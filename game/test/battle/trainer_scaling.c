#include "global.h"
#include "battle.h"
#include "battle_ai_main.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "test/test.h"
#include "trainer_scaling.h"
#include "constants/battle_ai.h"
#include "constants/opponents.h"

static void CreateTeam(struct Pokemon *party, u32 count)
{
    ZeroPartyMons(party);
    // The authored ace has the highest level and is not in the last slot.
    for (u32 slot = 0; slot < count; slot++)
        CreateMon(&party[slot], SPECIES_PIKACHU, slot == 3 ? 40 : 30, 0, OTID_STRUCT_PRESET(0));
}

TEST("Trainer level rolls reach both integer bounds for every reference level")
{
    static const struct TrainerLevelRange ranges[] = {{85, 110}, {85, 89}, {90, 94}, {95, 105}, {106, 110}, {105, 110}, {110, 110}};

    SeedRng(0x421);
    for (u32 i = 0; i < ARRAY_COUNT(ranges); i++)
    {
        for (u32 reference = 1; reference <= MAX_LEVEL; reference++)
        {
            u32 lower = min(MAX_LEVEL, (ranges[i].lower * reference + 99) / 100);
            u32 upper = max(lower, min(MAX_LEVEL, ranges[i].upper * reference / 100));
            u32 lowest = MAX_LEVEL;
            u32 highest = 0;

            for (u32 sample = 0; sample < 512; sample++)
            {
                u32 level = RollTrainerLevel(reference, &ranges[i]);
                lowest = min(lowest, level);
                highest = max(highest, level);
            }
            EXPECT_EQ(lowest, lower);
            EXPECT_EQ(highest, upper);
        }
    }
}

TEST("Trainer level reference sits near the strongest of the best two and keeps a share of the highest")
{
    static const struct { u8 levels[PARTY_SIZE]; u8 expected; u8 boss; } cases[] =
    {
        {{5}, 5, 5},
        {{50, 40}, 48, 48},
        {{80, 78, 76, 60, 55, 50}, 80, 80},
        {{50, 55, 60, 76, 78, 80}, 80, 80},
        {{80, 5, 5, 5, 5, 5}, 72, 76},
        {{50, 1}, 45, 48},
        {{100, 100, 100, 1, 1, 1}, 100, 100},
        {{10, 10, 11}, 11, 11},
        {{10, 11, 11}, 11, 11},
        {{76, 68, 56}, 74, 74},
        {{76, 56, 50}, 71, 73},
    };
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
    {
        ZeroPartyMons(party);
        for (u32 slot = 0; slot < PARTY_SIZE && cases[i].levels[slot] != 0; slot++)
            CreateMon(&party[slot], SPECIES_PIKACHU, cases[i].levels[slot], 0, OTID_STRUCT_PRESET(0));
        EXPECT_EQ(GetTrainerLevelReference(FALSE), cases[i].expected);
        EXPECT_EQ(GetTrainerLevelReference(TRUE), cases[i].boss);
    }
    ZeroPartyMons(party);
}

TEST("Trainer level reference uses only valid player-party levels and includes fainted Pokemon")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon boxed;
    u8 isEgg = TRUE;

    ZeroPartyMons(party);
    CreateMon(&boxed, SPECIES_PIKACHU, 100, 0, OTID_STRUCT_PRESET(0));
    SetBoxMonAt(0, 0, &boxed.box);
    EXPECT_EQ(GetTrainerLevelReference(FALSE), 0);

    CreateMon(&party[0], SPECIES_PIKACHU, 70, 0, OTID_STRUCT_PRESET(0));
    EXPECT_EQ(GetTrainerLevelReference(FALSE), 70);
    CreateMon(&party[2], SPECIES_LATIAS, 95, 0, OTID_STRUCT_PRESET(0));
    SetMonData(&party[2], MON_DATA_IS_EGG, &isEgg);
    CreateMon(&party[4], SPECIES_RAICHU, 80, 0, OTID_STRUCT_PRESET(0));
    party[4].hp = 0;
    party[5] = boxed;
    party[5].level = MAX_LEVEL + 1;
    EXPECT_EQ(GetTrainerLevelReference(FALSE), 78);
    ZeroPartyMons(party);
    ZeroBoxMonAt(0, 0);
}

TEST("Trainer teams share one roll with at most two levels of difference")
{
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    bool32 weakTeam = FALSE, strongTeam = FALSE;

    SeedRng(0x283);
    for (u32 sample = 0; sample < 400; sample++)
    {
        u32 lowest = MAX_LEVEL, highest = 0;

        CreateTeam(party, PARTY_SIZE);
        ScaleTrainerParty(party, 80, FALSE);
        for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        {
            lowest = min(lowest, party[slot].level);
            highest = max(highest, party[slot].level);
        }
        EXPECT_GE(lowest, 68);
        EXPECT_LE(highest, 88);
        EXPECT_LE(highest - lowest, 4);
        weakTeam |= highest < 76;
        strongTeam |= lowest > 83;
    }
    EXPECT(weakTeam);
    EXPECT(strongTeam);
    ZeroPartyMons(party);
}

TEST("Trainer teams are usually even and rarely very weak")
{
    // At reference 80 the bands are Lv. 68-71, 72-75, 76-84 and 85-88, with chances of 5%, 15%, 60% and 20%.
    // The two levels of difference per Pokemon spread them to about 98, 229, 859 and 315 of 1500.
    static const struct { u8 highest; u16 fewest; u16 most; } bands[] =
    {
        {71, 60, 140},
        {75, 170, 290},
        {84, 780, 940},
        {88, 245, 385},
    };
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 counts[ARRAY_COUNT(bands)] = {0};

    SeedRng(0x733);
    for (u32 sample = 0; sample < 1500; sample++)
    {
        u32 band = 0;

        CreateTeam(party, 1);
        ScaleTrainerParty(party, 80, FALSE);
        while (band < ARRAY_COUNT(bands) - 1 && party[0].level > bands[band].highest)
            band++;
        counts[band]++;
    }
    for (u32 band = 0; band < ARRAY_COUNT(bands); band++)
    {
        EXPECT_GE(counts[band], bands[band].fewest);
        EXPECT_LE(counts[band], bands[band].most);
    }
    ZeroPartyMons(party);
}

TEST("Trainer bosses stay even or above and no teammate passes the member with the highest authored level")
{
    u32 reference, teamLower, teamUpper, aceLower, aceUpper;
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];

    PARAMETRIZE { reference = 5;   teamLower = 5;   teamUpper = 5;   aceLower = 6;   aceUpper = 6; }
    PARAMETRIZE { reference = 20;  teamLower = 19;  teamUpper = 22;  aceLower = 22;  aceUpper = 22; }
    PARAMETRIZE { reference = 80;  teamLower = 76;  teamUpper = 88;  aceLower = 88;  aceUpper = 88; }
    PARAMETRIZE { reference = 100; teamLower = 95;  teamUpper = 100; aceLower = 100; aceUpper = 100; }

    SeedRng(0x517);
    for (u32 sample = 0; sample < 200; sample++)
    {
        CreateTeam(party, PARTY_SIZE);
        ScaleTrainerParty(party, reference, TRUE);
        for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        {
            EXPECT_GE(party[slot].level, slot == 3 ? aceLower : teamLower);
            EXPECT_LE(party[slot].level, slot == 3 ? aceUpper : teamUpper);
            EXPECT_LE(party[slot].level, party[3].level);
        }
    }
    ZeroPartyMons(party);
}

TEST("Trainer bosses use the last member as the ace when several share the highest authored level")
{
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];

    ZeroPartyMons(party);
    CreateMon(&party[0], SPECIES_CLAYDOL, 41, 0, OTID_STRUCT_PRESET(0));
    CreateMon(&party[1], SPECIES_LUNATONE, 42, 0, OTID_STRUCT_PRESET(0));
    CreateMon(&party[2], SPECIES_SOLROCK, 42, 0, OTID_STRUCT_PRESET(0));
    ScaleTrainerParty(party, 50, TRUE);
    EXPECT_LE(party[0].level, party[2].level);
    EXPECT_LE(party[1].level, party[2].level);
    EXPECT_GE(party[2].level, 55);
    ZeroPartyMons(party);
}

TEST("Trainer bosses are usually above the player")
{
    // At reference 80 the high band is Lv. 85-88, with a chance of 75%.
    // The two levels of difference per Pokemon leave about 980 of 1500 there.
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 high = 0;

    SeedRng(0x733);
    for (u32 sample = 0; sample < 1500; sample++)
    {
        CreateTeam(party, PARTY_SIZE);
        ScaleTrainerParty(party, 80, TRUE);
        high += party[0].level >= 85;
    }
    EXPECT_GE(high, 905);
    EXPECT_LE(high, 1055);
    ZeroPartyMons(party);
}

// The test ROM has its own trainer list. AdventuraTrainerScaling.lua fights the real ones.
TEST("Trainer bosses are only the leader, Elite Four and Champion classes of the three regions")
{
    static const u8 bosses[] =
    {
        TRAINER_CLASS_LEADER, TRAINER_CLASS_LEADER_FRLG, TRAINER_CLASS_LEADER_JOHTO,
        TRAINER_CLASS_ELITE_FOUR, TRAINER_CLASS_ELITE_FOUR_FRLG, TRAINER_CLASS_ELITE_FOUR_JOHTO,
        TRAINER_CLASS_CHAMPION, TRAINER_CLASS_CHAMPION_FRLG, TRAINER_CLASS_CHAMPION_JOHTO,
    };

    for (u32 trainerClass = 0; trainerClass < TRAINER_CLASS_COUNT; trainerClass++)
    {
        bool32 expected = FALSE;
        for (u32 i = 0; i < ARRAY_COUNT(bosses); i++)
            expected |= bosses[i] == trainerClass;
        EXPECT_EQ(IsBossTrainerClass(trainerClass), expected);
    }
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
    ScaleTrainerParty(party, 0, FALSE);
    EXPECT_EQ(party[0].level, 80);
    ScaleTrainerParty(party, 5, FALSE);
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

TEST("Trainer scaling keeps the first rival one or two levels below the strongest party member")
{
    static const u16 rivals[] = {
        TRAINER_BRENDAN_ROUTE_103_MUDKIP, TRAINER_BRENDAN_ROUTE_103_TREECKO, TRAINER_BRENDAN_ROUTE_103_TORCHIC,
        TRAINER_MAY_ROUTE_103_MUDKIP, TRAINER_MAY_ROUTE_103_TREECKO, TRAINER_MAY_ROUTE_103_TORCHIC,
    };
    struct Pokemon *player = gParties[B_TRAINER_PLAYER];
    struct Pokemon *rival = gParties[B_TRAINER_OPPONENT_A];
    u32 seen = 0;

    SeedRng(0x103);
    ZeroPartyMons(player);
    CreateMon(&player[0], SPECIES_PICHU, 1, 0, OTID_STRUCT_PRESET(0));
    CreateMon(&player[1], SPECIES_TORCHIC, 5, 0, OTID_STRUCT_PRESET(0));
    for (u32 i = 0; i < ARRAY_COUNT(rivals); i++)
    {
        EXPECT(IsFirstRivalBattle(rivals[i]));
        for (u32 sample = 0; sample < 32; sample++)
        {
            CreateTeam(rival, 1);
            ScaleOpponentParty(rival, rivals[i]);
            EXPECT_GE(rival[0].level, 3);
            EXPECT_LE(rival[0].level, 4);
            EXPECT_EQ(GetMonData(&rival[0], MON_DATA_HP_EV), 0);
            seen |= 1 << rival[0].level;
        }
    }
    EXPECT_EQ(seen, (1 << 3) | (1 << 4));
    EXPECT(!IsFirstRivalBattle(TRAINER_BRENDAN_ROUTE_110_MUDKIP));

    ZeroPartyMons(player);
    CreateMon(&player[0], SPECIES_TORCHIC, 1, 0, OTID_STRUCT_PRESET(0));
    CreateTeam(rival, 1);
    ScaleOpponentParty(rival, TRAINER_MAY_ROUTE_103_MUDKIP);
    EXPECT_EQ(rival[0].level, 1);
    ZeroPartyMons(player);
    ZeroPartyMons(rival);
}

TEST("Trainer best-move chances follow the class and never lower an ordinary Trainer")
{
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_CHAMPION, AI_FLAG_BASIC_TRAINER), 100);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_ELITE_FOUR, AI_FLAG_BASIC_TRAINER), 100);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_ELITE_FOUR_JOHTO, AI_FLAG_BASIC_TRAINER), 100);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_LEADER, AI_FLAG_BASIC_TRAINER), 95);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_LEADER_FRLG, AI_FLAG_BASIC_TRAINER), 95);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_RIVAL, AI_FLAG_BASIC_TRAINER), 90);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_TEAM_AQUA, AI_FLAG_CHECK_BAD_MOVE), 90);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_TEAM_MAGMA, AI_FLAG_CHECK_BAD_MOVE), 90);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_TEAM_ROCKET_FRLG, AI_FLAG_CHECK_BAD_MOVE), 90);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_YOUNGSTER, AI_FLAG_CHECK_BAD_MOVE), 85);
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_COOLTRAINER, AI_FLAG_BASIC_TRAINER), 100);
}

TEST("Trainer training grows from the start to the end of each tier")
{
    static const struct { u8 tier; u8 aceLevel; u8 ivLower; u8 ivUpper; u8 ev; } cases[] =
    {
        {TRAINER_TIER_VILLAIN, 5, 0, 2, 0},
        {TRAINER_TIER_VILLAIN, 20, 0, 2, 5},
        {TRAINER_TIER_VILLAIN, 44, 0, 2, 17},
        {TRAINER_TIER_VILLAIN, 62, 0, 2, 17},
        {TRAINER_TIER_ORDINARY, 5, 3, 13, 12},
        {TRAINER_TIER_ORDINARY, 20, 3, 13, 22},
        {TRAINER_TIER_ORDINARY, 46, 3, 13, 38},
        {TRAINER_TIER_LEADER, 11, 14, 14, 38},
        {TRAINER_TIER_LEADER, 15, 14, 14, 38},
        {TRAINER_TIER_LEADER, 31, 16, 16, 42},
        {TRAINER_TIER_LEADER, 46, 17, 17, 46},
        {TRAINER_TIER_LEADER, 65, 17, 17, 46},
        {TRAINER_TIER_ELITE_FOUR, 49, 18, 18, 46},
        {TRAINER_TIER_ELITE_FOUR, 55, 21, 21, 55},
        {TRAINER_TIER_CHAMPION, 58, 22, 22, 55},
        {TRAINER_TIER_CHAMPION, 63, 25, 25, 63},
        {TRAINER_TIER_ULTRA_ELITE, 78, 31, 31, 85},
    };

    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
    {
        struct TrainerTraining training = GetTrainerTierTraining(cases[i].tier, cases[i].aceLevel);

        EXPECT_EQ(training.ivLower, cases[i].ivLower);
        EXPECT_EQ(training.ivUpper, cases[i].ivUpper);
        EXPECT_EQ(training.ev, cases[i].ev);
    }
}

TEST("Trainer tiers put the villains last and Red, Steven and Blue's rematch first")
{
    static const u16 ultraElite[] =
    {
        TRAINER_RED_2, TRAINER_STEVEN, TRAINER_CHAMPION_REMATCH_SQUIRTLE,
        TRAINER_CHAMPION_REMATCH_BULBASAUR, TRAINER_CHAMPION_REMATCH_CHARMANDER,
    };
    static const u8 villains[] =
    {
        TRAINER_CLASS_TEAM_AQUA, TRAINER_CLASS_AQUA_ADMIN, TRAINER_CLASS_AQUA_LEADER,
        TRAINER_CLASS_TEAM_MAGMA, TRAINER_CLASS_MAGMA_ADMIN, TRAINER_CLASS_MAGMA_LEADER,
        TRAINER_CLASS_TEAM_ROCKET_FRLG, TRAINER_CLASS_BOSS_FRLG,
    };

    for (u32 i = 0; i < ARRAY_COUNT(ultraElite); i++)
    {
        EXPECT_EQ(GetTrainerTier(ultraElite[i]), TRAINER_TIER_ULTRA_ELITE);
        EXPECT(IsBossTrainer(ultraElite[i]));
    }
    for (u32 i = 0; i < ARRAY_COUNT(villains); i++)
        EXPECT_EQ(GetTrainerClassTier(villains[i]), TRAINER_TIER_VILLAIN);
    EXPECT_EQ(GetTrainerClassTier(TRAINER_CLASS_YOUNGSTER), TRAINER_TIER_ORDINARY);
    EXPECT_EQ(GetTrainerClassTier(TRAINER_CLASS_RIVAL), TRAINER_TIER_ORDINARY);
    EXPECT_EQ(GetTrainerClassTier(TRAINER_CLASS_LEADER_JOHTO), TRAINER_TIER_LEADER);
    EXPECT_EQ(GetTrainerClassTier(TRAINER_CLASS_ELITE_FOUR_FRLG), TRAINER_TIER_ELITE_FOUR);
    EXPECT_EQ(GetTrainerClassTier(TRAINER_CLASS_CHAMPION_FRLG), TRAINER_TIER_CHAMPION);
}

TEST("Trainer training rolls IVs in range, replaces the authored ones and refreshes the stats")
{
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 lowest = MAX_PER_STAT_IVS, highest = 0;
    u32 high = 30;

    SeedRng(0x511);
    for (u32 sample = 0; sample < 200; sample++)
    {
        ZeroPartyMons(party);
        CreateMonWithIVs(&party[0], SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PRESET(0), 0);
        CreateMonWithIVs(&party[1], SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PRESET(0), 0);
        SetMonData(&party[1], MON_DATA_SPEED_IV, &high);
        u32 untrainedHP = party[0].maxHP;

        TrainTrainerParty(party, TRAINER_TIER_ORDINARY);
        u32 iv = GetMonData(&party[0], MON_DATA_HP_IV);
        lowest = min(lowest, iv);
        highest = max(highest, iv);
        for (u32 stat = 0; stat < NUM_STATS; stat++)
        {
            EXPECT_EQ(GetMonData(&party[0], MON_DATA_HP_IV + stat), iv);
            EXPECT_EQ(GetMonData(&party[0], MON_DATA_HP_EV + stat), 38);
        }
        EXPECT_LE(GetMonData(&party[1], MON_DATA_SPEED_IV), 13);
        EXPECT_GT(party[0].maxHP, untrainedHP);
        EXPECT_EQ(party[0].hp, party[0].maxHP);
        EXPECT_EQ(GetMonData(&party[2], MON_DATA_SPECIES), SPECIES_NONE);
    }
    EXPECT_EQ(lowest, 3);
    EXPECT_EQ(highest, 13);
    ZeroPartyMons(party);
}
