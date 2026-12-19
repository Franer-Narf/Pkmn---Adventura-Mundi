#include "global.h"
#include "bank.h"
#include "bg.h"
#include "constants/characters.h"
#include "constants/songs.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "item_menu.h"
#include "money.h"
#include "player_pc.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"

enum
{
    BANK_MENU_AUTO_SAVE = 2,
    BANK_MENU_EXIT,
    BANK_MENU_WIDTH = 18,
    BANK_MENU_HEIGHT = 12,
    BANK_AMOUNT_X = 8,
    BANK_AMOUNT_Y = 39,
};

#define tWindow    data[6]
#define tDirection data[7]
#define tPlace     data[8]
#define AMOUNT_ARG 10
#define LIMIT_ARG  12
#define BALANCE_ARG 14

static const struct WindowTemplate sBankWindow =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = BANK_MENU_WIDTH,
    .height = BANK_MENU_HEIGHT,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const u8 sText_Cash[] = _("Cash");
static const u8 sText_Balance[] = _("Bank balance");
static const u8 sText_Deposit[] = _("Deposit");
static const u8 sText_Withdraw[] = _("Withdraw");
static const u8 sText_AutoSaveOn[] = _("Auto-save ON");
static const u8 sText_AutoSaveOff[] = _("Auto-save OFF");
static const u8 sText_Exit[] = _("Back");
static const u8 sText_Open[] = _("Open a bank account for free?");
static const u8 sText_Opened[] = _("Your bank account is open.");
static const u8 sText_Unavailable[] = _("Bank data is unavailable.");
static const u8 sText_NoCash[] = _("You have no cash to deposit.");
static const u8 sText_NoFunds[] = _("Your bank balance is zero.");
static const u8 sText_BankFull[] = _("Your bank account is full.");
static const u8 sText_WalletFull[] = _("Your wallet is full.");
static const u8 sText_BadAmount[] = _("That amount is unavailable.");
static const u8 sText_Deposited[] = _("Deposit completed.");
static const u8 sText_Withdrawn[] = _("Withdrawal completed.");
static const u8 sText_Limit[] = _("Limit");
static const u8 sText_ChooseAmount[] = _("Choose digits with {LEFT_ARROW}{RIGHT_ARROW}.\nChange with {UP_ARROW}{DOWN_ARROW}. SELECT: max.");
static const u8 sText_Confirm[] = _("Confirm this transfer?");

static void BankMenu_Show(u8 taskId);
static void BankMenu_ProcessInput(u8 taskId);
static void BankMenu_SelectAmount(u8 taskId);
static void BankMenu_ConfirmInput(u8 taskId);
static void BankMenu_OpenInput(u8 taskId);

static void PrintRow(u8 window, const u8 *label, u32 amount, u8 y)
{
    u8 text[BANK_BALANCE_DIGITS + 2];

    text[0] = CHAR_CURRENCY;
    if (!Bank_FormatBalance(text + 1, amount))
        return;
    AddTextPrinterParameterized(window, FONT_NORMAL, label, 4, y, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(window, FONT_NORMAL, text,
        GetStringRightAlignXOffset(FONT_NORMAL, text, BANK_MENU_WIDTH * 8 - 4), y, TEXT_SKIP_DRAW, NULL);
}

static bool32 DrawBalances(u8 taskId)
{
    u8 window = gTasks[taskId].tWindow;
    u32 balance;

    if (Bank_GetAccount(&balance) != BANK_ACCOUNT_OPEN)
        return FALSE;
    FillWindowPixelBuffer(window, PIXEL_FILL(1));
    PrintRow(window, sText_Cash, GetMoney(&gSaveBlock1Ptr->money), 0);
    PrintRow(window, sText_Balance, balance, 14);
    SetWordTaskArg(taskId, BALANCE_ARG, balance);
    return TRUE;
}

static bool32 BalanceChanged(u8 taskId)
{
    u32 balance;
    return gSaveBlock2Ptr->playTimeVBlanks == 0
        && Bank_GetAccount(&balance) == BANK_ACCOUNT_OPEN
        && balance != GetWordTaskArg(taskId, BALANCE_ARG);
}

static void BankMenu_Exit(u8 taskId)
{
    u8 window = gTasks[taskId].tWindow;

    if (window != WINDOW_NONE)
    {
        ClearStdWindowAndFrameToTransparent(window, FALSE);
        ClearWindowTilemap(window);
        RemoveWindow(window);
        ScheduleBgCopyTilemapToVram(0);
    }
    ReshowPlayerPC(taskId);
}

static void BankMenu_ShowAt(u8 taskId, u8 cursor)
{
    u8 window = gTasks[taskId].tWindow;

    if (window == WINDOW_NONE)
    {
        window = AddWindow(&sBankWindow);
        if (window == WINDOW_NONE)
        {
            ReshowPlayerPC(taskId);
            return;
        }
        gTasks[taskId].tWindow = window;
        SetStandardWindowBorderStyle(window, FALSE);
    }
    if (!DrawBalances(taskId))
    {
        DisplayItemMessageOnField(taskId, sText_Unavailable, BankMenu_Exit);
        return;
    }
    AddTextPrinterParameterized(window, FONT_NORMAL, sText_Deposit, 8, 31, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(window, FONT_NORMAL, sText_Withdraw, 8, 47, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(window, FONT_NORMAL, Bank_IsAutoSaveEnabled() ? sText_AutoSaveOn : sText_AutoSaveOff,
        8, 63, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(window, FONT_NORMAL, sText_Exit, 8, 79, TEXT_SKIP_DRAW, NULL);
    InitMenuNormal(window, FONT_NORMAL, 0, 31, 16, 4, cursor);
    CopyWindowToVram(window, COPYWIN_FULL);
    gTasks[taskId].func = BankMenu_ProcessInput;
}

static void BankMenu_Show(u8 taskId)
{
    BankMenu_ShowAt(taskId, 0);
}

static void BankMenu_ShowYesNo(u8 taskId)
{
    DisplayYesNoMenuWithDefault(1);
    gTasks[taskId].func = gTasks[taskId].tWindow == WINDOW_NONE ? BankMenu_OpenInput : BankMenu_ConfirmInput;
}

void PlayerPC_Bank(u8 taskId)
{
    gTasks[taskId].tWindow = WINDOW_NONE;
    switch (Bank_GetAccount(NULL))
    {
    case BANK_ACCOUNT_OPEN:
        ClearDialogWindowAndFrameToTransparent(0, TRUE);
        BankMenu_Show(taskId);
        break;
    case BANK_ACCOUNT_CLOSED:
        DisplayItemMessageOnField(taskId, sText_Open, BankMenu_ShowYesNo);
        break;
    case BANK_ACCOUNT_INVALID:
        DisplayItemMessageOnField(taskId, sText_Unavailable, BankMenu_Exit);
        break;
    }
}

static void BankMenu_OpenInput(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_NOTHING_CHOSEN:
        break;
    case 0:
        if (Bank_OpenAccount())
            DisplayItemMessageOnField(taskId, sText_Opened, BankMenu_Show);
        else
            DisplayItemMessageOnField(taskId, sText_Unavailable, BankMenu_Exit);
        break;
    default:
        BankMenu_Exit(taskId);
        break;
    }
}

static const u8 *BankMenu_Error(enum BankTransferResult result, enum BankTransfer direction)
{
    switch (result)
    {
    case BANK_TRANSFER_NO_FUNDS:
        return direction == BANK_DEPOSIT ? sText_NoCash : sText_NoFunds;
    case BANK_TRANSFER_DEST_FULL:
        return direction == BANK_DEPOSIT ? sText_BankFull : sText_WalletFull;
    case BANK_TRANSFER_INVALID_AMOUNT:
        return sText_BadAmount;
    default:
        return sText_Unavailable;
    }
}

static void BankMenu_DrawAmount(u8 taskId)
{
    u8 window = gTasks[taskId].tWindow;
    enum BankTransfer direction = gTasks[taskId].tDirection;
    u8 text[MAX_MONEY_DIGITS + 2];
    u32 markX;

    if (!DrawBalances(taskId))
    {
        DisplayItemMessageOnField(taskId, sText_Unavailable, BankMenu_Exit);
        return;
    }
    AddTextPrinterParameterized(window, FONT_NORMAL, direction == BANK_DEPOSIT ? sText_Deposit : sText_Withdraw,
        BANK_AMOUNT_X, 26, TEXT_SKIP_DRAW, NULL);
    text[0] = CHAR_CURRENCY;
    ConvertUIntToDecimalStringN(text + 1, GetWordTaskArg(taskId, AMOUNT_ARG), STR_CONV_MODE_LEADING_ZEROS, MAX_MONEY_DIGITS);
    AddTextPrinterParameterized(window, FONT_NORMAL, text, BANK_AMOUNT_X, BANK_AMOUNT_Y, TEXT_SKIP_DRAW, NULL);
    text[MAX_MONEY_DIGITS - gTasks[taskId].tPlace] = EOS;
    markX = BANK_AMOUNT_X + GetStringWidth(FONT_NORMAL, text, 0);
    FillWindowPixelRect(window, PIXEL_FILL(TEXT_COLOR_DARK_GRAY), markX, 53, 5, 1);
    PrintRow(window, sText_Limit, GetWordTaskArg(taskId, LIMIT_ARG), 62);
    CopyWindowToVram(window, COPYWIN_GFX);
}

static void BankMenu_BeginAmountInput(u8 taskId)
{
    gTasks[taskId].func = BankMenu_SelectAmount;
}

static void BankMenu_ProcessInput(u8 taskId)
{
    s8 choice = Menu_ProcessInputNoWrap();
    u32 limit;

    if (choice == MENU_NOTHING_CHOSEN)
    {
        u32 balance;
        if (BalanceChanged(taskId) && Bank_GetAccount(&balance) == BANK_ACCOUNT_OPEN)
        {
            u8 window = gTasks[taskId].tWindow;
            FillWindowPixelRect(window, PIXEL_FILL(1), 0, 14, BANK_MENU_WIDTH * 8, 16);
            PrintRow(window, sText_Balance, balance, 14);
            SetWordTaskArg(taskId, BALANCE_ARG, balance);
            CopyWindowToVram(window, COPYWIN_GFX);
        }
        return;
    }
    if (choice == MENU_B_PRESSED || choice == BANK_MENU_EXIT)
    {
        BankMenu_Exit(taskId);
        return;
    }
    if (choice == BANK_MENU_AUTO_SAVE)
    {
        Bank_SetAutoSaveEnabled(!Bank_IsAutoSaveEnabled());
        BankMenu_ShowAt(taskId, BANK_MENU_AUTO_SAVE);
        return;
    }

    enum BankTransferResult result = Bank_GetTransferLimit(choice, &limit);
    if (result != BANK_TRANSFER_OK)
    {
        DisplayItemMessageOnField(taskId, BankMenu_Error(result, choice), BankMenu_Show);
        return;
    }
    gTasks[taskId].tDirection = choice;
    gTasks[taskId].tPlace = 0;
    SetWordTaskArg(taskId, AMOUNT_ARG, 0);
    SetWordTaskArg(taskId, LIMIT_ARG, limit);
    DisplayItemMessageOnField(taskId, sText_ChooseAmount, BankMenu_BeginAmountInput);
    BankMenu_DrawAmount(taskId);
}

static void BankMenu_SelectAmount(u8 taskId)
{
    u32 amount = GetWordTaskArg(taskId, AMOUNT_ARG);
    u32 limit = GetWordTaskArg(taskId, LIMIT_ARG);
    s16 *place = &gTasks[taskId].tPlace;
    u32 step = 1;

    if (BalanceChanged(taskId))
    {
        if (Bank_GetTransferLimit(gTasks[taskId].tDirection, &limit) != BANK_TRANSFER_OK)
            limit = 0;
        amount = min(amount, limit);
        SetWordTaskArg(taskId, LIMIT_ARG, limit);
        SetWordTaskArg(taskId, AMOUNT_ARG, amount);
        BankMenu_DrawAmount(taskId);
    }

    if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && amount == 0))
    {
        PlaySE(SE_SELECT);
        ClearDialogWindowAndFrameToTransparent(0, TRUE);
        BankMenu_Show(taskId);
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        DisplayItemMessageOnField(taskId, sText_Confirm, BankMenu_ShowYesNo);
        return;
    }

    for (u32 i = 0; i < *place; i++)
        step *= 10;

    if (JOY_NEW(SELECT_BUTTON))
        amount = limit;
    else if (JOY_REPEAT(DPAD_LEFT) && *place < MAX_MONEY_DIGITS - 1)
        ++*place;
    else if (JOY_REPEAT(DPAD_RIGHT) && *place > 0)
        --*place;
    else if (JOY_REPEAT(DPAD_UP))
        amount = min(amount + step, limit);
    else if (JOY_REPEAT(DPAD_DOWN))
        amount = amount >= step ? amount - step : 0;
    else
        return;

    PlaySE(SE_SELECT);
    SetWordTaskArg(taskId, AMOUNT_ARG, amount);
    BankMenu_DrawAmount(taskId);
}

static void BankMenu_ConfirmInput(u8 taskId)
{
    s8 choice = Menu_ProcessInputNoWrapClearOnChoose();

    if (choice == MENU_NOTHING_CHOSEN)
        return;
    if (choice != 0)
    {
        DisplayItemMessageOnField(taskId, sText_ChooseAmount, BankMenu_BeginAmountInput);
        return;
    }

    enum BankTransfer direction = gTasks[taskId].tDirection;
    enum BankTransferResult result = Bank_Transfer(direction, GetWordTaskArg(taskId, AMOUNT_ARG));
    const u8 *message;
    if (result == BANK_TRANSFER_OK)
        message = direction == BANK_DEPOSIT ? sText_Deposited : sText_Withdrawn;
    else
        message = BankMenu_Error(result, direction);
    DisplayItemMessageOnField(taskId, message, BankMenu_Show);
}
