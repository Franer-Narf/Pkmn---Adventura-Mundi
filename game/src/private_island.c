#include "global.h"
#include "bank.h"
#include "event_data.h"
#include "money.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "palette.h"
#include "play_time.h"
#include "private_island.h"
#include "regions.h"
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
    // Continue from an older island save lacks the newest object templates, has Jirachi elsewhere, or
    // still has the sailor and the ferry of before the player's boat.
    static const u8 sLocalIds[] = {LOCALID_PRIVATE_ISLAND_SAILOR, LOCALID_PRIVATE_ISLAND_FERRY, LOCALID_PRIVATE_ISLAND_JIRACHI, LOCALID_PRIVATE_ISLAND_CUT_TREE};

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

// The ports of the player's boat and of the sea exits: only the ones already visited, and only while
// their region lets the player in. LILYCOVE sold the island, so it is always there.
static bool32 IsPortOpen(u32 port)
{
    switch (port)
    {
    case PRIVATE_ISLAND_PORT_LILYCOVE:
        return TRUE;
    case PRIVATE_ISLAND_PORT_SLATEPORT:
        return FlagGet(FLAG_VISITED_SLATEPORT_CITY);
    case PRIVATE_ISLAND_PORT_VERMILION:
        return FlagGet(FLAG_WORLD_MAP_VERMILION_CITY) && Adventura_InternationalTravelUnlocked();
    case PRIVATE_ISLAND_PORT_OLIVINE:
        return FlagGet(FLAG_VISITED_OLIVINE_CITY) && Adventura_InternationalTravelUnlocked()
            && Adventura_GetJohtoAccess() != JOHTO_ACCESS_LOCKED;
    default:
        return FALSE;
    }
}

// VAR_0x8004 = PRIVATE_ISLAND_PORT_*
void PrivateIsland_ScrIsPortOpen(void)
{
    gSpecialVar_Result = IsPortOpen(gSpecialVar_0x8004);
}

bool32 PrivateIsland_CanFlyTo(void)
{
    return PrivateIsland_CanTravel() && FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_VISITED);
}

// Their layouts always come from the ROM: a saved view can hold the art or the walls of an older version.
bool32 PrivateIsland_HasFixedLayout(void)
{
    switch (gMapHeader.mapLayoutId)
    {
    case LAYOUT_PRIVATE_ISLAND_EXTERIOR:
    case LAYOUT_PRIVATE_ISLAND_CHALET1F:
    case LAYOUT_PRIVATE_ISLAND_CHALET2F:
    case LAYOUT_PRIVATE_ISLAND_GARDEN:
    case LAYOUT_PRIVATE_ISLAND_CORRIDOR:
    case LAYOUT_PRIVATE_ISLAND_BOYS_ROOM:
    case LAYOUT_PRIVATE_ISLAND_GIRLS_ROOM:
    case LAYOUT_PRIVATE_ISLAND_GUEST_ROOM:
    case LAYOUT_PRIVATE_ISLAND_BATHROOM:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool32 IsWallAt(s32 x, s32 y)
{
    return MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET) != 0;
}

static bool32 IsWaterAt(s32 x, s32 y)
{
    return MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET));
}

static bool32 IsSavedPlayerSurfing(void)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].isPlayer)
            return gObjectEvents[i].currentElevation == 1;
    }
    return FALSE;
}

// The closest open tile, on land for who walks and in the water for who surfs.
static bool32 MoveToOpenTile(struct Coords16 *pos, bool32 surfing)
{
    s32 width = gMapHeader.mapLayout->width;
    s32 height = gMapHeader.mapLayout->height;

    for (s32 radius = 1; radius < 16; radius++)
    {
        for (s32 y = pos->y + radius; y >= pos->y - radius; y--) // South first, where the ways down are.
        {
            for (s32 x = pos->x - radius; x <= pos->x + radius; x++)
            {
                if (abs(x - pos->x) != radius && abs(y - pos->y) != radius)
                    continue;
                if (x < 0 || y < 0 || x >= width || y >= height || IsWallAt(x, y) || IsWaterAt(x, y) != surfing)
                    continue;
                pos->x = x;
                pos->y = y;
                return TRUE;
            }
        }
    }
    return FALSE;
}

static bool32 IsInsideEstate(const struct Coords16 *pos)
{
    return PrivateIsland_HasChalet()
        && pos->x >= PRIVATE_ISLAND_ESTATE_X && pos->x < PRIVATE_ISLAND_ESTATE_X + PRIVATE_ISLAND_ESTATE_WIDTH
        && pos->y >= PRIVATE_ISLAND_ESTATE_Y && pos->y <= PRIVATE_ISLAND_CHALET_DOOR_Y;
}

// A save from another version of these maps has other metatiles in its view.
static bool32 IsSavedViewOutdated(void)
{
    const u16 *view = gSaveBlock1Ptr->mapView;

    for (s32 y = 0; y < MAP_OFFSET_H; y++)
    {
        for (s32 x = 0; x < MAP_OFFSET_W; x++, view++)
        {
            u32 saved = *view & MAPGRID_METATILE_ID_MASK;

            // Outside the map there is nothing to compare.
            if (saved != MAPGRID_UNDEFINED && saved != MapGridGetMetatileIdAt(gSaveBlock1Ptr->pos.x + x, gSaveBlock1Ptr->pos.y + y))
                return TRUE;
        }
    }
    return FALSE;
}

// On Continue. Returns whether the map has to load again, because the save is from an older version of it:
// its objects are in other places, and the player may be where there is a wall now.
bool32 PrivateIsland_TryUpdateSavedMap(void)
{
    struct Coords16 *pos = &gSaveBlock1Ptr->pos;
    const struct WarpEvent *entrance = &gMapHeader.events->warps[0];

    bool32 surfing;

    if (!PrivateIsland_HasFixedLayout())
        return FALSE;
    surfing = IsSavedPlayerSurfing();
    if (!IsWallAt(pos->x, pos->y) && IsWaterAt(pos->x, pos->y) == surfing)
        return IsSavedViewOutdated();

    if (gMapHeader.mapLayoutId != LAYOUT_PRIVATE_ISLAND_EXTERIOR)
    {
        pos->x = entrance->x;
        pos->y = entrance->y + (gMapHeader.mapLayoutId == LAYOUT_PRIVATE_ISLAND_GARDEN); // Below the closed door.
    }
    else if (IsInsideEstate(pos) || !MoveToOpenTile(pos, surfing))
    {
        pos->x = PRIVATE_ISLAND_CHALET_DOOR_X;
        pos->y = PRIVATE_ISLAND_CHALET_DOOR_Y + 1;
    }
    return TRUE;
}

// Only the cells that change have a value. Each one brings its own collision and elevation.
static const u16 sEstateMetatiles[] = INCBIN_U16("data/maps/PrivateIsland_Exterior/chalet.bin");
STATIC_ASSERT(ARRAY_COUNT(sEstateMetatiles) == PRIVATE_ISLAND_ESTATE_WIDTH * PRIVATE_ISLAND_ESTATE_HEIGHT, EstateFootprint);

void PrivateIsland_ScrDrawChalet(void)
{
    s32 x, y;

    if (!PrivateIsland_HasChalet())
        return;

    for (y = 0; y < PRIVATE_ISLAND_ESTATE_HEIGHT; y++)
    {
        for (x = 0; x < PRIVATE_ISLAND_ESTATE_WIDTH; x++)
        {
            u16 tile = sEstateMetatiles[x + y * PRIVATE_ISLAND_ESTATE_WIDTH];

            if (tile != 0)
                MapGridSetMetatileEntryAt(MAP_OFFSET + PRIVATE_ISLAND_ESTATE_X + x, MAP_OFFSET + PRIVATE_ISLAND_ESTATE_Y + y, tile);
        }
    }
}

static const u16 sPrivateGardenRoofMetatiles[] = INCBIN_U16("data/layouts/PrivateIsland_Garden/roof.bin");
STATIC_ASSERT(ARRAY_COUNT(sPrivateGardenRoofMetatiles) == PRIVATE_ISLAND_GARDEN_ROOF_WIDTH * PRIVATE_ISLAND_GARDEN_ROOF_ROWS, GardenRoofFootprint);

void PrivateIsland_ScrDrawGardenRoof(void)
{
    s32 x, y;

    // Draw the upper projection in the north margin. It leaves the garden's
    // dimensions and coordinates intact and every margin tile impassable.
    for (y = 0; y < PRIVATE_ISLAND_GARDEN_ROOF_ROWS; y++)
    {
        for (x = 0; x < PRIVATE_ISLAND_GARDEN_ROOF_WIDTH; x++)
        {
            s32 mapX = MAP_OFFSET + PRIVATE_ISLAND_GARDEN_ROOF_X + x;
            s32 mapY = MAP_OFFSET - PRIVATE_ISLAND_GARDEN_ROOF_ROWS + y;
            MapGridSetMetatileEntryAt(mapX, mapY, sPrivateGardenRoofMetatiles[y * PRIVATE_ISLAND_GARDEN_ROOF_WIDTH + x]);
        }
    }
}
