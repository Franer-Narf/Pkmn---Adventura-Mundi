#include "global.h"
#include "bank.h"
#include "event_data.h"
#include "private_island.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/region_flags.h"

bool32 PrivateIsland_CanTravel(void)
{
    return FlagGet(FLAG_HOENN_CHAMPION) && FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
}

static u16 GetPurchaseStatus(u32 *balance)
{
    if (!FlagGet(FLAG_HOENN_CHAMPION))
        return PRIVATE_ISLAND_PURCHASE_LEAGUE_NEEDED;
    if (FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED))
        return PRIVATE_ISLAND_PURCHASE_OWNED;

    switch (Bank_GetAccount(balance))
    {
    case BANK_ACCOUNT_CLOSED:
        return PRIVATE_ISLAND_PURCHASE_BANK_CLOSED;
    case BANK_ACCOUNT_INVALID:
        return PRIVATE_ISLAND_PURCHASE_BANK_INVALID;
    case BANK_ACCOUNT_OPEN:
        return Bank_CanDebit(PRIVATE_ISLAND_PRICE) ? PRIVATE_ISLAND_PURCHASE_READY : PRIVATE_ISLAND_PURCHASE_NO_FUNDS;
    }

    return PRIVATE_ISLAND_PURCHASE_BANK_INVALID;
}

u16 PrivateIsland_TryPurchase(void)
{
    u16 status = GetPurchaseStatus(NULL);

    if (status != PRIVATE_ISLAND_PURCHASE_READY)
        return status;
    if (!Bank_Debit(PRIVATE_ISLAND_PRICE))
        return PRIVATE_ISLAND_PURCHASE_NO_FUNDS;

    FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    return PRIVATE_ISLAND_PURCHASE_COMPLETE;
}

void PrivateIsland_ScrQuote(void)
{
    u32 balance;

    gSpecialVar_Result = GetPurchaseStatus(&balance);
    if (gSpecialVar_Result == PRIVATE_ISLAND_PURCHASE_READY || gSpecialVar_Result == PRIVATE_ISLAND_PURCHASE_NO_FUNDS)
    {
        Bank_FormatBalance(gStringVar1, PRIVATE_ISLAND_PRICE);
        Bank_FormatBalance(gStringVar2, balance);
    }
}

void PrivateIsland_ScrPurchase(void)
{
    gSpecialVar_Result = PrivateIsland_TryPurchase();
}

void PrivateIsland_ScrCanTravel(void)
{
    gSpecialVar_Result = PrivateIsland_CanTravel();
}
