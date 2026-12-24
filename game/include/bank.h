#ifndef GUARD_BANK_H
#define GUARD_BANK_H

#define MAX_BANK_BALANCE 999999999u
#define BANK_BALANCE_DIGITS 9
#define BANK_ACCOUNT_OPEN_BIT (1u << 31)
#define BANK_AUTO_SAVE_DISABLED_BIT (1u << 30) // Ignored since v1.4. Older files may have it set.
#define BANK_BALANCE_MASK (BANK_AUTO_SAVE_DISABLED_BIT - 1)

#define BANK_REGIONAL_CHAMPIONSHIP_PRIZE 10000000u
#define BANK_WORLD_CHAMPIONSHIP_PRIZE 30000000u

enum BankAccountStatus
{
    BANK_ACCOUNT_CLOSED,
    BANK_ACCOUNT_OPEN,
    BANK_ACCOUNT_INVALID,
};

// Settle pending interest for an open account. Closed and invalid accounts are unchanged.
void Bank_UpdateInterest(void);
// Settles pending interest. Closed reports zero; invalid leaves the output untouched.
enum BankAccountStatus Bank_GetAccount(u32 *balance);
// Discards the account of the previous file and opens an empty one.
void Bank_StartNewGame(void);
// Opening starts the interest clock. Reopening retains its existing progress.
// Every file is opened when play starts, so only an invalid account can fail.
bool32 Bank_OpenAccount(void);
// A zero amount succeeds only for an open, valid account and transfers nothing.
bool32 Bank_CanCredit(u32 amount);
bool32 Bank_CanDebit(u32 amount);
bool32 Bank_Credit(u32 amount);
bool32 Bank_Debit(u32 amount);

enum BankEarnings
{
    BANK_EARNINGS_CASH,
    BANK_EARNINGS_BANK,  // The wallet was already full.
    BANK_EARNINGS_SPLIT, // The wallet filled up and the rest went to the bank.
};

// Money earned in battle is cash. What does not fit in the wallet goes to the bank.
// The outputs are the amounts actually credited.
enum BankEarnings Bank_CreditEarnings(u32 amount, u32 *cashCredited, u32 *bankCredited);

// Purchases take the cash first and the rest from the bank.
u32 Bank_GetSpendable(void);
bool32 Bank_CanPay(u32 cost);
// Takes everything when the cost is higher than the spendable money.
void Bank_Pay(u32 cost);

enum BankChampionship
{
    BANK_CHAMPIONSHIP_REGIONAL,
    BANK_CHAMPIONSHIP_WORLD,
};

enum BankPrizeResult
{
    BANK_PRIZE_CREDITED,
    BANK_PRIZE_PENDING_ACCOUNT,
    BANK_PRIZE_PENDING_CAPACITY,
    BANK_PRIZE_INVALID,
};

// The caller must own an unpaid entitlement and mark it paid on success in the
// same synchronous operation. A pending result never consumes the entitlement.
enum BankPrizeResult Bank_TryCreditChampionshipPrize(enum BankChampionship championship);

enum BankTransfer
{
    BANK_DEPOSIT,
    BANK_WITHDRAW,
};

enum BankTransferResult
{
    BANK_TRANSFER_OK,
    BANK_TRANSFER_UNAVAILABLE,
    BANK_TRANSFER_NO_FUNDS,
    BANK_TRANSFER_DEST_FULL,
    BANK_TRANSFER_INVALID_AMOUNT,
};

// For a valid transfer, limit receives the current maximum. Zero is not a transfer.
enum BankTransferResult Bank_GetTransferLimit(enum BankTransfer direction, u32 *limit);
enum BankTransferResult Bank_Transfer(enum BankTransfer direction, u32 amount);

// Engine text, without a currency symbol or padding. dest needs BANK_BALANCE_DIGITS + 1 bytes.
bool32 Bank_FormatBalance(u8 *dest, u32 balance);

#endif // GUARD_BANK_H
