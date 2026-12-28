#include "global.h"
#include "battle.h"
#include "constants/item.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "test/test.h"
#include "wild_encounter.h"
#include "wild_scaling.h"

TEST("Wild reference rounds the active party mean and includes fainted Pokemon")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon boxed;
    bool8 isEgg = TRUE;
    u16 disabled = SPECIES_TOTODILE_PIRATE - 1;
    u16 outOfRange = 2047;

    ZeroPartyMons(party);
    CreateMon(&boxed, SPECIES_RAICHU, 100, 0, OTID_STRUCT_PRESET(0));
    SetBoxMonAt(0, 0, &boxed.box);
    EXPECT_EQ(GetWildLevelReference(), 0);

    CreateMon(&party[0], SPECIES_PIKACHU, 15, 0, OTID_STRUCT_PRESET(0));
    EXPECT_EQ(GetWildLevelReference(), 15);
    CreateMon(&party[2], SPECIES_LATIAS, 95, 0, OTID_STRUCT_PRESET(0));
    SetMonData(&party[2], MON_DATA_IS_EGG, &isEgg);
    CreateMon(&party[3], SPECIES_RAICHU, 36, 0, OTID_STRUCT_PRESET(0));
    party[3].hp = 0;
    party[4] = boxed;
    SetMonData(&party[4], MON_DATA_SPECIES, &disabled);
    party[5] = boxed;
    SetMonData(&party[5], MON_DATA_SPECIES, &outOfRange);
    EXPECT(!IsSpeciesEnabled(disabled));
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_SPECIES_OR_EGG), SPECIES_EGG);
    EXPECT_EQ(GetMonData(&party[4], MON_DATA_SPECIES_OR_EGG), disabled);
    EXPECT_EQ(GetMonData(&party[5], MON_DATA_SPECIES_OR_EGG), outOfRange);
    EXPECT_EQ(GetValidBattlePartySpecies(&party[4]), SPECIES_NONE);
    EXPECT_EQ(GetValidBattlePartySpecies(&party[5]), SPECIES_NONE);
    EXPECT_EQ(GetWildLevelReference(), 26);

    CreateMon(&party[1], SPECIES_PIKACHU, 19, 0, OTID_STRUCT_PRESET(0));
    EXPECT_EQ(GetWildLevelReference(), 23);
    ZeroPartyMons(party);
    ZeroBoxMonAt(0, 0);
}

TEST("Wild species use the bounds of their permanent evolutionary stage")
{
    static const struct {
        enum Species species;
        u8 minimum;
        u8 maximum;
    } cases[] = {
        {SPECIES_BULBASAUR, 1, 15},
        {SPECIES_IVYSAUR, 12, 35},
        {SPECIES_VENUSAUR, 1, 100},
        {SPECIES_RATTATA, 1, 15},
        {SPECIES_RATICATE, 1, 100},
        {SPECIES_SHUCKLE, 1, 100},
        {SPECIES_EEVEE, 1, 15},
        {SPECIES_VAPOREON, 1, 100},
        {SPECIES_NINCADA, 1, 15},
        {SPECIES_SHEDINJA, 1, 100},
        {SPECIES_PICHU, 1, 15},
        {SPECIES_PIKACHU, 12, 35},
        {SPECIES_RAICHU, 1, 100},
        {SPECIES_GEODUDE_ALOLA, 1, 15},
        {SPECIES_GRAVELER_ALOLA, 12, 35},
        {SPECIES_GOLEM_ALOLA, 1, 100},
        {SPECIES_RATICATE_ALOLA_TOTEM, 1, 100},
        {SPECIES_VENUSAUR_MEGA, 1, 100},
        {SPECIES_UNOWN_B, 1, 100},
    };

    SeedRng(0x4301);
    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
    {
        u32 lower, upper;
        EXPECT(IsSpeciesEnabled(cases[i].species));
        GetWildLevelBounds(cases[i].species, &lower, &upper);
        EXPECT_EQ(cases[i].species * 100 + lower, cases[i].species * 100 + cases[i].minimum);
        EXPECT_EQ(cases[i].species * 100 + upper, cases[i].species * 100 + cases[i].maximum);

        for (u32 reference = 1; reference <= MAX_LEVEL; reference++)
        {
            u32 level = RollScaledWildLevel(cases[i].species, reference);
            u32 adjusted = min(max(reference, lower), upper);
            EXPECT_GE(level, lower);
            EXPECT_LE(level, upper);
            if (reference < 12)
                EXPECT_LE(level, max(lower, reference + max(2, reference / 2)));
            EXPECT_LE(level, adjusted + 30);
            EXPECT_LE(adjusted, level + 30);
        }
    }
}

TEST("Wild offsets have exactly 49 ranks per side and two central outcomes")
{
    u32 count[31] = {0};
    for (u32 rank = 0; rank < 49; rank++)
    {
        u32 distance = WildOffsetForRank(rank);
        EXPECT_GE(distance, 1);
        EXPECT_LE(distance, 30);
        count[distance]++;
    }
    u32 total = 2;
    for (u32 distance = 1; distance <= 30; distance++)
    {
        EXPECT_EQ(count[distance], distance <= 19 ? 2 : 1);
        total += 2 * count[distance];
    }
    EXPECT_EQ(total, 100);
}

TEST("Final stages and single species can reach both extremes at mid and high references")
{
    static const enum Species species[] = {SPECIES_RATICATE, SPECIES_VENUSAUR, SPECIES_SHUCKLE};
    SeedRng(0x250A);
    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
    {
        for (u32 reference = 50; reference <= 70; reference += 20)
        {
            bool32 low = FALSE, high = FALSE;
            for (u32 draw = 0; draw < 2000 && !(low && high); draw++)
            {
                u32 level = RollScaledWildLevel(species[i], reference);
                low |= level == reference - 30;
                high |= level == reference + 30;
            }
            EXPECT(low && high);
        }
    }
}

TEST("Wild levels use the full symmetric weights and reserve two percent at truncated edges")
{
    static const struct {
        u8 reference;
        u8 minimum;
        u8 maximum;
    } cases[] = {{50, 1, 100}, {100, 1, 100}, {1, 12, 35}, {18, 12, 35}, {5, 1, 7}};
    const u32 samples = 24000;

    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
    {
        u32 bins[61] = {0};
        u32 weights[61] = {0};
        u32 totalWeight = 0;
        u32 adjusted = min(max(cases[i].reference, cases[i].minimum), cases[i].maximum);

        SeedRng(0x4AB3 + i);
        for (u32 draw = 0; draw < samples; draw++)
        {
            u32 level = RollWildLevelInRange(cases[i].reference, cases[i].minimum, cases[i].maximum);
            EXPECT_GE(level, cases[i].minimum);
            EXPECT_LE(level, cases[i].maximum);
            EXPECT_LE(level, adjusted + 30);
            EXPECT_LE(adjusted, level + 30);
            bins[level + 30 - adjusted]++;
        }

        for (s32 difference = -30; difference <= 30; difference++)
        {
            s32 level = (s32)adjusted + difference;
            if (difference != 0 && level >= cases[i].minimum && level <= cases[i].maximum)
            {
                u32 distance = abs(difference);
                weights[difference + 30] = distance <= 19 ? 2 : 1;
                totalWeight += weights[difference + 30];
            }
        }

        for (u32 bin = 0; bin < ARRAY_COUNT(bins); bin++)
        {
            if (bin != 30 && weights[bin] == 0)
            {
                EXPECT_EQ(bins[bin], 0);
                continue;
            }

            u32 expected = bin == 30 ? samples / 50 : samples * 98 * weights[bin] / (100 * totalWeight);
            // 6 sqrt(np) is at least six binomial standard deviations, plus rounding.
            u32 error = abs((s32)bins[bin] - (s32)expected);
            EXPECT_LE(error * error, 36 * (expected + 1));
        }
    }

    u32 rngCalls = gRandom32CallCount;
    EXPECT_EQ(RollWildLevelInRange(100, 12, 12), 12);
    EXPECT_EQ(gRandom32CallCount, rngCalls);
}

TEST("Ordinary generation preserves species weights and checks Repel against the rolled level")
{
    static const struct WildPokemon slots[NUM_LAND_MONS_ENCOUNTER_SLOTS] = {
        [0] = {80, 80, SPECIES_SHUCKLE},
        [1 ... NUM_LAND_MONS_ENCOUNTER_SLOTS - 1] = {80, 80, SPECIES_ZANGOOSE},
    };
    static const struct WildPokemonInfo info = {20, slots};
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon *wild = gParties[B_TRAINER_OPPONENT_A];
    u32 shuckle = 0;
    u32 accepted = 0;

    SeedRng(0x4321);
    ZeroPartyMons(party);
    VarSet(VAR_REPEL_STEP_COUNT, 0);
    EXPECT(TryGenerateWildMon(&info, WILD_AREA_LAND, 0));
    EXPECT_EQ(wild[0].level, 80);
    CreateMon(&party[0], SPECIES_ALAKAZAM, 45, 0, OTID_STRUCT_PRESET(0));
    EXPECT(TryGenerateWildMon(&info, WILD_AREA_LAND, WILD_KEEP_ORIGINAL_LEVEL));
    EXPECT_EQ(wild[0].level, 80);

    for (u32 draw = 0; draw < 1000; draw++)
    {
        EXPECT(TryGenerateWildMon(&info, WILD_AREA_LAND, 0));
        enum Species species = GetMonData(&wild[0], MON_DATA_SPECIES);
        EXPECT(species == SPECIES_SHUCKLE || species == SPECIES_ZANGOOSE);
        shuckle += species == SPECIES_SHUCKLE;
        EXPECT_GE(wild[0].level, 15);
        EXPECT_LE(wild[0].level, 75);
    }
    EXPECT_GE(shuckle, 135);
    EXPECT_LE(shuckle, 265);

    VarSet(VAR_REPEL_STEP_COUNT, 30);
    for (u32 draw = 0; draw < 80; draw++)
    {
        if (TryGenerateWildMon(&info, WILD_AREA_LAND, WILD_CHECK_REPEL))
        {
            EXPECT_GE(wild[0].level, 45);
            EXPECT_LE(wild[0].level, 75);
            accepted++;
        }
    }
    EXPECT_GT(accepted, 0);
    EXPECT_LT(accepted, 80);
    VarSet(VAR_REPEL_STEP_COUNT, REPEL_LURE_MASK | 30);
    for (u32 draw = 0; draw < 32; draw++)
    {
        EXPECT(TryGenerateWildMon(&info, WILD_AREA_LAND, 0));
        EXPECT_GE(wild[0].level, 15);
        EXPECT_LE(wild[0].level, 75);
    }
    VarSet(VAR_REPEL_STEP_COUNT, 0);
    ZeroPartyMons(party);
}
