#include "global.h"
#include "battle.h"
#include "data.h"
#include "item.h"
#include "move.h"
#include "move_relearner.h"
#include "party_menu.h"
#include "pokemon.h"
#include "random.h"
#include "rival_variant.h"
#include "trainer_scaling.h"
#include "constants/opponents.h"

// Percentages of the reference level. Lower bounds round up and upper bounds round down.
#define TRAINER_LEVEL_REFERENCE_FLOOR 90  // Share of the strongest member the reference never falls below
#define BOSS_LEVEL_REFERENCE_FLOOR    95  // Same for bosses, so one strong Pokemon cannot sweep them alone
#define TRAINER_LEVEL_SPREAD          2   // Levels each Pokemon may differ from its trainer's roll
#define FIRST_RIVAL_MAX_LEVELS_BELOW  2   // Levels the first rival battle may stay below the strongest member

#define MAX_TRAINER_EVOLUTIONS         2
#define MAX_GROWTH_TARGETS             8
#define FIRST_SPECIAL_EVOLUTION_LEVEL  30  // With a stone, a trade or friendship
#define SECOND_SPECIAL_EVOLUTION_LEVEL 36
#define NATURAL_MOVE_MARGIN            10  // Levels below its natural average from which a move is out of place
#define OUTGROWN_MOVES_LEVELS          10  // Levels above the original from which written moves are replaced
#define TRAINER_ATTACKS                3   // Attacks of different types; the other slot may hold a status move
#define WILD_MIN_ATTACKS               2
#define MAX_OWN_MOVES                  96  // The longest list is far shorter
#define FEWEST_USEFUL_ATTACKS          2   // From here on, a status move is better than an attack that hardly does damage
#define LATEST_STATUS_MOVES            4   // Status moves are drawn from the last ones learned

// Share of the best score, in percent, from which an attack may be drawn. Lower ones vary more.
#define WILD_ATTACK_SHARE              50
#define TRAINER_ATTACK_SHARE           60
#define LEADER_ATTACK_SHARE            80
#define USEFUL_ATTACK_SHARE            30  // Of its first attack

// The authored level of a team's strongest member places it between the start and the end of its tier.
struct TrainerTierRule
{
    u8 firstLevel;
    u8 lastLevel;
    struct TrainerTraining first;
    struct TrainerTraining last;
};

// The strongest attacks each level allows: TMs and egg moves for everyone, and any attack for Leaders and stronger bosses.
static const struct TrainerMovePowerLimit { u8 lastLevel; u8 taught; u8 leader; } sTrainerMovePowerLimits[] =
{
    {15, 0, 60},
    {25, 60, 60},
    {35, 80, 70},
    {45, 100, 90},
    {MAX_LEVEL, UINT8_MAX, UINT8_MAX},
};

#define FIXED_IVS(iv) iv, iv

// IVs, and percentages of MAX_TOTAL_EVS spread over the six stats.
static const struct TrainerTierRule sTrainerTierRules[] =
{
    [TRAINER_TIER_VILLAIN]     = { 9, 44, {2, 4, 10},           {2, 4, 30}},
    [TRAINER_TIER_ORDINARY]    = { 5, 45, {8, 18, 45},          {8, 18, 55}},
    [TRAINER_TIER_RIVAL]       = {15, 46, {FIXED_IVS(19), 55},  {FIXED_IVS(22), 65}},
    [TRAINER_TIER_LEADER]      = {15, 46, {FIXED_IVS(19), 55},  {FIXED_IVS(22), 65}},
    [TRAINER_TIER_ELITE_FOUR]  = {49, 55, {FIXED_IVS(23), 65},  {FIXED_IVS(26), 75}},
    [TRAINER_TIER_CHAMPION]    = {58, 63, {FIXED_IVS(27), 75},  {FIXED_IVS(30), 85}},
    [TRAINER_TIER_ULTRA_ELITE] = { 1,  2, {FIXED_IVS(31), 100}, {FIXED_IVS(31), 100}},
};

#include "data/trainer_extra_mons.h"
#include "data/move_natural_levels.h"

// Chances, in percent, of no extra Pokémon and of one, two, three and four.
static const u8 sExtraMonChances[MAX_TRAINER_EXTRA_MONS + 1] = {10, 15, 35, 30, 10};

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
    {{90, 94}, 25},
    {{95, 105}, 35},
    {{106, 110}, 35},
};
static const struct TrainerLevelRange sBossLevelRange = {95, 110};
// Bosses are usually above the player instead of even.
static const struct TrainerLevelBand sBossLevelBands[] =
{
    {{95, 105}, 25},
    {{106, 110}, 75},
};
static const struct TrainerLevelRange sBossAceLevelRange = {113, 113};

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

enum TrainerTier GetTrainerClassTier(enum TrainerClassID trainerClass)
{
    switch (trainerClass)
    {
    case TRAINER_CLASS_TEAM_AQUA:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_TEAM_MAGMA:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_TEAM_ROCKET_FRLG:
    case TRAINER_CLASS_BOSS_FRLG:
        return TRAINER_TIER_VILLAIN;
    case TRAINER_CLASS_RIVAL:
    case TRAINER_CLASS_RIVAL_EARLY_FRLG:
    case TRAINER_CLASS_RIVAL_LATE_FRLG:
    case TRAINER_CLASS_RIVAL_JOHTO:
        return TRAINER_TIER_RIVAL;
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_LEADER_JOHTO:
        return TRAINER_TIER_LEADER;
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_ELITE_FOUR_JOHTO:
        return TRAINER_TIER_ELITE_FOUR;
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_CHAMPION_JOHTO:
    case TRAINER_CLASS_CHAMPION_SINNOH:
        return TRAINER_TIER_CHAMPION;
    default:
        return TRAINER_TIER_ORDINARY;
    }
}

// Everyone but ordinary Trainers: villains, rivals, Gym leaders, the Elite Four and Champions.
bool32 IsBossTrainerClass(enum TrainerClassID trainerClass)
{
    return GetTrainerClassTier(trainerClass) != TRAINER_TIER_ORDINARY;
}

// The friends found on the road, who use the Rival class.
bool32 IsCompanionTrainer(u16 trainerId)
{
    return (trainerId >= TRAINER_COMPANION_MAY_TREECKO && trainerId <= TRAINER_COMPANION_ETHAN)
        || trainerId == TRAINER_SINNOH_COMPANION_DAWN || trainerId == TRAINER_SINNOH_COMPANION_LUCAS;
}

// Facility opponents use their own numbering, so their IDs say nothing about who they are.
static bool32 IsFacilityBattle(void)
{
    return (gBattleTypeFlags & (BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL | BATTLE_TYPE_SECRET_BASE | BATTLE_TYPE_EREADER_TRAINER)) != 0;
}

// Red, Steven and Blue's rematch are optional, repeatable and the last challenge. Their classes do not tell.
enum TrainerTier GetTrainerTier(u16 trainerId)
{
    if (IsFacilityBattle() || IsCompanionTrainer(trainerId))
        return TRAINER_TIER_ORDINARY;
    switch (trainerId)
    {
    case TRAINER_RED_2:
    case TRAINER_STEVEN:
    case TRAINER_SINNOH_CYNTHIA_REMATCH:
    case TRAINER_CHAMPION_REMATCH_SQUIRTLE:
    case TRAINER_CHAMPION_REMATCH_BULBASAUR:
    case TRAINER_CHAMPION_REMATCH_CHARMANDER:
        return TRAINER_TIER_ULTRA_ELITE;
    default:
        return GetTrainerClassTier(GetTrainerClassFromId(trainerId));
    }
}

bool32 IsBossTrainer(u16 trainerId)
{
    return GetTrainerTier(trainerId) != TRAINER_TIER_ORDINARY;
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

// TM51 is a gift that only the player receives.
// The moves that Ari's TM and the TMs of Sinnoh added stay out, so that no team changes because of
// them. Some of them were tutor moves before, and trainers go on using those.
static bool32 IsTeachableByTrainers(enum Move move)
{
#define CASE_MOVE(_move) case CAT(MOVE_, _move):
    switch (move)
    {
    case MOVE_DARK_PULSE:
        return FALSE;
    FOREACH_SINNOH_TM(CASE_MOVE)
        for (u32 i = 0; gTutorMoves[i] != MOVE_UNAVAILABLE; i++)
        {
            if (gTutorMoves[i] == move)
                return TRUE;
        }
        return FALSE;
    default:
        return TRUE;
    }
#undef CASE_MOVE
}

// The TMs and HMs that trainers may use, which leave out the same ones as above.
static bool32 IsTrainerMachineMove(enum Move move)
{
#define CASE_MOVE(_move) case CAT(MOVE_, _move):
    switch (move)
    {
    case MOVE_DARK_PULSE:
    FOREACH_SINNOH_TM(CASE_MOVE)
        return FALSE;
    default:
        return GetTMHMItemIdFromMoveId(move) != ITEM_NONE;
    }
#undef CASE_MOVE
}

static bool32 IsOwnType(enum Species species, enum Type type)
{
    return type == gSpeciesInfo[species].types[0] || type == gSpeciesInfo[species].types[1];
}

// Take Down and Double-Edge, which most species can learn, on a Pokémon that is not Normal.
static bool32 IsForeignRecoilMove(enum Species species, enum Move move)
{
    return GetMoveType(move) == TYPE_NORMAL && GetMoveEffect(move) == EFFECT_RECOIL && !IsOwnType(species, TYPE_NORMAL);
}

static bool32 NeedsTrainerMoveReplacement(enum Species species, enum Move move, u32 level)
{
    bool32 learnedAboveLevel = FALSE;

    if (move >= MOVES_COUNT)
        return TRUE;

    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        if (IsTeachableByTrainers(move) && CanLearnTeachableMove(form, move))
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

static u32 InterpolateTraining(u32 first, u32 last, u32 step, u32 steps)
{
    return first + ((last - first) * step + steps / 2) / steps;
}

struct TrainerTraining GetTrainerTierTraining(enum TrainerTier tier, u32 aceLevel)
{
    const struct TrainerTierRule *rule = &sTrainerTierRules[tier];
    u32 steps = rule->lastLevel - rule->firstLevel;
    u32 step = min(rule->lastLevel, max(rule->firstLevel, aceLevel)) - rule->firstLevel;
    u32 evPercent = InterpolateTraining(rule->first.ev, rule->last.ev, step, steps);

    return (struct TrainerTraining)
    {
        .ivLower = InterpolateTraining(rule->first.ivLower, rule->last.ivLower, step, steps),
        .ivUpper = InterpolateTraining(rule->first.ivUpper, rule->last.ivUpper, step, steps),
        .ev = MAX_TOTAL_EVS * evPercent / 100 / NUM_STATS,
    };
}

// Replaces the authored IVs and EVs. Each Pokémon rolls its IVs once.
void TrainTrainerParty(struct Pokemon *party, enum TrainerTier tier)
{
    u32 aceSlot = GetTrainerAceSlot(party);

    if (aceSlot == PARTY_SIZE)
        return;

    struct TrainerTraining training = GetTrainerTierTraining(tier, party[aceSlot].level);

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &party[slot];

        if (GetValidBattlePartySpecies(mon) == SPECIES_NONE)
            continue;

        u32 iv = training.ivLower;
        if (training.ivLower != training.ivUpper)
            iv = RandomUniformDefault(RNG_NONE, training.ivLower, training.ivUpper);
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            SetMonData(mon, MON_DATA_HP_IV + stat, &iv);
            SetMonData(mon, MON_DATA_HP_EV + stat, &training.ev);
        }
        CalculateMonStats(mon);
        if (mon->hp != 0)
            SetMonData(mon, MON_DATA_HP, &mon->maxHP);
    }
}

// Pokémon that evolve without a level, such as with a stone or a trade, do it at these ones.
static u32 GetGrowthLevel(const struct Evolution *evolution, bool32 isSecondStage)
{
    if (evolution->method == EVO_LEVEL && evolution->param > 1)
        return evolution->param;
    return isSecondStage ? SECOND_SPECIAL_EVOLUTION_LEVEL : FIRST_SPECIAL_EVOLUTION_LEVEL;
}

// The species that this one has become by a level. Several targets are told apart by the personality.
enum Species GetGrownSpecies(enum Species species, u32 level, u32 personality)
{
    for (u32 stage = 0; stage < MAX_TRAINER_EVOLUTIONS; stage++)
    {
        const struct Evolution *evolutions = GetSpeciesEvolutions(species);
        enum Species targets[MAX_GROWTH_TARGETS];
        bool32 isSecondStage = GetSpeciesPreEvolution(species) != SPECIES_NONE;
        u32 count = 0, lowest = MAX_LEVEL + 1;

        if (evolutions == NULL)
            break;
        // The earliest level wins, so a stone never beats a Pokémon's usual evolution.
        for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            u32 growthLevel = GetGrowthLevel(&evolutions[i], isSecondStage);

            if (evolutions[i].method == EVO_NONE || !IsSpeciesEnabled(evolutions[i].targetSpecies) || growthLevel > lowest)
                continue;
            if (growthLevel < lowest)
            {
                lowest = growthLevel;
                count = 0;
            }
            if (count < ARRAY_COUNT(targets))
                targets[count++] = evolutions[i].targetSpecies;
        }
        if (count == 0 || level < lowest)
            break;
        species = targets[(personality >> 8) % count];
    }
    return species;
}

// Whether a level is close to the one at which species usually learn a move, or past it.
bool32 IsMoveNaturalAtLevel(enum Move move, u32 level)
{
    return level + NATURAL_MOVE_MARGIN > sMoveNaturalLevels[move] || sMoveNaturalLevels[move] == 0;
}

// Its own learnset sets the pace, except for the moves of any strength that evolved species relearn at level 1.
static bool32 CanTrainerMonKnowMove(enum Species species, enum Move move, u32 level)
{
    if (IsMoveNaturalAtLevel(move, level))
        return TRUE;
    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(form);

        for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            if (learnset[i].move == move && learnset[i].level > 1 && learnset[i].level <= level)
                return TRUE;
        }
    }
    return FALSE;
}

// Attacks that need luck, a setup or several turns to be worth their power.
static bool32 IsUnreliableTrainerMove(enum Move move)
{
    switch (GetMoveEffect(move))
    {
    case EFFECT_FOCUS_PUNCH:
    case EFFECT_DREAM_EATER:
    case EFFECT_BELCH:
    case EFFECT_BIDE:
    case EFFECT_SNORE:
    case EFFECT_FALSE_SWIPE:
    case EFFECT_ROLLOUT:
    case EFFECT_FUTURE_SIGHT:
    case EFFECT_HIDDEN_POWER:
    case EFFECT_FIRST_TURN_ONLY:
    case EFFECT_SPIT_UP:
    case EFFECT_STEAL_ITEM:
    case EFFECT_FLING:
    case EFFECT_NATURAL_GIFT:
    case EFFECT_LAST_RESORT:
    case EFFECT_SYNCHRONOISE:
        return TRUE;
    default:
        return IsExplosionMove(move)
            || MoveHasAdditionalEffectSelf(move, MOVE_EFFECT_RAGE)
            || MoveHasAdditionalEffectSelf(move, MOVE_EFFECT_THRASH)
            || MoveHasAdditionalEffect(move, MOVE_EFFECT_UPROAR);
    }
}

static u32 GetTrainerMovePower(enum Move move)
{
    u32 power = GetMovePower(move);

    if (power <= 1)
        return 0;
    if (IsMultiHitMove(move))
        return power * 3;
    switch (GetMoveEffect(move))
    {
    case EFFECT_TWO_TURNS_ATTACK:
    case EFFECT_SOLAR_BEAM:
    case EFFECT_SEMI_INVULNERABLE:
        return power / 2;
    default:
        return MoveHasAdditionalEffectSelf(move, MOVE_EFFECT_RECHARGE) ? power / 2 : power;
    }
}

static u32 GetTrainerMoveScore(enum Species species, enum Move move)
{
    u32 power = GetTrainerMovePower(move);
    enum Type type = GetMoveType(move);

    if (power == 0 || IsUnreliableTrainerMove(move))
        return 0;
    if (GetMoveAccuracy(move) != 0)
        power = power * GetMoveAccuracy(move) / 100;
    if (GetMoveCategory(move) == DAMAGE_CATEGORY_PHYSICAL)
        power *= gSpeciesInfo[species].baseAttack;
    else
        power *= gSpeciesInfo[species].baseSpAttack;
    if (IsOwnType(species, type))
        power += power / 2;
    return power;
}

static const struct TrainerMovePowerLimit *GetTrainerMovePowerLimit(u32 level)
{
    u32 i = 0;

    while (level > sTrainerMovePowerLimits[i].lastLevel)
        i++;
    return &sTrainerMovePowerLimits[i];
}

// The moves that a species learns by itself, at a level.
struct OwnMoves
{
    enum Move moves[MAX_OWN_MOVES];
    u32 count;
};

static void AddOwnMove(struct OwnMoves *own, enum Move move, u32 maxPower)
{
    if (move == MOVE_NONE || move >= MOVES_COUNT || GetMovePower(move) > maxPower || own->count == MAX_OWN_MOVES)
        return;
    for (u32 i = 0; i < own->count; i++)
    {
        if (own->moves[i] == move)
            return;
    }
    own->moves[own->count++] = move;
}

// In the order they are learned, from the first stage of its line to the last.
static void AddOwnLevelMoves(struct OwnMoves *own, enum Species species, u32 level, u32 maxPower)
{
    enum Species previous = GetSpeciesPreEvolution(species);
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);

    if (previous != SPECIES_NONE)
        AddOwnLevelMoves(own, previous, level, maxPower);
    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].level <= level && (learnset[i].level > 1 || IsMoveNaturalAtLevel(learnset[i].move, level)))
            AddOwnMove(own, learnset[i].move, maxPower);
    }
}

// Trainers also use egg moves and the TMs of the Pokémon's own types, but never tutor moves.
static void AddOwnTrainedMoves(struct OwnMoves *own, enum Species species, u32 level, u32 maxPower)
{
    maxPower = min(maxPower, GetTrainerMovePowerLimit(level)->taught);
    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        const u16 *eggMoves = GetSpeciesEggMoves(form);

        for (u32 i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
        {
            if (GetMovePower(eggMoves[i]) != 0 && IsMoveNaturalAtLevel(eggMoves[i], level))
                AddOwnMove(own, eggMoves[i], maxPower);
        }
    }

    const u16 *teachable = GetSpeciesTeachableLearnset(species);
    for (u32 i = 0; teachable[i] != MOVE_UNAVAILABLE; i++)
    {
        enum Move move = teachable[i];

        if (GetMovePower(move) != 0 && IsOwnType(species, GetMoveType(move)) && IsTrainerMachineMove(move) && IsMoveNaturalAtLevel(move, level))
            AddOwnMove(own, move, maxPower);
    }
}

// Leaves them only to those that know no other attack.
static void RemoveForeignRecoilMoves(struct OwnMoves *own, enum Species species)
{
    bool32 hasOther = FALSE;
    u32 kept = 0;

    for (u32 i = 0; i < own->count; i++)
        hasOther |= GetTrainerMoveScore(species, own->moves[i]) != 0 && !IsForeignRecoilMove(species, own->moves[i]);
    if (!hasOther)
        return;
    for (u32 i = 0; i < own->count; i++)
    {
        if (!IsForeignRecoilMove(species, own->moves[i]))
            own->moves[kept++] = own->moves[i];
    }
    own->count = kept;
}

static void GetOwnTrainerMoves(struct OwnMoves *own, enum Species species, u32 level, bool32 isLeader)
{
    u32 maxPower = isLeader ? GetTrainerMovePowerLimit(level)->leader : UINT8_MAX;

    own->count = 0;
    AddOwnLevelMoves(own, species, level, maxPower);
    AddOwnTrainedMoves(own, species, level, maxPower);
    RemoveForeignRecoilMoves(own, species);
}

static u32 GetTypeMask(enum Species species)
{
    return (1u << gSpeciesInfo[species].types[0]) | (1u << gSpeciesInfo[species].types[1]);
}

// One of its best attacks among some types. The better it is, the more likely.
static enum Move DrawOwnAttack(const struct OwnMoves *own, enum Species species, u32 types, u32 share)
{
    u32 best = 0, total = 0;

    for (u32 pass = 0; pass < 2; pass++)
    {
        u32 roll = 0;

        if (pass == 1)
        {
            if (total == 0)
                return MOVE_NONE;
            roll = RandomUniformDefault(RNG_NONE, 0, total - 1);
        }
        else
        {
            for (u32 i = 0; i < own->count; i++)
            {
                if (types & (1u << GetMoveType(own->moves[i])))
                    best = max(best, GetTrainerMoveScore(species, own->moves[i]));
            }
        }
        for (u32 i = 0; i < own->count; i++)
        {
            u32 score = GetTrainerMoveScore(species, own->moves[i]);

            if (score == 0 || !(types & (1u << GetMoveType(own->moves[i]))) || score * 100 < best * share)
                continue;
            u32 weight = score / 128 + 1; // Keeps the total of a whole list within 16 bits
            if (pass == 0)
                total += weight;
            else if (roll < weight)
                return own->moves[i];
            else
                roll -= weight;
        }
    }
    return MOVE_NONE;
}

// First of its own types and then of others. A Normal attack is the last resort of a Pokémon of another type.
static u32 DrawOwnAttacks(enum Move *moves, u32 count, const struct OwnMoves *own, enum Species species, u32 share)
{
    u32 ownTypes = GetTypeMask(species);
    u32 lastResort = (1u << TYPE_NORMAL) & ~ownTypes;
    u32 used = 0, found = 0;

    while (found < count)
    {
        enum Move move = found == 0 ? DrawOwnAttack(own, species, ownTypes, share) : MOVE_NONE;

        if (move == MOVE_NONE)
            move = DrawOwnAttack(own, species, ~(used | lastResort), share);
        if (found >= FEWEST_USEFUL_ATTACKS
         && GetTrainerMoveScore(species, move) * 100 < GetTrainerMoveScore(species, moves[0]) * USEFUL_ATTACK_SHARE)
            break;
        if (move == MOVE_NONE)
            move = DrawOwnAttack(own, species, lastResort & ~used, share);
        if (move == MOVE_NONE)
            break;
        used |= 1u << GetMoveType(move);
        moves[found++] = move;
    }
    return found;
}

static bool32 HasMove(const enum Move *moves, u32 count, enum Move move)
{
    for (u32 i = 0; i < count; i++)
    {
        if (moves[i] == move)
            return TRUE;
    }
    return FALSE;
}

// One of the latest moves that do no damage. Wild Pokémon also draw the attacks that Trainers avoid.
static enum Move DrawOwnOtherMove(const struct OwnMoves *own, enum Species species, const enum Move *moves, u32 count, bool32 isWild)
{
    enum Move latest[LATEST_STATUS_MOVES];
    u32 found = 0;

    for (u32 i = own->count; i != 0 && found < ARRAY_COUNT(latest); i--)
    {
        enum Move move = own->moves[i - 1];

        if (GetMoveEffect(move) == EFFECT_DO_NOTHING || HasMove(moves, count, move))
            continue;
        if (GetMoveCategory(move) == DAMAGE_CATEGORY_STATUS || (isWild && GetTrainerMoveScore(species, move) == 0))
            latest[found++] = move;
    }
    return found == 0 ? MOVE_NONE : latest[RandomUniformDefault(RNG_NONE, 0, found - 1)];
}

// Attacks first, then other moves, and at the end the latest ones by level that the Pokémon already knows.
static void SetOwnMoves(struct Pokemon *mon, const struct OwnMoves *own, enum Species species, u32 attacks, u32 share, bool32 isWild)
{
    enum Move moves[MAX_MON_MOVES] = {MOVE_NONE};
    u32 count = DrawOwnAttacks(moves, attacks, own, species, share);

    if (count == 0)
        return;
    while (count < MAX_MON_MOVES)
    {
        enum Move move = DrawOwnOtherMove(own, species, moves, count, isWild);

        if (move == MOVE_NONE)
            break;
        moves[count++] = move;
    }
    for (u32 slot = MAX_MON_MOVES; slot != 0 && count < MAX_MON_MOVES; slot--)
    {
        enum Move known = GetMonData(mon, MON_DATA_MOVE1 + slot - 1);

        if (known != MOVE_NONE && !HasMove(moves, count, known) && !IsForeignRecoilMove(species, known))
            moves[count++] = known;
    }
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        SetMonMoveSlot(mon, moves[slot], slot);
}

// A wild Pokémon knows some of the moves that its line learns by level, instead of always the last four.
void GiveWildMonMoves(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    struct OwnMoves own = {.count = 0};

    GiveMonInitialMoveset(mon);
    AddOwnLevelMoves(&own, species, mon->level, UINT8_MAX);

    bool32 isRedrawn = own.count > MAX_MON_MOVES;
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        isRedrawn |= IsForeignRecoilMove(species, GetMonData(mon, MON_DATA_MOVE1 + slot));
    RemoveForeignRecoilMoves(&own, species);
    if (isRedrawn)
        SetOwnMoves(mon, &own, species, RandomUniformDefault(RNG_NONE, WILD_MIN_ATTACKS, TRAINER_ATTACKS), WILD_ATTACK_SHARE, TRUE);
}

// Whether only a tutor could have taught it at this level.
static bool32 IsTutorOnlyMove(enum Species species, enum Move move, u32 level)
{
    if (!CanLearnTeachableMove(species, move) || GetTMHMItemIdFromMoveId(move) != ITEM_NONE)
        return FALSE;
    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        const u16 *eggMoves = GetSpeciesEggMoves(form);
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(form);

        for (u32 i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
        {
            if (eggMoves[i] == move)
                return FALSE;
        }
        for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            if (learnset[i].move == move && learnset[i].level <= level)
                return FALSE;
        }
    }
    return TRUE;
}

// Gives up the tutor moves and foreign recoil attacks of a written set for attacks of its own, of types that the set lacks if possible.
static void ReplaceForeignMoves(struct Pokemon *mon, enum Species species, u32 level, const struct OwnMoves *own, u32 share)
{
    enum Move moves[MAX_MON_MOVES];
    u32 replace = 0, used = 0;

    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        moves[slot] = GetMonData(mon, MON_DATA_MOVE1 + slot);
        if (moves[slot] == MOVE_NONE)
            continue;
        if (IsTutorOnlyMove(species, moves[slot], level) || IsForeignRecoilMove(species, moves[slot]))
            replace |= 1u << slot;
        else if (GetTrainerMoveScore(species, moves[slot]) != 0)
            used |= 1u << GetMoveType(moves[slot]);
    }
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        if (!(replace & (1u << slot)))
            continue;

        u32 type = 1u << GetMoveType(moves[slot]);
        u32 normal = IsOwnType(species, TYPE_NORMAL) ? 0 : 1u << TYPE_NORMAL;
        enum Move move = DrawOwnAttack(own, species, type & ~used & ~normal, share);

        if (move == MOVE_NONE)
            move = DrawOwnAttack(own, species, ~used & ~normal, share);
        if (move == MOVE_NONE)
            move = DrawOwnOtherMove(own, species, moves, MAX_MON_MOVES, FALSE);
        if (move == MOVE_NONE)
            move = DrawOwnAttack(own, species, ~used, share);
        if (move == MOVE_NONE)
            continue;
        used |= 1u << GetMoveType(move);
        moves[slot] = move;
        SetMonMoveSlot(mon, move, slot);
    }
}

// Trades each written attack for a stronger one of its type, so the team keeps the plan it was written with.
static void ImproveWrittenMoves(struct Pokemon *mon, enum Species species, const struct OwnMoves *own)
{
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        enum Move known = GetMonData(mon, MON_DATA_MOVE1 + slot);
        enum Move best = MOVE_NONE;
        u32 bestScore = GetTrainerMoveScore(species, known);

        if (bestScore == 0 || GetMovePriority(known) > 0)
            continue;
        for (u32 i = 0; i < own->count; i++)
        {
            enum Move move = own->moves[i];
            u32 score = GetTrainerMoveScore(species, move);

            if (GetMoveType(move) == GetMoveType(known) && GetTrainerMovePower(move) > GetTrainerMovePower(known) && score > bestScore)
            {
                best = move;
                bestScore = score;
            }
        }
        if (best != MOVE_NONE && !MonKnowsMove(mon, best))
            SetMonMoveSlot(mon, best, slot);
    }
}

// Its latest moves by level, without the ones that are out of place, unless it has no others.
static void GiveTrainerMonLevelMoves(struct Pokemon *mon, enum Species species, u32 level)
{
    enum Move kept[MAX_MON_MOVES] = {MOVE_NONE};
    u32 count = 0;

    GiveMonInitialMoveset(mon);
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + slot);

        if (move != MOVE_NONE && CanTrainerMonKnowMove(species, move, level))
            kept[count++] = move;
    }
    for (u32 slot = 0; slot < MAX_MON_MOVES && count != 0; slot++)
        SetMonMoveSlot(mon, kept[slot], slot);
}

static bool32 HasInitialMoveset(struct Pokemon *mon)
{
    struct Pokemon initial = *mon;

    GiveMonInitialMoveset(&initial);
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + slot) != GetMonData(&initial, MON_DATA_MOVE1 + slot))
            return FALSE;
    }
    return TRUE;
}

// Evolves a scaled Pokémon that is above its original level and gives it better moves. Moves written for a similar
// level are only improved. The attacks of Leaders and stronger bosses have a lower power limit.
void GrowTrainerMon(struct Pokemon *mon, u32 authoredLevel, bool32 hasInitialMoveset, bool32 isLeader)
{
    enum Species species = GetValidBattlePartySpecies(mon);
    u32 level = mon->level;

    if (species == SPECIES_NONE)
        return;

    enum Species grown = level <= authoredLevel ? species : GetGrownSpecies(species, level, GetMonData(mon, MON_DATA_PERSONALITY));
    if (grown != species)
    {
        SetMonData(mon, MON_DATA_SPECIES, &grown);
        EvolutionRenameMon(mon, species, grown);
        SetMonData(mon, MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[grown].growthRate][level]);
        CalculateMonStats(mon);
        if (mon->hp != 0)
            SetMonData(mon, MON_DATA_HP, &mon->maxHP);
    }

    struct OwnMoves own;
    u32 share = isLeader ? LEADER_ATTACK_SHARE : TRAINER_ATTACK_SHARE;

    GetOwnTrainerMoves(&own, grown, level, isLeader);
    if (hasInitialMoveset || level >= authoredLevel + OUTGROWN_MOVES_LEVELS)
    {
        GiveTrainerMonLevelMoves(mon, grown, level);
        SetOwnMoves(mon, &own, grown, TRAINER_ATTACKS, share, FALSE);
    }
    else
    {
        ReplaceForeignMoves(mon, grown, level, &own, share);
        ImproveWrittenMoves(mon, grown, &own);
    }
}

static bool32 HasLaterMagikarp(struct Pokemon *party, u32 slot)
{
    while (++slot < PARTY_SIZE)
    {
        if (GetValidBattlePartySpecies(&party[slot]) == SPECIES_MAGIKARP)
            return TRUE;
    }
    return FALSE;
}

static u32 RollExtraMonCount(void)
{
    u32 roll = RandomUniformDefault(RNG_NONE, 0, 99);
    u32 count = 0;

    while (count < MAX_TRAINER_EXTRA_MONS && roll >= sExtraMonChances[count])
        roll -= sExtraMonChances[count++];
    return count;
}

// Most battles add some of the Trainer's extra Pokémon, as far as they fit, just before the last member.
// Returns how many it added.
u32 AddExtraTrainerMons(struct Pokemon *party, u16 trainerId)
{
    enum Species extras[MAX_TRAINER_EXTRA_MONS];
    // Two Trainers side by side bring half a team each.
    u32 room = gBattleTypeFlags & BATTLE_TYPE_TWO_OPPONENTS ? MULTI_PARTY_SIZE : PARTY_SIZE;
    u32 size = 0, available = 0;

    if (trainerId >= ARRAY_COUNT(sTrainerExtraMons))
        return 0;
    while (size < PARTY_SIZE && GetValidBattlePartySpecies(&party[size]) != SPECIES_NONE)
        size++;
    while (available < MAX_TRAINER_EXTRA_MONS && sTrainerExtraMons[trainerId][available] != SPECIES_NONE)
    {
        extras[available] = sTrainerExtraMons[trainerId][available];
        available++;
    }
    if (size == 0 || size >= room || available == 0)
        return 0;

    u32 level = party[size - 1].level;
    u32 count = RollExtraMonCount();

    count = min(count, min(available, room - size));
    for (u32 i = 0; i < count; i++)
    {
        u32 pick = RandomUniformDefault(RNG_NONE, 0, available - 1);

        party[size] = party[size - 1];
        ZeroMonData(&party[size - 1]);
        CreateRandomMon(&party[size - 1], extras[pick], level);
        extras[pick] = extras[--available];
        size++;
    }
    return count;
}

static void ScaleTrainerTeam(struct Pokemon *party, u16 trainerId)
{
    bool32 isBoss = IsBossTrainer(trainerId);
    bool32 isFirstRival = IsFirstRivalBattle(trainerId);
    bool32 isLeader = GetTrainerTier(trainerId) >= TRAINER_TIER_LEADER;
    u32 extras = IsFacilityBattle() ? 0 : AddExtraTrainerMons(party, trainerId);
    u32 last = PARTY_SIZE - 1;
    u32 authoredLevels[PARTY_SIZE];
    bool32 hasInitialMoveset[PARTY_SIZE];

    while (last != 0 && GetValidBattlePartySpecies(&party[last]) == SPECIES_NONE)
        last--;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        bool32 isExtra = slot < last && slot + extras >= last;

        // Extra Pokémon come as the first stage of their line at any level. Leaders, the Elite Four and Champions
        // keep the species written for them.
        authoredLevels[slot] = isExtra ? 0 : isLeader ? MAX_LEVEL : party[slot].level;
        hasInitialMoveset[slot] = isExtra || (GetValidBattlePartySpecies(&party[slot]) != SPECIES_NONE && HasInitialMoveset(&party[slot]));
    }

    if (!IsFacilityBattle() && !isFirstRival)
        TrainTrainerParty(party, GetTrainerTier(trainerId));

    if (isFirstRival)
        ScaleFirstRivalParty(party);
    else
        ScaleTrainerParty(party, GetTrainerLevelReference(isBoss), isBoss);

    if (IsFacilityBattle() || isFirstRival)
        return;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        // Only the last Magikarp of a fisherman's team becomes a Gyarados.
        if (GetValidBattlePartySpecies(&party[slot]) == SPECIES_MAGIKARP && HasLaterMagikarp(party, slot))
            continue;
        GrowTrainerMon(&party[slot], authoredLevels[slot], hasInitialMoveset[slot], isLeader);
    }
}

void ScaleOpponentParty(struct Pokemon *party, u16 trainerId)
{
    ScaleTrainerTeam(party, trainerId);
    if (!IsFacilityBattle())
        RivalVariant_TrainSignatureMons(party, trainerId);
}

// A friend who battles beside the player keeps up with the player's team.
void ScalePartnerParty(struct Pokemon *party, u16 trainerId)
{
    ScaleTrainerTeam(party, trainerId);
    RivalVariant_TrainSignatureMons(party, trainerId);
}
