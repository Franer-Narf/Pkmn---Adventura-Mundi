#include "global.h"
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
