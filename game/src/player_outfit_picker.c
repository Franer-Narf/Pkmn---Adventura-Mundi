#include "global.h"
#include "player_outfit.h"
#include "main.h"
#include "task.h"
#include "menu.h"
#include "window.h"
#include "text.h"
#include "text_window.h"
#include "palette.h"
#include "sprite.h"
#include "trainer_pokemon_sprites.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "event_data.h"
#include "overworld.h"
#include "field_screen_effect.h"
#include "script.h"
#include "sound.h"
#include "constants/event_objects.h"
#include "constants/songs.h"
#include "constants/vars.h"

#define OUTFIT_PREVIEW_TRAINER_TAG 0xF374
#define OUTFIT_PREVIEW_OVERWORLD_TAG 0xF375

struct PlayerOutfitPicker
{
    u16 selection;
    bool8 active;
    bool8 intro;
    u8 windowId;
    u8 trainerSpriteId;
    u8 overworldSpriteId;
    void (*callback)(bool8 confirmed);
};

EWRAM_DATA struct PlayerOutfitPicker gPlayerOutfitPicker = {0};

// The picker shares bg0 with whatever screen opens it. In the field the standard window tiles
// are free. In the Birch intro bg0 uses charblock 3 with its tilemap at tile 0x180. The
// picker opens after the gender menu closes, so its window reuses the tiles of Birch's menu
// windows 1 and 2 (0x6D-0xF2, both redrawn from their own buffers when shown again), and its
// frame goes in the free tiles just below the tilemap (0x170-0x178); Birch keeps 0xF3-0x16F
// for its own frame and message box.
#define PICKER_WIDTH 13
#define PICKER_HEIGHT 10
#define INTRO_BASE_BLOCK 0x6D
#define INTRO_FRAME_TILE 0x170

static const struct WindowTemplate sWindow =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = PICKER_WIDTH,
    .height = PICKER_HEIGHT,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sIntroWindow =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = PICKER_WIDTH,
    .height = PICKER_HEIGHT,
    .paletteNum = 15,
    .baseBlock = INTRO_BASE_BLOCK,
};
static const u8 sTitle[] = _("CHOOSE YOUR LOOK");
static const u8 sIntroHelp[] = _("A: Confirm");
static const u8 sWardrobeHelp[] = _("A: Apply  B: Cancel");
static const u8 sCursor[] = _("{RIGHT_ARROW}");
// The lines are closer than the font is tall, so the text has no background.
static const u8 sTextColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};

static EWRAM_DATA struct SpriteTemplate sPreviewTemplate = {0};

static void DestroyPreviews(void)
{
    if (gPlayerOutfitPicker.trainerSpriteId < MAX_SPRITES)
        FreeAndDestroyTrainerPicSprite(gPlayerOutfitPicker.trainerSpriteId);
    if (gPlayerOutfitPicker.overworldSpriteId < MAX_SPRITES)
        DestroySpriteAndFreeResources(&gSprites[gPlayerOutfitPicker.overworldSpriteId]);
    FreeSpritePaletteByTag(OUTFIT_PREVIEW_TRAINER_TAG);
    FreeSpritePaletteByTag(OUTFIT_PREVIEW_OVERWORLD_TAG);
    gPlayerOutfitPicker.trainerSpriteId = MAX_SPRITES;
    gPlayerOutfitPicker.overworldSpriteId = MAX_SPRITES;
}

static void DrawPicker(void)
{
    u32 i;
    u8 window = gPlayerOutfitPicker.windowId;
    u32 count = GetPlayerAppearanceCount();
    u32 current = GetPlayerAppearanceIndex(gPlayerOutfitPicker.selection);
    u32 top = count > 4 ? 13 : 15;
    u32 step = count > 4 ? 11 : 13;
    FillWindowPixelBuffer(window, PIXEL_FILL(TEXT_COLOR_WHITE));
    AddTextPrinterParameterized3(window, FONT_NORMAL, 8, 0, sTextColors, 0, sTitle);
    for (i = 0; i < count; i++)
        AddTextPrinterParameterized3(window, FONT_NORMAL, 20, top + i * step, sTextColors, 0, GetOutfitStyleName(GetPlayerAppearanceByIndex(i), gSaveBlock2Ptr->playerGender));
    AddTextPrinterParameterized3(window, FONT_NORMAL, 7, top + current * step, sTextColors, 0, sCursor);
    AddTextPrinterParameterized3(window, FONT_SMALL, 8, 68, sTextColors, 0, gPlayerOutfitPicker.intro ? sIntroHelp : sWardrobeHelp);
    PutWindowTilemap(window);
    CopyWindowToVram(window, COPYWIN_FULL);
}

static bool8 CreatePreviews(void)
{
    enum Gender gender = gSaveBlock2Ptr->playerGender;
    u16 selection = gPlayerOutfitPicker.selection;
    u16 graphicsId = GetOutfitGraphicsId(selection, gender == FEMALE ? OBJ_EVENT_GFX_MAY_NORMAL : OBJ_EVENT_GFX_BRENDAN_NORMAL);
    const struct ObjectEventGraphicsInfo *info = GetObjectEventGraphicsInfo(graphicsId);
    u16 palette[16] = {0};
    struct SpritePalette spritePalette = {palette, OUTFIT_PREVIEW_OVERWORLD_TAG};
    u8 slot;
    u16 trainer;
    u32 i, freeSprites = 0;

    DestroyPreviews();
    // The sprite keeps this pointer and reads it again when destroyed, so it must outlive the call.
    sPreviewTemplate = (struct SpriteTemplate)
    {
        .tileTag = TAG_NONE,
        .paletteTag = OUTFIT_PREVIEW_OVERWORLD_TAG,
        .oam = info->oam,
        .anims = info->anims,
        .images = info->images,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };
    for (i = 0; i < MAX_SPRITES; i++)
        if (!gSprites[i].inUse)
            freeSprites++;
    if (freeSprites < 2)
        return FALSE;
    spritePalette.tag = OUTFIT_PREVIEW_TRAINER_TAG;
    if (LoadSpritePalette(&spritePalette) == 0xFF)
        return FALSE;
    spritePalette.tag = OUTFIT_PREVIEW_OVERWORLD_TAG;
    slot = LoadSpritePalette(&spritePalette);
    if (slot == 0xFF)
        return FALSE;
    trainer = CreateTrainerPicSprite(GetOutfitTrainerPic(selection, gender), TRUE, 159, 75, 0, OUTFIT_PREVIEW_TRAINER_TAG);
    if (trainer >= MAX_SPRITES)
        return FALSE;
    gPlayerOutfitPicker.trainerSpriteId = trainer;
    gSprites[trainer].oam.priority = 0;
    LoadOutfitPalette(selection, gender, OUTFIT_PALETTE_FRONT, OBJ_PLTT_ID(gSprites[trainer].oam.paletteNum));
    LoadOutfitPalette(selection, gender, OUTFIT_PALETTE_OVERWORLD, OBJ_PLTT_ID(slot));
    gPlayerOutfitPicker.overworldSpriteId = CreateSprite(&sPreviewTemplate, 210, 100, 0);
    if (gPlayerOutfitPicker.overworldSpriteId >= MAX_SPRITES)
    {
        FreeSpritePaletteByTag(OUTFIT_PREVIEW_OVERWORLD_TAG);
        return FALSE;
    }
    gSprites[gPlayerOutfitPicker.overworldSpriteId].oam.priority = 0;
    StartSpriteAnim(&gSprites[gPlayerOutfitPicker.overworldSpriteId], 0);
    return TRUE;
}

static void ClosePicker(u8 taskId, bool8 confirmed)
{
    void (*callback)(bool8) = gPlayerOutfitPicker.callback;
    if (confirmed)
        VarSet(VAR_PLAYER_PALETTE, gPlayerOutfitPicker.selection);
    DestroyPreviews();
    ClearStdWindowAndFrameToTransparent(gPlayerOutfitPicker.windowId, TRUE);
    RemoveWindow(gPlayerOutfitPicker.windowId);
    gPlayerOutfitPicker.active = FALSE;
    DestroyTask(taskId);
    callback(confirmed);
}

static void Task_OutfitPicker(u8 taskId)
{
    u16 selection = gPlayerOutfitPicker.selection;
    u8 index = GetPlayerAppearanceIndex(selection);
    if (!gTasks[taskId].data[0])
    {
        gTasks[taskId].data[0] = 1;
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        ClosePicker(taskId, TRUE);
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (!gPlayerOutfitPicker.intro)
            ClosePicker(taskId, FALSE);
        return;
    }
    if (JOY_NEW(DPAD_UP | DPAD_LEFT))
        index = (index + GetPlayerAppearanceCount() - 1) % GetPlayerAppearanceCount();
    else if (JOY_NEW(DPAD_DOWN | DPAD_RIGHT))
        index = (index + 1) % GetPlayerAppearanceCount();
    gPlayerOutfitPicker.selection = GetPlayerAppearanceByIndex(index);
    if (selection != gPlayerOutfitPicker.selection)
    {
        PlaySE(SE_SELECT);
        DrawPicker();
        if (!CreatePreviews())
        {
            gPlayerOutfitPicker.selection = selection;
            DrawPicker();
            if (!CreatePreviews())
                ClosePicker(taskId, FALSE);
        }
    }
}

bool8 OpenPlayerOutfitPicker(bool8 intro, void (*callback)(bool8 confirmed))
{
    u8 window;
    u16 frameTile;
    if (gPlayerOutfitPicker.active || GetTaskCount() >= NUM_TASKS)
        return FALSE;
    window = AddWindow(intro ? &sIntroWindow : &sWindow);
    if (window == WINDOW_NONE)
        return FALSE;
    gPlayerOutfitPicker.selection = intro ? PLAYER_APPEARANCE_DEFAULT : GetEquippedPlayerOutfit();
    gPlayerOutfitPicker.intro = intro;
    gPlayerOutfitPicker.windowId = window;
    gPlayerOutfitPicker.trainerSpriteId = MAX_SPRITES;
    gPlayerOutfitPicker.overworldSpriteId = MAX_SPRITES;
    gPlayerOutfitPicker.callback = callback;
    frameTile = intro ? INTRO_FRAME_TILE : STD_WINDOW_BASE_TILE_NUM;
    LoadUserWindowBorderGfx(window, frameTile, BG_PLTT_ID(14));
    Menu_LoadStdPalAt(BG_PLTT_ID(15));
    DrawStdFrameWithCustomTileAndPalette(window, FALSE, frameTile, 14);
    DrawPicker();
    if (!CreatePreviews())
    {
        DestroyPreviews();
        ClearStdWindowAndFrameToTransparent(window, TRUE);
        RemoveWindow(window);
        return FALSE;
    }
    gPlayerOutfitPicker.active = TRUE;
    CreateTask(Task_OutfitPicker, 1);
    return TRUE;
}

static void ReturnFromWardrobe(bool8 confirmed)
{
    if (confirmed)
        ObjectEventSetGraphicsId(&gObjectEvents[gPlayerAvatar.objectEventId], GetPlayerAvatarGraphicsIdByCurrentState());
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void ShowPlayerWardrobe(void)
{
    if (!OpenPlayerOutfitPicker(FALSE, ReturnFromWardrobe))
        ScriptContext_Enable();
}
