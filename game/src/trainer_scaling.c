#include "global.h"
#include "battle.h"
#include "data.h"
#include "move.h"
#include "pokemon.h"
#include "random.h"
#include "trainer_scaling.h"
#include "constants/opponents.h"

// Percentages of the reference level. Lower bounds round up and upper bounds round down.
#define TRAINER_LEVEL_REFERENCE_FLOOR 90  // Share of the strongest member the reference never falls below
#define BOSS_LEVEL_REFERENCE_FLOOR    95  // Same for bosses, so one strong Pokemon cannot sweep them alone
#define TRAINER_LEVEL_SPREAD          2   // Levels each Pokemon may differ from its trainer's roll
#define FIRST_RIVAL_MAX_LEVELS_BELOW  2   // Levels the first rival battle may stay below the strongest member

// The authored level of the ace places each gym between the first badge and the last.
#define FIRST_GYM_ACE_LEVEL 15
#define LAST_GYM_ACE_LEVEL  46

// Shares of MAX_PER_STAT_IVS, rounded to the nearest, and of MAX_TOTAL_EVS, spread over the six stats.
#define IV_SHARE(percent) ((MAX_PER_STAT_IVS * (percent) + 50) / 100)
#define EV_SHARE(percent) (MAX_TOTAL_EVS * (percent) / 100 / NUM_STATS)

struct TrainerLevelBand
{
    struct TrainerLevelRange range;
    u8 chance;
};

static const struct TrainerLevelRange sTrainerLevelRange = {85, 110};
// Bands that split the range above. The chances add up to 100.
static const struct TrainerLevelBand sTrainerLevelBands[] =
{
    {{85, 89}, 5},
    {{90, 94}, 15},
    {{95, 105}, 60},
    {{106, 110}, 20},
};
static const struct TrainerLevelRange sBossLevelRange = {95, 110};
// Bosses are usually above the player instead of even.
static const struct TrainerLevelBand sBossLevelBands[] =
{
    {{95, 105}, 25},
    {{106, 110}, 75},
};
static const struct TrainerLevelRange sBossAceLevelRange = {110, 110};

static u32 GetLowerTrainerLevel(u32 reference, const struct TrainerLevelRange *range)
{
    return min(MAX_LEVEL, max(1, (range->lower * reference + 99) / 100));
}

static u32 GetUpperTrainerLevel(u32 reference, const struct TrainerLevelRange *range)
{
    return max(GetLowerTrainerLevel(reference, range), min(MAX_LEVEL, (range->upper * reference) / 100));
}

static void GetTwoStrongestLevels(u32 *strongest, u32 *second)
{
    *strongest = *second = 0;
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
        u32 level = mon->level;

        if (level == 0 || level > MAX_LEVEL || GetValidBattlePartySpecies(mon) == SPECIES_NONE)
            continue;
        if (level > *strongest)
        {
            *second = *strongest;
            *strongest = level;
        }
        else if (level > *second)
        {
            *second = level;
        }
    }
}

// Three quarters of the way from the second strongest party member to the strongest, or the level of the only one.
u32 GetTrainerLevelReference(bool32 isBoss)
{
    u32 strongest, second;

    GetTwoStrongestLevels(&strongest, &second);
    if (strongest == 0)
        return 0;
    if (second == 0)
        second = strongest;

    u32 floor = isBoss ? BOSS_LEVEL_REFERENCE_FLOOR : TRAINER_LEVEL_REFERENCE_FLOOR;
    return max((3 * strongest + second + 2) / 4, (floor * strongest + 99) / 100);
}

u32 RollTrainerLevel(u32 reference, const struct TrainerLevelRange *range)
{
    u32 lower = GetLowerTrainerLevel(reference, range);
    u32 upper = GetUpperTrainerLevel(reference, range);

    if (lower == upper)
        return lower;
    // Use the ordinary uniform RNG for team construction, outside turn RNG rigging.
    return RandomUniformDefault(RNG_NONE, lower, upper);
}

// The first roll picks the band and the second the level within it.
static u32 RollTeamLevel(u32 reference, const struct TrainerLevelBand *bands, u32 count)
{
    u32 roll = RandomUniformDefault(RNG_NONE, 0, 99);
    u32 band = 0;

    while (band < count - 1 && roll >= bands[band].chance)
        roll -= bands[band++].chance;
    return RollTrainerLevel(reference, &bands[band].range);
}

// Gym leaders, the Elite Four and Champions.
bool32 IsBossTrainerClass(enum TrainerClassID trainerClass)
{
    switch (trainerClass)
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_LEADER_JOHTO:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_ELITE_FOUR_JOHTO:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_CHAMPION_JOHTO:
        return TRUE;
    default:
        return FALSE;
    }
}

// Facility opponents use their own numbering, so their IDs say nothing about who they are.
static bool32 IsFacilityBattle(void)
{
    return (gBattleTypeFlags & (BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL | BATTLE_TYPE_SECRET_BASE | BATTLE_TYPE_EREADER_TRAINER)) != 0;
}

bool32 IsBossTrainer(u16 trainerId)
{
    return !IsFacilityBattle() && IsBossTrainerClass(GetTrainerClassFromId(trainerId));
}

// The rival on Route 103, whose starter always has the type advantage.
bool32 IsFirstRivalBattle(u16 trainerId)
{
    if (IsFacilityBattle())
        return FALSE;
    switch (trainerId)
    {
    case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
    case TRAINER_BRENDAN_ROUTE_103_TREECKO:
    case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
    case TRAINER_MAY_ROUTE_103_MUDKIP:
    case TRAINER_MAY_ROUTE_103_TREECKO:
    case TRAINER_MAY_ROUTE_103_TORCHIC:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool32 NeedsTrainerMoveReplacement(enum Species species, enum Move move, u32 level)
{
    bool32 learnedAboveLevel = FALSE;

    if (move >= MOVES_COUNT)
        return TRUE;

    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        if (CanLearnTeachableMove(form, move))
            return FALSE;
        const u16 *eggMoves = GetSpeciesEggMoves(form);
        for (u32 i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
        {
            if (eggMoves[i] == move)
                return FALSE;
        }
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(form);
        for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            if (learnset[i].move != move)
                continue;
            if (learnset[i].level <= level)
                return FALSE;
            learnedAboveLevel = TRUE;
        }
    }

    // Existing authored sets can also carry gifts and transfers outside the current learnsets.
    // Replace a move when the available data identifies it as gated by level.
    return learnedAboveLevel;
}

static enum Move PickTrainerReplacementMove(enum Species species, u32 level, enum Move original, const enum Move *moves)
{
    enum Move best = MOVE_NONE;
    u32 bestScore = 0;

    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(form);
        for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            enum Move candidate = learnset[i].move;
            if (learnset[i].level > level || candidate == MOVE_NONE || candidate >= MOVES_COUNT)
                continue;

            u32 slot;
            for (slot = 0; slot < MAX_MON_MOVES; slot++)
            {
                if (moves[slot] == candidate)
                    break;
            }
            if (slot != MAX_MON_MOVES)
                continue;

            u32 score = 1;
            if (original < MOVES_COUNT)
            {
                if (GetMoveCategory(original) == GetMoveCategory(candidate))
                    score += 2;
                if (GetMoveType(original) == GetMoveType(candidate))
                    score++;
            }
            if (score > bestScore)
            {
                best = candidate;
                bestScore = score;
            }
        }
        if (bestScore == 4)
            break;
    }
    return best;
}

static void AdaptTrainerMoves(struct Pokemon *mon, enum Species species, u32 level)
{
    enum Move moves[MAX_MON_MOVES];
    u32 replace = 0;

    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        moves[slot] = GetMonData(mon, MON_DATA_MOVE1 + slot);
        if (moves[slot] != MOVE_NONE && NeedsTrainerMoveReplacement(species, moves[slot], level))
            replace |= 1u << slot;
    }
    if (replace == 0)
        return;

    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        if (replace & (1u << slot))
            moves[slot] = PickTrainerReplacementMove(species, level, moves[slot], moves);
    }

    // Keep known moves in their original order and leave empty slots at the end.
    u32 next = 0;
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        if (moves[slot] != MOVE_NONE)
            SetMonMoveSlot(mon, moves[slot], next++);
    }
    for (; next < MAX_MON_MOVES; next++)
        SetMonMoveSlot(mon, MOVE_NONE, next);
}

void SetTrainerMonLevel(struct Pokemon *mon, u32 level)
{
    enum Species species = GetValidBattlePartySpecies(mon);

    if (species == SPECIES_NONE || mon->level == level)
        return;

    u32 experience = gExperienceTables[gSpeciesInfo[species].growthRate][level];
    SetMonData(mon, MON_DATA_EXP, &experience);
    CalculateMonStats(mon);
    if (mon->hp != 0)
        SetMonData(mon, MON_DATA_HP, &mon->maxHP);
    AdaptTrainerMoves(mon, species, level);
}

// The ace is the member with the highest authored level, or the last of them on a tie.
static u32 GetTrainerAceSlot(struct Pokemon *party)
{
    u32 ace = PARTY_SIZE, highest = 0;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (GetValidBattlePartySpecies(&party[slot]) != SPECIES_NONE && party[slot].level >= highest)
        {
            ace = slot;
            highest = party[slot].level;
        }
    }
    return ace;
}

// One roll sets the strength of the whole team, so some trainers are weak and others are a threat.
void ScaleTrainerParty(struct Pokemon *party, u32 reference, bool32 isBoss)
{
    if (reference == 0)
        return;

    const struct TrainerLevelRange *range = isBoss ? &sBossLevelRange : &sTrainerLevelRange;
    s32 lower = GetLowerTrainerLevel(reference, range);
    s32 upper = GetUpperTrainerLevel(reference, range);
    s32 teamLevel = isBoss ? RollTeamLevel(reference, sBossLevelBands, ARRAY_COUNT(sBossLevelBands))
                           : RollTeamLevel(reference, sTrainerLevelBands, ARRAY_COUNT(sTrainerLevelBands));
    s32 highest = 0;
    u32 aceSlot = isBoss ? GetTrainerAceSlot(party) : PARTY_SIZE;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &party[slot];
        s32 level;

        if (slot == aceSlot || GetValidBattlePartySpecies(mon) == SPECIES_NONE)
            continue;
        level = teamLevel - TRAINER_LEVEL_SPREAD + (s32)RandomUniformDefault(RNG_NONE, 0, 2 * TRAINER_LEVEL_SPREAD);
        level = min(upper, max(lower, level));
        highest = max(highest, level);
        SetTrainerMonLevel(mon, level);
    }
    // No teammate stands above the ace.
    if (aceSlot != PARTY_SIZE)
    {
        s32 aceLevel = RollTrainerLevel(reference, &sBossAceLevelRange);

        SetTrainerMonLevel(&party[aceSlot], max(highest, aceLevel));
    }
}

// One or two levels below the strongest member of the player's party.
static void ScaleFirstRivalParty(struct Pokemon *party)
{
    u32 strongest, second;

    GetTwoStrongestLevels(&strongest, &second);
    if (strongest == 0)
        return;
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        s32 level = (s32)strongest - (s32)RandomUniformDefault(RNG_NONE, 1, FIRST_RIVAL_MAX_LEVELS_BELOW);

        if (GetValidBattlePartySpecies(&party[slot]) != SPECIES_NONE)
            SetTrainerMonLevel(&party[slot], max(1, level));
    }
}

struct TrainerTraining GetTrainerClassTraining(enum TrainerClassID trainerClass, u32 aceLevel)
{
    switch (trainerClass)
    {
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_CHAMPION_JOHTO:
        return (struct TrainerTraining){IV_SHARE(100), IV_SHARE(100), EV_SHARE(100)};
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_ELITE_FOUR_JOHTO:
        return (struct TrainerTraining){IV_SHARE(100), IV_SHARE(100), EV_SHARE(90)};
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_LEADER_JOHTO:
    {
        u32 level = min(LAST_GYM_ACE_LEVEL, max(FIRST_GYM_ACE_LEVEL, aceLevel));
        u32 iv = IV_SHARE(80) + (IV_SHARE(100) - IV_SHARE(80)) * (level - FIRST_GYM_ACE_LEVEL) / (LAST_GYM_ACE_LEVEL - FIRST_GYM_ACE_LEVEL);

        return (struct TrainerTraining){iv, iv, EV_SHARE(80)};
    }
    // The villains neglect their Pokémon.
    case TRAINER_CLASS_TEAM_AQUA:
    case TRAINER_CLASS_TEAM_MAGMA:
    case TRAINER_CLASS_TEAM_ROCKET_FRLG:
        return (struct TrainerTraining){2, 2, 0};
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_BOSS_FRLG:
        return (struct TrainerTraining){0, 0, 0};
    default:
        return (struct TrainerTraining){IV_SHARE(40), IV_SHARE(80), EV_SHARE(60)};
    }
}

// Each Pokémon rolls its IVs once. Higher authored IVs and EVs stay.
void TrainTrainerParty(struct Pokemon *party, enum TrainerClassID trainerClass)
{
    u32 aceSlot = GetTrainerAceSlot(party);

    if (aceSlot == PARTY_SIZE)
        return;

    struct TrainerTraining training = GetTrainerClassTraining(trainerClass, party[aceSlot].level);

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &party[slot];

        if (GetValidBattlePartySpecies(mon) == SPECIES_NONE)
            continue;

        u32 roll = training.ivLower;
        if (training.ivLower != training.ivUpper)
            roll = RandomUniformDefault(RNG_NONE, training.ivLower, training.ivUpper);
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            u32 iv = GetMonData(mon, MON_DATA_HP_IV + stat);
            u8 ev = GetMonData(mon, MON_DATA_HP_EV + stat);

            iv = max(iv, roll);
            ev = max(ev, training.ev);
            SetMonData(mon, MON_DATA_HP_IV + stat, &iv);
            SetMonData(mon, MON_DATA_HP_EV + stat, &ev);
        }
        CalculateMonStats(mon);
        if (mon->hp != 0)
            SetMonData(mon, MON_DATA_HP, &mon->maxHP);
    }
}

void ScaleOpponentParty(struct Pokemon *party, u16 trainerId)
{
    bool32 isBoss = IsBossTrainer(trainerId);

    if (!IsFacilityBattle() && !IsFirstRivalBattle(trainerId))
        TrainTrainerParty(party, GetTrainerClassFromId(trainerId));

    if (IsFirstRivalBattle(trainerId))
        ScaleFirstRivalParty(party);
    else
        ScaleTrainerParty(party, GetTrainerLevelReference(isBoss), isBoss);
}
