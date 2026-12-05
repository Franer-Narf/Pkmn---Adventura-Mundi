#include "global.h"
#include "battle.h"
#include "move.h"
#include "pokemon.h"
#include "random.h"
#include "trainer_scaling.h"

static enum Species GetValidTrainerScaleSpecies(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species > SPECIES_NONE && species < NUM_SPECIES && species != SPECIES_EGG && IsSpeciesEnabled(species))
        return species;
    return SPECIES_NONE;
}

u32 GetTrainerLevelReference(void)
{
    u32 reference = 0;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
        if (mon->level > reference && mon->level <= MAX_LEVEL && GetValidTrainerScaleSpecies(mon) != SPECIES_NONE)
            reference = mon->level;
    }
    return reference;
}

u32 RollTrainerLevel(u32 reference)
{
    u32 lower = max(1, (85 * reference + 99) / 100);
    u32 upper = min(MAX_LEVEL, (115 * reference) / 100);

    if (lower >= upper)
        return lower;
    // Use the ordinary uniform RNG for team construction, outside turn RNG rigging.
    return RandomUniformDefault(RNG_NONE, lower, upper);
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

void ScaleTrainerParty(struct Pokemon *party, u32 reference)
{
    if (reference == 0)
        return;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &party[slot];
        enum Species species = GetValidTrainerScaleSpecies(mon);
        if (species == SPECIES_NONE)
            continue;

        u32 level = RollTrainerLevel(reference);
        if (mon->level == level)
            continue;

        u32 experience = gExperienceTables[gSpeciesInfo[species].growthRate][level];
        SetMonData(mon, MON_DATA_EXP, &experience);
        CalculateMonStats(mon);
        if (mon->hp != 0)
            SetMonData(mon, MON_DATA_HP, &mon->maxHP);
        AdaptTrainerMoves(mon, species, level);
    }
}
