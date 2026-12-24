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

TEST("A new game discards the previous account and opens an empty one")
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
    EXPECT_EQ(balance, 0);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, BANK_ACCOUNT_OPEN_BIT);
}

TEST("Battle earnings are cash and only overflow into the bank")
{
    u32 word, amount, wallet, expectedBank, expectedCash, saved, kept;
    enum BankEarnings expected;
    u32 open = BANK_ACCOUNT_OPEN_BIT;
    u32 optedOut = BANK_ACCOUNT_OPEN_BIT | BANK_AUTO_SAVE_DISABLED_BIT;
    PARAMETRIZE { word = open; amount = 101; wallet = 11; expectedBank = 0; expectedCash = 101; expected = BANK_EARNINGS_CASH; }
    PARAMETRIZE { word = open | MAX_BANK_BALANCE; amount = 101; wallet = 0; expectedBank = 0; expectedCash = 101; expected = BANK_EARNINGS_CASH; }
    PARAMETRIZE { word = open; amount = 0; wallet = 11; expectedBank = 0; expectedCash = 0; expected = BANK_EARNINGS_CASH; }
    PARAMETRIZE { word = open; amount = 101; wallet = MAX_MONEY - 101; expectedBank = 0; expectedCash = 101; expected = BANK_EARNINGS_CASH; }
    PARAMETRIZE { word = open | 19; amount = 101; wallet = MAX_MONEY - 1; expectedBank = 100; expectedCash = 1; expected = BANK_EARNINGS_SPLIT; }
    PARAMETRIZE { word = open | 19; amount = 101; wallet = MAX_MONEY; expectedBank = 101; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = optedOut | 19; amount = 101; wallet = MAX_MONEY; expectedBank = 101; expectedCash = 0; expected = BANK_EARNINGS_BANK; }
    PARAMETRIZE { word = open | (MAX_BANK_BALANCE - 3); amount = 101; wallet = MAX_MONEY - 2; expectedBank = 3; expectedCash = 2; expected = BANK_EARNINGS_SPLIT; }
    PARAMETRIZE { word = open | MAX_BANK_BALANCE; amount = 101; wallet = MAX_MONEY; expectedBank = 0; expectedCash = 0; expected = BANK_EARNINGS_CASH; }
    PARAMETRIZE { word = 1; amount = 101; wallet = MAX_MONEY - 1; expectedBank = 0; expectedCash = 1; expected = BANK_EARNINGS_CASH; }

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

TEST("Payments take the cash first and the rest from the bank")
{
    u32 word, wallet, cost, expectedWord, expectedCash;
    bool32 enough;
    u32 open = BANK_ACCOUNT_OPEN_BIT;
    PARAMETRIZE { word = open | 500; wallet = 300; cost = 0;    enough = TRUE;  expectedCash = 300; expectedWord = open | 500; }
    PARAMETRIZE { word = open | 500; wallet = 300; cost = 300;  enough = TRUE;  expectedCash = 0;   expectedWord = open | 500; }
    PARAMETRIZE { word = open | 500; wallet = 300; cost = 301;  enough = TRUE;  expectedCash = 0;   expectedWord = open | 499; }
    PARAMETRIZE { word = open | 500; wallet = 300; cost = 800;  enough = TRUE;  expectedCash = 0;   expectedWord = open; }
    PARAMETRIZE { word = open | 500; wallet = 0;   cost = 200;  enough = TRUE;  expectedCash = 0;   expectedWord = open | 300; }
    PARAMETRIZE { word = open | 500; wallet = 300; cost = 801;  enough = FALSE; expectedCash = 0;   expectedWord = open; }
    PARAMETRIZE { word = 0;          wallet = 300; cost = 301;  enough = FALSE; expectedCash = 0;   expectedWord = 0; }
    PARAMETRIZE { word = 1;          wallet = 300; cost = 200;  enough = TRUE;  expectedCash = 100; expectedWord = 1; }
    PARAMETRIZE { word = 1;          wallet = 300; cost = 301;  enough = FALSE; expectedCash = 0;   expectedWord = 1; }
    PARAMETRIZE { word = open | MAX_BANK_BALANCE; wallet = MAX_MONEY; cost = MAX_MONEY + MAX_BANK_BALANCE; enough = TRUE; expectedCash = 0; expectedWord = open; }

    ClearSav2();
    gSaveBlock2Ptr->encryptionKey = 0x10F632AA;
    SetMoney(&gSaveBlock1Ptr->money, wallet);
    gSaveBlock2Ptr->bankAccount = word;

    EXPECT_EQ(Bank_CanPay(cost), enough);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), wallet);
    Bank_Pay(cost);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), expectedCash);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, expectedWord);
}

TEST("Interest settles before payments and transfers")
{
    u32 balance;
    ClearSav2();
    SetMoney(&gSaveBlock1Ptr->money, 500);
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(1000));

    gSaveBlock2Ptr->playTimeMinutes = 30;
    EXPECT(Bank_CanPay(1520));
    Bank_Pay(903);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 617); // 1000 + 20 of interest - 403
    SetMoney(&gSaveBlock1Ptr->money, 500);
    gSaveBlock2Ptr->playTimeHours = 1;
    gSaveBlock2Ptr->playTimeMinutes = 0;
    EXPECT_EQ(Bank_Transfer(BANK_DEPOSIT, 4), BANK_TRANSFER_OK);
    EXPECT_EQ(Bank_Transfer(BANK_WITHDRAW, 2), BANK_TRANSFER_OK);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, 631); // 617 + 12 of interest + 4 - 2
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
