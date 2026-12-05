#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "test/test.h"
#include "trainer_scaling.h"

TEST("Trainer levels reach both integer bounds for every reference level")
{
    SeedRng(0x421);
    for (u32 reference = 1; reference <= MAX_LEVEL; reference++)
    {
        u32 lower = reference - (15 * reference) / 100;
        u32 upper = min(MAX_LEVEL, reference + (15 * reference) / 100);
        u32 lowest = MAX_LEVEL;
        u32 highest = 0;

        for (u32 sample = 0; sample < 512; sample++)
        {
            u32 level = RollTrainerLevel(reference);
            lowest = min(lowest, level);
            highest = max(highest, level);
        }
        EXPECT_EQ(lowest, lower);
        EXPECT_EQ(highest, upper);
    }
}

TEST("Trainer levels have approximately even frequencies and independently sampled pairs")
{
    u32 bins[15] = {0};
    u16 nextLevels[15] = {0};

    SeedRng(0x283);
    for (u32 pair = 0; pair < 3072; pair++)
    {
        u32 first = RollTrainerLevel(50);
        u32 second = RollTrainerLevel(50);
        EXPECT_GE(first, 43);
        EXPECT_LE(first, 57);
        EXPECT_GE(second, 43);
        EXPECT_LE(second, 57);
        bins[first - 43]++;
        bins[second - 43]++;
        nextLevels[first - 43] |= 1u << (second - 43);
    }
    for (u32 bin = 0; bin < ARRAY_COUNT(bins); bin++)
    {
        EXPECT_GE(bins[bin], 335);
        EXPECT_LE(bins[bin], 485);
        EXPECT_EQ(nextLevels[bin], 0x7FFF);
    }
}

TEST("Trainer level reference uses only valid player-party levels and includes fainted Pokemon")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon boxed;
    u8 isEgg = TRUE;

    ZeroPartyMons(party);
    CreateMon(&boxed, SPECIES_PIKACHU, 100, 0, OTID_STRUCT_PRESET(0));
    SetBoxMonAt(0, 0, &boxed.box);
    EXPECT_EQ(GetTrainerLevelReference(), 0);

    CreateMon(&party[0], SPECIES_PIKACHU, 5, 0, OTID_STRUCT_PRESET(0));
    EXPECT_EQ(GetTrainerLevelReference(), 5);
    CreateMon(&party[2], SPECIES_LATIAS, 95, 0, OTID_STRUCT_PRESET(0));
    SetMonData(&party[2], MON_DATA_IS_EGG, &isEgg);
    CreateMon(&party[4], SPECIES_RAICHU, 80, 0, OTID_STRUCT_PRESET(0));
    party[4].hp = 0;
    party[5] = boxed;
    party[5].level = MAX_LEVEL + 1;
    EXPECT_EQ(GetTrainerLevelReference(), 80);
    ZeroPartyMons(party);
    ZeroBoxMonAt(0, 0);
}

TEST("Trainer scaling can lower an evolved Pokemon while keeping its species, item and teachable moves")
{
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u16 item = ITEM_LUCKY_EGG;

    ZeroPartyMons(party);
    CreateMon(&party[0], SPECIES_VENUSAUR, 80, 0, OTID_STRUCT_PRESET(0));
    SetMonData(&party[0], MON_DATA_HELD_ITEM, &item);
    SetMonMoveSlot(&party[0], MOVE_SOLAR_BEAM, 0);
    SetMonMoveSlot(&party[0], MOVE_WORRY_SEED, 1);
    ScaleTrainerParty(party, 0);
    EXPECT_EQ(party[0].level, 80);
    ScaleTrainerParty(party, 5);
    EXPECT_EQ(party[0].level, 5);
    EXPECT_EQ(GetLevelFromMonExp(&party[0]), 5);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_VENUSAUR);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_HELD_ITEM), item);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_MOVE1), MOVE_SOLAR_BEAM);
    EXPECT_GT(GetMonData(&party[0], MON_DATA_MOVE2), MOVE_NONE);
    EXPECT_NE(GetMonData(&party[0], MON_DATA_MOVE2), MOVE_WORRY_SEED);
    EXPECT_EQ(party[0].hp, party[0].maxHP);
    EXPECT_LT(party[0].maxHP, 40);
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_SPECIES), SPECIES_NONE);
}
