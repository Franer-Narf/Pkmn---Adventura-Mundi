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
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "tv.h"
#include "window.h"

enum
{
    BANK_MENU_EXIT = 2,
    BANK_MENU_WIDTH = 18,
    BANK_MENU_HEIGHT = 12,
    BANK_ROWS_Y = 33, // Below the balances and their separator
    BANK_ROW_HEIGHT = 16,
    BANK_AMOUNT_Y = 54,
};

enum
{
    BANK_AMOUNT_MAX,
    BANK_AMOUNT_HALF,
    BANK_AMOUNT_CUSTOM,
    BANK_AMOUNT_BACK,
    BANK_AMOUNT_COUNT,
};

#define tWindow    data[6]
#define tDirection data[7]
#define tPlace     data[8]
#define tFromScript data[9]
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
static const u8 sText_Exit[] = _("Back");
static const u8 sText_Unavailable[] = _("Bank data is unavailable.");
static const u8 sText_NoCash[] = _("You have no cash to deposit.");
static const u8 sText_NoFunds[] = _("Your bank balance is zero.");
static const u8 sText_BankFull[] = _("Your bank account is full.");
static const u8 sText_WalletFull[] = _("Your wallet is full.");
static const u8 sText_BadAmount[] = _("That amount is unavailable.");
static const u8 sText_Deposited[] = _("You deposited ¥{STR_VAR_1}.");
static const u8 sText_Withdrawn[] = _("You withdrew ¥{STR_VAR_1}.");
static const u8 sText_HowMuchDeposit[] = _("How much do you want to deposit?");
static const u8 sText_HowMuchWithdraw[] = _("How much do you want to withdraw?");
static const u8 sText_All[] = _("All");
static const u8 sText_Most[] = _("Maximum");
static const u8 sText_Half[] = _("Half");
static const u8 sText_Custom[] = _("Other amount");
static const u8 sText_AmountHelp[] = _("{UP_ARROW}{DOWN_ARROW} change the digit. {LEFT_ARROW}{RIGHT_ARROW} move.\n{A_BUTTON} accept. {B_BUTTON} go back.");

static void BankMenu_Show(u8 taskId);
static void BankMenu_ProcessInput(u8 taskId);
static void BankMenu_SelectAmount(u8 taskId);
static void BankMenu_ChooseAmount(u8 taskId);

static void PrintAmount(u8 window, u32 amount, u8 y)
{
    u8 text[BANK_BALANCE_DIGITS + 2];

    text[0] = CHAR_CURRENCY;
    if (!Bank_FormatBalance(text + 1, amount))
        return;
    AddTextPrinterParameterized(window, FONT_NORMAL, text,
        GetStringRightAlignXOffset(FONT_NORMAL, text, BANK_MENU_WIDTH * 8 - 4), y, TEXT_SKIP_DRAW, NULL);
}

static void PrintRow(u8 window, const u8 *label, u32 amount, u8 y)
{
    AddTextPrinterParameterized(window, FONT_NORMAL, label, 4, y, TEXT_SKIP_DRAW, NULL);
    PrintAmount(window, amount, y);
}

static void PrintOption(u8 window, const u8 *label, u32 row)
{
    AddTextPrinterParameterized(window, FONT_NORMAL, label, 8, BANK_ROWS_Y + row * BANK_ROW_HEIGHT, TEXT_SKIP_DRAW, NULL);
}

static void PrintAmountOption(u8 window, const u8 *label, u32 amount, u32 row)
{
    PrintOption(window, label, row);
    PrintAmount(window, amount, BANK_ROWS_Y + row * BANK_ROW_HEIGHT);
}

static bool32 DrawBalances(u8 taskId)
{
    u8 window = gTasks[taskId].tWindow;
    u32 balance;

    if (Bank_GetAccount(&balance) != BANK_ACCOUNT_OPEN)
        return FALSE;
    FillWindowPixelBuffer(window, PIXEL_FILL(1));
    PrintRow(window, sText_Cash, GetMoney(&gSaveBlock1Ptr->money), 0);
    PrintRow(window, sText_Balance, balance, 15);
    FillWindowPixelRect(window, PIXEL_FILL(TEXT_COLOR_LIGHT_GRAY), 4, 31, BANK_MENU_WIDTH * 8 - 8, 1);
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

// A bedroom PC opens the bank from its own menu. Every other PC opens it from the first menu, which is a script.
static void BankMenu_Leave(u8 taskId)
{
    if (gTasks[taskId].tFromScript)
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
    else
    {
        ReshowPlayerPC(taskId);
    }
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
    BankMenu_Leave(taskId);
}

static void BankMenu_Show(u8 taskId)
{
    u8 window = gTasks[taskId].tWindow;

    if (window == WINDOW_NONE)
    {
        window = AddWindow(&sBankWindow);
        if (window == WINDOW_NONE)
        {
            BankMenu_Leave(taskId);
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
    PrintOption(window, sText_Deposit, 0);
    PrintOption(window, sText_Withdraw, 1);
    PrintOption(window, sText_Exit, BANK_MENU_EXIT);
    InitMenuNormal(window, FONT_NORMAL, 0, BANK_ROWS_Y, BANK_ROW_HEIGHT, BANK_MENU_EXIT + 1, gTasks[taskId].tDirection);
    CopyWindowToVram(window, COPYWIN_FULL);
    gTasks[taskId].func = BankMenu_ProcessInput;
}

static void OpenBankMenu(u8 taskId)
{
    gTasks[taskId].tWindow = WINDOW_NONE;
    gTasks[taskId].tDirection = BANK_DEPOSIT;
    if (Bank_OpenAccount())
    {
        ClearDialogWindowAndFrameToTransparent(0, TRUE);
        BankMenu_Show(taskId);
    }
    else
    {
        DisplayItemMessageOnField(taskId, sText_Unavailable, BankMenu_Exit);
    }
}

void PlayerPC_Bank(u8 taskId)
{
    gTasks[taskId].tFromScript = FALSE;
    OpenBankMenu(taskId);
}

void BankPC(void)
{
    u8 taskId = CreateTask(TaskDummy, 0);

    gTasks[taskId].tFromScript = TRUE;
    OpenBankMenu(taskId);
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

static u32 HalfOf(u32 amount)
{
    return amount - amount / 2; // Never zero, because the limit is at least one.
}

static void BankMenu_DrawChoices(u8 taskId, u32 cursor)
{
    u8 window = gTasks[taskId].tWindow;
    u32 limit = GetWordTaskArg(taskId, LIMIT_ARG);
    u32 source;

    if (!DrawBalances(taskId))
    {
        DisplayItemMessageOnField(taskId, sText_Unavailable, BankMenu_Exit);
        return;
    }
    source = gTasks[taskId].tDirection == BANK_DEPOSIT ? GetMoney(&gSaveBlock1Ptr->money) : GetWordTaskArg(taskId, BALANCE_ARG);
    PrintAmountOption(window, limit == source ? sText_All : sText_Most, limit, BANK_AMOUNT_MAX);
    PrintAmountOption(window, sText_Half, HalfOf(limit), BANK_AMOUNT_HALF);
    PrintOption(window, sText_Custom, BANK_AMOUNT_CUSTOM);
    PrintOption(window, sText_Exit, BANK_AMOUNT_BACK);
    InitMenuNormal(window, FONT_NORMAL, 0, BANK_ROWS_Y, BANK_ROW_HEIGHT, BANK_AMOUNT_COUNT, cursor);
    CopyWindowToVram(window, COPYWIN_GFX);
}

static void BankMenu_BeginChoices(u8 taskId)
{
    gTasks[taskId].func = BankMenu_ChooseAmount;
}

static void BankMenu_ShowChoices(u8 taskId, u32 cursor)
{
    DisplayItemMessageOnField(taskId,
        gTasks[taskId].tDirection == BANK_DEPOSIT ? sText_HowMuchDeposit : sText_HowMuchWithdraw, BankMenu_BeginChoices);
    BankMenu_DrawChoices(taskId, cursor);
}

static void BankMenu_Back(u8 taskId)
{
    ClearDialogWindowAndFrameToTransparent(0, TRUE);
    BankMenu_Show(taskId);
}

static void BankMenu_Transfer(u8 taskId, u32 amount)
{
    enum BankTransfer direction = gTasks[taskId].tDirection;
    enum BankTransferResult result = Bank_Transfer(direction, amount);

    BankMenu_Show(taskId); // The new balances appear together with the message.
    if (result != BANK_TRANSFER_OK)
    {
        DisplayItemMessageOnField(taskId, BankMenu_Error(result, direction), BankMenu_Show);
        return;
    }
    PlaySE(SE_SHOP);
    Bank_FormatBalance(gStringVar1, amount);
    StringExpandPlaceholders(gStringVar4, direction == BANK_DEPOSIT ? sText_Deposited : sText_Withdrawn);
    DisplayItemMessageOnField(taskId, gStringVar4, BankMenu_Show);
}

static void BankMenu_DrawAmount(u8 taskId)
{
    u8 window = gTasks[taskId].tWindow;
    enum BankTransfer direction = gTasks[taskId].tDirection;
    u32 limit = GetWordTaskArg(taskId, LIMIT_ARG);
    u32 digits = CountDigits(limit);
    u8 text[MAX_MONEY_DIGITS + 2];
    u32 left, markX, markWidth;

    if (!DrawBalances(taskId))
    {
        DisplayItemMessageOnField(taskId, sText_Unavailable, BankMenu_Exit);
        return;
    }
    PrintOption(window, direction == BANK_DEPOSIT ? sText_Deposit : sText_Withdraw, 0);
    text[0] = CHAR_CURRENCY;
    ConvertUIntToDecimalStringN(text + 1, GetWordTaskArg(taskId, AMOUNT_ARG), STR_CONV_MODE_LEADING_ZEROS, digits);
    left = GetStringRightAlignXOffset(FONT_NORMAL, text, BANK_MENU_WIDTH * 8 - 4);
    AddTextPrinterParameterized(window, FONT_NORMAL, text, left, BANK_AMOUNT_Y, TEXT_SKIP_DRAW, NULL);
    text[digits - gTasks[taskId].tPlace + 1] = EOS;
    markX = GetStringWidth(FONT_NORMAL, text, 0);
    text[digits - gTasks[taskId].tPlace] = EOS;
    markWidth = markX - GetStringWidth(FONT_NORMAL, text, 0);
    FillWindowPixelRect(window, PIXEL_FILL(TEXT_COLOR_RED), left + markX - markWidth, BANK_AMOUNT_Y + 14, markWidth - 1, 2);
    PrintRow(window, sText_Most, limit, BANK_ROWS_Y + 3 * BANK_ROW_HEIGHT - 2);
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
            FillWindowPixelRect(window, PIXEL_FILL(1), 0, 15, BANK_MENU_WIDTH * 8, 16);
            PrintRow(window, sText_Balance, balance, 15);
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

    gTasks[taskId].tDirection = choice;
    enum BankTransferResult result = Bank_GetTransferLimit(choice, &limit);
    if (result != BANK_TRANSFER_OK)
    {
        DisplayItemMessageOnField(taskId, BankMenu_Error(result, choice), BankMenu_Show);
        return;
    }
    SetWordTaskArg(taskId, LIMIT_ARG, limit);
    BankMenu_ShowChoices(taskId, BANK_AMOUNT_MAX);
}

// The balance earned interest while a screen was open. Fails when no transfer is possible any more.
static bool32 RefreshLimit(u8 taskId)
{
    u32 limit;

    if (Bank_GetTransferLimit(gTasks[taskId].tDirection, &limit) != BANK_TRANSFER_OK)
        return FALSE;
    SetWordTaskArg(taskId, LIMIT_ARG, limit);
    return TRUE;
}

static void BankMenu_ChooseAmount(u8 taskId)
{
    s8 choice = Menu_ProcessInputNoWrap();
    u32 limit = GetWordTaskArg(taskId, LIMIT_ARG);

    switch (choice)
    {
    case MENU_NOTHING_CHOSEN:
        if (!BalanceChanged(taskId))
            break;
        if (RefreshLimit(taskId))
            BankMenu_DrawChoices(taskId, Menu_GetCursorPos());
        else
            BankMenu_Back(taskId);
        break;
    case BANK_AMOUNT_MAX:
        BankMenu_Transfer(taskId, limit);
        break;
    case BANK_AMOUNT_HALF:
        BankMenu_Transfer(taskId, HalfOf(limit));
        break;
    case BANK_AMOUNT_CUSTOM:
        gTasks[taskId].tPlace = CountDigits(limit) - 1;
        SetWordTaskArg(taskId, AMOUNT_ARG, 0);
        DisplayItemMessageOnField(taskId, sText_AmountHelp, BankMenu_BeginAmountInput);
        BankMenu_DrawAmount(taskId);
        break;
    default:
        BankMenu_Back(taskId);
        break;
    }
}

static void BankMenu_SelectAmount(u8 taskId)
{
    u32 amount = GetWordTaskArg(taskId, AMOUNT_ARG);
    u32 limit = GetWordTaskArg(taskId, LIMIT_ARG);
    s16 *place = &gTasks[taskId].tPlace;
    u32 step = 1;

    if (BalanceChanged(taskId))
    {
        if (!RefreshLimit(taskId))
        {
            BankMenu_Back(taskId);
            return;
        }
        limit = GetWordTaskArg(taskId, LIMIT_ARG);
        amount = min(amount, limit);
        *place = min(*place, CountDigits(limit) - 1);
        SetWordTaskArg(taskId, AMOUNT_ARG, amount);
        BankMenu_DrawAmount(taskId);
    }

    if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && amount == 0))
    {
        PlaySE(SE_SELECT);
        BankMenu_ShowChoices(taskId, BANK_AMOUNT_CUSTOM);
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        BankMenu_Transfer(taskId, amount);
        return;
    }

    for (u32 i = 0; i < *place; i++)
        step *= 10;

    if (JOY_NEW(SELECT_BUTTON))
        amount = limit;
    else if (JOY_REPEAT(DPAD_LEFT) && *place < (s32)CountDigits(limit) - 1)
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
