#include "global.h"
#include "data.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "new_game.h"
#include "overworld.h"
#include "pokemon.h"
#include "regions.h"
#include "rival_variant.h"
#include "strings.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/opponents.h"

// The Hoenn rival changes with two player names. A girl named Ari has Franer, with his own look and lines.
// A boy named Franer has Ari, who is May with another name and a black trench coat. The name decides it,
// so nothing is saved.

// Each text and the one that replaces it. Both end with NULL.
extern const u8 *const gRivalFranerTexts[][2];
extern const u8 *const gRivalAriTexts[][2];

#define GFX_LOOKS_COUNT (OBJ_EVENT_GFX_RIVAL_BRENDAN_FIELD_MOVE - OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL + 1)
#define SAME_ORDER(look, rival)    \
    (OBJ_EVENT_GFX_##look##_MACH_BIKE - OBJ_EVENT_GFX_##look##_NORMAL == OBJ_EVENT_GFX_##rival##_MACH_BIKE - OBJ_EVENT_GFX_##rival##_NORMAL    \
  && OBJ_EVENT_GFX_##look##_ACRO_BIKE - OBJ_EVENT_GFX_##look##_NORMAL == OBJ_EVENT_GFX_##rival##_ACRO_BIKE - OBJ_EVENT_GFX_##rival##_NORMAL    \
  && OBJ_EVENT_GFX_##look##_SURFING - OBJ_EVENT_GFX_##look##_NORMAL == OBJ_EVENT_GFX_##rival##_SURFING - OBJ_EVENT_GFX_##rival##_NORMAL    \
  && OBJ_EVENT_GFX_##look##_FIELD_MOVE - OBJ_EVENT_GFX_##look##_NORMAL == GFX_LOOKS_COUNT - 1    \
  && OBJ_EVENT_GFX_##rival##_FIELD_MOVE - OBJ_EVENT_GFX_##rival##_NORMAL == GFX_LOOKS_COUNT - 1)
STATIC_ASSERT(SAME_ORDER(FRANER, RIVAL_BRENDAN), FranerHasTheOrderOfBrendan);
STATIC_ASSERT(SAME_ORDER(ARI_COAT, RIVAL_MAY), AriHasTheOrderOfMay);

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
    u8 count = RIVAL_EGG_STEPS / RIVAL_EGG_STEPS_PER_COUNT;

    CreateEggWithStarterStats(&egg, SPECIES_EEVEE, TRUE);
    SetMonData(&egg, MON_DATA_FRIENDSHIP, &count);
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

// Franer and Ari have two Pokémon each in every team, whatever the rest of it is.
#define SIGNATURE_MONS 2
#define SIGNATURE_IV 31
#define SIGNATURE_EV (MAX_TOTAL_EVS / NUM_STATS)

static const u16 sSignatureMons[][SIGNATURE_MONS] =
{
    [RIVAL_VARIANT_FRANER] = {SPECIES_LATIOS, SPECIES_LATIAS},
    [RIVAL_VARIANT_ARI] = {SPECIES_LATIAS, SPECIES_LAPRAS},
};

// The Hoenn rival, except on Route 103, where the player has a single Pokémon.
static bool32 HasSignatureMons(u16 trainerId)
{
    switch (trainerId)
    {
    case TRAINER_BRENDAN_RUSTBORO_TREECKO:
    case TRAINER_BRENDAN_RUSTBORO_TORCHIC:
    case TRAINER_BRENDAN_RUSTBORO_MUDKIP:
    case TRAINER_BRENDAN_ROUTE_110_TREECKO:
    case TRAINER_BRENDAN_ROUTE_110_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_110_MUDKIP:
    case TRAINER_BRENDAN_ROUTE_119_TREECKO:
    case TRAINER_BRENDAN_ROUTE_119_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_119_MUDKIP:
    case TRAINER_BRENDAN_LILYCOVE_TREECKO:
    case TRAINER_BRENDAN_LILYCOVE_TORCHIC:
    case TRAINER_BRENDAN_LILYCOVE_MUDKIP:
    case TRAINER_COMPANION_BRENDAN_TREECKO:
    case TRAINER_COMPANION_BRENDAN_TORCHIC:
    case TRAINER_COMPANION_BRENDAN_MUDKIP:
        return RivalVariant_Get() == RIVAL_VARIANT_FRANER;
    case TRAINER_MAY_RUSTBORO_TREECKO:
    case TRAINER_MAY_RUSTBORO_TORCHIC:
    case TRAINER_MAY_RUSTBORO_MUDKIP:
    case TRAINER_MAY_ROUTE_110_TREECKO:
    case TRAINER_MAY_ROUTE_110_TORCHIC:
    case TRAINER_MAY_ROUTE_110_MUDKIP:
    case TRAINER_MAY_ROUTE_119_TREECKO:
    case TRAINER_MAY_ROUTE_119_TORCHIC:
    case TRAINER_MAY_ROUTE_119_MUDKIP:
    case TRAINER_MAY_LILYCOVE_TREECKO:
    case TRAINER_MAY_LILYCOVE_TORCHIC:
    case TRAINER_MAY_LILYCOVE_MUDKIP:
    case TRAINER_COMPANION_MAY_TREECKO:
    case TRAINER_COMPANION_MAY_TORCHIC:
    case TRAINER_COMPANION_MAY_MUDKIP:
        return RivalVariant_Get() == RIVAL_VARIANT_ARI;
    default:
        return FALSE;
    }
}

static bool32 IsSignatureMon(u32 variant, enum Species species)
{
    for (u32 i = 0; i < SIGNATURE_MONS; i++)
    {
        if (sSignatureMons[variant][i] == species)
            return TRUE;
    }
    return FALSE;
}

// Copies a team with the two Pokémon of a variant just before its last member, the starter. In a full team
// they take the place of the first members.
const struct Trainer *RivalVariant_AddSignatureMons(u32 variant, const struct Trainer *trainer, struct Trainer *copy, struct TrainerMon *party, u32 maxSize)
{
    u32 others = trainer->partySize - 1;
    u32 room = maxSize - SIGNATURE_MONS - 1;
    u32 size = 0;

    for (u32 i = others > room ? others - room : 0; i < others; i++)
    {
        if (!IsSignatureMon(variant, trainer->party[i].species))
            party[size++] = trainer->party[i];
    }
    for (u32 i = 0; i < SIGNATURE_MONS; i++)
    {
        party[size++] = (struct TrainerMon)
        {
            .species = sSignatureMons[variant][i],
            .lvl = trainer->party[others].lvl,
            .iv = TRAINER_PARTY_IVS(SIGNATURE_IV, SIGNATURE_IV, SIGNATURE_IV, SIGNATURE_IV, SIGNATURE_IV, SIGNATURE_IV),
            .ev = TRAINER_PARTY_EVS(SIGNATURE_EV, SIGNATURE_EV, SIGNATURE_EV, SIGNATURE_EV, SIGNATURE_EV, SIGNATURE_EV),
            .gender = TRAINER_MON_RANDOM_GENDER,
            .nature = trainer->party[others].nature,
            .ball = trainer->party[others].ball,
            .dynamaxLevel = trainer->party[others].dynamaxLevel,
        };
    }
    party[size++] = trainer->party[others];

    memcpy(copy, trainer, sizeof(*copy));
    copy->party = party;
    copy->partySize = size;
    return copy;
}

// Returns NULL for a Trainer whose team does not change.
const struct Trainer *RivalVariant_GetTrainer(u16 trainerId, struct Trainer *copy, struct TrainerMon *party, u32 maxSize)
{
    if (!HasSignatureMons(trainerId))
        return NULL;
    return RivalVariant_AddSignatureMons(RivalVariant_Get(), GetTrainerStructFromId(trainerId), copy, party, maxSize);
}

// Scaling gives every member the IVs and EVs of its Trainer, so these two get theirs back.
void RivalVariant_TrainSignatureMons(struct Pokemon *party, u16 trainerId)
{
    u32 iv = SIGNATURE_IV, ev = SIGNATURE_EV;

    if (!HasSignatureMons(trainerId))
        return;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &party[slot];

        if (!IsSignatureMon(RivalVariant_Get(), GetMonData(mon, MON_DATA_SPECIES)))
            continue;
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            SetMonData(mon, MON_DATA_HP_IV + stat, &iv);
            SetMonData(mon, MON_DATA_HP_EV + stat, &ev);
        }
        CalculateMonStats(mon);
        if (mon->hp != 0)
            SetMonData(mon, MON_DATA_HP, &mon->maxHP);
    }
}

// After the DYNAMO BADGE, the rival calls once to meet in the Oceanic Museum. In an older save, with the badge
// already won, the call comes on the first steps outdoors.
bool32 RivalVariant_ShouldCallToMuseum(void)
{
    if (FlagGet(FLAG_RIVAL_MUSEUM_CALL) || !FlagGet(FLAG_BADGE03_GET) || !FlagGet(FLAG_SYS_POKENAV_GET)
     || !FlagGet(FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_AQUA_GRUNTS)
     || RivalVariant_Get() == RIVAL_VARIANT_NONE || GetCurrentRegion() != REGION_HOENN)
        return FALSE;

    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        return TRUE;
    default:
        return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_MAUVILLE_CITY_GYM)
            && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_MAUVILLE_CITY_GYM);
    }
}

bool32 RivalVariant_IsWaitingInMuseum(void)
{
    return FlagGet(FLAG_RIVAL_MUSEUM_CALL) && !FlagGet(FLAG_RIVAL_MUSEUM_DONE) && RivalVariant_Get() != RIVAL_VARIANT_NONE;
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
    if (pic == TRAINER_PIC_BRENDAN && RivalVariant_Get() == RIVAL_VARIANT_FRANER)
        return TRAINER_PIC_FRANER;
    if (pic == TRAINER_PIC_MAY && RivalVariant_Get() == RIVAL_VARIANT_ARI)
        return TRAINER_PIC_ARI_COAT;
    return pic;
}

u32 RivalVariant_GetGraphicsId(u32 graphicsId)
{
    u32 brendan = graphicsId - OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL;
    u32 may = graphicsId - OBJ_EVENT_GFX_RIVAL_MAY_NORMAL;

    if (brendan < GFX_LOOKS_COUNT && RivalVariant_Get() == RIVAL_VARIANT_FRANER)
        return OBJ_EVENT_GFX_FRANER_NORMAL + brendan;
    if (may < GFX_LOOKS_COUNT && RivalVariant_Get() == RIVAL_VARIANT_ARI)
        return OBJ_EVENT_GFX_ARI_COAT_NORMAL + may;
    return graphicsId;
}
