#include "global.h"
#include "bank.h"
#include "event_data.h"
#include "money.h"
#include "private_island.h"
#include "constants/flags.h"
#include "constants/region_flags.h"
#include "test/test.h"

TEST("Private Island rejects purchases without changing the bank, cash or ownership")
{
    u32 bank;
    bool32 champion, owned;
    u16 result;

    PARAMETRIZE { bank = 0x80000000u | PRIVATE_ISLAND_PRICE; champion = FALSE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_LEAGUE_NEEDED; }
    PARAMETRIZE { bank = 0x80000000u | PRIVATE_ISLAND_PRICE; champion = FALSE; owned = TRUE; result = PRIVATE_ISLAND_PURCHASE_LEAGUE_NEEDED; }
    PARAMETRIZE { bank = 0; champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_BANK_CLOSED; }
    PARAMETRIZE { bank = 1; champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_BANK_INVALID; }
    PARAMETRIZE { bank = 0xFFFFFFFFu; champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_BANK_INVALID; }
    PARAMETRIZE { bank = 0x80000000u | (PRIVATE_ISLAND_PRICE - 1); champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_NO_FUNDS; }
    PARAMETRIZE { bank = 0x80000000u | PRIVATE_ISLAND_PRICE; champion = TRUE; owned = TRUE; result = PRIVATE_ISLAND_PURCHASE_OWNED; }

    if (champion)
        FlagSet(FLAG_HOENN_CHAMPION);
    else
        FlagClear(FLAG_HOENN_CHAMPION);
    if (owned)
        FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    else
        FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);

    gSaveBlock2Ptr->bankAccount = bank;
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY);
    EXPECT_EQ(PrivateIsland_CanTravel(), champion && owned);
    EXPECT_EQ(PrivateIsland_TryPurchase(), result);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, bank);
    EXPECT_EQ(FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED), owned);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), MAX_MONEY);
}

TEST("Private Island charges the bank exactly once without an international permit")
{
    u32 funds, balance;
    PARAMETRIZE { funds = PRIVATE_ISLAND_PRICE; }
    PARAMETRIZE { funds = PRIVATE_ISLAND_PRICE + 1; }
    PARAMETRIZE { funds = MAX_BANK_BALANCE; }

    FlagSet(FLAG_HOENN_CHAMPION);
    FlagClear(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED);
    FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    gSaveBlock2Ptr->bankAccount = 0;
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(funds));
    SetMoney(&gSaveBlock1Ptr->money, 12345);

    EXPECT(!PrivateIsland_CanTravel());
    EXPECT_EQ(PrivateIsland_TryPurchase(), PRIVATE_ISLAND_PURCHASE_COMPLETE);
    EXPECT(PrivateIsland_CanTravel());
    EXPECT_EQ(PrivateIsland_TryPurchase(), PRIVATE_ISLAND_PURCHASE_OWNED);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, funds - PRIVATE_ISLAND_PRICE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 12345);
    EXPECT(!FlagGet(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED));
}
