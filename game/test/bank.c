#include <stdint.h>
#include "global.h"
#include "bank.h"
#include "load_save.h"
#include "money.h"
#include "string_util.h"
#include "test/test.h"

TEST("A closed account opens empty without touching cash")
{
    u32 balance = MAX_BANK_BALANCE;

    ClearSav2();
    gSaveBlock2Ptr->encryptionKey = 0x12345678;
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY);

    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_CLOSED);
    EXPECT_EQ(balance, 0);
    EXPECT(!Bank_CanCredit(0));
    EXPECT(!Bank_CanDebit(0));
    EXPECT(!Bank_Credit(50000000));
    EXPECT(!Bank_Debit(1));
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, 0);

    EXPECT(Bank_OpenAccount());
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 0);
    EXPECT(Bank_Credit(50000000));
    EXPECT(Bank_OpenAccount());
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 50000000);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 999999);
}

TEST("Bank validates whole credits and debits across all monetary boundaries")
{
    u32 balance, amount;
    PARAMETRIZE { amount = 0; }
    PARAMETRIZE { amount = 1; }
    PARAMETRIZE { amount = 999999; }
    PARAMETRIZE { amount = 1000000; }
    PARAMETRIZE { amount = 10000000; }
    PARAMETRIZE { amount = 20000000; }
    PARAMETRIZE { amount = 50000000; }
    PARAMETRIZE { amount = 100000000; }
    PARAMETRIZE { amount = 999999998; }
    PARAMETRIZE { amount = 999999999; }
    PARAMETRIZE { amount = 1000000000; }
    PARAMETRIZE { amount = UINT32_MAX; }

    ClearSav2();
    ASSUME(Bank_OpenAccount());
    EXPECT_EQ(Bank_CanDebit(amount), amount == 0);
    EXPECT_EQ(Bank_Debit(amount), amount == 0);
    EXPECT_EQ(Bank_CanCredit(amount), amount <= MAX_BANK_BALANCE);
    EXPECT_EQ(Bank_Credit(amount), amount <= MAX_BANK_BALANCE);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    if (amount <= MAX_BANK_BALANCE)
    {
        EXPECT_EQ(balance, amount);
        EXPECT(Bank_CanDebit(amount));
        EXPECT(Bank_Debit(amount));
    }
    else
    {
        EXPECT_EQ(balance, 0);
    }
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 0);
}

TEST("Bank rejects overflow and overspending at a nonzero balance")
{
    u32 balance;
    ClearSav2();
    ASSUME(Bank_OpenAccount());

    EXPECT(Bank_Credit(999999));
    EXPECT(Bank_Credit(1));
    EXPECT(Bank_Credit(99000000));
    EXPECT(Bank_Credit(899999998));
    EXPECT(Bank_Credit(1));
    EXPECT(!Bank_CanCredit(1));
    EXPECT(!Bank_Credit(1));
    EXPECT(!Bank_Credit(UINT32_MAX));
    EXPECT(!Bank_CanDebit(1000000000));
    EXPECT(!Bank_Debit(1000000000));
    EXPECT(!Bank_Debit(UINT32_MAX));
    EXPECT(Bank_Credit(0));
    EXPECT(Bank_Debit(0));
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, MAX_BANK_BALANCE);
    EXPECT(Bank_Debit(50000000));
    EXPECT(Bank_Debit(50000000));
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 899999999);
}

TEST("Bank preserves invalid account words and refuses all operations")
{
    u32 word, balance = 27;
    PARAMETRIZE { word = 1; }
    PARAMETRIZE { word = BANK_AUTO_SAVE_DISABLED_BIT; }
    PARAMETRIZE { word = 0x80000000u | (MAX_BANK_BALANCE + 1); }
    PARAMETRIZE { word = UINT32_MAX; }

    gSaveBlock2Ptr->bankAccount = word;
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_INVALID);
    EXPECT_EQ(balance, 27);
    EXPECT(!Bank_OpenAccount());
    EXPECT(!Bank_CanCredit(0));
    EXPECT(!Bank_CanDebit(0));
    EXPECT(!Bank_Credit(1));
    EXPECT(!Bank_Debit(1));
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, word);
}

TEST("A new game discards the previous account and starts with the money in the bank")
{
    u32 word, balance;
    PARAMETRIZE { word = 0; }
    PARAMETRIZE { word = BANK_ACCOUNT_OPEN_BIT | 75000000; }
    PARAMETRIZE { word = UINT32_MAX; }

    ClearSav2();
    gSaveBlock2Ptr->bankAccount = word;
    gSaveBlock2Ptr->bankInterestDay.low = 5000;
    Bank_StartNewGame();
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 3000);

    gSaveBlock2Ptr->playTimeMinutes = 30;
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 3060);
}

TEST("Battle earnings go whole to the bank and only overflow into the wallet")
{
    u32 word, amount, wallet, expectedBank, expectedCash, saved, kept;
    enum BankEarnings expected;
    u32 open = BANK_ACCOUNT_OPEN_BIT;
    u32 optedOut = BANK_ACCOUNT_OPEN_BIT | BANK_AUTO_SAVE_DISABLED_BIT;
    PARAMETRIZE { word = open; amount = 101; wallet = 11; expectedBank = 101; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = open | 19; amount = 1; wallet = 0; expectedBank = 1; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = optedOut | 19; amount = 101; wallet = 11; expectedBank = 101; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = open; amount = 0; wallet = 11; expectedBank = 0; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = open; amount = 101; wallet = MAX_MONEY; expectedBank = 101; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = open | (MAX_BANK_BALANCE - 101); amount = 101; wallet = 0; expectedBank = 101; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = open | (MAX_BANK_BALANCE - 1); amount = 101; wallet = 0; expectedBank = 1; expectedCash = 100; expected = BANK_EARNINGS_SPLIT; }
    PARAMETRIZE { word = open | MAX_BANK_BALANCE; amount = 101; wallet = 0; expectedBank = 0; expectedCash = 101; expected = BANK_EARNINGS_SPLIT; }
    PARAMETRIZE { word = open | (MAX_BANK_BALANCE - 3); amount = 101; wallet = MAX_MONEY - 2; expectedBank = 3; expectedCash = 2; expected = BANK_EARNINGS_SPLIT; }
    PARAMETRIZE { word = 1; amount = 101; wallet = 11; expectedBank = 0; expectedCash = 101; expected = BANK_EARNINGS_CASH; }

    ClearSav2();
    gSaveBlock2Ptr->encryptionKey = 0x10F632AA;
    SetMoney(&gSaveBlock1Ptr->money, wallet);
    gSaveBlock2Ptr->bankAccount = word;

    EXPECT_EQ(Bank_CreditEarnings(amount, &kept, &saved), expected);
    EXPECT_EQ(saved, expectedBank);
    EXPECT_EQ(kept, expectedCash);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, word + expectedBank);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), wallet + expectedCash);
}

TEST("Interest settles before battle earnings and transfers")
{
    u32 cash, saved, balance;
    ClearSav2();
    SetMoney(&gSaveBlock1Ptr->money, 500);
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(1000));

    gSaveBlock2Ptr->playTimeMinutes = 30;
    EXPECT_EQ(Bank_CreditEarnings(403, &cash, &saved), BANK_EARNINGS_BANK);
    EXPECT_EQ(cash, 0);
    EXPECT_EQ(saved, 403);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 1423);
    gSaveBlock2Ptr->playTimeHours = 1;
    gSaveBlock2Ptr->playTimeMinutes = 0;
    EXPECT_EQ(Bank_Transfer(BANK_DEPOSIT, 4), BANK_TRANSFER_OK);
    EXPECT_EQ(Bank_Transfer(BANK_WITHDRAW, 2), BANK_TRANSFER_OK);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 1453); // 1423 + 28 of interest + 4 - 2
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 498);
}

TEST("Championship prizes stay pending until the entire award fits after interest")
{
    enum BankChampionship championship;
    u32 prize, balance;
    PARAMETRIZE { championship = BANK_CHAMPIONSHIP_REGIONAL; prize = 10000000; }
    PARAMETRIZE { championship = BANK_CHAMPIONSHIP_WORLD; prize = 30000000; }

    ClearSav2();
    SetMoney(&gSaveBlock1Ptr->money, 123);
    EXPECT_EQ(Bank_TryCreditChampionshipPrize(championship), BANK_PRIZE_PENDING_ACCOUNT);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, 0);
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(MAX_BANK_BALANCE - prize));
    EXPECT_EQ(Bank_TryCreditChampionshipPrize((enum BankChampionship)2), BANK_PRIZE_INVALID);

    gSaveBlock2Ptr->playTimeMinutes = 30;
    EXPECT_EQ(Bank_TryCreditChampionshipPrize(championship), BANK_PRIZE_PENDING_CAPACITY);
    u32 interest = (MAX_BANK_BALANCE - prize) / 50;
    u32 credited = min(MAX_BANK_BALANCE, MAX_BANK_BALANCE - prize + interest);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, credited);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 123);

    // The test caller retains the entitlement after both rejections.
    ASSUME(Bank_Debit(credited - (MAX_BANK_BALANCE - prize)));
    EXPECT_EQ(Bank_TryCreditChampionshipPrize(championship), BANK_PRIZE_CREDITED);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 123);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, MAX_BANK_BALANCE);
    EXPECT_EQ(Bank_TryCreditChampionshipPrize(championship), BANK_PRIZE_PENDING_CAPACITY);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, BANK_ACCOUNT_OPEN_BIT | MAX_BANK_BALANCE);
}

TEST("Bank formats nine decimal digits with the engine converter")
{
    u8 output[BANK_BALANCE_DIGITS + 2];
    output[BANK_BALANCE_DIGITS + 1] = 123;
    EXPECT(Bank_FormatBalance(output, 0));
    EXPECT_EQ(StringCompare(output, COMPOUND_STRING("0")), 0);
    EXPECT(Bank_FormatBalance(output, 999999));
    EXPECT_EQ(StringCompare(output, COMPOUND_STRING("999999")), 0);
    EXPECT(Bank_FormatBalance(output, 50000000));
    EXPECT_EQ(StringCompare(output, COMPOUND_STRING("50000000")), 0);
    EXPECT(Bank_FormatBalance(output, 100000000));
    EXPECT_EQ(StringCompare(output, COMPOUND_STRING("100000000")), 0);
    EXPECT(Bank_FormatBalance(output, MAX_BANK_BALANCE));
    EXPECT_EQ(StringCompare(output, COMPOUND_STRING("999999999")), 0);
    EXPECT_EQ(output[BANK_BALANCE_DIGITS + 1], 123);
    EXPECT(!Bank_FormatBalance(output, 1000000000));
    EXPECT(!Bank_FormatBalance(output, UINT32_MAX));
    EXPECT_EQ(StringCompare(output, COMPOUND_STRING("999999999")), 0);
}

TEST("Bank transfers reject stale or excessive amounts without touching either end")
{
    enum BankTransfer direction;
    u32 cash, balance, amount, limit, expectedLimit;
    enum BankTransferResult expected, expectedLimitResult;
    PARAMETRIZE { direction = BANK_DEPOSIT; cash = 0; balance = 75000000; amount = 1; expectedLimit = 0; expected = BANK_TRANSFER_NO_FUNDS; }
    PARAMETRIZE { direction = BANK_WITHDRAW; cash = 200; balance = 0; amount = 1; expectedLimit = 0; expected = BANK_TRANSFER_NO_FUNDS; }
    PARAMETRIZE { direction = BANK_DEPOSIT; cash = 999999; balance = MAX_BANK_BALANCE; amount = 1; expectedLimit = 0; expected = BANK_TRANSFER_DEST_FULL; }
    PARAMETRIZE { direction = BANK_WITHDRAW; cash = MAX_MONEY; balance = 1; amount = 1; expectedLimit = 0; expected = BANK_TRANSFER_DEST_FULL; }
    PARAMETRIZE { direction = BANK_DEPOSIT; cash = 3; balance = 100000000; amount = 4; expectedLimit = 3; expected = BANK_TRANSFER_INVALID_AMOUNT; }
    PARAMETRIZE { direction = BANK_WITHDRAW; cash = 1; balance = 3; amount = 4; expectedLimit = 3; expected = BANK_TRANSFER_INVALID_AMOUNT; }
    PARAMETRIZE { direction = BANK_WITHDRAW; cash = MAX_MONEY - 1; balance = MAX_BANK_BALANCE; amount = UINT32_MAX; expectedLimit = 1; expected = BANK_TRANSFER_INVALID_AMOUNT; }
    PARAMETRIZE { direction = BANK_DEPOSIT; cash = MAX_MONEY; balance = MAX_BANK_BALANCE - 1; amount = 2; expectedLimit = 1; expected = BANK_TRANSFER_INVALID_AMOUNT; }
    PARAMETRIZE { direction = BANK_DEPOSIT; cash = 2; balance = 5; amount = 0; expectedLimit = 2; expected = BANK_TRANSFER_INVALID_AMOUNT; }

    ClearSav2();
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(balance));
    gSaveBlock2Ptr->encryptionKey = 0x10F632AA;
    SetMoney(&gSaveBlock1Ptr->money, cash);
    expectedLimitResult = expected == BANK_TRANSFER_INVALID_AMOUNT ? BANK_TRANSFER_OK : expected;

    EXPECT_EQ(Bank_GetTransferLimit(direction, &limit), expectedLimitResult);
    EXPECT_EQ(limit, expectedLimit);
    EXPECT_EQ(Bank_Transfer(direction, amount), expected);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), cash);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, 0x80000000u | balance);
}

TEST("Bank transfers conserve the total at both monetary caps")
{
    u32 balance, limit;
    u32 *wallet = &gSaveBlock1Ptr->money;
    ClearSav2();
    SetMoney(wallet, 999999);
    EXPECT_EQ(Bank_Transfer(BANK_DEPOSIT, 1), BANK_TRANSFER_UNAVAILABLE);
    gSaveBlock2Ptr->bankAccount = UINT32_MAX;
    EXPECT_EQ(Bank_Transfer(BANK_WITHDRAW, 1), BANK_TRANSFER_UNAVAILABLE);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, UINT32_MAX);
    EXPECT_EQ(GetMoney(wallet), 999999);

    ClearSav2();
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(MAX_BANK_BALANCE - 1));
    EXPECT_EQ(Bank_GetTransferLimit(BANK_DEPOSIT, &limit), BANK_TRANSFER_OK);
    EXPECT_EQ(limit, 1);
    EXPECT_EQ(Bank_Transfer(BANK_DEPOSIT, 1), BANK_TRANSFER_OK);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, MAX_BANK_BALANCE);
    EXPECT_EQ(GetMoney(wallet), 999998);

    EXPECT_EQ(Bank_Transfer(BANK_WITHDRAW, 1), BANK_TRANSFER_OK);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, MAX_BANK_BALANCE - 1);
    EXPECT_EQ(GetMoney(wallet), MAX_MONEY);
    EXPECT_EQ(Bank_Transfer(BANK_DEPOSIT, MAX_MONEY), BANK_TRANSFER_INVALID_AMOUNT);
    EXPECT_EQ(GetMoney(wallet) + balance, 1000999997u);
}

TEST("Bank transfers a full wallet and later withdraws its maximum")
{
    u32 balance;
    u32 *wallet = &gSaveBlock1Ptr->money;
    ClearSav2();
    gSaveBlock2Ptr->encryptionKey = 0xA148FBCC;
    SetMoney(wallet, MAX_MONEY);
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(75000000));

    EXPECT_EQ(Bank_Transfer(BANK_DEPOSIT, MAX_MONEY), BANK_TRANSFER_OK);
    EXPECT_EQ(GetMoney(wallet), 0);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 75999999);
    EXPECT_EQ(Bank_Transfer(BANK_WITHDRAW, MAX_MONEY), BANK_TRANSFER_OK);
    EXPECT_EQ(GetMoney(wallet), MAX_MONEY);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 75000000);
}
