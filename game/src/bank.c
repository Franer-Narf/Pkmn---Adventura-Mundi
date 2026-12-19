#include "global.h"
#include "bank.h"
#include "money.h"
#include "play_time.h"
#include "string_util.h"

// A zero word is closed, including the zero-filled tail of older AMND sectors.
// Bit 31 opens the account. Bit 30 opts out of auto-save, so old accounts
// with valid balances start enabled. The low 30 bits hold the balance.
#define BANK_INTEREST_DIVISOR 50u // floor(2% of the balance)
#define BANK_AUTO_SAVE_DIVISOR 4u

STATIC_ASSERT(MAX_BANK_BALANCE <= BANK_BALANCE_MASK, BankBalanceFitsInAccountWord);
STATIC_ASSERT(MAX_BANK_BALANCE <= UINT32_MAX - MAX_BANK_BALANCE / BANK_INTEREST_DIVISOR, BankInterestFitsInWord);

static void SetBalance(u32 balance)
{
    gSaveBlock2Ptr->bankAccount = (gSaveBlock2Ptr->bankAccount & ~BANK_BALANCE_MASK) | balance;
}

static void SetInterestDay(u64 encodedDay)
{
    gSaveBlock2Ptr->bankInterestDay.low = (u32)encodedDay;
    gSaveBlock2Ptr->bankInterestDay.high = encodedDay >> 32;
}

static u32 SettleInterest(u32 amount)
{
    u64 today = AdventuraTime_GetDay() + 1;
    u64 lastDay = ((u64)gSaveBlock2Ptr->bankInterestDay.high << 32)
               | gSaveBlock2Ptr->bankInterestDay.low;

    if (today <= lastDay)
        return amount;

    // Previous v16 writers zeroed these eight bytes. Anchor old balances at
    // the current played day, without applying interest for earlier days.
    if (lastDay != 0)
    {
        u64 remaining = today - lastDay;

        // Below 50 the rounded interest is always zero. From 50, even the
        // slowest increasing balance reaches the cap in 878 daily steps.
        while (remaining != 0 && amount >= BANK_INTEREST_DIVISOR && amount < MAX_BANK_BALANCE)
        {
            amount = min(MAX_BANK_BALANCE, amount + amount / BANK_INTEREST_DIVISOR);
            remaining--;
        }
        SetBalance(amount);
    }

    SetInterestDay(today);
    return amount;
}

enum BankAccountStatus Bank_GetAccount(u32 *balance)
{
    u32 word = gSaveBlock2Ptr->bankAccount;
    u32 amount = word & BANK_BALANCE_MASK;

    if (word != 0 && (!(word & BANK_ACCOUNT_OPEN_BIT) || amount > MAX_BANK_BALANCE))
        return BANK_ACCOUNT_INVALID;

    if (word != 0)
        amount = SettleInterest(amount);

    if (balance != NULL)
        *balance = amount;
    return word == 0 ? BANK_ACCOUNT_CLOSED : BANK_ACCOUNT_OPEN;
}

void Bank_UpdateInterest(void)
{
    Bank_GetAccount(NULL);
}

bool32 Bank_OpenAccount(void)
{
    switch (Bank_GetAccount(NULL))
    {
    case BANK_ACCOUNT_OPEN:
        return TRUE;
    case BANK_ACCOUNT_CLOSED:
        gSaveBlock2Ptr->bankAccount = BANK_ACCOUNT_OPEN_BIT;
        SetInterestDay(AdventuraTime_GetDay() + 1);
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
    u32 balance;
    if (Bank_GetAccount(&balance) != BANK_ACCOUNT_OPEN || amount > MAX_BANK_BALANCE - balance)
        return FALSE;
    SetBalance(balance + amount);
    return TRUE;
}

bool32 Bank_Debit(u32 amount)
{
    u32 balance;
    if (Bank_GetAccount(&balance) != BANK_ACCOUNT_OPEN || amount > balance)
        return FALSE;
    SetBalance(balance - amount);
    return TRUE;
}

static bool32 AutoSaveEnabled(void)
{
    return !(gSaveBlock2Ptr->bankAccount & BANK_AUTO_SAVE_DISABLED_BIT);
}

bool32 Bank_IsAutoSaveEnabled(void)
{
    return Bank_GetAccount(NULL) == BANK_ACCOUNT_OPEN && AutoSaveEnabled();
}

bool32 Bank_SetAutoSaveEnabled(bool32 enabled)
{
    if (Bank_GetAccount(NULL) != BANK_ACCOUNT_OPEN)
        return FALSE;
    if (enabled)
        gSaveBlock2Ptr->bankAccount &= ~BANK_AUTO_SAVE_DISABLED_BIT;
    else
        gSaveBlock2Ptr->bankAccount |= BANK_AUTO_SAVE_DISABLED_BIT;
    return TRUE;
}

bool32 Bank_CreditTrainerReward(u32 reward, u32 *cashCredited, u32 *bankCredited)
{
    u32 balance;
    u32 *wallet = &gSaveBlock1Ptr->money;
    u32 cash = min(GetMoney(wallet), MAX_MONEY);
    bool32 enabled = Bank_GetAccount(&balance) == BANK_ACCOUNT_OPEN && AutoSaveEnabled();
    u32 saved = enabled ? min(reward / BANK_AUTO_SAVE_DIVISOR, MAX_BANK_BALANCE - balance) : 0;
    u32 kept = min(reward - saved, MAX_MONEY - cash);

    if (saved != 0)
        SetBalance(balance + saved);
    SetMoney(wallet, cash + kept);
    *cashCredited = kept;
    *bankCredited = saved;
    return enabled;
}

enum BankPrizeResult Bank_TryCreditChampionshipPrize(enum BankChampionship championship)
{
    u32 amount, balance;
    switch (championship)
    {
    case BANK_CHAMPIONSHIP_REGIONAL:
        amount = BANK_REGIONAL_CHAMPIONSHIP_PRIZE;
        break;
    case BANK_CHAMPIONSHIP_WORLD:
        amount = BANK_WORLD_CHAMPIONSHIP_PRIZE;
        break;
    default:
        return BANK_PRIZE_INVALID;
    }

    if (Bank_GetAccount(&balance) != BANK_ACCOUNT_OPEN)
        return BANK_PRIZE_PENDING_ACCOUNT;
    if (amount > MAX_BANK_BALANCE - balance)
        return BANK_PRIZE_PENDING_CAPACITY;
    SetBalance(balance + amount);
    return BANK_PRIZE_CREDITED;
}

enum BankTransferResult Bank_GetTransferLimit(enum BankTransfer direction, u32 *limit)
{
    u32 balance, funds, room;
    u32 cash = GetMoney(&gSaveBlock1Ptr->money);

    if (Bank_GetAccount(&balance) != BANK_ACCOUNT_OPEN || cash > MAX_MONEY)
        return BANK_TRANSFER_UNAVAILABLE;

    switch (direction)
    {
    case BANK_DEPOSIT:
        funds = cash;
        room = MAX_BANK_BALANCE - balance;
        break;
    case BANK_WITHDRAW:
        funds = balance;
        room = MAX_MONEY - cash;
        break;
    default:
        return BANK_TRANSFER_UNAVAILABLE;
    }

    *limit = min(funds, room);
    if (funds == 0)
        return BANK_TRANSFER_NO_FUNDS;
    if (room == 0)
        return BANK_TRANSFER_DEST_FULL;
    return BANK_TRANSFER_OK;
}

enum BankTransferResult Bank_Transfer(enum BankTransfer direction, u32 amount)
{
    u32 limit;
    u32 *wallet = &gSaveBlock1Ptr->money;
    enum BankTransferResult result = Bank_GetTransferLimit(direction, &limit);

    if (result != BANK_TRANSFER_OK)
        return result;
    if (amount == 0 || amount > limit)
        return BANK_TRANSFER_INVALID_AMOUNT;

    // The limit validates both ends. Nothing yields or saves between the two writes.
    u32 cash = GetMoney(wallet);
    if (direction == BANK_DEPOSIT)
    {
        if (!Bank_Credit(amount))
            return BANK_TRANSFER_UNAVAILABLE;
        SetMoney(wallet, cash - amount);
    }
    else
    {
        if (!Bank_Debit(amount))
            return BANK_TRANSFER_UNAVAILABLE;
        SetMoney(wallet, cash + amount);
    }
    return BANK_TRANSFER_OK;
}

bool32 Bank_FormatBalance(u8 *dest, u32 balance)
{
    if (balance > MAX_BANK_BALANCE)
        return FALSE;
    ConvertUIntToDecimalStringN(dest, balance, STR_CONV_MODE_LEFT_ALIGN, BANK_BALANCE_DIGITS);
    return TRUE;
}
