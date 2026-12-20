#include "global.h"
#include "battle.h"
#include "competition.h"
#include "data.h"
#include "event_data.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "regional_tournament.h"
#include "regions.h"
#include "script_pokemon_util.h"
#include "string_util.h"

#define REGIONAL_RESUME (COMPETITION_ENTRY_USED + 1)

struct RegionalCatalog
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

static const struct RegionalCatalog sCatalogs[] =
{
    [COMPETITION_HOENN] = {sHoennTrainers, 0x101, ARRAY_COUNT(sHoennTrainers), REGION_HOENN},
    [COMPETITION_JOHTO] = {sJohtoTrainers, 0x102, ARRAY_COUNT(sJohtoTrainers), REGION_JOHTO},
    [COMPETITION_KANTO] = {sKantoTrainers, 0x103, ARRAY_COUNT(sKantoTrainers), REGION_KANTO},
};

static EWRAM_DATA struct CompetitionBattle sRegionalTicket = {0};
static EWRAM_DATA bool8 sRegionalBattle = FALSE;

static enum CompetitionId GetDesk(void)
{
    const struct WarpData *map = &gSaveBlock1Ptr->location;
    switch ((map->mapGroup << 8) | map->mapNum)
    {
    case MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F: return COMPETITION_HOENN;
    case MAP_JOHTO_INDIGO_PLATEAU_POKEMON_CENTER: return COMPETITION_JOHTO;
    case MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F: return COMPETITION_KANTO;
    default: return COMPETITION_COUNT;
    }
}

static const struct RegionalCatalog *GetSavedCatalog(enum CompetitionId id)
{
    const struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    if (id >= ARRAY_COUNT(sCatalogs) || save->status == COMPETITION_NONE
     || save->competition != id || save->catalogId != sCatalogs[id].version
     || save->catalogCount != sCatalogs[id].count)
        return NULL;
    return &sCatalogs[id];
}

const struct Trainer *GetRegionalCompetitionTrainer(u16 trainerId)
{
#if TESTING
    return &gTrainers[DIFFICULTY_NORMAL][trainerId];
#else
    return &gTrainers[trainerId];
#endif
}

static bool32 IsEligibleTrainer(u16 trainerId)
{
    const struct Trainer *trainer = GetRegionalCompetitionTrainer(trainerId);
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
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (mon->hp != 0 && GetValidBattlePartySpecies(mon) != SPECIES_NONE)
            return TRUE;
    }
    return FALSE;
}

u16 Special_RegionalTournamentEntry(void)
{
    enum CompetitionId id = GetDesk();
    if (id >= ARRAY_COUNT(sCatalogs))
        return COMPETITION_ENTRY_INVALID;
    if (!IsRegionChampion(sCatalogs[id].region))
        return COMPETITION_ENTRY_LOCKED;

    enum CompetitionEntry entry = Competition_CanEnter(id);
    if (entry == COMPETITION_ENTRY_ACTIVE && GetSavedCatalog(id) != NULL)
        return REGIONAL_RESUME;
    return entry;
}

u16 Special_RegionalTournamentStart(void)
{
    enum CompetitionId id = GetDesk();
    if (id >= ARRAY_COUNT(sCatalogs) || !HasBattleReadyPokemon())
        return FALSE;

    const struct RegionalCatalog *catalog = &sCatalogs[id];
    for (u32 i = 0; i < catalog->count; i++)
        if (!IsEligibleTrainer(catalog->trainers[i]))
            return FALSE;
    return Competition_Start(id, catalog->version, catalog->count, Random32()) == COMPETITION_ENTRY_OK;
}

static const u8 *GetEntrantName(const struct RegionalCatalog *catalog, u16 index)
{
    if (index == COMPETITION_PLAYER)
        return gSaveBlock2Ptr->playerName;
    if (index < catalog->count)
        return GetRegionalCompetitionTrainer(catalog->trainers[index])->trainerName;
    return COMPOUND_STRING("Pending");
}

u16 Special_RegionalTournamentBracket(void)
{
    const struct RegionalCatalog *catalog = GetSavedCatalog(GetDesk());
    struct CompetitionMatch matches[4];
    u32 index = gSpecialVar_0x8007;
    if (catalog == NULL || gSpecialVar_0x8006 >= 3
     || index >= Competition_GetRound(gSpecialVar_0x8006, matches))
        return FALSE;

    StringCopy(gStringVar1, GetEntrantName(catalog, matches[index].left));
    StringCopy(gStringVar2, GetEntrantName(catalog, matches[index].right));
    StringCopy(gStringVar3, GetEntrantName(catalog, matches[index].winner));
    return TRUE;
}

u16 Special_RegionalTournamentStatus(void)
{
    if (GetSavedCatalog(GetDesk()) == NULL)
        return COMPETITION_NONE;

    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock2Ptr->competition.wins + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    return Competition_GetStatus();
}

static bool32 ResolveNextBattle(struct CompetitionBattle *battle, u16 *trainerId)
{
    const struct RegionalCatalog *catalog = GetSavedCatalog(GetDesk());
    if (catalog == NULL || !Competition_GetNextBattle(battle) || battle->opponent >= catalog->count)
        return FALSE;
    *trainerId = catalog->trainers[battle->opponent];
    return TRUE;
}

u16 Special_RegionalTournamentNext(void)
{
    struct CompetitionBattle battle;
    u16 trainerId;
    if (!ResolveNextBattle(&battle, &trainerId))
        return FALSE;

    ConvertIntToDecimalStringN(gStringVar1, battle.round + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringCopy(gStringVar2, GetRegionalCompetitionTrainer(trainerId)->trainerName);
    return TRUE;
}

bool32 IsRegionalCompetitionBattle(void)
{
    return sRegionalBattle;
}

static void FinishRegionalMatch(void)
{
    Competition_RecordResult(&sRegionalTicket, gBattleOutcome == B_OUTCOME_WON);
    HealPlayerParty();
    sRegionalBattle = FALSE;
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

u16 Special_RegionalTournamentLaunch(void)
{
    u16 trainerId;
    if (!HasBattleReadyPokemon() || !ResolveNextBattle(&sRegionalTicket, &trainerId)
     || !IsEligibleTrainer(trainerId))
        return FALSE;

    sRegionalBattle = TRUE;
    BattleSetup_StartRegionalCompetitionBattle(trainerId, FinishRegionalMatch);
    return TRUE;
}

u16 Special_RegionalTournamentWithdraw(void)
{
    struct CompetitionBattle battle;
    u16 trainerId;
    return ResolveNextBattle(&battle, &trainerId) && Competition_RecordResult(&battle, FALSE);
}

u16 Special_RegionalTournamentClaim(void)
{
    return Competition_ClaimPrize(GetDesk());
}

u16 Special_RegionalTournamentPrizePending(void)
{
    return Competition_HasPendingPrize(GetDesk());
}
