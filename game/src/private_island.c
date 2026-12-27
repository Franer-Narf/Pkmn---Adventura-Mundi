#include "global.h"
#include "bank.h"
#include "event_data.h"
#include "money.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "play_time.h"
#include "private_island.h"
#include "rtc.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "wild_scaling.h"
#include "constants/flags.h"
#include "constants/layouts.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/region_flags.h"

bool32 PrivateIsland_CanTravel(void)
{
    return FlagGet(FLAG_HOENN_CHAMPION) && FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
}

bool32 PrivateIsland_HasChalet(void)
{
    return FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED) && FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET);
}

// Wild Pokemon are kept scarce here: see GetOWESpawnLimit and ChooseWildMonIndex_Land.
bool32 PrivateIsland_IsWildArea(void)
{
    return gMapHeader.mapLayoutId == LAYOUT_PRIVATE_ISLAND_EXTERIOR
        || gMapHeader.mapLayoutId == LAYOUT_PRIVATE_ISLAND_CAVERNS
        || gMapHeader.mapLayoutId == LAYOUT_PRIVATE_ISLAND_UNDERWATER;
}

static bool32 CanMeetJirachi(void)
{
    u32 lastAttempt = VarGet(VAR_JIRACHI_ATTEMPT_DAY_LO) | ((u32)VarGet(VAR_JIRACHI_ATTEMPT_DAY_HI) << 16);

    return PrivateIsland_CanTravel() && FlagGet(FLAG_JOHTO_CHAMPION) && FlagGet(FLAG_KANTO_CHAMPION)
        && !FlagGet(FLAG_ADVENTURA_CAUGHT_JIRACHI) && lastAttempt != (u32)(AdventuraTime_GetDay() + 1);
}

void PrivateIsland_ScrInitObjects(void)
{
    // Continue from an older island save lacks the newest object templates, or has Jirachi elsewhere.
    static const u8 sLocalIds[] = {LOCALID_PRIVATE_ISLAND_JIRACHI, LOCALID_PRIVATE_ISLAND_CUT_TREE};

    for (u32 i = 0; i < ARRAY_COUNT(sLocalIds); i++)
        gSaveBlock1Ptr->objectEventTemplates[sLocalIds[i] - 1] = gMapHeader.events->objectEvents[sLocalIds[i] - 1];
    FlagSet(FLAG_HIDE_PRIVATE_ISLAND_JIRACHI);
}

void PrivateIsland_TryRefreshJirachi(void)
{
    const struct ObjectEventTemplate *template;
    bool32 visible;
    bool32 shouldAppear;
    u8 objectEventId;

    if (ScriptContext_IsEnabled() || ArePlayerFieldControlsLocked() || gPlayerAvatar.preventStep || gPaletteFade.active)
        return;

    visible = !FlagGet(FLAG_HIDE_PRIVATE_ISLAND_JIRACHI);
    shouldAppear = gTimeOfDay == TIME_NIGHT && CanMeetJirachi();
    if (!shouldAppear)
    {
        FlagSet(FLAG_HIDE_PRIVATE_ISLAND_JIRACHI);
        if (!TryGetObjectEventIdByLocalIdAndMap(LOCALID_PRIVATE_ISLAND_JIRACHI,
                                               MAP_NUM(MAP_PRIVATE_ISLAND_EXTERIOR),
                                               MAP_GROUP(MAP_PRIVATE_ISLAND_EXTERIOR), &objectEventId))
            RemoveObjectEvent(&gObjectEvents[objectEventId]);
        return;
    }

    if (visible)
        return;

    // A save made before Jirachi moved to the summit can still hold the old object.
    if (!TryGetObjectEventIdByLocalIdAndMap(LOCALID_PRIVATE_ISLAND_JIRACHI,
                                           MAP_NUM(MAP_PRIVATE_ISLAND_EXTERIOR),
                                           MAP_GROUP(MAP_PRIVATE_ISLAND_EXTERIOR), &objectEventId))
        RemoveObjectEvent(&gObjectEvents[objectEventId]);

    template = &gSaveBlock1Ptr->objectEventTemplates[LOCALID_PRIVATE_ISLAND_JIRACHI - 1];
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *objectEvent = &gObjectEvents[i];
        if (objectEvent->active && objectEvent->localId != LOCALID_PRIVATE_ISLAND_JIRACHI
         && objectEvent->currentCoords.x == template->x + MAP_OFFSET
         && objectEvent->currentCoords.y == template->y + MAP_OFFSET)
            return;
    }

    FlagClear(FLAG_HIDE_PRIVATE_ISLAND_JIRACHI);
    TrySpawnObjectEvents(0, 0);
}

void PrivateIsland_ScrStartJirachiAttempt(void)
{
    gSpecialVar_Result = !AdventuraTime_IsDay() && CanMeetJirachi();
    if (gSpecialVar_Result)
    {
        u32 day = AdventuraTime_GetDay() + 1;
        VarSet(VAR_JIRACHI_ATTEMPT_DAY_LO, day);
        VarSet(VAR_JIRACHI_ATTEMPT_DAY_HI, day >> 16);
    }
}

static u16 GetPurchaseStatus(u16 propertyFlag, u32 price, u32 *balance)
{
    if (!FlagGet(FLAG_HOENN_CHAMPION))
        return PRIVATE_ISLAND_PURCHASE_LEAGUE_NEEDED;
    if (propertyFlag == FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET && !FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED))
        return PRIVATE_ISLAND_PURCHASE_ISLAND_NEEDED;
    if (FlagGet(propertyFlag))
        return PRIVATE_ISLAND_PURCHASE_OWNED;

    switch (Bank_GetAccount(balance))
    {
    case BANK_ACCOUNT_CLOSED:
        return PRIVATE_ISLAND_PURCHASE_BANK_CLOSED;
    case BANK_ACCOUNT_INVALID:
        return PRIVATE_ISLAND_PURCHASE_BANK_INVALID;
    case BANK_ACCOUNT_OPEN:
        return Bank_CanPay(price) ? PRIVATE_ISLAND_PURCHASE_READY : PRIVATE_ISLAND_PURCHASE_NO_FUNDS;
    }

    return PRIVATE_ISLAND_PURCHASE_BANK_INVALID;
}

static u16 TryPurchase(u16 propertyFlag, u32 price)
{
    u16 status = GetPurchaseStatus(propertyFlag, price, NULL);

    if (status != PRIVATE_ISLAND_PURCHASE_READY)
        return status;
    Bank_Pay(price);

    // A newly acquired island cannot already have a paid chalet.
    if (propertyFlag == FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED)
        FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET);
    FlagSet(propertyFlag);
    return PRIVATE_ISLAND_PURCHASE_COMPLETE;
}

u16 PrivateIsland_TryPurchase(void)
{
    return TryPurchase(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED, PRIVATE_ISLAND_PRICE);
}

u16 PrivateIsland_TryPurchaseChalet(void)
{
    return TryPurchase(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET, PRIVATE_ISLAND_CHALET_PRICE);
}

static void Quote(u16 propertyFlag, u32 price)
{
    u32 balance;

    gSpecialVar_Result = GetPurchaseStatus(propertyFlag, price, &balance);
    if (gSpecialVar_Result == PRIVATE_ISLAND_PURCHASE_READY || gSpecialVar_Result == PRIVATE_ISLAND_PURCHASE_NO_FUNDS)
    {
        Bank_FormatBalance(gStringVar1, price);
        Bank_FormatBalance(gStringVar2, GetMoney(&gSaveBlock1Ptr->money));
        Bank_FormatBalance(gStringVar3, balance);
    }
}

void PrivateIsland_ScrQuote(void)
{
    Quote(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED, PRIVATE_ISLAND_PRICE);
}

void PrivateIsland_ScrQuoteChalet(void)
{
    Quote(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET, PRIVATE_ISLAND_CHALET_PRICE);
}

void PrivateIsland_ScrPurchase(void)
{
    gSpecialVar_Result = PrivateIsland_TryPurchase();
}

void PrivateIsland_ScrPurchaseChalet(void)
{
    gSpecialVar_Result = PrivateIsland_TryPurchaseChalet();
}

void PrivateIsland_ScrCanTravel(void)
{
    gSpecialVar_Result = PrivateIsland_CanTravel();
}

void PrivateIsland_ScrHasChalet(void)
{
    gSpecialVar_Result = PrivateIsland_HasChalet();
}

// Gives the kitchen's Rotom the level of any other wild Pokemon, near the party's.
void PrivateIsland_ScrScaleRotom(void)
{
    CreateScriptedWildMon(SPECIES_ROTOM, RollScaledWildLevel(SPECIES_ROTOM, GetWildLevelReference()), ITEM_NONE);
}

static const u16 sChaletMetatiles[] = INCBIN_U16("data/maps/PrivateIsland_Exterior/chalet.bin");
STATIC_ASSERT(ARRAY_COUNT(sChaletMetatiles) == PRIVATE_ISLAND_CHALET_WIDTH * PRIVATE_ISLAND_CHALET_HEIGHT, ChaletFootprint);

void PrivateIsland_ScrDrawChalet(void)
{
    s32 x, y;
    const s32 doorX = MAP_OFFSET + PRIVATE_ISLAND_CHALET_X + PRIVATE_ISLAND_CHALET_WIDTH / 2;
    const s32 doorY = MAP_OFFSET + PRIVATE_ISLAND_CHALET_Y + PRIVATE_ISLAND_CHALET_HEIGHT - 1;

    if (!PrivateIsland_HasChalet())
    {
        // Continue can reload a cached view before this script. Only ownership opens the door.
        const struct MapLayout *layout = gMapHeader.mapLayout;
        MapGridSetMetatileIdAt(doorX, doorY, layout->map[(doorY - MAP_OFFSET) * layout->width + doorX - MAP_OFFSET]);
        return;
    }

    for (y = 0; y < PRIVATE_ISLAND_CHALET_HEIGHT; y++)
    {
        for (x = 0; x < PRIVATE_ISLAND_CHALET_WIDTH; x++)
        {
            u16 tile = sChaletMetatiles[x + y * PRIVATE_ISLAND_CHALET_WIDTH];
            if (tile != 0)
            {
                s32 mapX = MAP_OFFSET + PRIVATE_ISLAND_CHALET_X + x;
                s32 mapY = MAP_OFFSET + PRIVATE_ISLAND_CHALET_Y + y;
                if (mapX != doorX || mapY != doorY)
                    tile |= MAPGRID_IMPASSABLE;
                MapGridSetMetatileIdAt(mapX, mapY, tile);
            }
        }
    }
}

static const u16 sPrivateGardenRoofMetatiles[] = INCBIN_U16("data/layouts/PrivateIsland_Garden/roof.bin");
STATIC_ASSERT(ARRAY_COUNT(sPrivateGardenRoofMetatiles) == PRIVATE_ISLAND_CHALET_WIDTH * PRIVATE_ISLAND_GARDEN_ROOF_ROWS, GardenRoofFootprint);

void PrivateIsland_ScrDrawGardenRoof(void)
{
    s32 x, y;

    // Draw the upper projection in the north margin. It leaves the garden's
    // dimensions and coordinates intact and every margin tile impassable.
    for (y = 0; y < PRIVATE_ISLAND_GARDEN_ROOF_ROWS; y++)
    {
        for (x = 0; x < PRIVATE_ISLAND_CHALET_WIDTH; x++)
        {
            s32 mapX = MAP_OFFSET + PRIVATE_ISLAND_GARDEN_ROOF_X + x;
            s32 mapY = MAP_OFFSET - PRIVATE_ISLAND_GARDEN_ROOF_ROWS + y;
            MapGridSetMetatileEntryAt(mapX, mapY, sPrivateGardenRoofMetatiles[y * PRIVATE_ISLAND_CHALET_WIDTH + x]);
        }
    }
}
