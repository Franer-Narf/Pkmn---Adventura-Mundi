#include "global.h"
#include "companions.h"
#include "event_data.h"
#include "field_weather.h"
#include "item.h"
#include "overworld.h"
#include "play_time.h"
#include "player_outfit.h"
#include "pokemon.h"
#include "private_island.h"
#include "random.h"
#include "rtc.h"
#include "rival_variant.h"
#include "script.h"
#include "string_util.h"
#include "constants/battle_partner.h"
#include "constants/companions.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/sinnoh_ids.h"
#include "constants/vars.h"
#include "constants/weather.h"

// The young assistants of Birch, Oak, Elm and Rowan. Each save meets the ones of the other gender: they
// turn up now and then in quiet places, and the player can give one of them the Twin Bracelet.

#define FIRST_ENCOUNTER_DAYS 2
#define ENCOUNTER_MIN_DAYS 1
#define ENCOUNTER_RANGE_DAYS 3
#define COURTSHIP_EXTRA_DAYS 1  // From the bracelet to the wedding, where every talk counts.
#define PARTNER_SHARE 3         // The partner takes PARTNER_SHARE - 1 of every PARTNER_SHARE encounters,
#define ISLAND_VISIT_SHARE 3    // and spends ISLAND_VISIT_SHARE - 1 of every ISLAND_VISIT_SHARE days on the island.
#define SPECIAL_TALKS 5
#define SPECIAL_TALKS_FOR_SUNSET 3
#define TOGETHER_TALKS 5
#define FRIEND_TALKS 4
#define TOGETHER_GOODBYES 3
#define MARRIED_TALKS 8
#define MARRIED_AWAY (COMPANION_TEXT_VOWS - COMPANION_TEXT_AWAY1 + COMPANION_TEXT_NIGHT1 - COMPANION_TEXT_AWAY5)
#define MARRIED_AGAIN (COMPANION_TEXT_AT_HOME1 - COMPANION_TEXT_AGAIN_MARRIED1 + COMPANION_TEXT_AT_HOME7 - COMPANION_TEXT_AGAIN_MARRIED4)
#define MARRIED_AT_HOME (COMPANION_TEXT_AWAY1 - COMPANION_TEXT_AT_HOME1 + COMPANION_TEXT_AWAY5 - COMPANION_TEXT_AT_HOME7)
#define TALK_ROUNDS 3           // Every talk above has two more versions, and none comes back before the rest.
#define RETURN_DAYS 4           // Days without seeing each other at home for a warmer welcome.
#define NIGHT_TALK_SHARE 2

#define SEED_ENCOUNTER 0x436F6D70
#define SEED_ISLAND    0x49736C61
#define SEED_SPECIAL   0x53706563
#define SEED_TOGETHER  0x546F6765
#define SEED_NIGHT     0x4E696768

enum CompanionId
{
    COMPANION_NONE,
    COMPANION_HOENN,
    COMPANION_KANTO,
    COMPANION_JOHTO,
    COMPANION_SINNOH,
    COMPANIONS_COUNT,
};

struct CompanionState // VAR_COMPANION_STATE
{
    u16 partner:2;       // enum CompanionId, whoever has the bracelet
    u16 companion:2;     // enum CompanionId of the last encounter
    u16 place:4;         // 1 + index in sPlaces of the last encounter
    u16 specialTalks:3;  // Once married, the low bits of the next talk away from home
    u16 togetherTalk:3;  // Before the sunset, the next one of the special talks left over
    u16 together:1;
    u16 goodbyeHigh:1;
} __attribute__((packed, aligned(2)));

struct CompanionTalks // VAR_COMPANION_TALKS
{
    u16 friendTalks:6;   // 2 bits for each companion before Sinnoh
    u16 congratulated:3; // 1 bit for each companion before Sinnoh
    u16 goodbye:2;
    u16 gift:3;          // Index in sGifts of the last gift
    u16 proposalReady:1; // They have had all their talks as a couple. Once married, the high bit of the next talk away
    u16 married:1;
} __attribute__((packed, aligned(2)));

// What did not fit in the other two. In a save from before it, 0 leaves their meaning as it was.
struct CompanionExtra // VAR_COMPANION_EXTRA
{
    u16 partnerHigh:1;
    u16 companionHigh:1;
    u16 placeHigh:1;
    u16 friendTalksSinnoh:2;
    u16 congratulatedSinnoh:1;
    u16 coupleRound:2;   // Of togetherTalk
    u16 friendRounds:8;  // 2 bits for each companion
} __attribute__((packed, aligned(2)));

STATIC_ASSERT(sizeof(struct CompanionState) == sizeof(u16), CompanionStateFitsInOneVar);
STATIC_ASSERT(sizeof(struct CompanionTalks) == sizeof(u16), CompanionTalksFitInOneVar);
STATIC_ASSERT(sizeof(struct CompanionExtra) == sizeof(u16), CompanionExtraFitsInOneVar);

struct Encounter
{
    enum CompanionId companion;
    u8 activity;
    u8 gift;
    u8 spot; // Index in sIslandSpots
    u8 nextInDays;
};

extern const u8 *const gCompanionTexts[2 * (COMPANIONS_COUNT - 1)][COMPANION_TEXTS_COUNT];
extern const u8 *const gCompanionWeddingTexts[2 * (COMPANIONS_COUNT - 1)][COMPANION_WEDDING_TEXTS_COUNT];
extern const u8 *const gCompanionPersonalWeddingTexts[2][COMPANION_WEDDING_TEXTS_COUNT]; // Spoken by Franer and by Ari
extern const u8 *const gCompanionMoreTexts[2 * (COMPANIONS_COUNT - 1) + 2][COMPANION_MORE_TEXTS_COUNT]; // The last two are Franer's and Ari's
extern const u8 *const gCompanionNames[2 * (COMPANIONS_COUNT - 1)];

// In the order of COMPANION_TEXT_GREET_*. The save keeps the index of the last one, so new places go at the end.
static const u16 sPlaces[] =
{
    MAP_ROUTE104, MAP_VERDANTURF_TOWN, MAP_DEWFORD_TOWN, MAP_MOSSDEEP_CITY,
    MAP_ROUTE1, MAP_ROUTE25, MAP_CINNABAR_ISLAND, MAP_ONE_ISLAND_TREASURE_BEACH,
    MAP_ROUTE30, MAP_NATIONAL_PARK_NORMAL, MAP_AZALEA_TOWN, MAP_ROUTE39,
    MAP_FALLARBOR_TOWN, MAP_PACIFIDLOG_TOWN, MAP_FORTREE_CITY,
    MAP_LAVENDER_TOWN, MAP_CERULEAN_CITY, MAP_ROUTE12,
    MAP_ECRUTEAK_CITY, MAP_OLIVINE_CITY, MAP_CIANWOOD_CITY,
    MAP_FLOAROMA_TOWN, MAP_LAKE_VERITY, MAP_HEARTHOME_CITY,
    MAP_SOLACEON_TOWN, MAP_SNOWPOINT_CITY, MAP_SUNYSHORE_CITY,
};
#define FIRST_PLACES (COMPANION_TEXT_GREET_ISLAND1 - COMPANION_TEXT_GREET_ROUTE104)
STATIC_ASSERT(ARRAY_COUNT(sPlaces) - FIRST_PLACES == COMPANION_TEXT_GREET_BEACH - COMPANION_TEXT_GREET_FALLARBOR, OneGreetingPerPlace);
STATIC_ASSERT(ARRAY_COUNT(sPlaces) < 32, PlaceFitsInItsBits);

// In the order of gCompanionTexts: companions of a male player and then of a female player.
// HasMet keeps each of them away until the player has met them.
static const u16 sGraphics[] =
{
    OBJ_EVENT_GFX_RIVAL_MAY_NORMAL, OBJ_EVENT_GFX_GREEN_NORMAL, OBJ_EVENT_GFX_JOHTO_MAY_NORMAL, OBJ_EVENT_GFX_SINNOH_DAWN,
    OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL, OBJ_EVENT_GFX_RED_NORMAL, OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL, OBJ_EVENT_GFX_SINNOH_LUCAS,
};

static const u16 sWeddingGraphics[] =
{
    OBJ_EVENT_GFX_WEDDING_MAY, OBJ_EVENT_GFX_WEDDING_LEAF, OBJ_EVENT_GFX_WEDDING_LYRA, OBJ_EVENT_GFX_WEDDING_DAWN,
    OBJ_EVENT_GFX_WEDDING_BRENDAN, OBJ_EVENT_GFX_WEDDING_RED, OBJ_EVENT_GFX_WEDDING_ETHAN, OBJ_EVENT_GFX_WEDDING_LUCAS,
};

static const u8 sBattles[] =
{
    COMPANION_BATTLE_MAY, COMPANION_BATTLE_LEAF, COMPANION_BATTLE_LYRA, COMPANION_BATTLE_DAWN,
    COMPANION_BATTLE_BRENDAN, COMPANION_BATTLE_RED, COMPANION_BATTLE_ETHAN, COMPANION_BATTLE_LUCAS,
};

static const struct
{
    u16 item;
    u16 quantity;
} sGifts[] =
{
    {ITEM_ULTRA_BALL, 5}, {ITEM_DUSK_BALL, 5}, {ITEM_HEART_SCALE, 1},
    {ITEM_PP_UP, 1}, {ITEM_RARE_CANDY, 1}, {ITEM_STAR_PIECE, 1},
};

enum IslandSpotId
{
    SPOT_PIER, // The sunset on the island
    SPOT_LAKE,
    SPOT_FACADE,
    SPOT_KITCHEN,
    SPOT_FIREPLACE,
    SPOT_STUDY,
    SPOT_BEACH,
    SPOT_SUMMIT, // The proposal
    SPOT_GARDEN,
    SPOT_DINING_ROOM,
    SPOT_SOFA,
    SPOT_BEDROOM,
    SPOTS_COUNT,
};

enum SpotOpens
{
    OPENS_ALWAYS,
    OPENS_WITH_CHALET,
    OPENS_WHEN_MARRIED, // The greeting speaks of the proposal or of living together.
};

struct IslandSpot
{
    u16 map;
    u8 localId;
    u8 x;
    u8 y;
    u8 elevation;
    u8 opens; // enum SpotOpens
    u16 greeting;
};

static const struct IslandSpot sIslandSpots[SPOTS_COUNT] =
{
    [SPOT_PIER] = {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 47, 63, 3, OPENS_ALWAYS, COMPANION_TEXT_GREET_ISLAND1},
    [SPOT_LAKE] = {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 55, 47, 3, OPENS_ALWAYS, COMPANION_TEXT_GREET_ISLAND2},
    [SPOT_FACADE] = {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 46, 35, 4, OPENS_ALWAYS, COMPANION_TEXT_GREET_ISLAND3},
    [SPOT_KITCHEN] = {MAP_PRIVATE_ISLAND_CHALET1F, LOCALID_PRIVATE_CHALET1F_COMPANION, 4, 2, 3, OPENS_WITH_CHALET, COMPANION_TEXT_GREET_HOME1},
    [SPOT_FIREPLACE] = {MAP_PRIVATE_ISLAND_CHALET1F, LOCALID_PRIVATE_CHALET1F_COMPANION, 16, 4, 3, OPENS_WITH_CHALET, COMPANION_TEXT_GREET_HOME2},
    [SPOT_STUDY] = {MAP_PRIVATE_ISLAND_CHALET2F, LOCALID_PRIVATE_CHALET2F_COMPANION, 16, 4, 3, OPENS_WITH_CHALET, COMPANION_TEXT_GREET_HOME3},
    [SPOT_BEACH] = {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 56, 64, 3, OPENS_ALWAYS, COMPANION_TEXT_GREET_BEACH},
    [SPOT_SUMMIT] = {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 47, 8, 4, OPENS_WHEN_MARRIED, COMPANION_TEXT_GREET_SUMMIT},
    [SPOT_GARDEN] = {MAP_PRIVATE_ISLAND_GARDEN, LOCALID_PRIVATE_GARDEN_COMPANION, 21, 11, 3, OPENS_WHEN_MARRIED, COMPANION_TEXT_GREET_GARDEN},
    [SPOT_DINING_ROOM] = {MAP_PRIVATE_ISLAND_CHALET1F, LOCALID_PRIVATE_CHALET1F_COMPANION, 6, 8, 3, OPENS_WITH_CHALET, COMPANION_TEXT_GREET_DINING_ROOM},
    [SPOT_SOFA] = {MAP_PRIVATE_ISLAND_CHALET1F, LOCALID_PRIVATE_CHALET1F_COMPANION, 13, 7, 3, OPENS_WHEN_MARRIED, COMPANION_TEXT_GREET_SOFA},
    [SPOT_BEDROOM] = {MAP_PRIVATE_ISLAND_CHALET2F, LOCALID_PRIVATE_CHALET2F_COMPANION, 8, 3, 3, OPENS_WHEN_MARRIED, COMPANION_TEXT_GREET_BEDROOM},
};

static EWRAM_DATA bool8 sSunset = FALSE;
static EWRAM_DATA bool8 sJustMarried = FALSE; // On the way home from the church
static EWRAM_DATA u8 sActivity = 0;
static EWRAM_DATA u8 sIslandSpot = 0;
static EWRAM_DATA u8 sMarriedAgain = 0; // Goes through the lines for talking again on the same day
static EWRAM_DATA bool8 sLongAway = FALSE; // The player is back home after RETURN_DAYS

static struct CompanionState *GetState(void)
{
    return (struct CompanionState *)GetVarPointer(VAR_COMPANION_STATE);
}

static struct CompanionTalks *GetTalks(void)
{
    return (struct CompanionTalks *)GetVarPointer(VAR_COMPANION_TALKS);
}

static struct CompanionExtra *GetExtra(void)
{
    return (struct CompanionExtra *)GetVarPointer(VAR_COMPANION_EXTRA);
}

static enum CompanionId GetPartner(void)
{
    return GetState()->partner | (GetExtra()->partnerHigh << 2);
}

static enum CompanionId GetCompanion(void)
{
    return GetState()->companion | (GetExtra()->companionHigh << 2);
}

static void SetCompanion(enum CompanionId companion)
{
    GetState()->companion = companion;
    GetExtra()->companionHigh = companion >> 2;
}

static u32 GetLastPlace(void)
{
    return GetState()->place | (GetExtra()->placeHigh << 4);
}

static void SetLastPlace(u32 place)
{
    GetState()->place = place;
    GetExtra()->placeHigh = place >> 4;
}

static u16 GetToday(void)
{
    return AdventuraTime_GetDay() + 1; // 0 means never
}

static u32 GetCharacter(enum CompanionId companion)
{
    u32 character = companion - COMPANION_HOENN;

    return gSaveBlock2Ptr->playerGender == MALE ? character : character + COMPANIONS_COUNT - 1;
}

static bool32 HasMet(enum CompanionId companion)
{
    switch (companion)
    {
    case COMPANION_HOENN: return TRUE;
    case COMPANION_KANTO: return FlagGet(FLAG_COMPANION_MET_KANTO);
    case COMPANION_JOHTO: return FlagGet(FLAG_COMPANION_MET_JOHTO);
    default:              return FlagGet(FLAG_SINNOH_MET_ASSISTANTS); // COMPANION_SINNOH, in Sandgem Town
    }
}

static bool32 IsSunsetReady(void)
{
    const struct CompanionState *state = GetState();

    return GetPartner() != COMPANION_NONE && !state->together
        && state->specialTalks >= SPECIAL_TALKS_FOR_SUNSET && FlagGet(FLAG_JOHTO_CHAMPION);
}

static bool32 IsMarried(void)
{
    return GetTalks()->married && GetPartner() != COMPANION_NONE;
}

static bool32 CanGetMarried(void)
{
    return GetState()->together && GetPartner() != COMPANION_NONE && !GetTalks()->married;
}

// Franer and Ari have a wedding of their own.
static bool32 IsPersonalWedding(void)
{
    return RivalVariant_Get() != RIVAL_VARIANT_NONE && GetPartner() == COMPANION_HOENN;
}

// The wedding ends in the house of the island.
static bool32 IsProposalReady(void)
{
    return CanGetMarried() && GetTalks()->proposalReady && PrivateIsland_HasChalet();
}

static u32 GetCurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

// 1 + index in sPlaces, or 0.
static u32 GetCurrentPlace(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sPlaces); i++)
    {
        if (sPlaces[i] == GetCurrentMap())
            return i + 1;
    }
    return 0;
}

static u32 GetTrainerSeed(void)
{
    const u8 *id = gSaveBlock2Ptr->playerTrainerId;

    return id[0] | (id[1] << 8) | (id[2] << 16) | (id[3] << 24);
}

static u32 RollForSave(u32 seed, u32 sides)
{
    rng_value_t rng = LocalRandomSeed(GetTrainerSeed() ^ seed);

    return LocalRandom(&rng) % sides;
}

static u32 RollForToday(u32 seed, u32 sides)
{
    rng_value_t rng = LocalRandomSeed((GetTrainerSeed() ^ seed) + GetToday());

    return LocalRandom(&rng) % sides;
}

// The save and the day decide everything, so loading again cannot change an encounter.
static struct Encounter RollEncounter(void)
{
    struct Encounter encounter = {0};
    enum CompanionId partner = GetPartner();
    rng_value_t rng = LocalRandomSeed((GetTrainerSeed() ^ SEED_ENCOUNTER) + VarGet(VAR_COMPANION_NEXT_DAY));
    enum CompanionId others[COMPANIONS_COUNT];
    u32 count = 0;
    bool32 partnerTurn = LocalRandom(&rng) % PARTNER_SHARE != 0;
    u32 pick = LocalRandom(&rng);

    encounter.activity = LocalRandom(&rng) % COMPANION_ACTIVITY_COUNT;
    encounter.gift = LocalRandom(&rng) % ARRAY_COUNT(sGifts);
    encounter.nextInDays = ENCOUNTER_MIN_DAYS + LocalRandom(&rng) % ENCOUNTER_RANGE_DAYS;
    if (partner != COMPANION_NONE && !IsMarried())
        encounter.nextInDays += COURTSHIP_EXTRA_DAYS;

    for (enum CompanionId i = COMPANION_HOENN; i < COMPANIONS_COUNT; i++)
    {
        if (i != partner && HasMet(i))
            others[count++] = i;
    }
    if (partner != COMPANION_NONE && (partnerTurn || count == 0 || IsSunsetReady() || IsProposalReady()))
        encounter.companion = partner;
    else
        encounter.companion = others[pick % count]; // The Hoenn companion or the partner is always there.
    return encounter;
}

static struct Encounter RollIslandVisit(bool32 *visits)
{
    struct Encounter encounter = {0};
    rng_value_t rng = LocalRandomSeed((GetTrainerSeed() ^ SEED_ISLAND) + GetToday());
    u8 spots[SPOTS_COUNT];
    u32 count = 0;

    *visits = LocalRandom(&rng) % ISLAND_VISIT_SHARE != 0 || IsMarried(); // They live there then.
    encounter.companion = GetPartner();
    encounter.activity = LocalRandom(&rng) % COMPANION_ACTIVITY_COUNT;
    encounter.gift = LocalRandom(&rng) % ARRAY_COUNT(sGifts);
    for (enum IslandSpotId i = 0; i < SPOTS_COUNT; i++)
    {
        if (IsMarried()
         || sIslandSpots[i].opens == OPENS_ALWAYS
         || (sIslandSpots[i].opens == OPENS_WITH_CHALET && PrivateIsland_HasChalet()))
            spots[count++] = i;
    }
    encounter.spot = spots[LocalRandom(&rng) % count];
    return encounter;
}

static void ScheduleNextEncounter(u32 days)
{
    VarSet(VAR_COMPANION_NEXT_DAY, GetToday() + days);
}

static void Show(enum CompanionId companion)
{
    VarSet(VAR_OBJ_GFX_ID_B, sGraphics[GetCharacter(companion)]);
    FlagClear(FLAG_HIDE_COMPANION);
}

static bool32 IsIslandMap(u32 map)
{
    for (u32 i = 0; i < SPOTS_COUNT; i++)
    {
        if (sIslandSpots[i].map == map)
            return TRUE;
    }
    return FALSE;
}

static void ShowOnIsland(enum CompanionId companion, const struct IslandSpot *spot)
{
    struct ObjectEventTemplate *template;

    if (spot->map != GetCurrentMap())
        return;
    template = &gSaveBlock1Ptr->objectEventTemplates[spot->localId - 1];
    template->x = spot->x;
    template->y = spot->y;
    template->elevation = spot->elevation;
    Show(companion);
}

static void OnIslandLoad(void)
{
    enum CompanionId partner = GetPartner();
    struct Encounter visit;
    bool32 visits;

    if (IsSunsetReady())
    {
        ShowOnIsland(partner, &sIslandSpots[SPOT_PIER]);
        return;
    }
    if (!GetState()->together)
        return;
    if (IsProposalReady())
    {
        ShowOnIsland(partner, &sIslandSpots[SPOT_SUMMIT]);
        return;
    }
    if (sJustMarried)
    {
        ShowOnIsland(partner, &sIslandSpots[SPOT_FIREPLACE]);
        return;
    }

    visit = RollIslandVisit(&visits);
    if (visits)
        ShowOnIsland(visit.companion, &sIslandSpots[visit.spot]);
}

// The player dresses for the wedding after their own appearance.
static u32 GetPlayerWeddingGraphics(void)
{
    // A girl looks like one of the companions of a boy, and the other way round.
    const u16 *graphics = &sWeddingGraphics[gSaveBlock2Ptr->playerGender == MALE ? COMPANIONS_COUNT - 1 : 0];

    if (!IsPersonalWedding())
    {
        switch (GetEquippedPlayerOutfit())
        {
        case PLAYER_APPEARANCE_HOENN: return graphics[0];
        case PLAYER_APPEARANCE_KANTO: return graphics[1];
        case PLAYER_APPEARANCE_JOHTO: return graphics[2];
        }
    }
    return gSaveBlock2Ptr->playerGender == MALE ? OBJ_EVENT_GFX_WEDDING_FRANER : OBJ_EVENT_GFX_WEDDING_ARI;
}

static u32 GetPartnerWeddingGraphics(void)
{
    if (IsPersonalWedding())
        return gSaveBlock2Ptr->playerGender == MALE ? OBJ_EVENT_GFX_WEDDING_ARI : OBJ_EVENT_GFX_WEDDING_FRANER;
    return sWeddingGraphics[GetCharacter(GetPartner())];
}

// The bride is VAR_OBJ_GFX_ID_B and the groom VAR_OBJ_GFX_ID_C.
static void DressNewlyweds(void)
{
    bool32 isPlayerGroom = gSaveBlock2Ptr->playerGender == MALE;

    VarSet(isPlayerGroom ? VAR_OBJ_GFX_ID_C : VAR_OBJ_GFX_ID_B, GetPlayerWeddingGraphics());
    VarSet(isPlayerGroom ? VAR_OBJ_GFX_ID_B : VAR_OBJ_GFX_ID_C, GetPartnerWeddingGraphics());
}

// Dawn and Lucas are at the lake with the story then (data/maps/LakeVerity/scripts.inc).
static bool32 IsLakeVerityOccupied(void)
{
    return GetCurrentMap() == MAP_LAKE_VERITY && VarGet(VAR_SINNOH_STORY) == 31 && !FlagGet(FLAG_SINNOH_LAKE_VERITY_DONE);
}

// Runs in every map load, before the map's own transition script and the first objects.
void Companions_OnMapLoad(void)
{
    enum CompanionId partner = GetPartner();
    u32 place = GetCurrentPlace();

    sSunset = FALSE;
    FlagSet(FLAG_HIDE_COMPANION);
    FlagSet(FLAG_HIDE_COMPANION_FRIEND);
    if (GetCurrentMap() == MAP_SLATEPORT_CITY_OCEANIC_MUSEUM_1F)
    {
        if (RivalVariant_IsWaitingInMuseum())
            Show(COMPANION_HOENN);
        return;
    }
    if (!FlagGet(FLAG_HOENN_CHAMPION) || IsLakeVerityOccupied())
        return;
    if (VarGet(VAR_COMPANION_NEXT_DAY) == 0)
        ScheduleNextEncounter(FIRST_ENCOUNTER_DAYS);

    if (FlagGet(FLAG_COMPANION_GIFT_WAITING) && place != 0 && place == GetLastPlace())
    {
        Show(GetCompanion());
        return;
    }

    switch (GetCurrentMap())
    {
    case MAP_PALLET_TOWN:
        if (!FlagGet(FLAG_COMPANION_KANTO_DONE))
        {
            Show(COMPANION_KANTO);
            VarSet(VAR_OBJ_GFX_ID_C, sGraphics[GetCharacter(COMPANION_HOENN)]);
            FlagClear(FLAG_HIDE_COMPANION_FRIEND);
        }
        return;
    case MAP_NEW_BARK_TOWN:
        if (!FlagGet(FLAG_COMPANION_JOHTO_DONE) && FlagGet(FLAG_KANTO_CHAMPION))
            Show(COMPANION_JOHTO);
        return;
    case MAP_LITTLEROOT_TOWN:
        if (IsSunsetReady())
            Show(partner);
        return;
    case MAP_PRIVATE_ISLAND_EXTERIOR:
    case MAP_PRIVATE_ISLAND_CHALET1F:
    case MAP_PRIVATE_ISLAND_CHALET2F:
    case MAP_PRIVATE_ISLAND_GARDEN:
        OnIslandLoad();
        return;
    case MAP_PRIVATE_ISLAND_WEDDING:
        if (partner != COMPANION_NONE)
            DressNewlyweds();
        return;
    }

    if (place != 0 && place != GetLastPlace() && GetToday() >= VarGet(VAR_COMPANION_NEXT_DAY))
        Show(RollEncounter().companion);
}

bool32 Companions_IsSunset(void)
{
    return sSunset;
}

static void BufferPartnerName(enum CompanionId companion)
{
    if (companion != COMPANION_NONE)
        StringCopy(gStringVar1, RivalVariant_GetText(gCompanionNames[GetCharacter(companion)]));
}

static void BeginEncounter(const struct Encounter *encounter)
{
    SetCompanion(encounter->companion);
    GetTalks()->gift = encounter->gift;
    FlagClear(FLAG_COMPANION_GIFT_WAITING);
    sActivity = encounter->activity;
    sIslandSpot = encounter->spot;
}

static bool32 IsAtSummit(void)
{
    const struct IslandSpot *summit = &sIslandSpots[SPOT_SUMMIT];
    const struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[summit->localId - 1];

    return GetCurrentMap() == summit->map && template->x == summit->x && template->y == summit->y;
}

void Companion_ScrStart(struct ScriptContext *ctx)
{
    u32 map = GetCurrentMap();
    struct Encounter encounter;

    gSpecialVar_Result = COMPANION_TALK_AGAIN;
    if (map == MAP_LITTLEROOT_TOWN || IsIslandMap(map))
    {
        SetCompanion(GetPartner());
        if (IsSunsetReady())
        {
            gSpecialVar_Result = COMPANION_TALK_SUNSET;
            return;
        }
        if (IsProposalReady() && IsAtSummit())
        {
            gSpecialVar_Result = COMPANION_TALK_PROPOSAL;
            return;
        }
    }
    if (FlagGet(FLAG_COMPANION_GIFT_WAITING))
    {
        gSpecialVar_Result = COMPANION_TALK_GIFT;
        return;
    }

    if (IsIslandMap(map))
    {
        u32 lastDay = VarGet(VAR_COMPANION_ISLAND_DAY);
        bool32 visits;

        if (!GetState()->together || lastDay == GetToday())
            return;
        sLongAway = lastDay != 0 && GetToday() >= lastDay + RETURN_DAYS;
        encounter = RollIslandVisit(&visits);
        BeginEncounter(&encounter);
        VarSet(VAR_COMPANION_ISLAND_DAY, GetToday());
        gSpecialVar_Result = COMPANION_TALK_MEETING;
        return;
    }

    if (GetCurrentPlace() == 0 || GetToday() < VarGet(VAR_COMPANION_NEXT_DAY))
        return;
    encounter = RollEncounter();
    BeginEncounter(&encounter);
    SetLastPlace(GetCurrentPlace());
    ScheduleNextEncounter(encounter.nextInDays);
    gSpecialVar_Result = COMPANION_TALK_MEETING;
}

// Lines of one kind, which start in one table and go on in gCompanionMoreTexts.
static u32 PickFrom(u32 first, u32 firstCount, u32 more, u32 line)
{
    return line < firstCount ? first + line : more + line - firstCount;
}

static u32 PickGreeting(void)
{
    if (!IsIslandMap(GetCurrentMap()))
        return PickFrom(COMPANION_TEXT_GREET_ROUTE104, FIRST_PLACES, COMPANION_TEXT_GREET_FALLARBOR, GetLastPlace() - 1);
    if (IsMarried() && sLongAway)
        return COMPANION_TEXT_RETURN1 + GetToday() % 2;
    return sIslandSpots[sIslandSpot].greeting;
}

static u32 PickFriendTalk(enum CompanionId companion)
{
    struct CompanionTalks *talks = GetTalks();
    struct CompanionExtra *extra = GetExtra();
    u32 shift = 2 * (companion - COMPANION_HOENN);
    u32 talk = ((talks->friendTalks | (extra->friendTalksSinnoh << 6)) >> shift) % FRIEND_TALKS;
    u32 round = ((extra->friendRounds >> shift) & 3) % TALK_ROUNDS;
    u32 next = (round * FRIEND_TALKS + talk + 1) % (TALK_ROUNDS * FRIEND_TALKS);
    u32 friendTalks = ((talks->friendTalks | (extra->friendTalksSinnoh << 6)) & ~(3 << shift)) | ((next % FRIEND_TALKS) << shift);

    talks->friendTalks = friendTalks;
    extra->friendTalksSinnoh = friendTalks >> 6;
    extra->friendRounds = (extra->friendRounds & ~(3 << shift)) | ((next / FRIEND_TALKS) << shift);
    return PickFrom(COMPANION_TEXT_FRIEND1, FRIEND_TALKS, COMPANION_TEXT_FRIEND5, round * FRIEND_TALKS + talk);
}

// Counts the talks of the partner, `perRound` in each round. Returns FALSE when there are none left before `rounds`.
static bool32 NextCoupleTalk(u32 perRound, u32 rounds, u32 *talk, u32 *round)
{
    struct CompanionState *state = GetState();
    struct CompanionExtra *extra = GetExtra();

    *talk = state->togetherTalk % perRound;
    *round = extra->coupleRound;
    if (*round >= rounds)
        return FALSE;
    state->togetherTalk = (*talk + 1) % perRound;
    if (state->togetherTalk == 0)
        extra->coupleRound++;
    return TRUE;
}

static void RestartCoupleTalks(void)
{
    GetState()->togetherTalk = 0;
    GetExtra()->coupleRound = 0;
}

// The save decides which version of a talk comes first, and `round` goes through the others.
static u32 PickVersion(u32 seed, u32 talk, u32 round)
{
    return (RollForSave(seed + talk, TALK_ROUNDS) + round) % TALK_ROUNDS;
}

// In order. After the last one, the versions that were left out until the sunset.
static bool32 PickSpecialTalk(u32 *text)
{
    struct CompanionState *state = GetState();
    u32 talk, round = 0;

    if (state->specialTalks < SPECIAL_TALKS)
        talk = state->specialTalks++;
    else if (NextCoupleTalk(SPECIAL_TALKS, TALK_ROUNDS - 1, &talk, &round))
        round++;
    else
        return FALSE;
    *text = PickFrom(COMPANION_TEXT_SPECIAL1, SPECIAL_TALKS, COMPANION_TEXT_SPECIAL6,
                     PickVersion(SEED_SPECIAL, talk, round) * SPECIAL_TALKS + talk);
    return TRUE;
}

static u32 PickTogetherTalk(void)
{
    u32 talk, round;

    if (GetExtra()->coupleRound >= TALK_ROUNDS)
        GetExtra()->coupleRound = 0;
    NextCoupleTalk(TOGETHER_TALKS, TALK_ROUNDS, &talk, &round);
    if (talk == TOGETHER_TALKS - 1)
        GetTalks()->proposalReady = TRUE;
    return PickFrom(COMPANION_TEXT_TOGETHER1, TOGETHER_TALKS, COMPANION_TEXT_TOGETHER6,
                    PickVersion(SEED_TOGETHER, talk, round) * TOGETHER_TALKS + talk);
}

static u32 PickMarriedTalk(void)
{
    struct CompanionState *state = GetState();
    struct CompanionTalks *talks = GetTalks();
    u32 talk, round;

    if (!IsIslandMap(GetCurrentMap()))
    {
        talk = (state->specialTalks | (talks->proposalReady << 3)) % MARRIED_AWAY;
        state->specialTalks = (talk + 1) % MARRIED_AWAY;
        talks->proposalReady = ((talk + 1) % MARRIED_AWAY) >> 3;
        return PickFrom(COMPANION_TEXT_AWAY1, COMPANION_TEXT_VOWS - COMPANION_TEXT_AWAY1, COMPANION_TEXT_AWAY5, talk);
    }
    if (GetWeatherOfTheDay() == WEATHER_RAIN)
        return COMPANION_TEXT_RAIN1 + GetToday() % 2;
    if (GetTimeOfDay() == TIME_NIGHT && RollForToday(SEED_NIGHT, NIGHT_TALK_SHARE) == 0)
        return COMPANION_TEXT_NIGHT1 + GetToday() % 2;

    if (GetExtra()->coupleRound >= TALK_ROUNDS)
        GetExtra()->coupleRound = 0;
    NextCoupleTalk(MARRIED_TALKS, TALK_ROUNDS, &talk, &round);
    return PickFrom(COMPANION_TEXT_MARRIED1, MARRIED_TALKS, COMPANION_TEXT_MARRIED9, round * MARRIED_TALKS + talk);
}

static bool32 TryCongratulate(enum CompanionId companion)
{
    struct CompanionTalks *talks = GetTalks();
    struct CompanionExtra *extra = GetExtra();
    u32 congratulated = talks->congratulated | (extra->congratulatedSinnoh << 3);
    u32 bit = 1 << (companion - COMPANION_HOENN);

    if (GetPartner() == COMPANION_NONE || congratulated & bit)
        return FALSE;
    talks->congratulated = congratulated | bit;
    extra->congratulatedSinnoh = (congratulated | bit) >> 3;
    return TRUE;
}

static u32 PickChat(void)
{
    enum CompanionId companion = GetCompanion();
    u32 text;

    if (companion == GetPartner())
    {
        if (IsMarried())
            return PickMarriedTalk();
        if (GetState()->together)
            return PickTogetherTalk();
        if (PickSpecialTalk(&text))
            return text;
    }
    else if (TryCongratulate(companion))
    {
        return COMPANION_TEXT_CONGRATULATIONS;
    }
    return PickFriendTalk(companion);
}

static u32 PickGoodbye(void)
{
    struct CompanionState *state = GetState();
    struct CompanionTalks *talks = GetTalks();
    u32 goodbye;

    if (GetCompanion() != GetPartner())
        return COMPANION_TEXT_GOODBYE_FRIEND;
    if (IsSunsetReady())
        return COMPANION_TEXT_GOODBYE_INVITE;
    if (!state->together)
        return COMPANION_TEXT_GOODBYE_SPECIAL;
    if (IsMarried())
    {
        goodbye = talks->goodbye | (state->goodbyeHigh << 2);
        talks->goodbye = goodbye + 1;
        state->goodbyeHigh = (goodbye + 1) >> 2;
        return PickFrom(COMPANION_TEXT_GOODBYE_MARRIED1, COMPANION_TEXT_AGAIN_MARRIED1 - COMPANION_TEXT_GOODBYE_MARRIED1,
                        COMPANION_TEXT_GOODBYE_MARRIED5, goodbye);
    }
    if (CanGetMarried() && talks->proposalReady)
        return IsProposalReady() ? COMPANION_TEXT_INVITE : COMPANION_TEXT_HINT;
    goodbye = talks->goodbye % TOGETHER_GOODBYES;
    talks->goodbye = (goodbye + 1) % TOGETHER_GOODBYES;
    return COMPANION_TEXT_GOODBYE_TOGETHER1 + goodbye;
}

// Another line each time. The day decides the first one.
static u32 PickMarriedAgain(void)
{
    u32 map = GetCurrentMap();
    u32 line = GetToday() + sMarriedAgain++;

    if (map == MAP_PRIVATE_ISLAND_CHALET1F || map == MAP_PRIVATE_ISLAND_CHALET2F)
        return PickFrom(COMPANION_TEXT_AT_HOME1, COMPANION_TEXT_AWAY1 - COMPANION_TEXT_AT_HOME1, COMPANION_TEXT_AT_HOME7, line % MARRIED_AT_HOME);
    return PickFrom(COMPANION_TEXT_AGAIN_MARRIED1, COMPANION_TEXT_AT_HOME1 - COMPANION_TEXT_AGAIN_MARRIED1, COMPANION_TEXT_AGAIN_MARRIED4, line % MARRIED_AGAIN);
}

static const u8 *GetText(u32 id)
{
    enum CompanionId companion = GetCompanion();
    u32 variant = RivalVariant_Get();

    if (id < COMPANION_TEXTS_COUNT)
        return gCompanionTexts[GetCharacter(companion)][id];
    id -= COMPANION_TEXTS_COUNT;
    if (id < COMPANION_WEDDING_TEXTS_COUNT)
    {
        if (IsPersonalWedding())
            return gCompanionPersonalWeddingTexts[variant == RIVAL_VARIANT_ARI][id];
        return gCompanionWeddingTexts[GetCharacter(GetPartner())][id];
    }
    id -= COMPANION_WEDDING_TEXTS_COUNT;
    if (variant != RIVAL_VARIANT_NONE && companion == COMPANION_HOENN)
        return gCompanionMoreTexts[2 * (COMPANIONS_COUNT - 1) + (variant == RIVAL_VARIANT_ARI)][id];
    return gCompanionMoreTexts[GetCharacter(companion)][id];
}

// VAR_0x8004 = COMPANION_LINE_* or COMPANION_LINES_COUNT + COMPANION_TEXT_*. Leaves the line ready for
// callstd and VAR_RESULT = whether this companion has it.
void Companion_ScrGetText(struct ScriptContext *ctx)
{
    const u8 *text;
    u32 id;

    switch (gSpecialVar_0x8004)
    {
    case COMPANION_LINE_GREETING:
        id = PickGreeting();
        break;
    case COMPANION_LINE_CHAT:
        id = PickChat();
        break;
    case COMPANION_LINE_GOODBYE:
        id = PickGoodbye();
        break;
    case COMPANION_LINE_SUNSET:
        id = GetCurrentMap() == MAP_PRIVATE_ISLAND_EXTERIOR ? COMPANION_TEXT_SUNSET_ISLAND : COMPANION_TEXT_SUNSET_TOWN;
        break;
    default:
        id = gSpecialVar_0x8004 - COMPANION_LINES_COUNT;
        if (id == COMPANION_TEXT_AGAIN && GetCompanion() == GetPartner() && IsMarried())
            id = PickMarriedAgain();
        break;
    }

    text = GetText(id);
    BufferPartnerName(GetPartner());
    ctx->data[0] = (u32)text;
    gSpecialVar_Result = text != NULL;
}

// VAR_RESULT = whether the bracelet can be offered now. STR_VAR_1 = the name of who is here.
void Companion_ScrCanGiveBracelet(struct ScriptContext *ctx)
{
    gSpecialVar_Result = GetPartner() == COMPANION_NONE && CheckBagHasItem(ITEM_TWIN_BRACELET, 1);
    if (gSpecialVar_Result)
        BufferPartnerName(GetCompanion());
}

void Companion_ScrGiveBracelet(struct ScriptContext *ctx)
{
    if (RemoveBagItem(ITEM_TWIN_BRACELET, 1))
    {
        GetState()->partner = GetState()->companion;
        GetExtra()->partnerHigh = GetExtra()->companionHigh;
    }
}

void Companion_ScrGetActivity(struct ScriptContext *ctx)
{
    gSpecialVar_Result = sActivity;
}

// VAR_0x8005 and VAR_0x8006 = the gift.
void Companion_ScrGetGift(struct ScriptContext *ctx)
{
    u32 gift = GetTalks()->gift % ARRAY_COUNT(sGifts);

    gSpecialVar_0x8005 = sGifts[gift].item;
    gSpecialVar_0x8006 = sGifts[gift].quantity;
}

static u32 GetBattle(u32 character)
{
    u32 battle = sBattles[character];

    if (battle == COMPANION_BATTLE_MAY || battle == COMPANION_BATTLE_BRENDAN)
        battle += VarGet(VAR_STARTER_MON) % 3;
    return battle;
}

void Companion_ScrGetBattle(struct ScriptContext *ctx)
{
    gSpecialVar_Result = GetBattle(GetCharacter(GetCompanion()));
}

// The spouse also fights beside the player, with the last three POKéMON of the team they use against them.
u32 Companions_GetSpousePartner(void)
{
    return IsMarried() ? PARTNER_SPOUSE_MAY + GetCharacter(GetPartner()) : PARTNER_NONE;
}

u32 Companions_GetSpouseTrainer(u32 partnerId)
{
    static const u16 sTrainers[] =
    {
        [COMPANION_BATTLE_MAY]         = TRAINER_COMPANION_MAY_TREECKO,
        [COMPANION_BATTLE_MAY + 1]     = TRAINER_COMPANION_MAY_TORCHIC,
        [COMPANION_BATTLE_MAY + 2]     = TRAINER_COMPANION_MAY_MUDKIP,
        [COMPANION_BATTLE_BRENDAN]     = TRAINER_COMPANION_BRENDAN_TREECKO,
        [COMPANION_BATTLE_BRENDAN + 1] = TRAINER_COMPANION_BRENDAN_TORCHIC,
        [COMPANION_BATTLE_BRENDAN + 2] = TRAINER_COMPANION_BRENDAN_MUDKIP,
        [COMPANION_BATTLE_LEAF]        = TRAINER_COMPANION_LEAF,
        [COMPANION_BATTLE_LYRA]        = TRAINER_COMPANION_LYRA,
        [COMPANION_BATTLE_RED]         = TRAINER_COMPANION_RED,
        [COMPANION_BATTLE_ETHAN]       = TRAINER_COMPANION_ETHAN,
        [COMPANION_BATTLE_DAWN]        = TRAINER_SINNOH_COMPANION_DAWN,
        [COMPANION_BATTLE_LUCAS]       = TRAINER_SINNOH_COMPANION_LUCAS,
    };

    if (partnerId < PARTNER_SPOUSE_MAY || partnerId > PARTNER_SPOUSE_LUCAS)
        return TRAINER_NONE;
    return sTrainers[GetBattle(partnerId - PARTNER_SPOUSE_MAY)];
}

// VAR_RESULT: 0 single, 1 married, 2 married to PROF. ROWAN's assistant, whom everyone knows in Sinnoh.
// The spouse is VAR_OBJ_GFX_ID_B and their name goes to STR_VAR_1.
void Companion_ScrGetSpouse(struct ScriptContext *ctx)
{
    enum CompanionId partner = GetPartner();

    gSpecialVar_Result = 0;
    if (!IsMarried())
        return;
    gSpecialVar_Result = partner == COMPANION_SINNOH ? 2 : 1;
    VarSet(VAR_OBJ_GFX_ID_B, sGraphics[GetCharacter(partner)]);
    BufferPartnerName(partner);
}

static void SetSunset(bool32 sunset)
{
    sSunset = sunset;
    gTimeUpdateCounter = 0; // Apply the new light now, while the screen is black.
}

void Companion_ScrStartSunset(struct ScriptContext *ctx)
{
    SetSunset(TRUE);
}

void Companion_ScrEndSunset(struct ScriptContext *ctx)
{
    SetSunset(FALSE);
}

void Companion_ScrBecomeCouple(struct ScriptContext *ctx)
{
    GetState()->together = TRUE;
    RestartCoupleTalks();
    VarSet(VAR_COMPANION_ISLAND_DAY, GetToday()); // They have already spent today together.
}

// VAR_RESULT = whether whoever was here has just asked to meet on the summit and leaves for it.
void Companion_ScrLeaveForSummit(struct ScriptContext *ctx)
{
    gSpecialVar_Result = IsIslandMap(GetCurrentMap()) && GetCompanion() == GetPartner() && IsProposalReady();
}

// After their object is gone. They appear up there when the player arrives.
void Companion_ScrWaitOnSummit(struct ScriptContext *ctx)
{
    ShowOnIsland(GetPartner(), &sIslandSpots[SPOT_SUMMIT]);
}

void Companion_ScrGetMarried(struct ScriptContext *ctx)
{
    GetTalks()->married = TRUE;
    GetTalks()->goodbye = 0;
    GetTalks()->proposalReady = FALSE;
    GetState()->specialTalks = 0;
    RestartCoupleTalks();
    VarSet(VAR_COMPANION_ISLAND_DAY, GetToday()); // They have already spent today together.
}

void Companion_ScrGoHomeMarried(struct ScriptContext *ctx)
{
    sJustMarried = TRUE;
}

// VAR_RESULT = whether they come home from the church. Only once.
void Companion_ScrTryArriveMarried(struct ScriptContext *ctx)
{
    gSpecialVar_Result = sJustMarried;
    sJustMarried = FALSE;
}
