#include "global.h"
#include "follower_helper.h"
#include "item.h"
#include "random.h"
#include "test/test.h"
#include "constants/items.h"

static void Walk(u32 steps)
{
    while (steps--)
        Follower_CountGiftStep();
}

static bool32 IsFollowerBerry(enum Item item)
{
    return item == ITEM_CHERI_BERRY || item == ITEM_CHESTO_BERRY || item == ITEM_PECHA_BERRY
        || item == ITEM_RAWST_BERRY || item == ITEM_ASPEAR_BERRY || item == ITEM_ORAN_BERRY;
}

TEST("A single follower gift roll consumes its walking opportunity")
{
    SetBagItemsPointers();
    Walk(127);
    EXPECT_EQ(Follower_TryGiveGift(255), ITEM_NONE);
    Walk(1);
    SeedRng(7);
    enum Item item = Follower_TryGiveGift(255);
    if (item != ITEM_NONE)
        EXPECT_EQ(IsFollowerBerry(item), TRUE);
    EXPECT_EQ(Follower_TryGiveGift(255), ITEM_NONE);
    Walk(1024);
    item = Follower_TryGiveGift(255);
    if (item != ITEM_NONE)
        EXPECT_EQ(IsFollowerBerry(item), TRUE);
    EXPECT_EQ(Follower_TryGiveGift(255), ITEM_NONE);
}

TEST("Follower gift rates at both friendship thresholds match the walking odds")
{
    static const u16 friendships[] = {0, 80, 81, 170, 171, 255};
    static const u16 expected[] = {50, 50, 100, 100, 150, 150};

    SetBagItemsPointers();
    for (u32 band = 0; band < ARRAY_COUNT(friendships); band++)
    {
        u32 gifts = 0;
        SeedRng(0x5EED);
        for (u32 sample = 0; sample < 1000; sample++)
        {
            Walk(128);
            enum Item item = Follower_TryGiveGift(friendships[band]);
            if (item == ITEM_NONE)
                continue;
            EXPECT_EQ(IsFollowerBerry(item), TRUE);
            EXPECT_EQ(RemoveBagItem(item, 1), TRUE);
            gifts++;
        }
        // About four standard deviations at n=1000, with fixed seeds.
        u32 tolerance = band < 2 ? 28 : (band < 4 ? 38 : 46);
        EXPECT_GE(gifts, expected[band] - tolerance);
        EXPECT_LE(gifts, expected[band] + tolerance);
    }
}
