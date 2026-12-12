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
