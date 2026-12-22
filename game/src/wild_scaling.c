#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "random.h"
#include "wild_scaling.h"

#define MAX_WILD_LEVEL_OFFSET 20
#define NEAR_WILD_LEVEL_OFFSET 9
#define NEW_TEAM_LEVEL 12     // Below this mean level, wild Pokemon stay close to the team
#define MIN_NEW_TEAM_LEAD 2   // Levels above a new team that wild Pokemon may always reach

#if TESTING
#define WILD_TESTABLE
#else
#define WILD_TESTABLE static
#endif

u32 GetWildLevelReference(void)
{
    u32 total = 0;
    u32 count = 0;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
        if (mon->level >= MIN_LEVEL && mon->level <= MAX_LEVEL && GetValidBattlePartySpecies(mon) != SPECIES_NONE)
        {
            total += mon->level;
            count++;
        }
    }

    return count == 0 ? 0 : (total + count / 2) / count;
}

static bool32 HasPermanentEvolution(enum Species species)
{
    const struct Evolution *evo = GetSpeciesEvolutions(species);

    if (evo != NULL)
    {
        for (; evo->method != EVOLUTIONS_END; evo++)
        {
            if (evo->method != EVO_NONE && IsSpeciesEnabled(evo->targetSpecies))
                return TRUE;
        }
    }
    return FALSE;
}

static enum Species GetPermanentPreEvolution(enum Species species)
{
    enum Species previous = GetSpeciesPreEvolution(species);

    if (previous != SPECIES_NONE)
    {
        const struct Evolution *evo = GetSpeciesEvolutions(previous);
        for (; evo->method != EVOLUTIONS_END; evo++)
        {
            if (evo->targetSpecies == species && evo->method != EVO_NONE)
                return previous;
        }
    }
    return SPECIES_NONE;
}

WILD_TESTABLE void GetWildLevelBounds(enum Species species, u32 *minimum, u32 *maximum)
{
    enum Species previous = GetPermanentPreEvolution(species);
    bool32 canEvolve = HasPermanentEvolution(species);

    if (!canEvolve && previous == SPECIES_NONE
     && (GetSpeciesPreEvolution(species) != SPECIES_NONE
      || (!gSpeciesInfo[species].isAlolanForm && !gSpeciesInfo[species].isGalarianForm
       && !gSpeciesInfo[species].isHisuianForm && !gSpeciesInfo[species].isPaldeanForm)))
    {
        // Cosmetic forms and offspring-only aliases use the stage of their usual form.
        const u16 *forms = GetSpeciesFormTable(species);
        if (forms != NULL && forms[0] != species && IsSpeciesEnabled(forms[0]))
        {
            previous = GetPermanentPreEvolution(forms[0]);
            canEvolve = HasPermanentEvolution(forms[0]);
        }
    }

    *minimum = 1;
    *maximum = 75;
    if (previous == SPECIES_NONE)
    {
        if (canEvolve)
            *maximum = 15;
    }
    else if (canEvolve)
    {
        *minimum = 12;
        *maximum = 35;
    }
    else
    {
        *minimum = GetPermanentPreEvolution(previous) != SPECIES_NONE ? 25 : 12;
    }
}

static u32 DrawUniformWildRank(u32 count)
{
    // Multiply-high selection with rejection of the excess 16-bit outcomes.
    u32 product = (u32)Random() * count;
    if ((u16)product < count)
    {
        u32 threshold = (1u << 16) % count;
        while ((u16)product < threshold)
            product = (u32)Random() * count;
    }
    return product >> 16;
}

static u32 WildOffsetWeight(u32 levels)
{
    return 2 * levels + min(levels, NEAR_WILD_LEVEL_OFFSET);
}

static u32 WildOffsetForRank(u32 rank)
{
    if (rank < NEAR_WILD_LEVEL_OFFSET * 3)
        return 1 + rank / 3;
    return 10 + (rank - NEAR_WILD_LEVEL_OFFSET * 3) / 2;
}

WILD_TESTABLE u32 RollWildLevelInRange(u32 reference, u32 minimum, u32 maximum)
{
    reference = min(max(reference, minimum), maximum);
    if (minimum == maximum || DrawUniformWildRank(50) == 0)
        return reference;

    u32 below = WildOffsetWeight(min(reference - minimum, MAX_WILD_LEVEL_OFFSET));
    u32 above = WildOffsetWeight(min(maximum - reference, MAX_WILD_LEVEL_OFFSET));
    u32 rank = DrawUniformWildRank(below + above);

    if (rank < below)
        return reference - WildOffsetForRank(rank);
    return reference + WildOffsetForRank(rank - below);
}

u32 RollScaledWildLevel(enum Species species, u32 reference)
{
    u32 minimum, maximum;

    GetWildLevelBounds(species, &minimum, &maximum);
    if (reference < NEW_TEAM_LEVEL) // At most half as many levels again as the team
        maximum = max(minimum, min(maximum, reference + max(MIN_NEW_TEAM_LEAD, reference / 2)));
    return RollWildLevelInRange(reference, minimum, maximum);
}
