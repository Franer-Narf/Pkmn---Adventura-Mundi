#include "global.h"
#include "battle.h"
#include "competition.h"
#include "data.h"
#include "event_data.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "competition_desk.h"
#include "regions.h"
#include "script_pokemon_util.h"
#include "string_util.h"

#define COMPETITION_DESK_RESUME (COMPETITION_ENTRY_USED + 1)

struct CompetitionCatalog
{
    const u16 *trainers;
    u16 version;
    u16 count;
    enum Region region;
};

// These are indices in a versioned save catalog. Preserve the order and retain
// previous versions if the selection changes. The parties themselves are shared.
static const u16 sHoennTrainers[] =
{
    TRAINER_SIDNEY, TRAINER_PHOEBE, TRAINER_GLACIA, TRAINER_DRAKE,
    TRAINER_WALLACE, TRAINER_STEVEN, TRAINER_ROXANNE_1, TRAINER_BRAWLY_1,
    TRAINER_WATTSON_1, TRAINER_FLANNERY_1, TRAINER_NORMAN_1, TRAINER_WINONA_1,
    TRAINER_JUAN_1,
};

static const u16 sJohtoTrainers[] =
{
    TRAINER_WILL_2, TRAINER_KOGA_2, TRAINER_BRUNO_2, TRAINER_KAREN_2_JT,
    TRAINER_LANCE_1, TRAINER_FALKNER_1, TRAINER_BUGSY_1, TRAINER_WHITNEY_1,
    TRAINER_MORTY_1, TRAINER_CHUCK_1, TRAINER_JASMINE_1, TRAINER_PRYCE_1, TRAINER_CLAIR_1,
};

static const u16 sKantoTrainers[] =
{
    TRAINER_ELITE_FOUR_LORELEI_2, TRAINER_ELITE_FOUR_BRUNO_2,
    TRAINER_ELITE_FOUR_AGATHA_2, TRAINER_ELITE_FOUR_LANCE_2, TRAINER_CHAMPION_FIRST_SQUIRTLE,
    TRAINER_LEADER_BROCK, TRAINER_LEADER_MISTY, TRAINER_LEADER_LT_SURGE,
    TRAINER_LEADER_ERIKA, TRAINER_LEADER_KOGA, TRAINER_LEADER_SABRINA, TRAINER_LEADER_BLAINE,
};

// The generated identifiers refer to the first teams used at the League and Gyms.
static const u16 sSinnohTrainers[] =
{
    TRAINER_SINNOH_SIDNEY, TRAINER_SINNOH_PHOEBE, TRAINER_SINNOH_GLACIA, TRAINER_SINNOH_DRAKE,
    TRAINER_SINNOH_CYNTHIA, TRAINER_SINNOH_ROARK_1, TRAINER_SINNOH_ALEXIA, TRAINER_SINNOH_JEFFREY_3,
    TRAINER_SINNOH_CAMERON_5, TRAINER_SINNOH_JACKI_5, TRAINER_SINNOH_JERRY_2,
    TRAINER_SINNOH_KAREN_5, TRAINER_SINNOH_MIGUEL_2,
};

// Koga, Bruno and Lance appear in two regional lists under distinct IDs.
// Their variants share one world slot and the edition seed chooses its team.
static const u16 sWorldAliases[][2] =
{
    {TRAINER_KOGA_2, TRAINER_LEADER_KOGA},
    {TRAINER_BRUNO_2, TRAINER_ELITE_FOUR_BRUNO_2},
    {TRAINER_LANCE_1, TRAINER_ELITE_FOUR_LANCE_2},
};

// These championship characters have full authored singles teams in gTrainers.
// The old Dome continues to use its original pools for legacy saves.
static const u16 sWorldSpecialTrainers[] = {TRAINER_RED_2, TRAINER_ROCKET_JESSIE_2};

#define WORLD_CATALOG_COUNT (ARRAY_COUNT(sHoennTrainers) + ARRAY_COUNT(sJohtoTrainers) \
                           + ARRAY_COUNT(sKantoTrainers) - ARRAY_COUNT(sWorldAliases) \
                           + ARRAY_COUNT(sWorldSpecialTrainers))
STATIC_ASSERT(WORLD_CATALOG_COUNT >= 31, WorldCatalogMustFillBracket);

static const struct CompetitionCatalog sCatalogs[] =
{
    [COMPETITION_HOENN] = {sHoennTrainers, 0x101, ARRAY_COUNT(sHoennTrainers), REGION_HOENN},
    [COMPETITION_JOHTO] = {sJohtoTrainers, 0x102, ARRAY_COUNT(sJohtoTrainers), REGION_JOHTO},
    [COMPETITION_KANTO] = {sKantoTrainers, 0x103, ARRAY_COUNT(sKantoTrainers), REGION_KANTO},
    [COMPETITION_WORLD] = {NULL, 0x104, WORLD_CATALOG_COUNT, REGION_NONE},
    [COMPETITION_SINNOH] = {sSinnohTrainers, 0x105, ARRAY_COUNT(sSinnohTrainers), REGION_SINNOH},
};

static EWRAM_DATA struct CompetitionBattle sCompetitionTicket = {0};
static EWRAM_DATA bool8 sCompetitionDeskBattle = FALSE;

static enum CompetitionId GetDesk(void)
{
    const struct WarpData *map = &gSaveBlock1Ptr->location;
    switch ((map->mapGroup << 8) | map->mapNum)
    {
    case MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F: return COMPETITION_HOENN;
    case MAP_JOHTO_INDIGO_PLATEAU_POKEMON_CENTER: return COMPETITION_JOHTO;
    case MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F: return COMPETITION_KANTO;
    case MAP_BATTLE_FRONTIER_BATTLE_DOME_LOBBY: return COMPETITION_WORLD;
    case MAP_POKEMON_LEAGUE_NORTH_POKEMON_CENTER_1F: return COMPETITION_SINNOH;
    default: return COMPETITION_COUNT;
    }
}

static const struct CompetitionCatalog *GetSavedCatalog(enum CompetitionId id)
{
    const struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    if (id >= ARRAY_COUNT(sCatalogs) || save->status == COMPETITION_NONE
     || save->competition != id || save->catalogId != sCatalogs[id].version
     || save->catalogCount != sCatalogs[id].count)
        return NULL;
    return &sCatalogs[id];
}

// Catalogue 0x104: Hoenn in order, Johto in order, the non-alias Kanto
// entrants in order, then the two championship guests.
static u16 GetCatalogTrainer(const struct CompetitionCatalog *catalog, u32 index, u32 seed)
{
    if (catalog->trainers != NULL)
        return catalog->trainers[index];
    if (index < ARRAY_COUNT(sHoennTrainers))
        return sHoennTrainers[index];
    index -= ARRAY_COUNT(sHoennTrainers);
    if (index < ARRAY_COUNT(sJohtoTrainers))
    {
        u16 trainer = sJohtoTrainers[index];
        for (u32 i = 0; i < ARRAY_COUNT(sWorldAliases); i++)
            if (trainer == sWorldAliases[i][0])
                return sWorldAliases[i][(seed >> i) & 1];
        return trainer;
    }

    index -= ARRAY_COUNT(sJohtoTrainers);
    for (u32 i = 0; i < ARRAY_COUNT(sKantoTrainers); i++)
    {
        u16 trainer = sKantoTrainers[i];
        if (trainer == TRAINER_LEADER_KOGA || trainer == TRAINER_ELITE_FOUR_BRUNO_2
         || trainer == TRAINER_ELITE_FOUR_LANCE_2)
            continue;
        if (index-- == 0)
            return trainer;
    }
    return sWorldSpecialTrainers[index];
}

static void BufferRoundCount(enum CompetitionId id)
{
    StringCopy(gStringVar3, id == COMPETITION_WORLD ? COMPOUND_STRING("5") : COMPOUND_STRING("3"));
}

u16 Special_CompetitionDeskIsWorld(void)
{
    return GetDesk() == COMPETITION_WORLD;
}

u16 Special_CompetitionDeskClaimCap(void)
{
    return GetDesk() == COMPETITION_WORLD && Competition_ClaimWorldCap();
}

const struct Trainer *GetCompetitionDeskTrainer(u16 trainerId)
{
#if TESTING
    return &gTrainers[DIFFICULTY_NORMAL][trainerId];
#else
    return &gTrainers[trainerId];
#endif
}

// Disabled families have no species data. Check the national number for forms too.
static bool32 IsSinnohCupSpecies(enum Species species)
{
    enum NationalDexOrder number = SpeciesToNationalPokedexNum(species);
    return number >= NATIONAL_DEX_BULBASAUR && number <= NATIONAL_DEX_SHAYMIN
        && number != NATIONAL_DEX_UXIE && number != NATIONAL_DEX_MESPRIT && number != NATIONAL_DEX_AZELF
        && number != NATIONAL_DEX_DIALGA && number != NATIONAL_DEX_PALKIA && number != NATIONAL_DEX_GIRATINA;
}

static bool32 IsEligibleTrainer(u16 trainerId)
{
    const struct Trainer *trainer = GetCompetitionDeskTrainer(trainerId);
    if (trainer->party == NULL || trainer->partySize == 0 || trainer->partySize > PARTY_SIZE
     || trainer->poolSize != 0 || trainer->overrideTrainer != 0
     || trainer->battleType != TRAINER_BATTLE_TYPE_SINGLES)
        return FALSE;

    for (u32 slot = 0; slot < trainer->partySize; slot++)
    {
        const struct TrainerMon *mon = &trainer->party[slot];
        if (mon->species == SPECIES_NONE || mon->species >= NUM_SPECIES || !IsSpeciesEnabled(mon->species)
         || mon->lvl == 0 || mon->lvl > MAX_LEVEL || mon->heldItem >= ITEMS_COUNT)
            return FALSE;
        if (GetDesk() == COMPETITION_SINNOH && !IsSinnohCupSpecies(mon->species))
            return FALSE;
        const struct SpeciesInfo *info = &gSpeciesInfo[mon->species];
        if (info->isFrontierBanned || info->isRestrictedLegendary || info->isSubLegendary || info->isMythical)
            return FALSE;
        for (u32 move = 0; move < MAX_MON_MOVES; move++)
            if (mon->moves[move] >= MOVES_COUNT)
                return FALSE;
    }
    return TRUE;
}

static bool32 HasBattleReadyPokemon(void)
{
    bool32 ready = FALSE;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetValidBattlePartySpecies(mon);
        if (species == SPECIES_NONE)
            continue;
        if (GetDesk() == COMPETITION_SINNOH && !IsSinnohCupSpecies(species))
            return FALSE;
        if (mon->hp != 0)
            ready = TRUE;
    }
    return ready;
}

u16 Special_CompetitionDeskEntry(void)
{
    enum CompetitionId id = GetDesk();
    if (id >= ARRAY_COUNT(sCatalogs))
        return COMPETITION_ENTRY_INVALID;
    if (!Competition_HasQualified(id))
        return COMPETITION_ENTRY_LOCKED;

    enum CompetitionEntry entry = Competition_CanEnter(id);
    if (entry == COMPETITION_ENTRY_ACTIVE && GetSavedCatalog(id) != NULL)
        return COMPETITION_DESK_RESUME;
    return entry;
}

u16 Special_CompetitionDeskStart(void)
{
    enum CompetitionId id = GetDesk();
    if (id >= ARRAY_COUNT(sCatalogs) || !HasBattleReadyPokemon())
        return FALSE;

    const struct CompetitionCatalog *catalog = &sCatalogs[id];
    u32 seed = Random32();
    for (u32 i = 0; i < catalog->count; i++)
        if (!IsEligibleTrainer(GetCatalogTrainer(catalog, i, seed)))
            return FALSE;
    return Competition_Start(id, catalog->version, catalog->count, seed) == COMPETITION_ENTRY_OK;
}

static const u8 *GetEntrantName(const struct CompetitionCatalog *catalog, u16 index)
{
    if (index == COMPETITION_PLAYER)
        return gSaveBlock2Ptr->playerName;
    if (index < catalog->count)
        return GetCompetitionDeskTrainer(GetCatalogTrainer(catalog, index, gSaveBlock2Ptr->competition.seed))->trainerName;
    return COMPOUND_STRING("Pending");
}

u16 Special_CompetitionDeskBracket(void)
{
    const struct CompetitionCatalog *catalog = GetSavedCatalog(GetDesk());
    struct CompetitionMatch matches[COMPETITION_MAX_PARTICIPANTS / 2];
    u32 index = gSpecialVar_0x8007;
    if (catalog == NULL || gSpecialVar_0x8006 >= (GetDesk() == COMPETITION_WORLD ? 5 : 3)
     || index >= Competition_GetRound(gSpecialVar_0x8006, matches))
        return FALSE;

    StringCopy(gStringVar1, GetEntrantName(catalog, matches[index].left));
    StringCopy(gStringVar2, GetEntrantName(catalog, matches[index].right));
    StringCopy(gStringVar3, GetEntrantName(catalog, matches[index].winner));
    return TRUE;
}

u16 Special_CompetitionDeskStatus(void)
{
    if (GetSavedCatalog(GetDesk()) == NULL)
        return COMPETITION_NONE;

    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock2Ptr->competition.wins + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    BufferRoundCount(GetDesk());
    return Competition_GetStatus();
}

static bool32 ResolveNextBattle(struct CompetitionBattle *battle, u16 *trainerId)
{
    const struct CompetitionCatalog *catalog = GetSavedCatalog(GetDesk());
    if (catalog == NULL || !Competition_GetNextBattle(battle) || battle->opponent >= catalog->count)
        return FALSE;
    *trainerId = GetCatalogTrainer(catalog, battle->opponent, gSaveBlock2Ptr->competition.seed);
    return TRUE;
}

u16 Special_CompetitionDeskNext(void)
{
    struct CompetitionBattle battle;
    u16 trainerId;
    if (!ResolveNextBattle(&battle, &trainerId))
        return FALSE;

    ConvertIntToDecimalStringN(gStringVar1, battle.round + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringCopy(gStringVar2, GetCompetitionDeskTrainer(trainerId)->trainerName);
    BufferRoundCount(battle.competition);
    return TRUE;
}

bool32 IsCompetitionDeskBattle(void)
{
    return sCompetitionDeskBattle;
}

static void FinishCompetitionDeskMatch(void)
{
    Competition_RecordResult(&sCompetitionTicket, gBattleOutcome == B_OUTCOME_WON);
    HealPlayerParty();
    sCompetitionDeskBattle = FALSE;
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

u16 Special_CompetitionDeskLaunch(void)
{
    u16 trainerId;
    if (!HasBattleReadyPokemon() || !ResolveNextBattle(&sCompetitionTicket, &trainerId)
     || !IsEligibleTrainer(trainerId))
        return FALSE;

    sCompetitionDeskBattle = TRUE;
    BattleSetup_StartCompetitionDeskBattle(trainerId, FinishCompetitionDeskMatch);
    return TRUE;
}

u16 Special_CompetitionDeskWithdraw(void)
{
    struct CompetitionBattle battle;
    u16 trainerId;
    return ResolveNextBattle(&battle, &trainerId) && Competition_RecordResult(&battle, FALSE);
}

u16 Special_CompetitionDeskClaim(void)
{
    return Competition_ClaimPrize(GetDesk());
}

u16 Special_CompetitionDeskPrizePending(void)
{
    return Competition_HasPendingPrize(GetDesk());
}

void Special_CompetitionDeskPrizeAmount(void)
{
#ifdef SPANISH
    StringCopy(gStringVar2, GetDesk() == COMPETITION_WORLD ? COMPOUND_STRING("30.000.000")
                                                          : COMPOUND_STRING("10.000.000"));
#else
    StringCopy(gStringVar2, GetDesk() == COMPETITION_WORLD ? COMPOUND_STRING("30,000,000")
                                                          : COMPOUND_STRING("10,000,000"));
#endif
}
