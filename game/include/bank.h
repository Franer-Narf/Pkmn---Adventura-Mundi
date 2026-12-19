#ifndef GUARD_BANK_H
#define GUARD_BANK_H

#define MAX_BANK_BALANCE 999999999u
#define BANK_BALANCE_DIGITS 9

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
// Opening starts the interest clock. Reopening retains its existing progress.
bool32 Bank_OpenAccount(void);
// A zero amount succeeds only for an open, valid account and transfers nothing.
bool32 Bank_CanCredit(u32 amount);
bool32 Bank_CanDebit(u32 amount);
bool32 Bank_Credit(u32 amount);
bool32 Bank_Debit(u32 amount);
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
