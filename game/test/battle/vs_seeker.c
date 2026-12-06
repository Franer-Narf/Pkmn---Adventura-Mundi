#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "item.h"
#include "random.h"
#include "test/test.h"
#include "vs_seeker.h"
#include "constants/region_flags.h"

TEST("The Vs. Seeker accepts half of independent requests")
{
    u32 pairs[4] = {0};

    SeedRng(0x4517);
    for (u32 i = 0; i < 8192; i++)
    {
        u32 first = RollVsSeekerResponse();
        u32 second = RollVsSeekerResponse();
        pairs[first * 2 + second]++;
    }
    for (u32 i = 0; i < ARRAY_COUNT(pairs); i++)
    {
        EXPECT_GE(pairs[i], 1808);
        EXPECT_LE(pairs[i], 2288);
    }
}

TEST("The Vs. Seeker saturates at 100 and keeps charge on map changes")
{
    EXPECT(AddBagItem(ITEM_VS_SEEKER, 1));
    InitVsSeekerCharge();
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematchStepCounter, 100);
    gSaveBlock1Ptr->trainerRematchStepCounter = 0;
    for (u32 i = 0; i < 99; i++)
        EXPECT(!UpdateVsSeekerStepCounter());
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematchStepCounter, 99);
    MapResetTrainerRematches(24, 43);
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematchStepCounter, 99);
    EXPECT(UpdateVsSeekerStepCounter());
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematchStepCounter, 100);
    EXPECT(!UpdateVsSeekerStepCounter());
    EXPECT_EQ(gSaveBlock1Ptr->trainerRematchStepCounter, 100);
    EXPECT(RemoveBagItem(ITEM_VS_SEEKER, 1));
}

TEST("The Vs. Seeker is unavailable throughout the three League circuits")
{
    static const u16 circuits[][2] = {
        {MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM, MAP_EVER_GRANDE_CITY_HALL5},
        {MAP_EVER_GRANDE_CITY_HALL_OF_FAME, MAP_EVER_GRANDE_CITY_HALL_OF_FAME},
        {MAP_JOHTO_POKEMON_LEAGUE_WILLS_ROOM, MAP_JOHTO_POKEMON_LEAGUE_HALL_OF_FAME},
        {MAP_POKEMON_LEAGUE_LORELEIS_ROOM, MAP_POKEMON_LEAGUE_HALL_OF_FAME},
    };
    s8 savedGroup = gSaveBlock1Ptr->location.mapGroup;
    s8 savedMap = gSaveBlock1Ptr->location.mapNum;

    for (u32 i = 0; i < ARRAY_COUNT(circuits); i++)
    {
        for (u32 map = circuits[i][0]; map <= circuits[i][1]; map++)
        {
            gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
            gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
            EXPECT(!IsValidLocationForVsSeeker());
        }
    }
    gSaveBlock1Ptr->location.mapGroup = savedGroup;
    gSaveBlock1Ptr->location.mapNum = savedMap;
}

TEST("The Vs. Seeker respects Kanto badge gates and repeats the last team")
{
    static const u16 teams[] = {
        TRAINER_YOUNGSTER_BEN, TRAINER_YOUNGSTER_BEN_2, TRAINER_YOUNGSTER_BEN_3, TRAINER_YOUNGSTER_BEN_4,
    };
    bool32 won[ARRAY_COUNT(teams)];
    bool32 badges[NUM_BADGES];
    bool32 champion = FlagGet(FLAG_KANTO_CHAMPION);
    for (u32 i = 0; i < ARRAY_COUNT(teams); i++)
    {
        won[i] = HasTrainerBeenFought(teams[i]);
        ClearTrainerFlag(teams[i]);
    }
    for (u32 i = 0; i < NUM_BADGES; i++)
    {
        badges[i] = HasBadge(REGION_KANTO, i);
        FlagClear(GetBadgeFlag(REGION_KANTO, i));
    }
    FlagClear(FLAG_KANTO_CHAMPION);

    SetTrainerFlag(teams[0]);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(teams[0]), teams[0]);
    for (u32 i = 0; i < NUM_BADGES - 1; i++)
        FlagSet(GetBadgeFlag(REGION_KANTO, i));
    for (u32 i = 1; i < ARRAY_COUNT(teams); i++)
    {
        EXPECT_EQ(GetRematchTrainerIdVSSeeker(teams[0]), teams[i]);
        VsSeekerRecordVariantDefeated(teams[i]);
    }
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(teams[0]), teams[3]);

    for (u32 i = 0; i < ARRAY_COUNT(teams); i++)
        if (!won[i]) ClearTrainerFlag(teams[i]);
    for (u32 i = 0; i < NUM_BADGES; i++)
    {
        if (badges[i]) FlagSet(GetBadgeFlag(REGION_KANTO, i));
        else FlagClear(GetBadgeFlag(REGION_KANTO, i));
    }
    if (champion) FlagSet(FLAG_KANTO_CHAMPION);
}
