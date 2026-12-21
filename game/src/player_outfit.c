#include "global.h"
#include "player_outfit.h"
#include "event_data.h"
#include "palette.h"
#include "data.h"
#include "sprite.h"
#include "trainer_pokemon_sprites.h"
#include "constants/event_objects.h"
#include "constants/vars.h"

struct OutfitStyle
{
    const u8 *name;
    enum TrainerPicID trainerPics[GENDER_COUNT];
    u16 paletteTags[GENDER_COUNT];
    const u16 *overworldPalettes[GENDER_COUNT];
};

extern const u16 gObjectEventPal_Brendan[];
extern const u16 gObjectEventPal_May[];
extern const u16 gObjectEventPal_PlayerFrlg[];
extern const u16 gObjectEventPal_JohtoBrendan[];
extern const u16 gObjectEventPal_JohtoMay[];
static const u8 sName_Kanto[] = _("Kanto");
static const u8 sName_Johto[] = _("Johto");
static const u8 sName_Hoenn[] = _("Hoenn");

// Indexed by style. The legacy ORIGINAL style is never selected: NormalizePlayerAppearance
// turns it into Hoenn, which uses the same original Brendan/May graphics.
static const struct OutfitStyle sOutfitStyles[PLAYER_OUTFIT_STYLE_COUNT] =
{
    [PLAYER_OUTFIT_STYLE_KANTO] =
    {sName_Kanto, {TRAINER_PIC_RED, TRAINER_PIC_LEAF},
     {OBJ_EVENT_PAL_TAG_KANTO_BRENDAN, OBJ_EVENT_PAL_TAG_KANTO_MAY},
     {gObjectEventPal_PlayerFrlg, gObjectEventPal_PlayerFrlg}},
    [PLAYER_OUTFIT_STYLE_JOHTO] =
    {sName_Johto, {TRAINER_PIC_JOHTO_BRENDAN, TRAINER_PIC_JOHTO_MAY},
     {OBJ_EVENT_PAL_TAG_JOHTO_BRENDAN, OBJ_EVENT_PAL_TAG_JOHTO_MAY},
     {gObjectEventPal_JohtoBrendan, gObjectEventPal_JohtoMay}},
    [PLAYER_OUTFIT_STYLE_HOENN] =
    {sName_Hoenn, {TRAINER_PIC_BRENDAN, TRAINER_PIC_MAY},
     {OBJ_EVENT_PAL_TAG_BRENDAN, OBJ_EVENT_PAL_TAG_MAY},
     {gObjectEventPal_Brendan, gObjectEventPal_May}},
};

// Picker order: Hoenn, Johto, Kanto.
static const u16 sAppearances[PLAYER_APPEARANCE_COUNT] =
{
    PLAYER_APPEARANCE_HOENN,
    PLAYER_APPEARANCE_JOHTO,
    PLAYER_APPEARANCE_KANTO,
};

// Row 0 holds the original Brendan/May ids every caller passes in. Hoenn maps to the same
// row; its legacy OBJ_EVENT_GFX_HOENN_* ids point at the original graphics too.
static const u16 sOutfitGraphics[PLAYER_OUTFIT_STYLE_COUNT][GENDER_COUNT][9] =
{
    [PLAYER_OUTFIT_STYLE_ORIGINAL] = {
        {OBJ_EVENT_GFX_BRENDAN_NORMAL, OBJ_EVENT_GFX_BRENDAN_MACH_BIKE, OBJ_EVENT_GFX_BRENDAN_ACRO_BIKE, OBJ_EVENT_GFX_BRENDAN_SURFING, OBJ_EVENT_GFX_BRENDAN_FIELD_MOVE, OBJ_EVENT_GFX_BRENDAN_FISHING, OBJ_EVENT_GFX_BRENDAN_WATERING, OBJ_EVENT_GFX_BRENDAN_UNDERWATER, OBJ_EVENT_GFX_BRENDAN_DECORATING},
        {OBJ_EVENT_GFX_MAY_NORMAL, OBJ_EVENT_GFX_MAY_MACH_BIKE, OBJ_EVENT_GFX_MAY_ACRO_BIKE, OBJ_EVENT_GFX_MAY_SURFING, OBJ_EVENT_GFX_MAY_FIELD_MOVE, OBJ_EVENT_GFX_MAY_FISHING, OBJ_EVENT_GFX_MAY_WATERING, OBJ_EVENT_GFX_MAY_UNDERWATER, OBJ_EVENT_GFX_MAY_DECORATING},
    },
    [PLAYER_OUTFIT_STYLE_KANTO] = {
        {OBJ_EVENT_GFX_KANTO_BRENDAN_NORMAL, OBJ_EVENT_GFX_KANTO_BRENDAN_MACH_BIKE, OBJ_EVENT_GFX_KANTO_BRENDAN_ACRO_BIKE, OBJ_EVENT_GFX_KANTO_BRENDAN_SURFING, OBJ_EVENT_GFX_KANTO_BRENDAN_FIELD_MOVE, OBJ_EVENT_GFX_KANTO_BRENDAN_FISHING, OBJ_EVENT_GFX_KANTO_BRENDAN_WATERING, OBJ_EVENT_GFX_KANTO_BRENDAN_UNDERWATER, OBJ_EVENT_GFX_KANTO_BRENDAN_DECORATING},
        {OBJ_EVENT_GFX_KANTO_MAY_NORMAL, OBJ_EVENT_GFX_KANTO_MAY_MACH_BIKE, OBJ_EVENT_GFX_KANTO_MAY_ACRO_BIKE, OBJ_EVENT_GFX_KANTO_MAY_SURFING, OBJ_EVENT_GFX_KANTO_MAY_FIELD_MOVE, OBJ_EVENT_GFX_KANTO_MAY_FISHING, OBJ_EVENT_GFX_KANTO_MAY_WATERING, OBJ_EVENT_GFX_KANTO_MAY_UNDERWATER, OBJ_EVENT_GFX_KANTO_MAY_DECORATING},
    },
    [PLAYER_OUTFIT_STYLE_JOHTO] = {
        {OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL, OBJ_EVENT_GFX_JOHTO_BRENDAN_MACH_BIKE, OBJ_EVENT_GFX_JOHTO_BRENDAN_ACRO_BIKE, OBJ_EVENT_GFX_JOHTO_BRENDAN_SURFING, OBJ_EVENT_GFX_JOHTO_BRENDAN_FIELD_MOVE, OBJ_EVENT_GFX_JOHTO_BRENDAN_FISHING, OBJ_EVENT_GFX_JOHTO_BRENDAN_WATERING, OBJ_EVENT_GFX_JOHTO_BRENDAN_UNDERWATER, OBJ_EVENT_GFX_JOHTO_BRENDAN_DECORATING},
        {OBJ_EVENT_GFX_JOHTO_MAY_NORMAL, OBJ_EVENT_GFX_JOHTO_MAY_MACH_BIKE, OBJ_EVENT_GFX_JOHTO_MAY_ACRO_BIKE, OBJ_EVENT_GFX_JOHTO_MAY_SURFING, OBJ_EVENT_GFX_JOHTO_MAY_FIELD_MOVE, OBJ_EVENT_GFX_JOHTO_MAY_FISHING, OBJ_EVENT_GFX_JOHTO_MAY_WATERING, OBJ_EVENT_GFX_JOHTO_MAY_UNDERWATER, OBJ_EVENT_GFX_JOHTO_MAY_DECORATING},
    },
    [PLAYER_OUTFIT_STYLE_HOENN] = {
        {OBJ_EVENT_GFX_HOENN_BRENDAN_NORMAL, OBJ_EVENT_GFX_HOENN_BRENDAN_MACH_BIKE, OBJ_EVENT_GFX_HOENN_BRENDAN_ACRO_BIKE, OBJ_EVENT_GFX_HOENN_BRENDAN_SURFING, OBJ_EVENT_GFX_HOENN_BRENDAN_FIELD_MOVE, OBJ_EVENT_GFX_HOENN_BRENDAN_FISHING, OBJ_EVENT_GFX_HOENN_BRENDAN_WATERING, OBJ_EVENT_GFX_HOENN_BRENDAN_UNDERWATER, OBJ_EVENT_GFX_HOENN_BRENDAN_DECORATING},
        {OBJ_EVENT_GFX_HOENN_MAY_NORMAL, OBJ_EVENT_GFX_HOENN_MAY_MACH_BIKE, OBJ_EVENT_GFX_HOENN_MAY_ACRO_BIKE, OBJ_EVENT_GFX_HOENN_MAY_SURFING, OBJ_EVENT_GFX_HOENN_MAY_FIELD_MOVE, OBJ_EVENT_GFX_HOENN_MAY_FISHING, OBJ_EVENT_GFX_HOENN_MAY_WATERING, OBJ_EVENT_GFX_HOENN_MAY_UNDERWATER, OBJ_EVENT_GFX_HOENN_MAY_DECORATING},
    },
};

static u32 GetStyle(u16 selection)
{
    return NormalizePlayerAppearance(selection) / PLAYER_OUTFIT_COLOR_COUNT;
}

// Deterministic and idempotent 9.2 -> 9.4 conversion: keep the regional style of any
// style/color pair, and read the original style and every invalid value as Hoenn.
u16 NormalizePlayerAppearance(u16 value)
{
    u16 style = value / PLAYER_OUTFIT_COLOR_COUNT;
    if (value >= PLAYER_OUTFIT_STYLE_COUNT * PLAYER_OUTFIT_COLOR_COUNT || style == PLAYER_OUTFIT_STYLE_ORIGINAL)
        return PLAYER_APPEARANCE_DEFAULT;
    return style * PLAYER_OUTFIT_COLOR_COUNT;
}

u16 GetPlayerAppearanceByIndex(u8 index)
{
    return sAppearances[index % PLAYER_APPEARANCE_COUNT];
}

u8 GetPlayerAppearanceIndex(u16 value)
{
    u32 i;
    value = NormalizePlayerAppearance(value);
    for (i = 0; i < PLAYER_APPEARANCE_COUNT; i++)
        if (sAppearances[i] == value)
            return i;
    return 0;
}

u16 GetEquippedPlayerOutfit(void)
{
    return NormalizePlayerAppearance(VarGet(VAR_PLAYER_PALETTE));
}

const u8 *GetOutfitStyleName(u16 selection)
{
    return sOutfitStyles[GetStyle(selection)].name;
}

u16 GetOriginalOutfitGraphicsId(u16 graphicsId)
{
    u32 style, gender, pose;
    for (style = 1; style < PLAYER_OUTFIT_STYLE_COUNT; style++)
        for (gender = 0; gender < GENDER_COUNT; gender++)
            for (pose = 0; pose < ARRAY_COUNT(sOutfitGraphics[0][0]); pose++)
                if (sOutfitGraphics[style][gender][pose] == graphicsId)
                    return sOutfitGraphics[0][gender][pose];
    return graphicsId;
}

u16 GetOutfitGraphicsId(u16 selection, u16 originalGraphicsId)
{
    u32 gender, pose;
    u32 style = GetStyle(selection);
    // Hoenn hands out the original ids so every vanilla Brendan/May comparison keeps working.
    if (style == PLAYER_OUTFIT_STYLE_HOENN)
        style = PLAYER_OUTFIT_STYLE_ORIGINAL;
    originalGraphicsId = GetOriginalOutfitGraphicsId(originalGraphicsId);
    for (gender = 0; gender < GENDER_COUNT; gender++)
        for (pose = 0; pose < ARRAY_COUNT(sOutfitGraphics[0][0]); pose++)
            if (sOutfitGraphics[0][gender][pose] == originalGraphicsId)
                return sOutfitGraphics[style][gender][pose];
    return originalGraphicsId;
}

enum TrainerPicID GetOutfitTrainerPic(u16 selection, enum Gender gender)
{
    return sOutfitStyles[GetStyle(selection)].trainerPics[gender == FEMALE];
}

enum TrainerPicID GetEquippedOutfitTrainerPic(void)
{
    return GetOutfitTrainerPic(GetEquippedPlayerOutfit(), gSaveBlock2Ptr->playerGender);
}

u16 GetOutfitPaletteTag(u16 selection, enum Gender gender)
{
    return sOutfitStyles[GetStyle(selection)].paletteTags[gender == FEMALE];
}

void LoadOutfitPalette(u16 selection, enum Gender gender, enum PlayerOutfitPaletteLayout layout, u16 offset)
{
    const struct OutfitStyle *style = &sOutfitStyles[GetStyle(selection)];
    gender = gender == FEMALE;
    if (layout == OUTFIT_PALETTE_OVERWORLD)
        LoadPalette(style->overworldPalettes[gender], offset, PLTT_SIZE_4BPP);
    else if (layout == OUTFIT_PALETTE_FRONT)
        LoadPalette(GetTrainerFrontPicPalette(style->trainerPics[gender]), offset, PLTT_SIZE_4BPP);
    else
        LoadPalette(GetTrainerBackPicPalette(style->trainerPics[gender]), offset, PLTT_SIZE_4BPP);
}

u16 CreateEquippedOutfitTrainerSprite(s16 x, s16 y, u8 paletteSlot, u16 paletteTag)
{
    u16 spriteId = CreateTrainerPicSprite(GetEquippedOutfitTrainerPic(), TRUE, x, y, paletteSlot, paletteTag);
    if (spriteId < MAX_SPRITES)
        LoadOutfitPalette(GetEquippedPlayerOutfit(), gSaveBlock2Ptr->playerGender, OUTFIT_PALETTE_FRONT, OBJ_PLTT_ID(gSprites[spriteId].oam.paletteNum));
    return spriteId;
}
