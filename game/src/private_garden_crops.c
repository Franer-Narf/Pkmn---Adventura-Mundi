#include "global.h"
#include "berry.h"
#include "bg.h"
#include "clock.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "item_menu.h"
#include "overworld.h"
#include "palette.h"
#include "play_time.h"
#include "private_garden.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "constants/berry.h"
#include "constants/items.h"
#include "constants/layouts.h"

#define PRIVATE_GARDEN_MARKER 0x34445247 // GRD4 in the save
#define CROP_FIRST_BG_TILE 836
#define CROP_TILES_PER_FRAME 4
#define CROP_BED_HEIGHT 2
#define WELL_BERRY_CHANCE 50 // percent of the days

static const struct
{
    u8 x;
    u8 y;
    u8 width;
} sCropBeds[] =
{
    {5, 8, 3}, {22, 9, 3}, {4, 14, 4}, {22, 14, 4},
};

static const enum Item sWellBerries[] =
{
    ITEM_LIECHI_BERRY, ITEM_GANLON_BERRY, ITEM_SALAC_BERRY, ITEM_PETAYA_BERRY, ITEM_APICOT_BERRY,
    ITEM_LANSAT_BERRY, ITEM_STARF_BERRY, ITEM_ENIGMA_BERRY, ITEM_MICLE_BERRY, ITEM_CUSTAP_BERRY,
    ITEM_JABOCA_BERRY, ITEM_ROWAP_BERRY, ITEM_KEE_BERRY, ITEM_MARANGA_BERRY,
};

static const u32 sCropTiles[] = INCGFX_U32("graphics/field/private_garden_crops.png", ".4bpp");
static const u16 ALIGNED(4) sCropPalette[] = INCGFX_U16("graphics/field/private_garden_crops.png", ".gbapal");

STATIC_ASSERT(BERRY_TREE_PRIVATE_GARDEN_FIRST + BERRY_TREE_PRIVATE_GARDEN_LEGACY_COUNT == BERRY_TREES_COUNT, PrivateGardenLegacyRange);
STATIC_ASSERT(ARRAY_COUNT(sCropTiles) * sizeof(u32) == (4 + 6) * CROP_TILES_PER_FRAME * TILE_SIZE_4BPP, PrivateGardenCropTileCount);

struct BerryTree *PrivateGarden_GetCrop(u32 index)
{
    if (index >= BERRY_TREE_PRIVATE_GARDEN_COUNT)
        return NULL;
    if (index < BERRY_TREE_PRIVATE_GARDEN_LEGACY_COUNT)
        return &gSaveBlock1Ptr->berryTrees[BERRY_TREE_PRIVATE_GARDEN_FIRST + index];
    return &gSaveBlock1Ptr->privateGardenTrees[index - BERRY_TREE_PRIVATE_GARDEN_LEGACY_COUNT];
}

void PrivateGarden_InitCrops(void)
{
    bool32 initialized = gSaveBlock1Ptr->privateGardenMarker == PRIVATE_GARDEN_MARKER;

    for (u32 i = 0; i < BERRY_TREE_PRIVATE_GARDEN_COUNT; i++)
    {
        struct BerryTree *crop = PrivateGarden_GetCrop(i);
        if (!initialized || crop->berry > NUM_BERRIES || crop->stage > BERRY_STAGE_BERRIES
         || crop->berry == BERRY_ID_NONE || crop->stage == BERRY_STAGE_NO_BERRY
         || (crop->stage == BERRY_STAGE_BERRIES && crop->berryYield == 0))
            *crop = (struct BerryTree){0};
    }
    gSaveBlock1Ptr->privateGardenMarker = PRIVATE_GARDEN_MARKER;
}

static struct BerryTree *GetCropAt(s32 x, s32 y)
{
    u32 base = 0;
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;

    for (u32 i = 0; i < ARRAY_COUNT(sCropBeds); i++)
    {
        u32 dx = x - sCropBeds[i].x;
        u32 dy = y - sCropBeds[i].y;
        u32 width = sCropBeds[i].width;
        if (dx < width && dy < CROP_BED_HEIGHT)
            return PrivateGarden_GetCrop(base + dy * width + dx);
        base += width * CROP_BED_HEIGHT;
    }
    return NULL;
}

bool32 PrivateGarden_IsCropPlot(s32 x, s32 y)
{
    return PrivateGarden_IsCurrentMap() && GetCropAt(x, y) != NULL;
}

static struct BerryTree *GetFacingCrop(void)
{
    s16 x, y;
    if (!PrivateGarden_IsCurrentMap())
        return NULL;
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    return GetCropAt(x, y);
}

bool32 PrivateGarden_IsFacingEmptyPlot(void)
{
    const struct BerryTree *crop = GetFacingCrop();
    return crop != NULL && crop->stage == BERRY_STAGE_NO_BERRY;
}

bool32 PrivateGarden_TryWaterCrop(void)
{
    struct BerryTree *crop = GetFacingCrop();
    if (crop == NULL || !CheckBagHasItem(ITEM_WAILMER_PAIL, 1))
        return FALSE;
    DoTimeBasedEvents();
    if (crop->stage < BERRY_STAGE_PLANTED || crop->stage > BERRY_STAGE_FLOWERING)
        return FALSE;
    return WaterBerryTree(crop);
}

static void RedrawFacingCrop(void)
{
    s16 x, y;
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    CurrentMapDrawMetatileAt(x, y);
}

void PrivateGarden_ScrInspectCrop(struct ScriptContext *ctx)
{
    const struct BerryTree *crop = GetFacingCrop();
    if (crop != NULL)
        DoTimeBasedEvents();
    gSpecialVar_0x8004 = crop == NULL ? BERRY_STAGE_NO_BERRY : crop->stage;
    gSpecialVar_0x8006 = 0;
    if (crop != NULL && crop->berry != BERRY_ID_NONE)
    {
        gSpecialVar_0x8006 = crop->berryYield;
        CopyItemNameHandlePlural(BerryTypeToItemId(crop->berry), gStringVar1,
            crop->stage == BERRY_STAGE_BERRIES ? crop->berryYield : 1);
    }
}

void PrivateGarden_ScrPlantCrop(struct ScriptContext *ctx)
{
    struct BerryTree *crop = GetFacingCrop();
    enum BerryId berry = ItemIdToBerryType(gSpecialVar_ItemId);
    gSpecialVar_Result = FALSE;
    if (crop == NULL || crop->stage != BERRY_STAGE_NO_BERRY || berry == BERRY_ID_NONE)
        return;
    DoTimeBasedEvents();
    if (!RemoveBagItem(gSpecialVar_ItemId, 1))
        return;

    *crop = (struct BerryTree){0};
    InitPlantedBerryTree(crop, berry, BERRY_STAGE_PLANTED, TRUE);
    CopyItemNameHandlePlural(gSpecialVar_ItemId, gStringVar1, 1);
    RedrawFacingCrop();
    gSpecialVar_Result = TRUE;
}

void PrivateGarden_ScrPickCrop(struct ScriptContext *ctx)
{
    struct BerryTree *crop = GetFacingCrop();
    gSpecialVar_Result = FALSE;
    if (crop == NULL || crop->stage != BERRY_STAGE_BERRIES || crop->berryYield == 0)
        return;
    if (!AddBagItem(BerryTypeToItemId(crop->berry), crop->berryYield))
        return;

    *crop = (struct BerryTree){0};
    RedrawFacingCrop();
    gSpecialVar_Result = TRUE;
}

void PrivateGarden_ScrWaterCrop(struct ScriptContext *ctx)
{
    gSpecialVar_Result = PrivateGarden_TryWaterCrop();
}

static u16 GetWellDay(void)
{
    return (u16)(AdventuraTime_GetDay() + 1);
}

// The day and the daily seed decide the Berry, so a reload or a full Bag cannot change it.
void PrivateGarden_ScrRollWellBerry(struct ScriptContext *ctx)
{
    rng_value_t rng;

    DoTimeBasedEvents();
    gSpecialVar_Result = ITEM_NONE;
    if (VarGet(VAR_PRIVATE_GARDEN_WELL_DAY) == GetWellDay())
        return;

    rng = LocalRandomSeed((gSaveBlock1Ptr->dailySeed ^ PRIVATE_GARDEN_MARKER) + GetWellDay());
    if (LocalRandom(&rng) % 100 < WELL_BERRY_CHANCE)
        gSpecialVar_Result = sWellBerries[LocalRandom(&rng) % ARRAY_COUNT(sWellBerries)];
}

void PrivateGarden_ScrEmptyWell(struct ScriptContext *ctx)
{
    VarSet(VAR_PRIVATE_GARDEN_WELL_DAY, GetWellDay());
}

void PrivateGarden_LoadCropTiles(void)
{
    LoadBgTiles(2, sCropTiles, sizeof(sCropTiles), CROP_FIRST_BG_TILE);
}

void PrivateGarden_LoadCropPalette(bool8 skipFaded)
{
    if (skipFaded)
        CpuCopy16(sCropPalette, &gPlttBufferUnfaded[PLTT_ID(PRIVATE_GARDEN_CROP_BG_PALETTE)], sizeof(sCropPalette));
    else
        LoadPalette(sCropPalette, PLTT_ID(PRIVATE_GARDEN_CROP_BG_PALETTE), sizeof(sCropPalette));
}

void PrivateGarden_DrawCrop(s32 x, s32 y, u16 offset)
{
    const struct BerryTree *crop = GetCropAt(x, y);
    u16 tile;
    u32 frame;

    if (crop == NULL || crop->stage < BERRY_STAGE_PLANTED || crop->stage > BERRY_STAGE_BERRIES)
        return;

    frame = crop->stage - BERRY_STAGE_PLANTED;
    if (crop->stage == BERRY_STAGE_BERRIES)
        frame += GetBerryInfo(crop->berry)->color;

    // The plots have a transparent top layer over their permanent soil graphics.
    tile = (PRIVATE_GARDEN_CROP_BG_PALETTE << 12) | (CROP_FIRST_BG_TILE + frame * CROP_TILES_PER_FRAME);
    gOverworldTilemapBuffer_Bg1[offset] = tile;
    gOverworldTilemapBuffer_Bg1[offset + 1] = tile + 1;
    gOverworldTilemapBuffer_Bg1[offset + 0x20] = tile + 2;
    gOverworldTilemapBuffer_Bg1[offset + 0x21] = tile + 3;
}

void PrivateGarden_RedrawCrops(void)
{
    if (gMapHeader.mapLayoutId != LAYOUT_PRIVATE_ISLAND_GARDEN || gOverworldTilemapBuffer_Bg1 == NULL)
        return;

    for (u32 i = 0; i < ARRAY_COUNT(sCropBeds); i++)
        for (u32 dy = 0; dy < CROP_BED_HEIGHT; dy++)
            for (u32 dx = 0; dx < sCropBeds[i].width; dx++)
                CurrentMapDrawMetatileAt(sCropBeds[i].x + MAP_OFFSET + dx, sCropBeds[i].y + MAP_OFFSET + dy);
}
