#include "global.h"
#include "battle_script_commands.h"
#include "battle_setup.h"
#include "event_data.h"
#include "test/battle.h"
#include "constants/opponents.h"

WILD_BATTLE_TEST("Pokemon gain experience after catching a Pokemon (Gen6+)")
{
    u8 level = 0;
    u32 config = 0;

    PARAMETRIZE { level = MAX_LEVEL; config = GEN_5; }
    PARAMETRIZE { level = 50;        config = GEN_5; }
    PARAMETRIZE { level = 50;        config = GEN_6; }

    GIVEN {
        WITH_CONFIG(B_EXP_CATCH, config);
        PLAYER(SPECIES_WOBBUFFET) { Level(level); }
        OPPONENT(SPECIES_CATERPIE) { HP(1); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_ULTRA_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, 0)); }
    } SCENE {
        MESSAGE("You used Ultra Ball!");
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW, player);
        if (level != MAX_LEVEL && config >= GEN_6) {
            EXPERIENCE_BAR(player);
        } else {
            NOT EXPERIENCE_BAR(player);
        }
    }
}

WILD_BATTLE_TEST("Higher leveled Pokemon give more exp", s32 exp)
{
    u8 level = 0;

    PARAMETRIZE { level = 5; }
    PARAMETRIZE { level = 10; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(level); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_GT(results[1].exp, results[0].exp);
    }
}

WILD_BATTLE_TEST("Lucky Egg boosts gained exp points by 50%", s32 exp)
{
    enum Item item = ITEM_NONE;

    PARAMETRIZE { item = ITEM_LUCKY_EGG; }
    PARAMETRIZE { item = ITEM_NONE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].exp, Q_4_12(1.5), results[0].exp);
    }
}

#if (B_SCALED_EXP == GEN_5 || B_SCALED_EXP >= GEN_7)

WILD_BATTLE_TEST("Exp is scaled to player and opponent's levels", s32 exp)
{
    u8 level = 0;

    PARAMETRIZE { level = 5; }
    PARAMETRIZE { level = 10; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(level); }
        OPPONENT(SPECIES_CATERPIE) { Level(5); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } FINALLY {
        EXPECT_GT(results[0].exp, results[1].exp);
    }
}

#endif

WILD_BATTLE_TEST("Large exp gains are supported", s32 exp) // #1455
{
    u8 level = 0;

    PARAMETRIZE { level = 10; }
    PARAMETRIZE { level = 50; }
    PARAMETRIZE { level = MAX_LEVEL; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(1); Item(ITEM_LUCKY_EGG); OTName("Test"); } // OT Name is different so it gets more exp as a traded mon
        OPPONENT(SPECIES_BLISSEY) { Level(level); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet used Scratch!");
        MESSAGE("The wild Blissey fainted!");
        EXPERIENCE_BAR(player, captureGainedExp: &results[i].exp);
    } THEN {
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL) > 1);
        EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP) > 1);
    } FINALLY {
        EXPECT_GT(results[1].exp, results[0].exp);
        EXPECT_GT(results[2].exp, results[1].exp);
    }
}

// EXP received at Exp Rate 1x from wild Pokemon.
static u32 AwardedExp(u32 exp)
{
    return max(1, exp * B_WILD_EXP_PERCENT / 100);
}

// EXP received at Exp Rate 1x from the test Trainers LEAF and RED, both of the Rival class.
static u32 AwardedRivalExp(u32 exp)
{
    return max(1, exp * B_KEY_TRAINER_EXP_PERCENT / 100);
}

WILD_BATTLE_TEST("Transformed Pokemon gives the experience points of the copied species in Gen 3 and 4")
{
    u32 speciesExp = 0;
    u32 gen = 0;
    s32 gainedExp;

    for (u32 j = GEN_1; j <= GEN_LATEST; j++)
    {
        if (j == GEN_3 || j == GEN_4)
        {
            PARAMETRIZE(speciesExp = SPECIES_BLISSEY, gen = j);
        }
        else
        {
            PARAMETRIZE(speciesExp = SPECIES_DITTO, gen = j);
        }
    }

    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_TRANSFORM_BATTLE_REWARDS, gen);
        PLAYER(SPECIES_BLISSEY) { Level(1); Moves(MOVE_MEMENTO);}
        OPPONENT(SPECIES_DITTO) { Level(7); Ability(ABILITY_IMPOSTER); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_MEMENTO); }
    } SCENE {
        EXPERIENCE_BAR(player, captureGainedExp: &gainedExp);
    } THEN {
        EXPECT_EQ(gainedExp, AwardedExp(gSpeciesInfo[speciesExp].expYield));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), 1 + AwardedExp(gSpeciesInfo[speciesExp].expYield));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP_EV), gSpeciesInfo[speciesExp].evYield_HP);
    }
}

static u32 WobbuffetExpAtLevel(u32 level)
{
    return gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][level];
}

WILD_BATTLE_TEST("Party EXP awards one full share and five three-quarter shares regardless of the old flag or item")
{
    bool32 legacyFlag = FALSE;
    enum Item item = ITEM_NONE;
    u32 partySize = 1;

    PARAMETRIZE { }
    PARAMETRIZE { partySize = PARTY_SIZE; }
    PARAMETRIZE { partySize = PARTY_SIZE; legacyFlag = TRUE; item = ITEM_EXP_SHARE; }

    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        if (legacyFlag)
            FlagSet(FLAG_QOL_SHARED_EXP);
        else
            FlagClear(FLAG_QOL_SHARED_EXP);
        PLAYER(SPECIES_WOBBUFFET) { Level(25); Item(item); }
        for (u32 slot = 1; slot < partySize; slot++)
            PLAYER(SPECIES_WOBBUFFET) { Level(25); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(9); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        const u32 baseExp = gSpeciesInfo[SPECIES_CATERPIE].expYield * 9 / 7;
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), WobbuffetExpAtLevel(25) + AwardedExp(baseExp));
        for (u32 slot = 1; slot < partySize; slot++)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_EXP), WobbuffetExpAtLevel(25) + AwardedExp(baseExp * 3 / 4));
        for (u32 slot = partySize; slot < PARTY_SIZE; slot++)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_EXP), 0);
        FlagClear(FLAG_QOL_SHARED_EXP);
    }
}

AI_SINGLE_BATTLE_TEST("Party EXP keeps both participants after a trainer battle switch and excludes fainted and level 100 mons")
{
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); HP(0); }
        PLAYER(SPECIES_WOBBUFFET) { Level(MAX_LEVEL); }
        OPPONENT(SPECIES_CATERPIE) { Level(9); HP(1); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        const u32 baseExp = gSpeciesInfo[SPECIES_CATERPIE].expYield * 9 / 7;
        const u32 startExp = WobbuffetExpAtLevel(20);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), startExp + AwardedRivalExp(baseExp));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), startExp + AwardedRivalExp(baseExp));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_EXP), startExp + AwardedRivalExp(baseExp * 3 / 4));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_EXP), startExp);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][4], MON_DATA_EXP), WobbuffetExpAtLevel(MAX_LEVEL));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HP_EV), gSpeciesInfo[SPECIES_CATERPIE].evYield_HP);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_HP_EV), 0);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][4], MON_DATA_HP_EV), gSpeciesInfo[SPECIES_CATERPIE].evYield_HP);
    }
}

WILD_BATTLE_TEST("Party EXP applies each Exp Rate after rounding the base share and applying individual bonuses")
{
    u32 rate = OPTIONS_EXP_MULT_1X;
    u32 numerator = 2;

    PARAMETRIZE { rate = OPTIONS_EXP_MULT_0_5X; numerator = 1; }
    PARAMETRIZE { }
    PARAMETRIZE { rate = OPTIONS_EXP_MULT_1_5X; numerator = 3; }
    PARAMETRIZE { rate = OPTIONS_EXP_MULT_2X; numerator = 4; }

    GIVEN {
        gSaveBlock2Ptr->optionsExpMultiplier = rate;
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); Item(ITEM_LUCKY_EGG); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); OTName("Trade"); }
        OPPONENT(SPECIES_CATERPIE) { Level(19); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        const u32 baseExp = gSpeciesInfo[SPECIES_CATERPIE].expYield * 19 / 7;
        const u32 sharedExp = baseExp * 3 / 4;
        const u32 startExp = WobbuffetExpAtLevel(20);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), startExp + AwardedExp(baseExp * numerator / 2));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), startExp + AwardedExp(sharedExp * numerator / 2));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_EXP), startExp + AwardedExp((sharedExp * 3 / 2) * numerator / 2));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_EXP), startExp + AwardedExp((sharedExp * 3 / 2) * numerator / 2));
        gSaveBlock2Ptr->optionsExpMultiplier = OPTIONS_EXP_MULT_1X;
    }
}

WILD_BATTLE_TEST("Party EXP preserves the minimum award after level scaling and the half rate")
{
    GIVEN {
        gSaveBlock2Ptr->optionsExpMultiplier = OPTIONS_EXP_MULT_0_5X;
        PLAYER(SPECIES_WOBBUFFET) { Level(99); }
        PLAYER(SPECIES_WOBBUFFET) { Level(99); }
        OPPONENT(SPECIES_CATERPIE) { Level(1); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), WobbuffetExpAtLevel(99) + 1);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), WobbuffetExpAtLevel(99) + 1);
        gSaveBlock2Ptr->optionsExpMultiplier = OPTIONS_EXP_MULT_1X;
    }
}

WILD_BATTLE_TEST("Party EXP is disabled in the Bug-Catching Contest")
{
    GIVEN {
        FlagSet(FLAG_SYS_BUG_CONTEST_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(9); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), WobbuffetExpAtLevel(20));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), WobbuffetExpAtLevel(20));
        FlagClear(FLAG_SYS_BUG_CONTEST_MODE);
    }
}

static bool32 TestMonKnowsMove(struct Pokemon *mon, enum Move move)
{
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

// #116: GEN9+ applies a multi-level EXP dump in one shot, then
// Cmd_handlelearnnewmove walks beforeLvlUp->level up to the new level.
WILD_BATTLE_TEST("Leveling multiple levels at once teaches a move only on the final level")
{
    u32 startLevel = 0;
    u32 foeLevel = 0;

    PARAMETRIZE { startLevel = 13; foeLevel = 56; } // 13→15
    PARAMETRIZE { startLevel = 12; foeLevel = 65; } // 12→15

    GIVEN {
        ASSUME(B_LEVEL_UP_NOTIFICATION >= GEN_9);
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_MAGIKARP);
        ASSUME(learnset[1].level == 15 && learnset[1].move == MOVE_TACKLE);
        ASSUME(learnset[2].level == 25 && learnset[2].move == MOVE_FLAIL);
        PLAYER(SPECIES_MAGIKARP) { Level(startLevel); }
        OPPONENT(SPECIES_BLISSEY) { Level(foeLevel); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("The wild Blissey fainted!");
        EXPERIENCE_BAR(player);
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 15);
        EXPECT_EQ(gLevelUpStartLevels[0], startLevel);
        EXPECT(TestMonKnowsMove(&gParties[B_TRAINER_PLAYER][0], MOVE_TACKLE));
        EXPECT(!TestMonKnowsMove(&gParties[B_TRAINER_PLAYER][0], MOVE_FLAIL));
    }
}

WILD_BATTLE_TEST("Leveling multiple levels at once teaches both moves learned at the same level")
{
    u32 startLevel = 0;
    u32 foeLevel = 0;
    u32 expectedLevel = 0;
    enum Item item = ITEM_NONE;

    PARAMETRIZE { startLevel = 13; foeLevel = 38; expectedLevel = 15; item = ITEM_NONE; }      // 2-level, dual at landing
    PARAMETRIZE { startLevel = 12; foeLevel = 43; expectedLevel = 15; item = ITEM_NONE; }      // 3-level, dual at landing
    PARAMETRIZE { startLevel = 14; foeLevel = 43; expectedLevel = 16; item = ITEM_EVERSTONE; } // 2-level, dual in the middle

    GIVEN {
        ASSUME(B_LEVEL_UP_NOTIFICATION >= GEN_9);
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_BULBASAUR);
        ASSUME(learnset[5].level == 12 && learnset[5].move == MOVE_RAZOR_LEAF);
        ASSUME(learnset[6].level == 15 && learnset[6].move == MOVE_POISON_POWDER);
        ASSUME(learnset[7].level == 15 && learnset[7].move == MOVE_SLEEP_POWDER);
        ASSUME(learnset[8].level == 18 && learnset[8].move == MOVE_SEED_BOMB);
        PLAYER(SPECIES_BULBASAUR) { Level(startLevel); Item(item); }
        OPPONENT(SPECIES_BLISSEY) { Level(foeLevel); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        MESSAGE("The wild Blissey fainted!");
        EXPERIENCE_BAR(player);
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), expectedLevel);
        EXPECT_EQ(gLevelUpStartLevels[0], startLevel);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE2), MOVE_POISON_POWDER);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE3), MOVE_SLEEP_POWDER);
        EXPECT(!TestMonKnowsMove(&gParties[B_TRAINER_PLAYER][0], MOVE_RAZOR_LEAF));
        EXPECT(!TestMonKnowsMove(&gParties[B_TRAINER_PLAYER][0], MOVE_SEED_BOMB));
    }
}

AI_DOUBLE_BATTLE_TEST("Party EXP gives both active Pokemon full experience in a double battle")
{
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(9); Moves(MOVE_MEMENTO); }
        OPPONENT(SPECIES_CATERPIE) { Level(9); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { }
    } THEN {
        const u32 baseExp = gSpeciesInfo[SPECIES_CATERPIE].expYield * 9 / 7;
        const u32 startExp = WobbuffetExpAtLevel(20);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), startExp + AwardedRivalExp(baseExp));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), startExp + AwardedRivalExp(baseExp));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_EXP), startExp + AwardedRivalExp(baseExp * 3 / 4));
    }
}

AI_TWO_VS_ONE_BATTLE_TEST("Partner Pokemon do not gain experience")
{
    GIVEN {
        PLAYER(SPECIES_METAPOD) { Level(1); }
        PARTNER(SPECIES_DITTO) { Level(1); }
        OPPONENT(SPECIES_BRELOOM) { Moves(MOVE_MEMENTO); }
        OPPONENT(SPECIES_BRELOOM) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { }
    } THEN {
        EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 1);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PARTNER][0], MON_DATA_LEVEL), 1);
    }
}

AI_ONE_VS_TWO_BATTLE_TEST("Both opponent's Pokemon give experience in battle against two opponents")
{
    u32 expectedXp = 1; // level 1 xp
    expectedXp += AwardedRivalExp(gSpeciesInfo[SPECIES_WYNAUT].expYield * 100 / 7); // level (100) * scaling multipler (1 / 7)
    expectedXp += AwardedRivalExp(gSpeciesInfo[SPECIES_WOBBUFFET].expYield * 100 / 7);
    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        WITH_CONFIG(B_UNEVOLVED_EXP_MULTIPLIER, GEN_3);
        PLAYER(SPECIES_METAPOD) { Level(1); Speed(3); }
        PLAYER(SPECIES_WOBBUFFET) { Level(100); Speed(3); }
        OPPONENT_B(SPECIES_WYNAUT) { Moves(MOVE_MEMENTO); Speed(2); }
        OPPONENT_B(SPECIES_WYNAUT) { Moves(MOVE_CELEBRATE); Speed(1); }
        OPPONENT_A(SPECIES_WOBBUFFET) { Moves(MOVE_MEMENTO); Speed(1); }
        OPPONENT_A(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); Speed(1); }
    } WHEN {
        TURN { }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), expectedXp);
    }
}

// Trainers of trainer_control.party
#define TRAINER_RIVAL_CLASS_TEST    2
#define TRAINER_ORDINARY_CLASS_TEST 3

AI_SINGLE_BATTLE_TEST("Rivals give more experience than ordinary Trainers")
{
    u32 trainerId = 0;
    u32 percent = 0;

    PARAMETRIZE { trainerId = TRAINER_RIVAL_CLASS_TEST;    percent = B_KEY_TRAINER_EXP_PERCENT; }
    PARAMETRIZE { trainerId = TRAINER_ORDINARY_CLASS_TEST; percent = B_TRAINER_EXP_PERCENT; }

    GIVEN {
        WITH_CONFIG(B_SCALED_EXP, GEN_3);
        gBattleTestRunnerState->data.recordedBattle.opponentA = trainerId;
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(20); Moves(MOVE_MEMENTO); }
    } WHEN {
        TURN { }
    } THEN {
        const u32 baseExp = gSpeciesInfo[SPECIES_CATERPIE].expYield * 20 / 7;
        const u32 startExp = WobbuffetExpAtLevel(20);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), startExp + baseExp * percent / 100);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), startExp + baseExp * 3 / 4 * percent / 100);
    }
}

TEST("Experience percentage depends on who owns the fainted Pokemon")
{
    static const struct { u16 trainerId; u8 percent; } sTrainers[] =
    {
        {TRAINER_RIVAL_CLASS_TEST,      B_KEY_TRAINER_EXP_PERCENT},
        {TRAINER_ORDINARY_CLASS_TEST,   B_TRAINER_EXP_PERCENT},
        // Listed by id: their class does not tell them apart.
        {TRAINER_PROTON_1,              B_KEY_TRAINER_EXP_PERCENT},
        {TRAINER_ARCHER,                B_KEY_TRAINER_EXP_PERCENT},
        {TRAINER_RED_2,                 B_KEY_TRAINER_EXP_PERCENT},
        {TRAINER_COMPANION_MAY_TREECKO, B_TRAINER_EXP_PERCENT},
        {TRAINER_COMPANION_LEAF,        B_TRAINER_EXP_PERCENT},
        {TRAINER_COMPANION_ETHAN,       B_TRAINER_EXP_PERCENT},
        {TRAINER_SINNOH_COMPANION_DAWN, B_TRAINER_EXP_PERCENT},
        {TRAINER_SINNOH_COMPANION_LUCAS, B_TRAINER_EXP_PERCENT},
    };
    const u32 flags = gBattleTypeFlags;
    const u16 opponentA = TRAINER_BATTLE_PARAM.opponentA;
    const u16 opponentB = TRAINER_BATTLE_PARAM.opponentB;

    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    for (u32 i = 0; i < ARRAY_COUNT(sTrainers); i++)
    {
        TRAINER_BATTLE_PARAM.opponentA = sTrainers[i].trainerId;
        EXPECT_EQ(GetBaseExpPercent(B_BATTLER_1), sTrainers[i].percent);
    }

    TRAINER_BATTLE_PARAM.opponentA = TRAINER_ORDINARY_CLASS_TEST;
    TRAINER_BATTLE_PARAM.opponentB = TRAINER_RIVAL_CLASS_TEST;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_TWO_OPPONENTS;
    EXPECT_EQ(GetBaseExpPercent(B_BATTLER_1), B_TRAINER_EXP_PERCENT);
    EXPECT_EQ(GetBaseExpPercent(B_BATTLER_3), B_KEY_TRAINER_EXP_PERCENT);

    // A wild battle ignores the Trainer that was fought before it.
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_RIVAL_CLASS_TEST;
    gBattleTypeFlags = 0;
    EXPECT_EQ(GetBaseExpPercent(B_BATTLER_1), B_WILD_EXP_PERCENT);

    // Battle Net and Secret Base opponents are not in the Trainer list.
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_BATTLE_TOWER;
    EXPECT_EQ(GetBaseExpPercent(B_BATTLER_1), B_TRAINER_EXP_PERCENT);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_SECRET_BASE;
    EXPECT_EQ(GetBaseExpPercent(B_BATTLER_1), B_TRAINER_EXP_PERCENT);

    TRAINER_BATTLE_PARAM.opponentA = opponentA;
    TRAINER_BATTLE_PARAM.opponentB = opponentB;
    gBattleTypeFlags = flags;
}

WILD_BATTLE_TEST("Party EXP keeps the wild percentage at both wild level extremes")
{
    u32 level = 0, full = 0, shared = 0;
    // Mean 50. Shuckle yields 177. Take 10%, then the level factor and +1.
    PARAMETRIZE { level = 20; full = 22; shared = 17; }
    PARAMETRIZE { level = 80; full = 460; shared = 345; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(50); }
        PLAYER(SPECIES_WOBBUFFET) { Level(50); }
        OPPONENT(SPECIES_SHUCKLE) { Level(level); HP(1); Ability(ABILITY_GLUTTONY); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), WobbuffetExpAtLevel(50) + full);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), WobbuffetExpAtLevel(50) + shared);
    }
}

WILD_BATTLE_TEST("An award larger than the missing points completes level 100")
{
    const u32 exp = WobbuffetExpAtLevel(100) - 100;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(99); SetMonData(gBattleTestRunnerState->data.currentMon, MON_DATA_EXP, &exp); }
        OPPONENT(SPECIES_BLISSEY) { Level(100); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP), WobbuffetExpAtLevel(100));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 100);
    }
}
