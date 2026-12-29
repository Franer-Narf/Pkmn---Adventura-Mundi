#include "global.h"
#include "competition.h"
#include "event_data.h"
#include "frontier_util.h"
#include "item.h"
#include "play_time.h"
#include "random.h"
#include "regions.h"

#define WORLD_STREAK_LIMIT 30

STATIC_ASSERT(COMPETITION_WORLD == 3 && COMPETITION_SINNOH == 4, CompetitionSaveIds);
STATIC_ASSERT(COMPETITION_COUNT <= 8, CompetitionSaveMasks);

static bool32 IsCompetitionId(enum CompetitionId id)
{
    return (u32)id < COMPETITION_COUNT;
}

static u32 GetRounds(enum CompetitionId id)
{
    return id == COMPETITION_WORLD ? 5 : 3;
}

static u64 GetEntryDay(const struct CompetitionSave *save)
{
    return ((u64)save->dayHigh << 32) | save->dayLow;
}

bool32 Competition_HasQualified(enum CompetitionId id)
{
    switch (id)
    {
    case COMPETITION_HOENN:
        return IsRegionChampion(REGION_HOENN);
    case COMPETITION_JOHTO:
        return IsRegionChampion(REGION_JOHTO);
    case COMPETITION_KANTO:
        return IsRegionChampion(REGION_KANTO);
    case COMPETITION_SINNOH:
        return IsRegionChampion(REGION_SINNOH);
    case COMPETITION_WORLD:
        return IsRegionChampion(REGION_HOENN) && IsRegionChampion(REGION_JOHTO)
            && IsRegionChampion(REGION_KANTO);
    default:
        return FALSE;
    }
}

enum CompetitionStatus Competition_GetStatus(void)
{
    return gSaveBlock2Ptr->competition.status;
}

bool32 Competition_HasPendingPrize(enum CompetitionId id)
{
    return IsCompetitionId(id) && (gSaveBlock2Ptr->competition.pendingPrizeMask & (1u << id));
}

static enum CompetitionEntry CheckEntry(const struct CompetitionSave *save, enum CompetitionId id, u64 day)
{
    if (!IsCompetitionId(id))
        return COMPETITION_ENTRY_INVALID;
    if (save->status == COMPETITION_ACTIVE)
        return COMPETITION_ENTRY_ACTIVE;
    if (!Competition_HasQualified(id))
        return COMPETITION_ENTRY_LOCKED;
    if (Competition_HasPendingPrize(id))
        return COMPETITION_ENTRY_PENDING;
    // The legacy Cap ledger can fill after entry. Its overflow count has
    // independent capacity, so no already accepted entry can lose a Cap.
    if (id == COMPETITION_WORLD
        && (save->extraWorldCaps == 0xFF || VarGet(VAR_WORLD_CHAMPIONSHIP_PRIZES) == 0xFFFF))
        return COMPETITION_ENTRY_PENDING;
    if (day < GetEntryDay(save) || (day == GetEntryDay(save) && (save->attemptedMask & (1u << id))))
        return COMPETITION_ENTRY_USED;
    return COMPETITION_ENTRY_OK;
}

enum CompetitionEntry Competition_CanEnter(enum CompetitionId id)
{
    return CheckEntry(&gSaveBlock2Ptr->competition, id, AdventuraTime_GetDay());
}

enum CompetitionEntry Competition_Start(enum CompetitionId id, u16 catalogId, u16 catalogCount, u32 seed)
{
    struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    u64 day = AdventuraTime_GetDay();
    enum CompetitionEntry entry = CheckEntry(save, id, day);

    if (entry != COMPETITION_ENTRY_OK)
        return entry;
    if (catalogId == 0 || catalogCount < (1u << GetRounds(id)) - 1 || catalogCount > COMPETITION_UNDECIDED)
        return COMPETITION_ENTRY_INVALID;

    if (day != GetEntryDay(save))
        save->attemptedMask = 0;
    save->dayLow = day;
    save->dayHigh = day >> 32;
    save->attemptedMask |= 1u << id;
    save->seed = seed;
    save->catalogId = catalogId;
    save->catalogCount = catalogCount;
    save->competition = id;
    save->wins = 0;
    save->status = COMPETITION_ACTIVE;
    return COMPETITION_ENTRY_OK;
}

static void DealEntrants(u16 *entrants, u32 count, u16 catalogCount, rng_value_t *rng)
{
    u16 swaps[COMPETITION_MAX_PARTICIPANTS - 1];
    u32 player = LocalRandom32(rng) % count;
    u32 drawn = 0;

    for (u32 slot = 0; slot < count; slot++)
    {
        if (slot == player)
        {
            entrants[slot] = COMPETITION_PLAYER;
            continue;
        }

        // Sparse Fisher-Yates: look up the value at the chosen position by
        // undoing earlier swaps. Memory depends on bracket size, not catalog size.
        u32 position = drawn + LocalRandom32(rng) % (catalogCount - drawn);
        u32 value = position;
        for (u32 i = drawn; i != 0; )
        {
            i--;
            if (value == swaps[i])
                value = i;
            else if (value == i)
                value = swaps[i];
        }
        swaps[drawn++] = position;
        entrants[slot] = value;
    }
}

static u16 GetWinner(const struct CompetitionSave *save, u32 round, u16 left, u16 right, bool32 rightWins)
{
    if (left == COMPETITION_UNDECIDED || right == COMPETITION_UNDECIDED)
        return COMPETITION_UNDECIDED;
    if (left != COMPETITION_PLAYER && right != COMPETITION_PLAYER)
        return rightWins ? right : left;
    if (round < save->wins)
        return COMPETITION_PLAYER;
    if (round == save->wins && save->status == COMPETITION_LOST)
        return left == COMPETITION_PLAYER ? right : left;
    return COMPETITION_UNDECIDED;
}

u32 Competition_GetRound(u32 round, struct CompetitionMatch *out)
{
    const struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    u16 entrants[COMPETITION_MAX_PARTICIPANTS];
    u32 count;
    rng_value_t rng;

    if (save->status < COMPETITION_ACTIVE || save->status > COMPETITION_WON
        || !IsCompetitionId(save->competition) || round >= GetRounds(save->competition))
        return 0;
    count = 1u << GetRounds(save->competition);
    if (save->catalogCount < count - 1 || save->catalogCount > COMPETITION_UNDECIDED)
        return 0;

    rng = LocalRandomSeed(save->seed);
    DealEntrants(entrants, count, save->catalogCount, &rng);
    // Like the Dome, adjacent entrants meet and winners feed the next round.
    // Always consume one local roll per match to keep NPC results stable.
    for (u32 current = 0; current <= round; current++)
    {
        count /= 2;
        for (u32 i = 0; i < count; i++)
        {
            u16 left = entrants[2 * i];
            u16 right = entrants[2 * i + 1];
            u16 winner = GetWinner(save, current, left, right, LocalRandom32(&rng) & 1);
            entrants[i] = winner;
            if (current == round)
                out[i] = (struct CompetitionMatch){left, right, winner};
        }
    }
    return count;
}

bool32 Competition_GetNextBattle(struct CompetitionBattle *battle)
{
    const struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    struct CompetitionMatch matches[COMPETITION_MAX_PARTICIPANTS / 2];
    u32 count;

    if (save->status != COMPETITION_ACTIVE)
        return FALSE;
    count = Competition_GetRound(save->wins, matches);
    for (u32 i = 0; i < count; i++)
    {
        u16 opponent;
        if (matches[i].left == COMPETITION_PLAYER)
            opponent = matches[i].right;
        else if (matches[i].right == COMPETITION_PLAYER)
            opponent = matches[i].left;
        else
            continue;

        *battle = (struct CompetitionBattle){
            .day = GetEntryDay(save),
            .catalogId = save->catalogId,
            .opponent = opponent,
            .competition = save->competition,
            .round = save->wins,
        };
        return TRUE;
    }
    return FALSE;
}

enum BankPrizeResult Competition_ClaimPrize(enum CompetitionId id)
{
    enum BankPrizeResult result;

    if (!Competition_HasPendingPrize(id))
        return BANK_PRIZE_INVALID;
    result = Bank_TryCreditChampionshipPrize(id == COMPETITION_WORLD
                                          ? BANK_CHAMPIONSHIP_WORLD : BANK_CHAMPIONSHIP_REGIONAL);
    if (result == BANK_PRIZE_CREDITED)
        gSaveBlock2Ptr->competition.pendingPrizeMask &= ~(1u << id);
    return result;
}

bool32 Competition_ClaimWorldCap(void)
{
    struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    u16 pending = VarGet(VAR_WORLD_CHAMPIONSHIP_PRIZES);

    if ((pending == 0 && save->extraWorldCaps == 0) || !AddBagItem(ITEM_PP_MAX, 1))
        return FALSE;
    if (save->extraWorldCaps != 0)
        save->extraWorldCaps--;
    else
        VarSet(VAR_WORLD_CHAMPIONSHIP_PRIZES, pending - 1);
    return TRUE;
}

static void AwardWorldSecondaryPrizes(struct CompetitionSave *save)
{
    FlagSet(FLAG_WORLD_CHAMPION);
    if (!AddBagItem(ITEM_PP_MAX, 1))
    {
        u16 pending = VarGet(VAR_WORLD_CHAMPIONSHIP_PRIZES);
        if (pending == 0xFFFF)
            save->extraWorldCaps++;
        else
            VarSet(VAR_WORLD_CHAMPIONSHIP_PRIZES, pending + 1);
    }

    if (save->worldStreak < WORLD_STREAK_LIMIT)
        save->worldStreak++;
    AwardWorldCompetitionBattlePoints(save->worldStreak);
}

bool32 Competition_RecordResult(const struct CompetitionBattle *battle, bool32 won)
{
    struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    struct CompetitionBattle current;

    if (!Competition_GetNextBattle(&current) || current.day != battle->day
        || current.competition != battle->competition || current.catalogId != battle->catalogId
        || current.round != battle->round || current.opponent != battle->opponent)
        return FALSE;

    if (!won)
    {
        save->status = COMPETITION_LOST;
        if (save->competition == COMPETITION_WORLD)
            save->worldStreak = 0;
    }
    else if (++save->wins == GetRounds(save->competition))
    {
        save->status = COMPETITION_WON;
        save->pendingPrizeMask |= 1u << save->competition;
        Competition_ClaimPrize(save->competition);
        if (save->competition == COMPETITION_WORLD)
            AwardWorldSecondaryPrizes(save);
    }
    return TRUE;
}
