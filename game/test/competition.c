#include "global.h"
#include "competition.h"
#include "constants/region_flags.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "money.h"
#include "random.h"
#include "test/test.h"

static void Prepare(void)
{
    ClearSav1();
    ClearSav2();
    FlagSet(FLAG_HOENN_CHAMPION);
    FlagSet(FLAG_JOHTO_CHAMPION);
    FlagSet(FLAG_KANTO_CHAMPION);
}

static bool32 Contains(u16 value, const struct CompetitionMatch *match)
{
    return value == match->left || value == match->right;
}

static void WinBracket(u32 rounds)
{
    for (u32 i = 0; i < rounds; i++)
    {
        struct CompetitionBattle battle = {0};
        EXPECT(Competition_GetNextBattle(&battle));
        EXPECT_EQ(battle.round, i);
        EXPECT(Competition_RecordResult(&battle, TRUE));
        EXPECT(!Competition_RecordResult(&battle, TRUE));
    }
}

TEST("Competition replays unique slots and the same NPC results without using global RNG")
{
    enum CompetitionId id;
    u16 catalogCount;
    u32 seed;
    PARAMETRIZE { id = COMPETITION_HOENN; catalogCount = 7; seed = 0; }
    PARAMETRIZE { id = COMPETITION_HOENN; catalogCount = 500; seed = 123456; }
    PARAMETRIZE { id = COMPETITION_WORLD; catalogCount = 31; seed = 1; }
    PARAMETRIZE { id = COMPETITION_WORLD; catalogCount = 0xFFFE; seed = 0xFFFFFFFF; }

    struct CompetitionMatch bracket[16] = {0};
    struct CompetitionMatch replay[16] = {0};
    u32 rounds = id == COMPETITION_WORLD ? 5 : 3;
    Prepare();
    rng_value_t before = gRngValue;
    EXPECT_EQ(Competition_Start(id, 1, catalogCount, seed), COMPETITION_ENTRY_OK);
    EXPECT_EQ(Competition_GetRound(0, bracket), 1u << (rounds - 1));
    u32 playerCount = 0;
    for (u32 i = 0; i < (1u << (rounds - 1)); i++)
    {
        EXPECT(bracket[i].left != bracket[i].right);
        EXPECT(bracket[i].left < catalogCount || bracket[i].left == COMPETITION_PLAYER);
        EXPECT(bracket[i].right < catalogCount || bracket[i].right == COMPETITION_PLAYER);
        for (u32 j = 0; j < i; j++)
        {
            EXPECT(!Contains(bracket[i].left, &bracket[j]));
            EXPECT(!Contains(bracket[i].right, &bracket[j]));
        }
        if (Contains(COMPETITION_PLAYER, &bracket[i]))
        {
            playerCount++;
            EXPECT_EQ(bracket[i].winner, COMPETITION_UNDECIDED);
        }
        else
        {
            EXPECT(Contains(bracket[i].winner, &bracket[i]));
        }
    }
    EXPECT_EQ(playerCount, 1);
    WinBracket(rounds);
    EXPECT_EQ(Competition_GetStatus(), COMPETITION_WON);
    EXPECT_EQ(Competition_GetRound(rounds, replay), 0);
    EXPECT_EQ(Competition_GetRound(0, replay), 1u << (rounds - 1));
    for (u32 i = 0; i < (1u << (rounds - 1)); i++)
    {
        EXPECT_EQ(bracket[i].left, replay[i].left);
        EXPECT_EQ(bracket[i].right, replay[i].right);
        EXPECT_EQ(replay[i].winner, Contains(COMPETITION_PLAYER, &bracket[i])
            ? COMPETITION_PLAYER : bracket[i].winner);
    }
    EXPECT_EQ(Competition_GetRound(rounds - 1, replay), 1);
    EXPECT_EQ(replay[0].winner, COMPETITION_PLAYER);
    EXPECT_EQ(memcmp(&before, &gRngValue, sizeof(before)), 0);
}

TEST("Competition admission is read-only, needs the right leagues and rejects short catalogs")
{
    Prepare();
    FlagClear(FLAG_JOHTO_CHAMPION);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_JOHTO), COMPETITION_ENTRY_LOCKED);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_WORLD), COMPETITION_ENTRY_LOCKED);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_KANTO), COMPETITION_ENTRY_OK);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_COUNT), COMPETITION_ENTRY_INVALID);
    EXPECT_EQ(Competition_Start(COMPETITION_HOENN, 1, 6, 12), COMPETITION_ENTRY_INVALID);
    EXPECT_EQ(Competition_Start(COMPETITION_HOENN, 0, 7, 12), COMPETITION_ENTRY_INVALID);
    EXPECT_EQ(Competition_Start(COMPETITION_HOENN, 1, 0xFFFF, 12), COMPETITION_ENTRY_INVALID);
    FlagSet(FLAG_JOHTO_CHAMPION);
    EXPECT_EQ(Competition_Start(COMPETITION_WORLD, 1, 30, 12), COMPETITION_ENTRY_INVALID);
    const struct CompetitionSave empty = {0};
    EXPECT_EQ(memcmp(&gSaveBlock2Ptr->competition, &empty, sizeof(empty)), 0);
}

TEST("Competition consumes attempts independently and resumes across a virtual day boundary")
{
    struct CompetitionBattle current = {0}, stale = {0};
    struct CompetitionMatch final[16];
    Prepare();
    gSaveBlock2Ptr->playTimeMinutes = 29;
    EXPECT_EQ(Competition_Start(COMPETITION_HOENN, 2, 10, 123), COMPETITION_ENTRY_OK);
    EXPECT(Competition_GetNextBattle(&stale));
    EXPECT(stale.day == 0);
    EXPECT(Competition_RecordResult(&stale, TRUE));
    gSaveBlock2Ptr->playTimeMinutes = 30;
    EXPECT_EQ(Competition_CanEnter(COMPETITION_JOHTO), COMPETITION_ENTRY_ACTIVE);
    EXPECT(Competition_GetNextBattle(&current));
    EXPECT(current.day == 0);
    EXPECT_EQ(current.round, 1);
    EXPECT(!Competition_RecordResult(&stale, FALSE));
    EXPECT(Competition_RecordResult(&current, FALSE));
    EXPECT_EQ(Competition_GetStatus(), COMPETITION_LOST);
    EXPECT_EQ(Competition_GetRound(2, final), 1);
    EXPECT(final[0].winner != COMPETITION_PLAYER && Contains(final[0].winner, &final[0]));
    EXPECT_EQ(Competition_Start(COMPETITION_HOENN, 2, 10, 123), COMPETITION_ENTRY_OK);
    EXPECT(Competition_GetNextBattle(&current));
    EXPECT(current.day == 1);
    EXPECT(!Competition_RecordResult(&stale, TRUE));
    EXPECT(Competition_RecordResult(&current, FALSE));
    EXPECT_EQ(Competition_CanEnter(COMPETITION_HOENN), COMPETITION_ENTRY_USED);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_JOHTO), COMPETITION_ENTRY_OK);
    gSaveBlock2Ptr->playTimeMinutes = 29;
    EXPECT_EQ(Competition_CanEnter(COMPETITION_JOHTO), COMPETITION_ENTRY_USED);
}

TEST("Sinnoh uses its own league, daily bit and regional prize independently of World")
{
    u32 balance;
    Prepare();
    EXPECT_EQ(Competition_CanEnter(COMPETITION_SINNOH), COMPETITION_ENTRY_LOCKED);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_WORLD), COMPETITION_ENTRY_OK);
    FlagClear(FLAG_KANTO_CHAMPION);
    FlagSet(FLAG_SINNOH_CHAMPION);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_WORLD), COMPETITION_ENTRY_LOCKED);
    EXPECT_EQ(Competition_Start(COMPETITION_SINNOH, 0x105, 13, 17), COMPETITION_ENTRY_OK);
    WinBracket(3);
    EXPECT_EQ(gSaveBlock2Ptr->competition.attemptedMask, 16);
    EXPECT_EQ(gSaveBlock2Ptr->competition.pendingPrizeMask, 16);
    EXPECT(!FlagGet(FLAG_WORLD_CHAMPION));
    EXPECT(Bank_OpenAccount());
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_SINNOH), BANK_PRIZE_CREDITED);
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_SINNOH), BANK_PRIZE_INVALID);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 10000000);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_SINNOH), COMPETITION_ENTRY_USED);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_HOENN), COMPETITION_ENTRY_OK);
}

TEST("Competition retains independent prize rights and only pays the full amount once")
{
    u32 bank;
    Prepare();
    SetMoney(&gSaveBlock1Ptr->money, 1234);
    EXPECT_EQ(Competition_Start(COMPETITION_HOENN, 1, 7, 15), COMPETITION_ENTRY_OK);
    WinBracket(3);
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_HOENN), BANK_PRIZE_PENDING_ACCOUNT);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_HOENN), COMPETITION_ENTRY_PENDING);
    EXPECT(Bank_OpenAccount());
    EXPECT(Bank_Credit(MAX_BANK_BALANCE));
    EXPECT_EQ(Competition_Start(COMPETITION_WORLD, 2, 31, 17), COMPETITION_ENTRY_OK);
    WinBracket(5);
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_WORLD), BANK_PRIZE_PENDING_CAPACITY);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_WORLD), COMPETITION_ENTRY_PENDING);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_KANTO), COMPETITION_ENTRY_OK);
    EXPECT(FlagGet(FLAG_WORLD_CHAMPION));
    EXPECT_EQ(gSaveBlock2Ptr->frontier.battlePoints, 1);
    EXPECT_EQ(gSaveBlock2Ptr->frontier.domeWinStreaks[0][0], 0);
    EXPECT(Bank_Debit(40000000));
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_HOENN), BANK_PRIZE_CREDITED);
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_HOENN), BANK_PRIZE_INVALID);
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_WORLD), BANK_PRIZE_CREDITED);
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_WORLD), BANK_PRIZE_INVALID);
    EXPECT_EQ(Bank_GetAccount(&bank), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(bank, MAX_BANK_BALANCE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1234);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_WORLD), COMPETITION_ENTRY_USED);
}

TEST("Competition keeps earned world caps if the bag cannot accept them")
{
    Prepare();
    gSaveBlock2Ptr->encryptionKey = 0;
    SetBagItemsPointers();
    VarSet(VAR_WORLD_CHAMPIONSHIP_PRIZES, 10);
    u32 pocket = gItemsInfo[ITEM_PP_MAX].pocket;
    // Fill the pocket with other items so AddBagItem cannot merge a stack.
    for (u32 i = 0; i < gBagPockets[pocket].capacity; i++)
    {
        gBagPockets[pocket].itemSlots[i].itemId = ITEM_BOTTLE_CAP;
        gBagPockets[pocket].itemSlots[i].quantity = 1;
    }
    EXPECT_EQ(Competition_Start(COMPETITION_WORLD, 1, 31, 0), COMPETITION_ENTRY_OK);
    WinBracket(5);
    EXPECT_EQ(VarGet(VAR_WORLD_CHAMPIONSHIP_PRIZES), 11);
    EXPECT(!Competition_ClaimWorldCap());
    gBagPockets[pocket].itemSlots[0].itemId = ITEM_NONE;
    gBagPockets[pocket].itemSlots[0].quantity = 0;
    EXPECT(Competition_ClaimWorldCap());
    EXPECT_EQ(VarGet(VAR_WORLD_CHAMPIONSHIP_PRIZES), 10);
    EXPECT(CheckBagHasItem(ITEM_PP_MAX, 1));
}

TEST("Competition keeps a Cap when the original pending ledger fills after entry")
{
    struct CompetitionSave *save = &gSaveBlock2Ptr->competition;
    Prepare();
    SetBagItemsPointers();
    struct BagPocket *pocket = &gBagPockets[POCKET_ITEMS];
    for (u32 slot = 0; slot < pocket->capacity; slot++)
        pocket->itemSlots[slot] = (struct ItemSlot){ITEM_BOTTLE_CAP, 1};

    VarSet(VAR_WORLD_CHAMPIONSHIP_PRIZES, 0xFFFE);
    EXPECT_EQ(Competition_Start(COMPETITION_WORLD, 1, 31, 0), COMPETITION_ENTRY_OK);
    VarSet(VAR_WORLD_CHAMPIONSHIP_PRIZES, 0xFFFF);
    WinBracket(5);
    EXPECT_EQ(VarGet(VAR_WORLD_CHAMPIONSHIP_PRIZES), 0xFFFF);
    EXPECT_EQ(save->extraWorldCaps, 1);
    EXPECT(!Competition_ClaimWorldCap());
    pocket->itemSlots[0] = (struct ItemSlot){0};
    EXPECT(Competition_ClaimWorldCap());
    EXPECT_EQ(save->extraWorldCaps, 0);
    EXPECT_EQ(VarGet(VAR_WORLD_CHAMPIONSHIP_PRIZES), 0xFFFF);
}

TEST("Competition settles interest before automatic payment and preserves the full virtual day")
{
    struct CompetitionBattle battle = {0};
    u32 balance;

    Prepare();
    gSaveBlock2Ptr->adventuraTime.rollovers = 6000000;
    EXPECT(Bank_OpenAccount());
    EXPECT(Bank_Credit(10000));
    EXPECT_EQ(Competition_Start(COMPETITION_HOENN, 80, 19, 42), COMPETITION_ENTRY_OK);
    EXPECT(Competition_GetNextBattle(&battle));
    EXPECT(battle.day > (1ull << 32));
    gSaveBlock2Ptr->playTimeMinutes = 30;
    WinBracket(3);
    EXPECT(!Competition_HasPendingPrize(COMPETITION_HOENN));
    EXPECT_EQ(Competition_ClaimPrize(COMPETITION_HOENN), BANK_PRIZE_INVALID);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 10010200);
    EXPECT_EQ(Competition_CanEnter(COMPETITION_HOENN), COMPETITION_ENTRY_OK);
}
