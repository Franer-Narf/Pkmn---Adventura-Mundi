#include "global.h"
#include "companions.h"
#include "event_data.h"
#include "item.h"
#include "overworld.h"
#include "play_time.h"
#include "player_outfit.h"
#include "pokemon.h"
#include "private_island.h"
#include "random.h"
#include "rival_variant.h"
#include "script.h"
#include "string_util.h"
#include "constants/companions.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/vars.h"

// The young assistants of Birch, Oak and Elm. Each save meets the three of the other gender: they
// turn up now and then in quiet places, and the player can give one of them the Twin Bracelet.

#define ENCOUNTER_MIN_DAYS 2
#define ENCOUNTER_MAX_DAYS 4
#define PARTNER_SHARE 3         // The partner takes PARTNER_SHARE - 1 of every PARTNER_SHARE encounters,
#define ISLAND_VISIT_SHARE 3    // and spends ISLAND_VISIT_SHARE - 1 of every ISLAND_VISIT_SHARE days on the island.
#define SPECIAL_TALKS 5
#define SPECIAL_TALKS_FOR_SUNSET 3
#define TOGETHER_TALKS 5
#define FRIEND_TALKS 4
#define TOGETHER_GOODBYES 3
#define MARRIED_TALKS 8
#define MARRIED_GOODBYES 4
#define MARRIED_AGAIN 3
#define MARRIED_AT_HOME 6
#define MARRIED_AWAY 4

#define SEED_ENCOUNTER 0x436F6D70
#define SEED_ISLAND    0x49736C61

enum CompanionId
{
    COMPANION_NONE,
    COMPANION_HOENN,
    COMPANION_KANTO,
    COMPANION_JOHTO,
    COMPANIONS_COUNT,
};

struct CompanionState // VAR_COMPANION_STATE
{
    u16 partner:2;       // enum CompanionId, whoever has the bracelet
    u16 companion:2;     // enum CompanionId of the last encounter
    u16 place:4;         // 1 + index in sPlaces of the last encounter
    u16 specialTalks:3;
    u16 togetherTalk:3;
    u16 together:1;
    u16 unused:1;
} __attribute__((packed, aligned(2)));

struct CompanionTalks // VAR_COMPANION_TALKS
{
    u16 friendTalks:6;   // 2 bits for each companion
    u16 congratulated:3; // 1 bit for each companion
    u16 goodbye:2;
    u16 gift:3;          // Index in sGifts of the last gift
    u16 proposalReady:1; // They have had all their talks as a couple
    u16 married:1;
} __attribute__((packed, aligned(2)));

STATIC_ASSERT(sizeof(struct CompanionState) == sizeof(u16), CompanionStateFitsInOneVar);
STATIC_ASSERT(sizeof(struct CompanionTalks) == sizeof(u16), CompanionTalksFitInOneVar);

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
extern const u8 *const gCompanionNames[2 * (COMPANIONS_COUNT - 1)];

// In the order of COMPANION_TEXT_GREET_*.
static const u16 sPlaces[] =
{
    MAP_ROUTE104, MAP_VERDANTURF_TOWN, MAP_DEWFORD_TOWN, MAP_MOSSDEEP_CITY,
    MAP_ROUTE1, MAP_ROUTE25, MAP_CINNABAR_ISLAND, MAP_ONE_ISLAND_TREASURE_BEACH,
    MAP_ROUTE30, MAP_NATIONAL_PARK_NORMAL, MAP_AZALEA_TOWN, MAP_ROUTE39,
};
STATIC_ASSERT(COMPANION_TEXT_GREET_ROUTE104 == 0 && COMPANION_TEXT_GREET_ISLAND1 == ARRAY_COUNT(sPlaces), OneGreetingPerPlace);

// In the order of gCompanionTexts: companions of a male player and then of a female player.
static const u16 sGraphics[] =
{
    OBJ_EVENT_GFX_RIVAL_MAY_NORMAL, OBJ_EVENT_GFX_GREEN_NORMAL, OBJ_EVENT_GFX_JOHTO_MAY_NORMAL,
    OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL, OBJ_EVENT_GFX_RED_NORMAL, OBJ_EVENT_GFX_JOHTO_BRENDAN_NORMAL,
};

static const u16 sWeddingGraphics[] =
{
    OBJ_EVENT_GFX_WEDDING_MAY, OBJ_EVENT_GFX_WEDDING_LEAF, OBJ_EVENT_GFX_WEDDING_LYRA,
    OBJ_EVENT_GFX_WEDDING_BRENDAN, OBJ_EVENT_GFX_WEDDING_RED, OBJ_EVENT_GFX_WEDDING_ETHAN,
};

static const u8 sBattles[] =
{
    COMPANION_BATTLE_MAY, COMPANION_BATTLE_LEAF, COMPANION_BATTLE_LYRA,
    COMPANION_BATTLE_BRENDAN, COMPANION_BATTLE_RED, COMPANION_BATTLE_ETHAN,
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

#define SPOTS_OUTSIDE 3 // The rest are in the chalet
#define SPOT_FIREPLACE 4

struct IslandSpot
{
    u16 map;
    u8 localId;
    u8 x;
    u8 y;
    u8 elevation;
};

// In the order of COMPANION_TEXT_GREET_ISLAND1 and COMPANION_TEXT_GREET_HOME1.
static const struct IslandSpot sIslandSpots[] =
{
    {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 47, 63, 3}, // By the pier. The sunset is always here.
    {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 55, 47, 3}, // By the lake.
    {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 46, 35, 4}, // In front of the house.
    {MAP_PRIVATE_ISLAND_CHALET1F, LOCALID_PRIVATE_CHALET1F_COMPANION, 3, 3, 3}, // Kitchen.
    {MAP_PRIVATE_ISLAND_CHALET1F, LOCALID_PRIVATE_CHALET1F_COMPANION, 13, 4, 3}, // Fireplace.
    {MAP_PRIVATE_ISLAND_CHALET2F, LOCALID_PRIVATE_CHALET2F_COMPANION, 17, 3, 3}, // Study.
};
STATIC_ASSERT(COMPANION_TEXT_GREET_HOME1 == COMPANION_TEXT_GREET_ISLAND1 + SPOTS_OUTSIDE
           && COMPANION_TEXT_FRIEND1 == COMPANION_TEXT_GREET_ISLAND1 + ARRAY_COUNT(sIslandSpots), OneGreetingPerIslandSpot);

// Where the proposal takes place.
static const struct IslandSpot sSummit = {MAP_PRIVATE_ISLAND_EXTERIOR, LOCALID_PRIVATE_ISLAND_COMPANION, 47, 8, 4};

static EWRAM_DATA bool8 sSunset = FALSE;
static EWRAM_DATA bool8 sJustMarried = FALSE; // On the way home from the church
static EWRAM_DATA u8 sActivity = 0;
static EWRAM_DATA u8 sIslandSpot = 0;
static EWRAM_DATA u8 sMarriedAgain = 0; // Goes through the lines for talking again on the same day

static struct CompanionState *GetState(void)
{
    return (struct CompanionState *)GetVarPointer(VAR_COMPANION_STATE);
}

static struct CompanionTalks *GetTalks(void)
{
    return (struct CompanionTalks *)GetVarPointer(VAR_COMPANION_TALKS);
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
    default:              return FALSE;
    }
}

static bool32 IsSunsetReady(void)
{
    const struct CompanionState *state = GetState();

    return state->partner != COMPANION_NONE && !state->together
        && state->specialTalks >= SPECIAL_TALKS_FOR_SUNSET && FlagGet(FLAG_JOHTO_CHAMPION);
}

static bool32 IsMarried(void)
{
    return GetTalks()->married && GetState()->partner != COMPANION_NONE;
}

static bool32 CanGetMarried(void)
{
    const struct CompanionState *state = GetState();

    return state->together && state->partner != COMPANION_NONE && !GetTalks()->married;
}

// Franer and Ari have a wedding of their own.
static bool32 IsPersonalWedding(void)
{
    return RivalVariant_Get() != RIVAL_VARIANT_NONE && GetState()->partner == COMPANION_HOENN;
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

// The save and the day decide everything, so loading again cannot change an encounter.
static struct Encounter RollEncounter(void)
{
    struct Encounter encounter = {0};
    const struct CompanionState *state = GetState();
    rng_value_t rng = LocalRandomSeed((GetTrainerSeed() ^ SEED_ENCOUNTER) + VarGet(VAR_COMPANION_NEXT_DAY));
    enum CompanionId others[COMPANIONS_COUNT];
    u32 count = 0;
    bool32 partnerTurn = LocalRandom(&rng) % PARTNER_SHARE != 0;
    u32 pick = LocalRandom(&rng);

    encounter.activity = LocalRandom(&rng) % COMPANION_ACTIVITY_COUNT;
    encounter.gift = LocalRandom(&rng) % ARRAY_COUNT(sGifts);
    encounter.nextInDays = ENCOUNTER_MIN_DAYS + LocalRandom(&rng) % (ENCOUNTER_MAX_DAYS - ENCOUNTER_MIN_DAYS + 1);

    for (enum CompanionId i = COMPANION_HOENN; i < COMPANIONS_COUNT; i++)
    {
        if (i != state->partner && HasMet(i))
            others[count++] = i;
    }
    if (state->partner != COMPANION_NONE && (partnerTurn || count == 0 || IsSunsetReady() || IsProposalReady()))
        encounter.companion = state->partner;
    else
        encounter.companion = others[pick % count]; // The Hoenn companion or the partner is always there.
    return encounter;
}

static struct Encounter RollIslandVisit(bool32 *visits)
{
    struct Encounter encounter = {0};
    rng_value_t rng = LocalRandomSeed((GetTrainerSeed() ^ SEED_ISLAND) + GetToday());

    *visits = LocalRandom(&rng) % ISLAND_VISIT_SHARE != 0 || IsMarried(); // They live there then.
    encounter.companion = GetState()->partner;
    encounter.activity = LocalRandom(&rng) % COMPANION_ACTIVITY_COUNT;
    encounter.gift = LocalRandom(&rng) % ARRAY_COUNT(sGifts);
    encounter.spot = LocalRandom(&rng) % (PrivateIsland_HasChalet() ? ARRAY_COUNT(sIslandSpots) : SPOTS_OUTSIDE);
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
    for (u32 i = 0; i < ARRAY_COUNT(sIslandSpots); i++)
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
    const struct CompanionState *state = GetState();
    struct Encounter visit;
    bool32 visits;

    if (IsSunsetReady())
    {
        ShowOnIsland(state->partner, &sIslandSpots[0]);
        return;
    }
    if (!state->together)
        return;
    if (IsProposalReady())
    {
        ShowOnIsland(state->partner, &sSummit);
        return;
    }
    if (sJustMarried)
    {
        ShowOnIsland(state->partner, &sIslandSpots[SPOT_FIREPLACE]);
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
    return sWeddingGraphics[GetCharacter(GetState()->partner)];
}

// The bride is VAR_OBJ_GFX_ID_B and the groom VAR_OBJ_GFX_ID_C.
static void DressNewlyweds(void)
{
    bool32 isPlayerGroom = gSaveBlock2Ptr->playerGender == MALE;

    VarSet(isPlayerGroom ? VAR_OBJ_GFX_ID_C : VAR_OBJ_GFX_ID_B, GetPlayerWeddingGraphics());
    VarSet(isPlayerGroom ? VAR_OBJ_GFX_ID_B : VAR_OBJ_GFX_ID_C, GetPartnerWeddingGraphics());
}

// Runs in every map load, before the map's own transition script and the first objects.
void Companions_OnMapLoad(void)
{
    const struct CompanionState *state = GetState();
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
    if (!FlagGet(FLAG_HOENN_CHAMPION))
        return;
    if (VarGet(VAR_COMPANION_NEXT_DAY) == 0)
        ScheduleNextEncounter(ENCOUNTER_MIN_DAYS);

    if (FlagGet(FLAG_COMPANION_GIFT_WAITING) && place != 0 && place == state->place)
    {
        Show(state->companion);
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
            Show(state->partner);
        return;
    case MAP_PRIVATE_ISLAND_EXTERIOR:
    case MAP_PRIVATE_ISLAND_CHALET1F:
    case MAP_PRIVATE_ISLAND_CHALET2F:
        OnIslandLoad();
        return;
    case MAP_PRIVATE_ISLAND_WEDDING:
        if (state->partner != COMPANION_NONE)
            DressNewlyweds();
        return;
    }

    if (place != 0 && place != state->place && GetToday() >= VarGet(VAR_COMPANION_NEXT_DAY))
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
    GetState()->companion = encounter->companion;
    GetTalks()->gift = encounter->gift;
    FlagClear(FLAG_COMPANION_GIFT_WAITING);
    sActivity = encounter->activity;
    sIslandSpot = encounter->spot;
}

static bool32 IsAtSummit(void)
{
    const struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[sSummit.localId - 1];

    return GetCurrentMap() == sSummit.map && template->x == sSummit.x && template->y == sSummit.y;
}

void Companion_ScrStart(struct ScriptContext *ctx)
{
    struct CompanionState *state = GetState();
    u32 map = GetCurrentMap();
    struct Encounter encounter;

    gSpecialVar_Result = COMPANION_TALK_AGAIN;
    if (map == MAP_LITTLEROOT_TOWN || IsIslandMap(map))
    {
        state->companion = state->partner;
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
        bool32 visits;

        if (!state->together || VarGet(VAR_COMPANION_ISLAND_DAY) == GetToday())
            return;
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
    state->place = GetCurrentPlace();
    ScheduleNextEncounter(encounter.nextInDays);
    gSpecialVar_Result = COMPANION_TALK_MEETING;
}

static u32 PickGreeting(void)
{
    if (IsIslandMap(GetCurrentMap()))
        return COMPANION_TEXT_GREET_ISLAND1 + sIslandSpot;
    return COMPANION_TEXT_GREET_ROUTE104 + GetState()->place - 1;
}

static u32 PickChat(void)
{
    struct CompanionState *state = GetState();
    struct CompanionTalks *talks = GetTalks();
    u32 index = state->companion - COMPANION_HOENN;
    u32 talk;

    if (state->companion == state->partner)
    {
        if (IsMarried())
        {
            talk = state->togetherTalk;
            state->togetherTalk = (talk + 1) % MARRIED_TALKS;
            if (!IsIslandMap(GetCurrentMap()))
                return COMPANION_TEXT_AWAY1 + talk % MARRIED_AWAY;
            return COMPANION_TEXT_MARRIED1 + talk;
        }
        if (state->together)
        {
            talk = state->togetherTalk;
            state->togetherTalk = (talk + 1) % TOGETHER_TALKS;
            if (talk == TOGETHER_TALKS - 1 && CanGetMarried())
                talks->proposalReady = TRUE;
            return COMPANION_TEXT_TOGETHER1 + talk;
        }
        // In order. After the last one, everyday talk until the sunset.
        if (state->specialTalks < SPECIAL_TALKS)
            return COMPANION_TEXT_SPECIAL1 + state->specialTalks++;
    }
    else if (state->partner != COMPANION_NONE && !(talks->congratulated & (1 << index)))
    {
        talks->congratulated |= 1 << index;
        return COMPANION_TEXT_CONGRATULATIONS;
    }

    talk = (talks->friendTalks >> (2 * index)) % FRIEND_TALKS;
    talks->friendTalks = (talks->friendTalks & ~(3 << (2 * index))) | (((talk + 1) % FRIEND_TALKS) << (2 * index));
    return COMPANION_TEXT_FRIEND1 + talk;
}

static u32 PickGoodbye(void)
{
    const struct CompanionState *state = GetState();
    struct CompanionTalks *talks = GetTalks();
    u32 goodbye;

    if (state->companion != state->partner)
        return COMPANION_TEXT_GOODBYE_FRIEND;
    if (IsSunsetReady())
        return COMPANION_TEXT_GOODBYE_INVITE;
    if (!state->together)
        return COMPANION_TEXT_GOODBYE_SPECIAL;
    if (IsMarried())
    {
        goodbye = talks->goodbye;
        talks->goodbye = (goodbye + 1) % MARRIED_GOODBYES;
        return COMPANION_TEXT_GOODBYE_MARRIED1 + goodbye;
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
        return COMPANION_TEXT_AT_HOME1 + line % MARRIED_AT_HOME;
    return COMPANION_TEXT_AGAIN_MARRIED1 + line % MARRIED_AGAIN;
}

// VAR_0x8004 = COMPANION_LINE_* or COMPANION_LINES_COUNT + COMPANION_TEXT_*. Leaves the line ready for
// callstd and VAR_RESULT = whether this companion has it.
void Companion_ScrGetText(struct ScriptContext *ctx)
{
    const struct CompanionState *state = GetState();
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
        if (id == COMPANION_TEXT_AGAIN && state->companion == state->partner && IsMarried())
            id = PickMarriedAgain();
        break;
    }

    if (id < COMPANION_TEXTS_COUNT)
        text = gCompanionTexts[GetCharacter(state->companion)][id];
    else if (IsPersonalWedding())
        text = gCompanionPersonalWeddingTexts[RivalVariant_Get() == RIVAL_VARIANT_ARI][id - COMPANION_TEXTS_COUNT];
    else
        text = gCompanionWeddingTexts[GetCharacter(state->partner)][id - COMPANION_TEXTS_COUNT];
    BufferPartnerName(state->partner);
    ctx->data[0] = (u32)text;
    gSpecialVar_Result = text != NULL;
}

// VAR_RESULT = whether the bracelet can be offered now. STR_VAR_1 = the name of who is here.
void Companion_ScrCanGiveBracelet(struct ScriptContext *ctx)
{
    const struct CompanionState *state = GetState();

    gSpecialVar_Result = state->partner == COMPANION_NONE && CheckBagHasItem(ITEM_TWIN_BRACELET, 1);
    if (gSpecialVar_Result)
        BufferPartnerName(state->companion);
}

void Companion_ScrGiveBracelet(struct ScriptContext *ctx)
{
    struct CompanionState *state = GetState();

    if (RemoveBagItem(ITEM_TWIN_BRACELET, 1))
        state->partner = state->companion;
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

void Companion_ScrGetBattle(struct ScriptContext *ctx)
{
    u32 battle = sBattles[GetCharacter(GetState()->companion)];

    if (battle == COMPANION_BATTLE_MAY || battle == COMPANION_BATTLE_BRENDAN)
        battle += VarGet(VAR_STARTER_MON) % 3;
    gSpecialVar_Result = battle;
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
    VarSet(VAR_COMPANION_ISLAND_DAY, GetToday()); // They have already spent today together.
}

// VAR_RESULT = whether whoever was here has just asked to meet on the summit and leaves for it.
void Companion_ScrLeaveForSummit(struct ScriptContext *ctx)
{
    gSpecialVar_Result = IsIslandMap(GetCurrentMap()) && GetState()->companion == GetState()->partner && IsProposalReady();
}

// After their object is gone. They appear up there when the player arrives.
void Companion_ScrWaitOnSummit(struct ScriptContext *ctx)
{
    ShowOnIsland(GetState()->partner, &sSummit);
}

void Companion_ScrGetMarried(struct ScriptContext *ctx)
{
    GetTalks()->married = TRUE;
    GetTalks()->goodbye = 0;
    GetState()->togetherTalk = 0;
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
