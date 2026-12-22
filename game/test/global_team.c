#include "global.h"
#include "event_data.h"
#include "load_save.h"
#include "mail.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "overworld.h"
#include "regional_travel.h"
#include "regions.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/vars.h"

void RegionHub_ScrEnterRegion(struct ScriptContext *ctx);

static void ResetGlobalTravel(void)
{
    memset(gSaveBlock1Ptr, 0, sizeof(*gSaveBlock1Ptr));
    memset(gSaveBlock2Ptr, 0, sizeof(*gSaveBlock2Ptr));
    memset(gSaveBlock3Ptr, 0, sizeof(*gSaveBlock3Ptr));
    memset(gPokemonStoragePtr, 0, sizeof(*gPokemonStoragePtr));
    ZeroPlayerPartyMons();
    ClearAllMail();
    gSaveBlock3Ptr->region.regionalTravel.nextIdentity = 1;
    SetCurrentRegion(REGION_HOENN);
    FlagSet(GetBadgeFlag(REGION_KANTO, 0));
    FlagSet(GetBadgeFlag(REGION_JOHTO, 0));
    FlagSet(GetBadgeFlag(REGION_HOENN, 0));
    FlagSet(FLAG_HOENN_CHAMPION);
    for (u32 i = 1; i <= HOENN_DEX_COUNT / 2; i++)
        GetSetPokedexFlag(HoennToNationalOrder(i), FLAG_SET_CAUGHT);
    FlagSet(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED);
    SetWarpDestination(MAP_GROUP(MAP_REGION_HUB), MAP_NUM(MAP_REGION_HUB), 0, 16, 4);
}

static u32 HashData(const void *data, u32 size)
{
    const u8 *bytes = data;
    u32 hash = 2166136261u;
    while (size--)
        hash = (hash ^ *bytes++) * 16777619u;
    return hash;
}

static enum RegionalTravelResult TravelKeep(enum Region region)
{
    struct RegionalTravelRequest request = {region, REGIONAL_TEAM_KEEP, FALSE, FALSE};
    return RegionalTravel_Commit(&request);
}

TEST("Global team survives directed campaign crossings")
{
    struct Pokemon party[PARTY_SIZE];
    u32 storageHash, mailHash, i, value;
    ResetGlobalTravel();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        CreateMon(&gParties[B_TRAINER_PLAYER][i], SPECIES_PIKACHU, 20 + i, 12345, OTID_STRUCT_PRESET(54321));
        CalculateMonStats(&gParties[B_TRAINER_PLAYER][i]);
    }
    CalculatePlayerPartyCount();
    value = 0;
    SetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HP, &value);
    value = TRUE;
    SetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_IS_EGG, &value);
    ASSUME(GiveMailToMonByItemId(&gParties[B_TRAINER_PLAYER][1], ITEM_ORANGE_MAIL) < PARTY_SIZE);
    gSaveBlock2Ptr->followerSlot = 2;
    ASSUME(RegionalTravel_RecordDeparture(REGION_HOENN));
    memcpy(party, gParties[B_TRAINER_PLAYER], sizeof(party));
    storageHash = HashData(gPokemonStoragePtr, sizeof(*gPokemonStoragePtr));
    mailHash = HashData(gSaveBlock1Ptr->mail, sizeof(gSaveBlock1Ptr->mail));
    EXPECT_EQ(TravelKeep(REGION_JOHTO), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(TravelKeep(REGION_KANTO), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(TravelKeep(REGION_HOENN), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(TravelKeep(REGION_KANTO), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(TravelKeep(REGION_JOHTO), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(memcmp(party, gParties[B_TRAINER_PLAYER], sizeof(party)), 0);
    EXPECT_EQ(CalculatePlayerPartyCount(), PARTY_SIZE);
    EXPECT_EQ(HashData(gPokemonStoragePtr, sizeof(*gPokemonStoragePtr)), storageHash);
    EXPECT_EQ(HashData(gSaveBlock1Ptr->mail, sizeof(gSaveBlock1Ptr->mail)), mailHash);
    EXPECT_EQ(gSaveBlock2Ptr->followerSlot, 2);
    for (i = 0; i < REGIONAL_CAMPAIGNS; i++)
        EXPECT_EQ(gSaveBlock3Ptr->region.regionalTravel.teams[i].count, 0);
}

TEST("Global team travels with a full PC and one active Pokemon")
{
    struct Pokemon before, filler;
    u32 box, slot, storageHash;
    ResetGlobalTravel();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_BULBASAUR, 20, 12345, OTID_STRUCT_PRESET(54321));
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculatePlayerPartyCount();
    CreateMon(&filler, SPECIES_MAGIKARP, 5, 12345, OTID_STRUCT_PRESET(54321));
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (slot = 0; slot < IN_BOX_COUNT; slot++)
            SetBoxMonAt(box, slot, &filler.box);
    before = gParties[B_TRAINER_PLAYER][0];
    storageHash = HashData(gPokemonStoragePtr, sizeof(*gPokemonStoragePtr));
    EXPECT_EQ(TravelKeep(REGION_KANTO), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(memcmp(&before, &gParties[B_TRAINER_PLAYER][0], sizeof(before)), 0);
    EXPECT_EQ(HashData(gPokemonStoragePtr, sizeof(*gPokemonStoragePtr)), storageHash);
    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
}

TEST("Global team hub gate and canceled preview do not box the party")
{
    struct Pokemon before;
    u32 storageHash;
    struct RegionalTravelRequest request = {REGION_JOHTO, REGIONAL_TEAM_KEEP, FALSE, FALSE};
    struct RegionalTravelPreview preview;
    ResetGlobalTravel();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_PIKACHU, 20, 12345, OTID_STRUCT_PRESET(54321));
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculatePlayerPartyCount();
    before = gParties[B_TRAINER_PLAYER][0];
    storageHash = HashData(gPokemonStoragePtr, sizeof(*gPokemonStoragePtr));
    EXPECT_EQ(RegionalTravel_Preview(&request, &preview), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(memcmp(&before, &gParties[B_TRAINER_PLAYER][0], sizeof(before)), 0);
    VarSet(VAR_RESULT, 0);
    RegionHub_ScrEnterRegion(NULL);
    EXPECT_EQ(memcmp(&before, &gParties[B_TRAINER_PLAYER][0], sizeof(before)), 0);
    EXPECT_EQ(HashData(gPokemonStoragePtr, sizeof(*gPokemonStoragePtr)), storageHash);
}

TEST("Global team hub gate arms each regional whiteout destination")
{
    struct Pokemon before;
    ResetGlobalTravel();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_PIKACHU, 20, 12345, OTID_STRUCT_PRESET(54321));
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculatePlayerPartyCount();
    before = gParties[B_TRAINER_PLAYER][0];
    VarSet(VAR_RESULT, 0);
    RegionHub_ScrEnterRegion(NULL);
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapGroup, MAP_GROUP(MAP_PALLET_TOWN));
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapNum, MAP_NUM(MAP_PALLET_TOWN));
    VarSet(VAR_RESULT, 1);
    RegionHub_ScrEnterRegion(NULL);
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapGroup, MAP_GROUP(MAP_NEW_BARK_TOWN));
    EXPECT_EQ(gSaveBlock1Ptr->lastHealLocation.mapNum, MAP_NUM(MAP_NEW_BARK_TOWN));
    EXPECT_EQ(memcmp(&before, &gParties[B_TRAINER_PLAYER][0], sizeof(before)), 0);
}
