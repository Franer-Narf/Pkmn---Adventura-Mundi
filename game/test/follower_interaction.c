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

TEST("The six berries have equal gift weights and the same low resale value")
{
    static const enum Item berries[] = {
        ITEM_CHERI_BERRY, ITEM_CHESTO_BERRY, ITEM_PECHA_BERRY,
        ITEM_RAWST_BERRY, ITEM_ASPEAR_BERRY, ITEM_ORAN_BERRY,
    };
    u16 counts[ARRAY_COUNT(berries)] = {0};
    u32 gifts = 0;

    SetBagItemsPointers();
    SeedRng(0x5EED191);
    for (u32 sample = 0; sample < 8192; sample++)
    {
        Walk(128);
        enum Item item = Follower_TryGiveGift(191);
        if (item == ITEM_NONE)
            continue;
        EXPECT_EQ(IsFollowerBerry(item), TRUE);
        for (u32 i = 0; i < ARRAY_COUNT(berries); i++)
            if (item == berries[i])
                counts[i]++;
        EXPECT_EQ(RemoveBagItem(item, 1), TRUE);
        gifts++;
    }

    EXPECT_GE(gifts, 1090);
    EXPECT_LE(gifts, 1370);
    for (u32 i = 0; i < ARRAY_COUNT(berries); i++)
    {
        // More than four standard deviations around the conditional uniform mean.
        EXPECT_GE(counts[i], gifts / ARRAY_COUNT(berries) - 65);
        EXPECT_LE(counts[i], gifts / ARRAY_COUNT(berries) + 65);
        EXPECT_EQ(GetItemPrice(berries[i]), 20);
        EXPECT_EQ(GetItemSellPrice(berries[i]), 5);
    }
}
