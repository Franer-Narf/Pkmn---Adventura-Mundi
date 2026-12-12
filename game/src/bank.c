#include "global.h"
#include "bank.h"
#include "string_util.h"

// A zero word is closed, including the zero-filled tail of older AMND sectors.
// Bit 31 marks an open account; the other bits hold the balance.
#define BANK_ACCOUNT_OPEN_BIT (1u << 31)

STATIC_ASSERT(MAX_BANK_BALANCE < BANK_ACCOUNT_OPEN_BIT, BankBalanceFitsInAccountWord);

enum BankAccountStatus Bank_GetAccount(u32 *balance)
{
    u32 word = gSaveBlock2Ptr->bankAccount;
    u32 amount = word & ~BANK_ACCOUNT_OPEN_BIT;

    if (word != 0 && (!(word & BANK_ACCOUNT_OPEN_BIT) || amount > MAX_BANK_BALANCE))
        return BANK_ACCOUNT_INVALID;

    if (balance != NULL)
        *balance = amount;
    return word == 0 ? BANK_ACCOUNT_CLOSED : BANK_ACCOUNT_OPEN;
}

bool32 Bank_OpenAccount(void)
{
    switch (Bank_GetAccount(NULL))
    {
    case BANK_ACCOUNT_OPEN:
        return TRUE;
    case BANK_ACCOUNT_CLOSED:
        gSaveBlock2Ptr->bankAccount = BANK_ACCOUNT_OPEN_BIT;
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 Bank_CanCredit(u32 amount)
{
    u32 balance;
    return Bank_GetAccount(&balance) == BANK_ACCOUNT_OPEN && amount <= MAX_BANK_BALANCE - balance;
}

bool32 Bank_CanDebit(u32 amount)
{
    u32 balance;
    return Bank_GetAccount(&balance) == BANK_ACCOUNT_OPEN && amount <= balance;
}

bool32 Bank_Credit(u32 amount)
{
    if (!Bank_CanCredit(amount))
        return FALSE;
    gSaveBlock2Ptr->bankAccount += amount;
    return TRUE;
}

bool32 Bank_Debit(u32 amount)
{
    if (!Bank_CanDebit(amount))
        return FALSE;
    gSaveBlock2Ptr->bankAccount -= amount;
    return TRUE;
}

bool32 Bank_FormatBalance(u8 *dest, u32 balance)
{
    if (balance > MAX_BANK_BALANCE)
        return FALSE;
    ConvertUIntToDecimalStringN(dest, balance, STR_CONV_MODE_LEFT_ALIGN, BANK_BALANCE_DIGITS);
    return TRUE;
}
