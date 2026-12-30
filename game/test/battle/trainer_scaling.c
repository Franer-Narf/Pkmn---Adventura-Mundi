#include "global.h"
#include "battle.h"
#include "battle_ai_main.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "test/test.h"
#include "party_menu.h"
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
    static const struct TrainerLevelRange ranges[] = {{85, 110}, {85, 89}, {90, 94}, {95, 105}, {106, 110}, {105, 110}, {113, 113}};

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

TEST("Trainer teams are as often even as strong and rarely very weak")
{
    // At reference 80 the bands are Lv. 68-71, 72-75, 76-84 and 85-88, with chances of 5%, 25%, 35% and 35%.
    // The two levels of difference per Pokemon spread them to about 120, 308, 591 and 481 of 1500.
    static const struct { u8 highest; u16 fewest; u16 most; } bands[] =
    {
        {71, 75, 165},
        {75, 238, 378},
        {84, 511, 671},
        {88, 406, 556},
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
    PARAMETRIZE { reference = 20;  teamLower = 19;  teamUpper = 22;  aceLower = 23;  aceUpper = 23; }
    PARAMETRIZE { reference = 80;  teamLower = 76;  teamUpper = 88;  aceLower = 91;  aceUpper = 91; }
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
    EXPECT_GE(party[2].level, 57);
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
TEST("Trainer bosses are the villain, rival, leader, Elite Four and Champion classes of the three regions")
{
    static const u8 bosses[] =
    {
        TRAINER_CLASS_LEADER, TRAINER_CLASS_LEADER_FRLG, TRAINER_CLASS_LEADER_JOHTO,
        TRAINER_CLASS_ELITE_FOUR, TRAINER_CLASS_ELITE_FOUR_FRLG, TRAINER_CLASS_ELITE_FOUR_JOHTO,
        TRAINER_CLASS_CHAMPION, TRAINER_CLASS_CHAMPION_FRLG, TRAINER_CLASS_CHAMPION_JOHTO, TRAINER_CLASS_CHAMPION_SINNOH,
        TRAINER_CLASS_RIVAL, TRAINER_CLASS_RIVAL_EARLY_FRLG, TRAINER_CLASS_RIVAL_LATE_FRLG, TRAINER_CLASS_RIVAL_JOHTO,
        TRAINER_CLASS_TEAM_AQUA, TRAINER_CLASS_AQUA_ADMIN, TRAINER_CLASS_AQUA_LEADER,
        TRAINER_CLASS_TEAM_MAGMA, TRAINER_CLASS_MAGMA_ADMIN, TRAINER_CLASS_MAGMA_LEADER,
        TRAINER_CLASS_TEAM_ROCKET_FRLG, TRAINER_CLASS_BOSS_FRLG,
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
    EXPECT_EQ(GetTrainerClassBestMoveChance(TRAINER_CLASS_RIVAL, AI_FLAG_BASIC_TRAINER), 95);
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
        {TRAINER_TIER_VILLAIN, 5, 2, 4, 8},
        {TRAINER_TIER_VILLAIN, 20, 2, 4, 13},
        {TRAINER_TIER_VILLAIN, 44, 2, 4, 25},
        {TRAINER_TIER_VILLAIN, 62, 2, 4, 25},
        {TRAINER_TIER_ORDINARY, 5, 8, 18, 38},
        {TRAINER_TIER_ORDINARY, 20, 8, 18, 41},
        {TRAINER_TIER_ORDINARY, 46, 8, 18, 46},
        {TRAINER_TIER_RIVAL, 31, 21, 21, 51},
        {TRAINER_TIER_LEADER, 11, 19, 19, 46},
        {TRAINER_TIER_LEADER, 15, 19, 19, 46},
        {TRAINER_TIER_LEADER, 31, 21, 21, 51},
        {TRAINER_TIER_LEADER, 46, 22, 22, 55},
        {TRAINER_TIER_LEADER, 65, 22, 22, 55},
        {TRAINER_TIER_ELITE_FOUR, 49, 23, 23, 55},
        {TRAINER_TIER_ELITE_FOUR, 55, 26, 26, 63},
        {TRAINER_TIER_CHAMPION, 58, 27, 27, 63},
        {TRAINER_TIER_CHAMPION, 63, 30, 30, 72},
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
    EXPECT_EQ(GetTrainerClassTier(TRAINER_CLASS_RIVAL), TRAINER_TIER_RIVAL);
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
            EXPECT_EQ(GetMonData(&party[0], MON_DATA_HP_EV + stat), 46);
        }
        EXPECT_LE(GetMonData(&party[1], MON_DATA_SPEED_IV), 18);
        EXPECT_GT(party[0].maxHP, untrainedHP);
        EXPECT_EQ(party[0].hp, party[0].maxHP);
        EXPECT_EQ(GetMonData(&party[2], MON_DATA_SPECIES), SPECIES_NONE);
    }
    EXPECT_EQ(lowest, 8);
    EXPECT_EQ(highest, 18);
    ZeroPartyMons(party);
}

TEST("Trainer growth evolves each species at its own level and special evolutions at a fixed one")
{
    static const struct { u16 species; u8 level; u16 grown; } cases[] = {
        {SPECIES_POOCHYENA, 17, SPECIES_POOCHYENA},
        {SPECIES_POOCHYENA, 18, SPECIES_MIGHTYENA},
        {SPECIES_BULBASAUR, 15, SPECIES_BULBASAUR},
        {SPECIES_BULBASAUR, 16, SPECIES_IVYSAUR},
        {SPECIES_BULBASAUR, 32, SPECIES_VENUSAUR},
        {SPECIES_VENUSAUR, 100, SPECIES_VENUSAUR},
        {SPECIES_VULPIX, 29, SPECIES_VULPIX},
        {SPECIES_VULPIX, 30, SPECIES_NINETALES},
        {SPECIES_KADABRA, 35, SPECIES_KADABRA},
        {SPECIES_ABRA, 36, SPECIES_ALAKAZAM},
        {SPECIES_TAUROS, 100, SPECIES_TAUROS},
    };

    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
        EXPECT_EQ(GetGrownSpecies(cases[i].species, cases[i].level, 0), cases[i].grown);
}

TEST("Trainer growth teaches the moves of the new level and keeps written ones for a similar level")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    CreateMon(mon, SPECIES_POOCHYENA, 5, 0, OTID_STRUCT_PRESET(0));
    GiveMonInitialMoveset(mon);
    SetTrainerMonLevel(mon, 40);
    GrowTrainerMon(mon, 5, TRUE, FALSE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_MIGHTYENA);
    EXPECT_EQ(mon->level, 40);
    EXPECT_EQ(GetLevelFromMonExp(mon), 40);
    EXPECT_EQ(mon->hp, mon->maxHP);
    u32 damaging = 0;
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        damaging += GetMovePower(GetMonData(mon, MON_DATA_MOVE1 + slot)) >= 60;
    EXPECT_GE(damaging, 2);

    // It doesn't evolve at the original level or below it.
    CreateMon(mon, SPECIES_POOCHYENA, 40, 0, OTID_STRUCT_PRESET(0));
    GrowTrainerMon(mon, 40, TRUE, FALSE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_POOCHYENA);

    for (u32 level = 25; level <= 30; level += 5)
    {
        CreateMon(mon, SPECIES_KOFFING, 20, 0, OTID_STRUCT_PRESET(0));
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
            SetMonMoveSlot(mon, slot == 0 ? MOVE_TOXIC : MOVE_NONE, slot);
        SetTrainerMonLevel(mon, level);
        GrowTrainerMon(mon, 20, FALSE, FALSE);
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2) == MOVE_NONE, level == 25);
    }
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("Trainer battles add up to four extra Pokemon before the last member while there is room")
{
    struct Pokemon *player = gParties[B_TRAINER_PLAYER];
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    static const struct { u8 playerSize; u8 ownSize; u8 fewest; u8 most; } cases[] = {
        {6, 1, 1, 5}, {6, 3, 3, 6}, {6, 5, 5, 6}, {6, 6, 6, 6}, {1, 1, 1, 5}, {1, 2, 2, 6},
    };

    SeedRng(0x222);
    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
    {
        u32 seen = 0;

        ZeroPartyMons(player);
        for (u32 slot = 0; slot < cases[i].playerSize; slot++)
            CreateMon(&player[slot], SPECIES_MUDKIP, 10, 0, OTID_STRUCT_PRESET(0));
        for (u32 sample = 0; sample < 64; sample++)
        {
            u32 size = 0;

            ZeroPartyMons(party);
            for (u32 slot = 0; slot < cases[i].ownSize; slot++)
                CreateMon(&party[slot], SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PRESET(0));
            u32 added = AddExtraTrainerMons(party, TRAINER_CALVIN_1);
            while (size < PARTY_SIZE && GetMonData(&party[size], MON_DATA_SPECIES) != SPECIES_NONE)
                size++;
            EXPECT_EQ(size, cases[i].ownSize + added);
            EXPECT_GE(size, cases[i].fewest);
            EXPECT_LE(size, cases[i].most);
            EXPECT_EQ(GetMonData(&party[size - 1], MON_DATA_SPECIES), SPECIES_WOBBUFFET);
            for (u32 slot = 0; slot < size; slot++)
                EXPECT_EQ(party[slot].level, 5);
            seen |= 1 << size;
        }
        for (u32 size = cases[i].fewest; size <= cases[i].most; size++)
            EXPECT(seen & (1 << size));
    }

    // The Elite Four keep the team written for them.
    ZeroPartyMons(party);
    CreateMon(&party[0], SPECIES_XATU, 50, 0, OTID_STRUCT_PRESET(0));
    EXPECT_EQ(AddExtraTrainerMons(party, TRAINER_WILL_1), 0);
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_SPECIES), SPECIES_NONE);
    ZeroPartyMons(party);
    ZeroPartyMons(player);
}

TEST("Extra Pokemon of a Leader grow and stay below the ace, and the written ones stay the same")
{
    struct Pokemon *player = gParties[B_TRAINER_PLAYER];
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 size = 0;

    ZeroPartyMons(player);
    CreateMon(&player[0], SPECIES_WOBBUFFET, 60, 0, OTID_STRUCT_PRESET(0));
    // One battle in ten adds nobody: take the first roll that adds someone.
    for (u32 seed = 0x333; seed < 0x333 + 50; seed++)
    {
        SeedRng(seed);
        ZeroPartyMons(party);
        CreateMon(&party[0], SPECIES_GEODUDE, 12, 0, OTID_STRUCT_PRESET(0));
        CreateMon(&party[1], SPECIES_NOSEPASS, 15, 0, OTID_STRUCT_PRESET(0));
        ScaleOpponentParty(party, TRAINER_ROXANNE_1);
        if (GetMonData(&party[2], MON_DATA_SPECIES) != SPECIES_NONE)
            break;
    }

    while (size < PARTY_SIZE && GetMonData(&party[size], MON_DATA_SPECIES) != SPECIES_NONE)
        size++;
    EXPECT_GE(size, 3);
    EXPECT_LE(size, PARTY_SIZE);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_GEODUDE);
    EXPECT_EQ(GetMonData(&party[size - 1], MON_DATA_SPECIES), SPECIES_NOSEPASS);
    EXPECT_EQ(party[size - 1].level, 68);
    for (u32 slot = 1; slot < size - 1; slot++)
    {
        enum Species species = GetMonData(&party[slot], MON_DATA_SPECIES);

        EXPECT(species == SPECIES_AGGRON || species == SPECIES_RHYPERIOR || species == SPECIES_CORSOLA || species == SPECIES_SUDOWOODO);
        EXPECT_LE(party[slot].level, 68);
        EXPECT_EQ(GetMonData(&party[slot], MON_DATA_HP_IV), 19);
    }
    ZeroPartyMons(party);
    ZeroPartyMons(player);
}

TEST("Trainer battles add zero to four extra Pokemon 10%, 15%, 35%, 30% and 10% of the time")
{
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    static const u16 expected[MAX_TRAINER_EXTRA_MONS + 1] = {150, 225, 525, 450, 150};
    u32 counts[MAX_TRAINER_EXTRA_MONS + 1] = {0};

    gBattleTypeFlags = BATTLE_TYPE_TRAINER; // A battle test before this one may leave others
    SeedRng(0x444);
    for (u32 sample = 0; sample < 1500; sample++)
    {
        ZeroPartyMons(party);
        CreateMon(&party[0], SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PRESET(0));
        counts[AddExtraTrainerMons(party, TRAINER_CALVIN_1)]++;
    }
    for (u32 i = 0; i <= MAX_TRAINER_EXTRA_MONS; i++)
    {
        EXPECT_GE(counts[i], expected[i] - 80);
        EXPECT_LE(counts[i], expected[i] + 80);
    }
    ZeroPartyMons(party);
}

static bool32 LearnsByLevel(enum Species species, enum Move move, u32 level)
{
    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(form);

        for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        {
            if (learnset[i].move == move && learnset[i].level <= level)
                return TRUE;
        }
    }
    return FALSE;
}

static bool32 LearnsAsEgg(enum Species species, enum Move move)
{
    for (enum Species form = species; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
    {
        const u16 *eggMoves = GetSpeciesEggMoves(form);

        for (u32 i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
        {
            if (eggMoves[i] == move)
                return TRUE;
        }
    }
    return FALSE;
}

static bool32 IsTypeOf(enum Species species, enum Type type)
{
    return gSpeciesInfo[species].types[0] == type || gSpeciesInfo[species].types[1] == type;
}

static const enum Species sOwnMoveSpecies[] = {
    SPECIES_GOLBAT, SPECIES_CROBAT, SPECIES_SHARPEDO, SPECIES_MIGHTYENA, SPECIES_TENTACRUEL, SPECIES_AZUMARILL,
    SPECIES_GOLEM, SPECIES_ALAKAZAM, SPECIES_MACHAMP, SPECIES_VILEPLUME, SPECIES_GYARADOS, SPECIES_ARCANINE,
    SPECIES_RATICATE, SPECIES_SNORLAX, SPECIES_LUNATONE, SPECIES_SABLEYE, SPECIES_SHELGON, SPECIES_RALTS,
};

TEST("Trainer Pokemon only use moves of their own, or the TMs of their types, and never those of a tutor")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    bool32 isLeader = FALSE;
    u32 level = 0;

    for (u32 i = 20; i <= MAX_LEVEL; i += 16)
    {
        PARAMETRIZE { level = i; isLeader = FALSE; }
        PARAMETRIZE { level = i; isLeader = TRUE; }
    }

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    for (u32 i = 0; i < ARRAY_COUNT(sOwnMoveSpecies); i++)
    {
        enum Species species = sOwnMoveSpecies[i];

        CreateMon(mon, species, level, 0, OTID_STRUCT_PRESET(0));
        GiveMonInitialMoveset(mon);
        GrowTrainerMon(mon, MAX_LEVEL, TRUE, isLeader);
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            enum Move move = GetMonData(mon, MON_DATA_MOVE1 + slot);

            if (move == MOVE_NONE)
                continue;
            EXPECT(LearnsByLevel(species, move, level) || LearnsAsEgg(species, move)
                || (GetTMHMItemIdFromMoveId(move) != ITEM_NONE && IsTypeOf(species, GetMoveType(move))));
            EXPECT(IsTypeOf(species, TYPE_NORMAL) || (move != MOVE_DOUBLE_EDGE && move != MOVE_TAKE_DOWN));
        }
    }
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("Trainer Pokemon use the TMs of their own types within the power limit of their level")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    bool32 known[MAX_LEVEL + 1] = {FALSE};

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    for (u32 i = 0; i < 200; i++)
    {
        u32 level = 34 + i % 6;

        // Its line learns no Electric attack over 80 power by level until later.
        CreateMon(mon, SPECIES_PIKACHU, level, 0, OTID_STRUCT_PRESET(0));
        GiveMonInitialMoveset(mon);
        GrowTrainerMon(mon, MAX_LEVEL, TRUE, FALSE);
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            enum Move move = GetMonData(mon, MON_DATA_MOVE1 + slot);

            if (move != MOVE_NONE && !LearnsByLevel(SPECIES_PIKACHU, move, level) && !LearnsAsEgg(SPECIES_PIKACHU, move))
            {
                known[level] = TRUE;
                EXPECT_LE(GetMovePower(move), level <= 35 ? 80 : 100);
            }
        }
    }
    EXPECT(known[36] || known[37] || known[38] || known[39]);
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("The attacks of a trainer Pokemon change from battle to battle")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    enum Move seen[16];
    u32 count = 0;

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    for (u32 i = 0; i < 40; i++)
    {
        CreateMon(mon, SPECIES_SHARPEDO, 50, 0, OTID_STRUCT_PRESET(0));
        GiveMonInitialMoveset(mon);
        GrowTrainerMon(mon, MAX_LEVEL, TRUE, FALSE);
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            enum Move move = GetMonData(mon, MON_DATA_MOVE1 + slot);
            u32 k = 0;

            while (k < count && seen[k] != move)
                k++;
            if (k == count && count < ARRAY_COUNT(seen))
                seen[count++] = move;
        }
    }
    EXPECT_GE(count, 7);
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("Written tutor moves give way to attacks of the Pokemon's own")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    static const enum Move written[MAX_MON_MOVES] = {MOVE_CRUNCH, MOVE_FIRE_FANG, MOVE_DOUBLE_EDGE, MOVE_SWAGGER};

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    CreateMon(mon, SPECIES_MIGHTYENA, 46, 0, OTID_STRUCT_PRESET(0));
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        SetMonMoveSlot(mon, written[slot], slot);
    GrowTrainerMon(mon, 46, FALSE, TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_CRUNCH);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_FIRE_FANG);
    EXPECT_NE(GetMonData(mon, MON_DATA_MOVE3), MOVE_DOUBLE_EDGE);
    EXPECT_NE(GetMonData(mon, MON_DATA_MOVE3), MOVE_NONE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE4), MOVE_SWAGGER);
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("Wild Pokemon draw their moves from all the ones their line learns by level")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 level = 0;

    for (u32 i = 4; i <= MAX_LEVEL; i += 12)
        PARAMETRIZE { level = i; }

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    for (u32 i = 0; i < ARRAY_COUNT(sOwnMoveSpecies); i++)
    {
        enum Species species = sOwnMoveSpecies[i];

        CreateMon(mon, species, level, 0, OTID_STRUCT_PRESET(0));
        GiveWildMonMoves(mon);
        EXPECT_NE(GetMonData(mon, MON_DATA_MOVE1), MOVE_NONE);
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            enum Move move = GetMonData(mon, MON_DATA_MOVE1 + slot);

            if (move == MOVE_NONE)
                continue;
            EXPECT(LearnsByLevel(species, move, level));
            EXPECT(IsTypeOf(species, TYPE_NORMAL) || (move != MOVE_DOUBLE_EDGE && move != MOVE_TAKE_DOWN));
            for (u32 k = 0; k < slot; k++)
                EXPECT_NE(GetMonData(mon, MON_DATA_MOVE1 + k), move);
        }
    }
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("Trainer Pokemon with written moves only trade an attack for a stronger one of its type")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    static const enum Move written[MAX_MON_MOVES] = {MOVE_TOXIC, MOVE_SLUDGE, MOVE_SMOKESCREEN, MOVE_SELF_DESTRUCT};
    bool32 isLeader;
    u32 level;
    enum Move poison;

    // Sludge Bomb has 90 power, so its TM needs level 36. Koffing learns it before by level, but a Leader has to wait.
    PARAMETRIZE { isLeader = FALSE; level = 30; poison = MOVE_SLUDGE; }
    PARAMETRIZE { isLeader = FALSE; level = 40; poison = MOVE_SLUDGE_BOMB; }
    PARAMETRIZE { isLeader = TRUE;  level = 35; poison = MOVE_SLUDGE; }
    PARAMETRIZE { isLeader = TRUE;  level = 40; poison = MOVE_SLUDGE_BOMB; }

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    CreateMon(mon, SPECIES_KOFFING, level, 0, OTID_STRUCT_PRESET(0));
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        SetMonMoveSlot(mon, written[slot], slot);
    GrowTrainerMon(mon, MAX_LEVEL, FALSE, isLeader);
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1 + slot), written[slot] == MOVE_SLUDGE ? poison : written[slot]);
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("Leaders have a lower power limit than ordinary Trainers for the attacks of the same level")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    static const struct { enum Species species; u8 level; u8 most; } cases[] = {
        {SPECIES_STANTLER, 28, 70}, {SPECIES_URSARING, 34, 70}, {SPECIES_SNORLAX, 44, 90},
    };

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
    {
        CreateMon(mon, cases[i].species, cases[i].level, 0, OTID_STRUCT_PRESET(0));
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
            SetMonMoveSlot(mon, slot == 0 ? MOVE_TACKLE : MOVE_NONE, slot);
        GrowTrainerMon(mon, MAX_LEVEL, FALSE, TRUE);
        EXPECT_GT(GetMovePower(GetMonData(mon, MON_DATA_MOVE1)), GetMovePower(MOVE_TACKLE));
        EXPECT_LE(GetMovePower(GetMonData(mon, MON_DATA_MOVE1)), cases[i].most);
    }
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}

TEST("Moves are out of place ten levels or more below their natural average")
{
    EXPECT(!IsMoveNaturalAtLevel(MOVE_EARTHQUAKE, 8));
    EXPECT(!IsMoveNaturalAtLevel(MOVE_EARTHQUAKE, 32));
    EXPECT(IsMoveNaturalAtLevel(MOVE_EARTHQUAKE, 33));
    EXPECT(IsMoveNaturalAtLevel(MOVE_TACKLE, 1));
    EXPECT(IsMoveNaturalAtLevel(MOVE_SURF, 1)); // No species learns it by level, so only its power limits it
}

TEST("Trainer Pokemon only know moves near their natural level or from their own learnset")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    static const enum Species sSpecies[] = {
        SPECIES_LOTAD, SPECIES_GEODUDE, SPECIES_RALTS, SPECIES_POOCHYENA, SPECIES_ARCANINE, SPECIES_GYARADOS,
        SPECIES_MACHOKE, SPECIES_URSARING, SPECIES_NIDOKING, SPECIES_MAGMAR, SPECIES_ZUBAT, SPECIES_SABLEYE,
    };
    u32 level;

    PARAMETRIZE { level = 8; }
    PARAMETRIZE { level = 18; }
    PARAMETRIZE { level = 28; }
    PARAMETRIZE { level = 40; }

    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
    for (u32 i = 0; i < ARRAY_COUNT(sSpecies); i++)
    {
        CreateMon(mon, sSpecies[i], level, 0, OTID_STRUCT_PRESET(0));
        GiveMonInitialMoveset(mon);
        GrowTrainerMon(mon, MAX_LEVEL, TRUE, FALSE);
        EXPECT_NE(GetMonData(mon, MON_DATA_MOVE1), MOVE_NONE);
        for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            enum Move move = GetMonData(mon, MON_DATA_MOVE1 + slot);
            bool32 isOwn = move == MOVE_NONE || IsMoveNaturalAtLevel(move, level);

            for (enum Species form = sSpecies[i]; form != SPECIES_NONE; form = GetSpeciesPreEvolution(form))
            {
                const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(form);

                for (u32 j = 0; learnset[j].move != LEVEL_UP_MOVE_END; j++)
                    isOwn |= learnset[j].move == move && learnset[j].level > 1 && learnset[j].level <= level;
            }
            EXPECT(isOwn);
        }
    }
    ZeroPartyMons(gParties[B_TRAINER_OPPONENT_A]);
}
