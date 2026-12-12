#include <stdint.h>
#include "global.h"
#include "bank.h"
#include "load_save.h"
#include "money.h"
#include "string_util.h"
#include "test/test.h"

TEST("Bank starts closed and opens explicitly without touching cash")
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
