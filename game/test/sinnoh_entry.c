#include "global.h"
#include "battle_setup.h"
#include "battle_tower.h"
#include "event_data.h"
#include "field_move.h"
#include "frontier_util.h"
#include "battle_frontier.h"
#include "pokedex.h"
#include "pokemon.h"
#include "regional_centers.h"
#include "regional_travel.h"
#include "regions.h"
#include "test/test.h"
#include "constants/battle_frontier.h"
#include "constants/battle_tower.h"
#include "constants/event_objects.h"
#include "constants/frontier_util.h"
#include "constants/maps.h"
#include "constants/region_flags.h"
#include "constants/sinnoh_ids.h"
#include "constants/trainers.h"

static void NextTowerOpponent(u32 mode, u32 battle)
{
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER);
    VarSet(VAR_FRONTIER_BATTLE_MODE, mode);
    gSaveBlock2Ptr->frontier.lvlMode = FRONTIER_LVL_50;
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = battle;
    TRAINER_BATTLE_PARAM.opponentA = 0;
    gSpecialVar_0x8004 = BATTLE_TOWER_FUNC_SET_OPPONENT;
    CallBattleTowerFunc();
}

TEST("Barry is the seventh single battle of the Battle Tower until he has battled the player")
{
    FlagSet(FLAG_HOENN_CHAMPION);
    FlagClear(FLAG_SINNOH_TOWER_BARRY_FOUGHT);
    VarSet(VAR_SINNOH_ACCESS, SINNOH_ACCESS_LOCKED);

    NextTowerOpponent(FRONTIER_MODE_SINGLES, 6);
    EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, FRONTIER_TRAINER_SINNOH_BARRY);
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_0), OBJ_EVENT_GFX_SINNOH_BARRY);

    NextTowerOpponent(FRONTIER_MODE_SINGLES, 5);
    EXPECT_NE(TRAINER_BATTLE_PARAM.opponentA, FRONTIER_TRAINER_SINNOH_BARRY);
    NextTowerOpponent(FRONTIER_MODE_DOUBLES, 6);
    EXPECT_NE(TRAINER_BATTLE_PARAM.opponentA, FRONTIER_TRAINER_SINNOH_BARRY);
    FlagClear(FLAG_HOENN_CHAMPION);
    NextTowerOpponent(FRONTIER_MODE_SINGLES, 6);
    EXPECT_NE(TRAINER_BATTLE_PARAM.opponentA, FRONTIER_TRAINER_SINNOH_BARRY);
    FlagSet(FLAG_HOENN_CHAMPION);
    FlagSet(FLAG_SINNOH_TOWER_BARRY_FOUGHT);
    NextTowerOpponent(FRONTIER_MODE_SINGLES, 6);
    EXPECT_NE(TRAINER_BATTLE_PARAM.opponentA, FRONTIER_TRAINER_SINNOH_BARRY);
}

TEST("Barry brings three different Pokemon at both levels of the Battle Tower")
{
    u32 level, i, j;

    PARAMETRIZE { level = FRONTIER_LVL_50; }
    PARAMETRIZE { level = FRONTIER_LVL_OPEN; }

    FlagSet(FLAG_HOENN_CHAMPION);
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 80, 1, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    NextTowerOpponent(FRONTIER_MODE_SINGLES, 6);
    gSaveBlock2Ptr->frontier.lvlMode = level;
    for (u32 round = 0; round < 20; round++)
    {
        FillFrontierTrainerParty(FRONTIER_PARTY_SIZE);
        for (i = 0; i < FRONTIER_PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
            EXPECT_NE(GetMonData(mon, MON_DATA_SPECIES), SPECIES_NONE);
            EXPECT_EQ(GetMonData(mon, MON_DATA_HP_IV), 12);
            for (j = 0; j < i; j++)
                EXPECT_NE(GetMonData(mon, MON_DATA_SPECIES), GetMonData(&gParties[B_TRAINER_OPPONENT_A][j], MON_DATA_SPECIES));
        }
    }
}

TEST("Sinnoh opens in two steps and World Transit waits for the second")
{
    VarSet(VAR_SINNOH_ACCESS, SINNOH_ACCESS_LOCKED);
    EXPECT(!RegionalTravel_IsOpeningComplete(REGION_SINNOH));
    VarSet(VAR_SINNOH_ACCESS, SINNOH_ACCESS_ISLAND);
    EXPECT(!RegionalTravel_IsOpeningComplete(REGION_SINNOH));
    VarSet(VAR_SINNOH_ACCESS, SINNOH_ACCESS_OPEN);
    EXPECT(RegionalTravel_IsOpeningComplete(REGION_SINNOH));
    // A value from the future is not a locked region.
    VarSet(VAR_SINNOH_ACCESS, SINNOH_ACCESS_OPEN + 5);
    EXPECT_EQ(Adventura_GetSinnohAccess(), SINNOH_ACCESS_OPEN);
}

TEST("The species caught for the island count from before the trip")
{
    u32 before = GetSinnohPokedexCount(FLAG_GET_CAUGHT);
    GetSetPokedexFlag(NATIONAL_DEX_STARLY, FLAG_SET_SEEN);
    GetSetPokedexFlag(NATIONAL_DEX_STARLY, FLAG_SET_CAUGHT);
    GetSetPokedexFlag(NATIONAL_DEX_WURMPLE, FLAG_SET_SEEN);
    GetSetPokedexFlag(NATIONAL_DEX_WURMPLE, FLAG_SET_CAUGHT);
    GetSetPokedexFlag(NATIONAL_DEX_CHIKORITA, FLAG_SET_SEEN);
    GetSetPokedexFlag(NATIONAL_DEX_CHIKORITA, FLAG_SET_CAUGHT);
    gSpecialVar_Result = 0;
    Adventura_ScrSinnohSpeciesCaught(NULL);
    EXPECT_EQ(gSpecialVar_Result, before + 2);
}

TEST("World Transit lands in Sandgem Town, and in Canalave City with Surf's badge")
{
    struct RegionalTravelRequest request = { .destination = REGION_SINNOH, .team = REGIONAL_TEAM_KEEP };
    struct RegionalTravelPreview preview;

    FlagSet(FLAG_HOENN_CHAMPION);
    FlagSet(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED);
    for (u32 i = 1; i <= HOENN_DEX_COUNT / 2; i++)
        GetSetPokedexFlag(HoennToNationalOrder(i), FLAG_SET_CAUGHT);
    SetCurrentRegion(REGION_HOENN);
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 1, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]); // without HP nobody may travel
    CalculatePlayerPartyCount();
    VarSet(VAR_SINNOH_ACCESS, SINNOH_ACCESS_ISLAND);
    EXPECT_EQ(RegionalTravel_Preview(&request, &preview), REGIONAL_TRAVEL_OPENING);

    VarSet(VAR_SINNOH_ACCESS, SINNOH_ACCESS_OPEN);
    EXPECT_EQ(RegionalTravel_Commit(&request), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(gCurrentRegion, REGION_SINNOH);
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapNum, MAP_NUM(MAP_SANDGEM_TOWN));
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapGroup, MAP_GROUP(MAP_SANDGEM_TOWN));

    SetCurrentRegion(REGION_HOENN);
    FlagSet(FLAG_SINNOH_BADGE(4));
    EXPECT_EQ(RegionalTravel_Commit(&request), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapNum, MAP_NUM(MAP_CANALAVE_CITY));
}

TEST("Sinnoh's last Center has its own record and leaves the other regions' alone")
{
    u16 center[3];
    u16 id = RegionalCenter_ForMap(MAP_GROUP(MAP_JUBILIFE_CITY_POKEMON_CENTER_1F), MAP_NUM(MAP_JUBILIFE_CITY_POKEMON_CENTER_1F));

    memcpy(center, gSaveBlock3Ptr->region.regionalTravel.center, sizeof(center));
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_JUBILIFE_CITY_POKEMON_CENTER_1F);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_JUBILIFE_CITY_POKEMON_CENTER_1F);
    RegionalTravel_RecordCenterEntry();
    EXPECT_EQ(VarGet(VAR_SINNOH_CENTER), id);
    EXPECT_EQ(memcmp(center, gSaveBlock3Ptr->region.regionalTravel.center, sizeof(center)), 0);
}
