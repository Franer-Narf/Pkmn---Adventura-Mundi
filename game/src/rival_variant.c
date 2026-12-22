#include "global.h"
#include "event_data.h"
#include "new_game.h"
#include "pokemon.h"
#include "rival_variant.h"
#include "strings.h"
#include "constants/characters.h"
#include "constants/event_objects.h"

// The Hoenn rival changes with two player names. A girl named Ari has Franer, with his own lines, and he
// and Elm's assistant trade looks. A boy named Franer has Ari, who is May with another name. The name
// decides it, so nothing is saved.

// Each text and the one that replaces it. Both end with NULL.
extern const u8 *const gRivalFranerTexts[][2];
extern const u8 *const gRivalAriTexts[][2];

#define GFX_LOOKS_COUNT (OBJ_EVENT_GFX_RIVAL_BRENDAN_FIELD_MOVE - OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL + 1)
STATIC_ASSERT(OBJ_EVENT_GFX_JOHTO_BRENDAN_MACH_BIKE - OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL == OBJ_EVENT_GFX_RIVAL_BRENDAN_MACH_BIKE - OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
           && OBJ_EVENT_GFX_JOHTO_BRENDAN_ACRO_BIKE - OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL == OBJ_EVENT_GFX_RIVAL_BRENDAN_ACRO_BIKE - OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
           && OBJ_EVENT_GFX_JOHTO_BRENDAN_SURFING - OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL == OBJ_EVENT_GFX_RIVAL_BRENDAN_SURFING - OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
           && OBJ_EVENT_GFX_JOHTO_BRENDAN_FIELD_MOVE - OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL == GFX_LOOKS_COUNT - 1, BothLooksHaveTheSameOrder);

static bool32 IsPlayerNamed(const u8 *lowercaseName)
{
    for (u32 i = 0; i <= PLAYER_NAME_LENGTH; i++)
    {
        u32 c = gSaveBlock2Ptr->playerName[i];

        if (c >= CHAR_A && c <= CHAR_Z)
            c += CHAR_a - CHAR_A;
        if (c != lowercaseName[i])
            return FALSE;
        if (c == EOS)
            return TRUE;
    }
    return FALSE;
}

u32 RivalVariant_Get(void)
{
    static const u8 sAri[] = {CHAR_a, CHAR_r, CHAR_i, EOS};
    static const u8 sFraner[] = {CHAR_f, CHAR_r, CHAR_a, CHAR_n, CHAR_e, CHAR_r, EOS};

    if (gSaveBlock2Ptr->playerGender == FEMALE)
        return IsPlayerNamed(sAri) ? RIVAL_VARIANT_FRANER : RIVAL_VARIANT_NONE;
    return IsPlayerNamed(sFraner) ? RIVAL_VARIANT_ARI : RIVAL_VARIANT_NONE;
}

void RivalVariant_ScrGet(struct ScriptContext *ctx)
{
    gSpecialVar_Result = RivalVariant_Get();
}

// An Eevee as strong as the Egg the game starts with.
void RivalVariant_ScrGiveEgg(struct ScriptContext *ctx)
{
    struct Pokemon egg;

    CreateEggWithStarterStats(&egg, SPECIES_EEVEE, TRUE);
    gSpecialVar_Result = GiveCapturedMonToPlayer(&egg);
}

const u8 *RivalVariant_GetText(const u8 *text)
{
    u32 variant = RivalVariant_Get();
    const u8 *const (*texts)[2] = variant == RIVAL_VARIANT_FRANER ? gRivalFranerTexts : gRivalAriTexts;

    if (variant == RIVAL_VARIANT_NONE)
        return text;

    for (u32 i = 0; texts[i][0] != NULL; i++)
    {
        if (texts[i][0] == text)
            return texts[i][1];
    }
    return text;
}

const u8 *RivalVariant_GetTrainerName(enum TrainerPicID pic, const u8 *name)
{
    if (pic == TRAINER_PIC_BRENDAN && RivalVariant_Get() == RIVAL_VARIANT_FRANER)
        return gText_TrainerName_Franer;
    if (pic == TRAINER_PIC_MAY && RivalVariant_Get() == RIVAL_VARIANT_ARI)
        return gText_TrainerName_Ari;
    return name;
}

enum TrainerPicID RivalVariant_GetTrainerPic(enum TrainerPicID pic)
{
    if ((pic != TRAINER_PIC_BRENDAN && pic != TRAINER_PIC_JOHTO_BRENDAN) || RivalVariant_Get() != RIVAL_VARIANT_FRANER)
        return pic;
    return pic == TRAINER_PIC_BRENDAN ? TRAINER_PIC_JOHTO_BRENDAN : TRAINER_PIC_BRENDAN;
}

u32 RivalVariant_GetGraphicsId(u32 graphicsId)
{
    u32 rival = graphicsId - OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL;
    u32 johto = graphicsId - OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL;

    if ((rival >= GFX_LOOKS_COUNT && johto >= GFX_LOOKS_COUNT) || RivalVariant_Get() != RIVAL_VARIANT_FRANER)
        return graphicsId;
    return rival < GFX_LOOKS_COUNT ? OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL + rival : OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL + johto;
}
