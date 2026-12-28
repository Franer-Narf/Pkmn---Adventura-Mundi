#include "global.h"
#include "bank.h"
#include "event_data.h"
#include "money.h"
#include "private_island.h"
#include "wild_encounter.h"
#include "wild_encounter_ow.h"
#include "constants/layouts.h"
#include "constants/flags.h"
#include "constants/region_flags.h"
#include "test/test.h"

TEST("Private Island rejects purchases without changing the bank, cash or ownership")
{
    u32 bank;
    bool32 champion, owned;
    u16 result;

    PARAMETRIZE { bank = 0x80000000u | PRIVATE_ISLAND_PRICE; champion = FALSE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_LEAGUE_NEEDED; }
    PARAMETRIZE { bank = 0x80000000u | PRIVATE_ISLAND_PRICE; champion = FALSE; owned = TRUE; result = PRIVATE_ISLAND_PURCHASE_LEAGUE_NEEDED; }
    PARAMETRIZE { bank = 0; champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_BANK_CLOSED; }
    PARAMETRIZE { bank = 1; champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_BANK_INVALID; }
    PARAMETRIZE { bank = 0xFFFFFFFFu; champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_BANK_INVALID; }
    PARAMETRIZE { bank = 0x80000000u | (PRIVATE_ISLAND_PRICE - MAX_MONEY - 1); champion = TRUE; owned = FALSE; result = PRIVATE_ISLAND_PURCHASE_NO_FUNDS; }
    PARAMETRIZE { bank = 0x80000000u | PRIVATE_ISLAND_PRICE; champion = TRUE; owned = TRUE; result = PRIVATE_ISLAND_PURCHASE_OWNED; }

    if (champion)
        FlagSet(FLAG_HOENN_CHAMPION);
    else
        FlagClear(FLAG_HOENN_CHAMPION);
    if (owned)
        FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    else
        FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);

    gSaveBlock2Ptr->bankAccount = bank;
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY);
    EXPECT_EQ(PrivateIsland_CanTravel(), champion && owned);
    EXPECT_EQ(PrivateIsland_TryPurchase(), result);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, bank);
    EXPECT_EQ(FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED), owned);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), MAX_MONEY);
}

TEST("Private Island takes the cash and the rest from the bank exactly once without an international permit")
{
    u32 funds, balance;
    PARAMETRIZE { funds = PRIVATE_ISLAND_PRICE - 12345; }
    PARAMETRIZE { funds = PRIVATE_ISLAND_PRICE; }
    PARAMETRIZE { funds = PRIVATE_ISLAND_PRICE + 1; }
    PARAMETRIZE { funds = MAX_BANK_BALANCE; }

    FlagSet(FLAG_HOENN_CHAMPION);
    FlagClear(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED);
    FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    gSaveBlock2Ptr->bankAccount = 0;
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(funds));
    SetMoney(&gSaveBlock1Ptr->money, 12345);

    EXPECT(!PrivateIsland_CanTravel());
    EXPECT_EQ(PrivateIsland_TryPurchase(), PRIVATE_ISLAND_PURCHASE_COMPLETE);
    EXPECT(PrivateIsland_CanTravel());
    EXPECT_EQ(PrivateIsland_TryPurchase(), PRIVATE_ISLAND_PURCHASE_OWNED);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, funds - (PRIVATE_ISLAND_PRICE - 12345));
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT(!FlagGet(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED));
}

TEST("Chalet requires the League, owned island, valid account and full funds")
{
    bool32 champion, island, chalet;
    u32 bank;
    u16 result;

    PARAMETRIZE { champion = FALSE; island = TRUE; chalet = FALSE; bank = 0x80000000u | PRIVATE_ISLAND_CHALET_PRICE; result = PRIVATE_ISLAND_PURCHASE_LEAGUE_NEEDED; }
    PARAMETRIZE { champion = TRUE; island = FALSE; chalet = FALSE; bank = 0x80000000u | PRIVATE_ISLAND_CHALET_PRICE; result = PRIVATE_ISLAND_PURCHASE_ISLAND_NEEDED; }
    PARAMETRIZE { champion = TRUE; island = FALSE; chalet = TRUE; bank = 0x80000000u | PRIVATE_ISLAND_CHALET_PRICE; result = PRIVATE_ISLAND_PURCHASE_ISLAND_NEEDED; }
    PARAMETRIZE { champion = TRUE; island = TRUE; chalet = FALSE; bank = 0; result = PRIVATE_ISLAND_PURCHASE_BANK_CLOSED; }
    PARAMETRIZE { champion = TRUE; island = TRUE; chalet = FALSE; bank = 1; result = PRIVATE_ISLAND_PURCHASE_BANK_INVALID; }
    PARAMETRIZE { champion = TRUE; island = TRUE; chalet = FALSE; bank = 0x80000000u | (PRIVATE_ISLAND_CHALET_PRICE - MAX_MONEY - 1); result = PRIVATE_ISLAND_PURCHASE_NO_FUNDS; }
    PARAMETRIZE { champion = TRUE; island = TRUE; chalet = TRUE; bank = 0x80000000u | PRIVATE_ISLAND_CHALET_PRICE; result = PRIVATE_ISLAND_PURCHASE_OWNED; }

    if (champion)
        FlagSet(FLAG_HOENN_CHAMPION);
    else
        FlagClear(FLAG_HOENN_CHAMPION);
    if (island)
        FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    else
        FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    if (chalet)
        FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET);
    else
        FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET);

    gSaveBlock2Ptr->bankAccount = bank;
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY);
    EXPECT_EQ(PrivateIsland_TryPurchaseChalet(), result);
    EXPECT_EQ(PrivateIsland_HasChalet(), island && chalet);
    EXPECT_EQ(FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED), island);
    EXPECT_EQ(FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET), chalet);
    EXPECT_EQ(gSaveBlock2Ptr->bankAccount, bank);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), MAX_MONEY);
}

TEST("Chalet is paid exactly once, cash first, and keeps island ownership")
{
    u32 funds, balance;
    PARAMETRIZE { funds = PRIVATE_ISLAND_CHALET_PRICE - 12345; }
    PARAMETRIZE { funds = PRIVATE_ISLAND_CHALET_PRICE; }
    PARAMETRIZE { funds = MAX_BANK_BALANCE; }

    FlagSet(FLAG_HOENN_CHAMPION);
    FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    FlagClear(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED);
    FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET);
    gSaveBlock2Ptr->bankAccount = 0;
    ASSUME(Bank_OpenAccount());
    ASSUME(Bank_Credit(funds));
    SetMoney(&gSaveBlock1Ptr->money, 12345);

    EXPECT_EQ(PrivateIsland_TryPurchaseChalet(), PRIVATE_ISLAND_PURCHASE_COMPLETE);
    EXPECT(PrivateIsland_HasChalet());
    EXPECT(PrivateIsland_CanTravel());
    EXPECT_EQ(PrivateIsland_TryPurchaseChalet(), PRIVATE_ISLAND_PURCHASE_OWNED);
    EXPECT_EQ(Bank_GetAccount(&balance), BANK_ACCOUNT_OPEN);
    EXPECT_EQ(balance, funds - (PRIVATE_ISLAND_CHALET_PRICE - 12345));
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT(!FlagGet(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED));
}

TEST("Buying the island cannot grandfather an orphaned chalet flag")
{
    FlagSet(FLAG_HOENN_CHAMPION);
    FlagClear(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET);
    gSaveBlock2Ptr->bankAccount = 0x80000000u | PRIVATE_ISLAND_PRICE;
    EXPECT(!PrivateIsland_HasChalet());
    EXPECT_EQ(PrivateIsland_TryPurchase(), PRIVATE_ISLAND_PURCHASE_COMPLETE);
    EXPECT(PrivateIsland_CanTravel());
    EXPECT(!PrivateIsland_HasChalet());
    EXPECT(!FlagGet(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET));
}

extern u32 Test_GetOWESpawnLimit(void);

static u32 IslandHeader(u16 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    return GetCurrentMapWildMonHeaderId();
}

static u32 IslandFamilyMask(const struct WildPokemonInfo *info)
{
    u32 mask = 0;
    if (info == NULL)
        return 0;
    for (u32 i = 0; i < NUM_LAND_MONS_ENCOUNTER_SLOTS; i++)
    {
        switch (info->wildPokemon[i].species)
        {
        case SPECIES_BELDUM: case SPECIES_METANG: mask |= 1; break;
        case SPECIES_BAGON: case SPECIES_SHELGON: case SPECIES_SALAMENCE: mask |= 2; break;
        case SPECIES_GIBLE: case SPECIES_GABITE: case SPECIES_GARCHOMP: mask |= 4; break;
        case SPECIES_VIBRAVA: case SPECIES_FLYGON: mask |= 8; break;
        case SPECIES_ALTARIA: mask |= 16; break;
        case SPECIES_TURTWIG: mask |= 32; break;
        case SPECIES_CHIMCHAR: mask |= 64; break;
        case SPECIES_PIPLUP: mask |= 128; break;
        default: return 256;
        }
    }
    return mask;
}

TEST("Private Island rotates one family per non-Sunday, including Saturday to Monday")
{
    u32 meadow = IslandHeader(MAP_PRIVATE_ISLAND_EXTERIOR);
    u32 caves = IslandHeader(MAP_PRIVATE_ISLAND_CAVERNS);
    ASSUME(meadow != HEADER_NONE && caves != HEADER_NONE);
    gSaveBlock2Ptr->playTimeSeconds = 0;
    gSaveBlock2Ptr->adventuraTime.rollovers = 0;
    gSaveBlock2Ptr->adventuraTime.rolloverHigh = 0;
    u32 turn = 0;
    for (u32 day = 0; day < 36; day++)
    {
        gSaveBlock2Ptr->playTimeHours = day / 2;
        gSaveBlock2Ptr->playTimeMinutes = day % 2 * 30;
        EXPECT_EQ(GetDayOfWeek(), day % WEEKDAY_COUNT);
        const struct WildPokemonInfo *grass = GetLocalLandMons(meadow, TIME_OF_DAY_DEFAULT);
        EXPECT(GetLocalLandMons(meadow, TIME_OF_DAY_DEFAULT) == grass);
        u32 pair = 0;
        if (GetDayOfWeek() == WEEKDAY_SUN)
        {
            EXPECT(grass == NULL);
        }
        else
        {
            pair = (1 << (turn % 5)) | (1 << ((turn + 1) % 5));
            EXPECT_EQ(IslandFamilyMask(grass), pair | 32 | 64 | 128);
            turn++;
        }
        EXPECT_EQ(IslandFamilyMask(GetLocalLandMons(caves, TIME_OF_DAY_DEFAULT)), 31 ^ pair);
    }
}

TEST("Private Island limits visible wild Pokemon to one on land and underwater")
{
    u16 saved = gMapHeader.mapLayoutId;
    gMapHeader.mapLayoutId = LAYOUT_PRIVATE_ISLAND_EXTERIOR;
    EXPECT_EQ(Test_GetOWESpawnLimit(), 1);
    gMapHeader.mapLayoutId = LAYOUT_PRIVATE_ISLAND_CAVERNS;
    EXPECT_EQ(Test_GetOWESpawnLimit(), 1);
    gMapHeader.mapLayoutId = LAYOUT_PRIVATE_ISLAND_UNDERWATER;
    EXPECT_EQ(Test_GetOWESpawnLimit(), 1);
    u32 header = IslandHeader(MAP_PRIVATE_ISLAND_UNDERWATER);
    ASSUME(header != HEADER_NONE);
    const struct WildEncounterTypes *types = &gWildMonHeaders[header].encounterTypes[TIME_OF_DAY_DEFAULT];
    EXPECT(types->landMonsInfo == NULL);
    EXPECT(types->waterMonsInfo != NULL);
    gMapHeader.mapLayoutId = saved;
}

extern void Test_StartWildOWESpawnCooldown(void);
extern bool32 Test_IsWaitingForOWESpawn(void);

TEST("Regio waits 480 field frames across warps even if the ordinary timer resets")
{
    u16 saved = gMapHeader.mapLayoutId;
    gMapHeader.mapLayoutId = LAYOUT_PRIVATE_ISLAND_EXTERIOR;
    SetInstantOWESpawnTimer();
    EXPECT(!Test_IsWaitingForOWESpawn());
    Test_StartWildOWESpawnCooldown();
    for (u32 frame = 0; frame < 480; frame++)
    {
        if (frame == 120)
        {
            gMapHeader.mapLayoutId = LAYOUT_PRIVATE_ISLAND_CAVERNS;
            SetMinimumOWESpawnTimer();
        }
        if (frame == 240)
        {
            gMapHeader.mapLayoutId = LAYOUT_ROUTE101;
            SetInstantOWESpawnTimer();
            EXPECT(!Test_IsWaitingForOWESpawn());
            Test_StartWildOWESpawnCooldown();
            gMapHeader.mapLayoutId = LAYOUT_PRIVATE_ISLAND_UNDERWATER;
            SetMinimumOWESpawnTimer();
        }
        if (frame == 479)
            SetInstantOWESpawnTimer();
        EXPECT(Test_IsWaitingForOWESpawn());
    }
    EXPECT(!Test_IsWaitingForOWESpawn());
    gMapHeader.mapLayoutId = saved;
}
