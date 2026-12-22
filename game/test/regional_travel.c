#include "global.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "load_save.h"
#include "item.h"
#include "mail.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "regional_travel.h"
#include "regions.h"
#include "string_util.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"

void TestCreateShedinja(enum Species preEvoSpecies, enum Species postEvoSpecies, struct Pokemon *mon);

static void ResetTravel(void)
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

static struct Pokemon *MakePartyMon(u32 slot, enum Species species)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
    CreateMon(mon, species, 20, 12345, OTID_STRUCT_PRESET(54321));
    CalculateMonStats(mon);
    CalculatePlayerPartyCount();
    return mon;
}

static u32 MonId(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_REGIONAL_ID);
}

static u32 HashBytes(u32 hash, const void *data, u32 size)
{
    const u8 *bytes = data;
    while (size--)
        hash = (hash ^ *bytes++) * 16777619;
    return hash;
}

static u32 TravelStateHash(void)
{
    u32 hash = 2166136261u;
    hash = HashBytes(hash, gSaveBlock1Ptr, sizeof(*gSaveBlock1Ptr));
    hash = HashBytes(hash, gSaveBlock2Ptr, sizeof(*gSaveBlock2Ptr));
    hash = HashBytes(hash, gSaveBlock3Ptr, sizeof(*gSaveBlock3Ptr));
    hash = HashBytes(hash, gPokemonStoragePtr, sizeof(*gPokemonStoragePtr));
    hash = HashBytes(hash, gParties[B_TRAINER_PLAYER], sizeof(gParties[B_TRAINER_PLAYER]));
    hash = HashBytes(hash, &gPartiesCount[B_TRAINER_PLAYER], sizeof(gPartiesCount[B_TRAINER_PLAYER]));
    return HashBytes(hash, &gCurrentRegion, sizeof(gCurrentRegion));
}

static u32 CountIdentity(u32 identity)
{
    u32 box, slot, count = 0;
    for (slot = 0; slot < PARTY_SIZE; slot++)
        if (GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_SPECIES) != SPECIES_NONE
         && MonId(&gParties[B_TRAINER_PLAYER][slot]) == identity)
            count++;
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (slot = 0; slot < IN_BOX_COUNT; slot++)
            if (GetBoxMonDataAt(box, slot, MON_DATA_SPECIES) != SPECIES_NONE
             && GetBoxMonDataAt(box, slot, MON_DATA_REGIONAL_ID) == identity)
                count++;
    return count;
}

TEST("Regional travel identity uses all twenty bits without changing Pokemon data")
{
    struct Pokemon mon;
    u32 identity = 0;
    PARAMETRIZE { identity = 1; }
    PARAMETRIZE { identity = 0x55555; }
    PARAMETRIZE { identity = REGIONAL_ID_MAX; }
    CreateMon(&mon, SPECIES_PIKACHU, 20, 12345, OTID_STRUCT_PRESET(54321));
    SetMonData(&mon, MON_DATA_REGIONAL_ID, &identity);
    EXPECT_EQ(MonId(&mon), identity);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_PERSONALITY), 12345);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_OT_ID), 54321);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SANITY_IS_BAD_EGG), FALSE);
    EXPECT_EQ(sizeof(struct BoxPokemon), 80);
    EXPECT_EQ(sizeof(struct Pokemon), 100);
}

TEST("Regional travel gives distinct references to individuals with identical personality and OT")
{
    ResetTravel();
    MakePartyMon(0, SPECIES_PIKACHU);
    MakePartyMon(1, SPECIES_PIKACHU);
    EXPECT(RegionalTravel_RecordDeparture(REGION_JOHTO));
    EXPECT_EQ(gSaveBlock3Ptr->region.regionalTravel.teams[1].count, 0);
    EXPECT_EQ(MonId(&gParties[B_TRAINER_PLAYER][0]), 1);
    EXPECT_EQ(MonId(&gParties[B_TRAINER_PLAYER][1]), 2);
}

TEST("Regional travel supports every directed pair and same-region return")
{
    u32 source = REGION_KANTO, target = REGION_KANTO;
    u32 s, t;
    struct RegionalTravelRequest request;
    for (s = REGION_KANTO; s <= REGION_HOENN; s++)
        for (t = REGION_KANTO; t <= REGION_HOENN; t++)
            PARAMETRIZE { source = s; target = t; }
    ResetTravel();
    MakePartyMon(0, SPECIES_PIKACHU);
    ASSUME(RegionalTravel_RecordDeparture(source));
    SetCurrentRegion(source);
    request = (struct RegionalTravelRequest){target, REGIONAL_TEAM_KEEP, FALSE, FALSE};
    EXPECT_EQ(RegionalTravel_Commit(&request), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(gCurrentRegion, target);
    EXPECT_EQ(gSaveBlock2Ptr->currentRegion, target);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(CountIdentity(1), 1);
}

TEST("Regional travel refuses the retired per-region team recall without mutation")
{
    struct RegionalTravelRequest request = {REGION_JOHTO, REGIONAL_TEAM_RECALL, FALSE, FALSE};
    u32 before;
    ResetTravel();
    MakePartyMon(0, SPECIES_PIKACHU);
    ASSUME(RegionalTravel_RecordDeparture(REGION_JOHTO));
    before = TravelStateHash();
    EXPECT_EQ(RegionalTravel_Commit(&request), REGIONAL_TRAVEL_NO_MEMORY);
    EXPECT_EQ(TravelStateHash(), before);
}

TEST("Regional travel keep-current validates usability without healing or storage side effects")
{
    struct RegionalTravelRequest request = {REGION_JOHTO, REGIONAL_TEAM_KEEP, FALSE, FALSE};
    struct Pokemon beforeParty;
    u32 hp = 7, status = STATUS1_POISON, boxesBefore;
    ResetTravel();
    MakePartyMon(0, SPECIES_PIKACHU);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP, &hp);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_STATUS, &status);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_WORLD_RIBBON, &(u8){TRUE});
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_ASSIGNED_TITLE, &(u8){12});
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_ASSIGNED_TITLE), 12);
    gSaveBlock2Ptr->followerSlot = 1;
    beforeParty = gParties[B_TRAINER_PLAYER][0];
    boxesBefore = HashBytes(0, gPokemonStoragePtr, sizeof(*gPokemonStoragePtr));
    EXPECT_EQ(RegionalTravel_Commit(&request), REGIONAL_TRAVEL_OK);
    EXPECT_EQ(memcmp(&beforeParty, &gParties[B_TRAINER_PLAYER][0], sizeof(beforeParty)), 0);
    EXPECT_EQ(HashBytes(0, gPokemonStoragePtr, sizeof(*gPokemonStoragePtr)), boxesBefore);
    EXPECT_EQ(gSaveBlock2Ptr->followerSlot, 1);
    hp = 0;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP, &hp);
    boxesBefore = TravelStateHash();
    EXPECT_EQ(RegionalTravel_Commit(&request), REGIONAL_TRAVEL_NO_USABLE_MON);
    EXPECT_EQ(TravelStateHash(), boxesBefore);
}

TEST("Regional travel allocation exhaustion does not partially assign IDs or replace memory")
{
    u32 before;
    ResetTravel();
    MakePartyMon(0, SPECIES_PIKACHU);
    MakePartyMon(1, SPECIES_BULBASAUR);
    gSaveBlock3Ptr->region.regionalTravel.nextIdentity = REGIONAL_ID_MAX;
    before = TravelStateHash();
    EXPECT(!RegionalTravel_RecordDeparture(REGION_JOHTO));
    EXPECT_EQ(TravelStateHash(), before);
    EXPECT_EQ(MonId(&gParties[B_TRAINER_PLAYER][0]), 0);
    EXPECT_EQ(MonId(&gParties[B_TRAINER_PLAYER][1]), 0);
}

TEST("Regional travel egg hatch retains the individual's identity")
{
    u32 egg = TRUE;
    ResetTravel();
    MakePartyMon(0, SPECIES_TOGEPI);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_IS_EGG, &egg);
    ASSUME(RegionalTravel_RecordDeparture(REGION_JOHTO));
    gSpecialVar_0x8004 = 0;
    ScriptHatchMon();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_IS_EGG), FALSE);
    EXPECT_EQ(MonId(&gParties[B_TRAINER_PLAYER][0]), 1);
}

TEST("Regional travel split evolution keeps the Ninjask reference and assigns Shedinja a new identity")
{
    struct Pokemon *original;
    u32 species = SPECIES_NINJASK;
    ResetTravel();
    original = MakePartyMon(0, SPECIES_NINCADA);
    ASSUME(RegionalTravel_RecordDeparture(REGION_JOHTO));
    ASSUME(AddBagItem(ITEM_POKE_BALL, 1));
    SetMonData(original, MON_DATA_SPECIES, &species);
    SetMonData(original, MON_DATA_WORLD_RIBBON, &(u8){TRUE});
    SetMonData(original, MON_DATA_ASSIGNED_TITLE, &(u8){12});
    TestCreateShedinja(SPECIES_NINCADA, SPECIES_NINJASK, original);
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 2);
    EXPECT_EQ(GetMonData(original, MON_DATA_SPECIES), SPECIES_NINJASK);
    EXPECT_EQ(MonId(original), 1);
    EXPECT_EQ(GetMonData(original, MON_DATA_ASSIGNED_TITLE), 12);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_ASSIGNED_TITLE), 0);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_SHEDINJA);
    EXPECT_EQ(MonId(&gParties[B_TRAINER_PLAYER][1]), 0);
    EXPECT(RegionalTravel_RecordDeparture(REGION_KANTO));
    EXPECT_EQ(MonId(&gParties[B_TRAINER_PLAYER][1]), 2);
    EXPECT_EQ(CountIdentity(1), 1);
    EXPECT_EQ(CountIdentity(2), 1);
}

TEST("Regional travel opening predicates use actual starter handovers rather than narration bits")
{
    ResetTravel();
    FlagClear(GetBadgeFlag(REGION_KANTO, 0));
    FlagClear(GetBadgeFlag(REGION_JOHTO, 0));
    FlagClear(GetBadgeFlag(REGION_HOENN, 0));
    FlagClear(FLAG_HOENN_CHAMPION);
    gSaveBlock2Ptr->kantoIntroDone = TRUE;
    gSaveBlock2Ptr->johtoIntroDone = TRUE;
    gSaveBlock2Ptr->hoennIntroDone = TRUE;
    FlagSet(FLAG_SYS_POKEMON_GET);
    VarSet(VAR_LITTLEROOT_INTRO_STATE, 7);
    EXPECT(!RegionalTravel_IsOpeningComplete(REGION_HOENN));
    VarSet(VAR_BIRCH_LAB_STATE, 2);
    EXPECT(!RegionalTravel_IsOpeningComplete(REGION_HOENN));
    VarSet(VAR_BIRCH_LAB_STATE, 3);
    EXPECT(RegionalTravel_IsOpeningComplete(REGION_HOENN));
    VarSet(VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 2);
    EXPECT(!RegionalTravel_IsOpeningComplete(REGION_KANTO));
    VarSet(VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 4);
    EXPECT(RegionalTravel_IsOpeningComplete(REGION_KANTO));
    FlagSet(FLAG_JOHTO_STARTER_CHOSEN);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, 1);
    EXPECT(!RegionalTravel_IsOpeningComplete(REGION_JOHTO));
    VarSet(VAR_NEWBARKTOWN_LABSTATE, 2);
    EXPECT(RegionalTravel_IsOpeningComplete(REGION_JOHTO));
}

TEST("Regional travel mature regional progress overrides stale opening variables")
{
    u32 region = REGION_KANTO;
    PARAMETRIZE { region = REGION_KANTO; }
    PARAMETRIZE { region = REGION_JOHTO; }
    PARAMETRIZE { region = REGION_HOENN; }
    ResetTravel();
    EXPECT(RegionalTravel_IsOpeningComplete(region));
}

TEST("Regional travel unfinished opening refuses new choices without mutation")
{
    struct RegionalTravelRequest request = {REGION_JOHTO, REGIONAL_TEAM_KEEP, FALSE, FALSE};
    u32 before;
    ResetTravel();
    MakePartyMon(0, SPECIES_PIKACHU);
    ASSUME(RegionalTravel_RecordDeparture(REGION_JOHTO));
    FlagClear(GetBadgeFlag(REGION_JOHTO, 0));
    before = TravelStateHash();
    EXPECT_EQ(RegionalTravel_Commit(&request), REGIONAL_TRAVEL_OPENING);
    EXPECT_EQ(TravelStateHash(), before);
}

TEST("Regional travel walk-in entrances keep one team without changing campaign")
{
    u32 map;
    PARAMETRIZE { map = MAP_SLATEPORT_CITY_BATTLE_TENT_LOBBY; }
    PARAMETRIZE { map = MAP_VERDANTURF_TOWN_BATTLE_TENT_LOBBY; }
    PARAMETRIZE { map = MAP_FALLARBOR_TOWN_BATTLE_TENT_LOBBY; }
    PARAMETRIZE { map = MAP_TRAINER_HILL_ENTRANCE; }
    PARAMETRIZE { map = MAP_SEVEN_ISLAND_TRAINER_TOWER; }
    ResetTravel();
    SetCurrentRegion(REGION_JOHTO);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SEVEN_ISLAND);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SEVEN_ISLAND);
    gMapHeader.regionMapSectionId = MAPSEC_SEVEN_ISLAND;
    MakePartyMon(0, SPECIES_PIKACHU);
    EXPECT(RegionalTravel_TryEnterWalkInFacility(MAP_GROUP(map), MAP_NUM(map)));
    for (u32 i = 0; i < REGIONAL_CAMPAIGNS; i++)
        EXPECT_EQ(gSaveBlock3Ptr->region.regionalTravel.teams[i].count, 0);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(GetActiveRegion(), REGION_JOHTO);
}

TEST("Regional travel facility refusal is atomic and repair permits retry")
{
    u32 before;
    ResetTravel();
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SLATEPORT_CITY);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SLATEPORT_CITY);
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    MakePartyMon(0, SPECIES_PIKACHU);
    ASSUME(RegionalTravel_RecordDeparture(REGION_HOENN));
    gParties[B_TRAINER_PLAYER][1] = gParties[B_TRAINER_PLAYER][0];
    CalculatePlayerPartyCount();
    before = TravelStateHash();
    EXPECT(!RegionalTravel_TryEnterWalkInFacility(MAP_GROUP(MAP_TRAINER_HILL_ENTRANCE), MAP_NUM(MAP_TRAINER_HILL_ENTRANCE)));
    EXPECT_EQ(TravelStateHash(), before);
    ZeroMonData(&gParties[B_TRAINER_PLAYER][1]);
    CalculatePlayerPartyCount();
    EXPECT(RegionalTravel_TryEnterWalkInFacility(MAP_GROUP(MAP_TRAINER_HILL_ENTRANCE), MAP_NUM(MAP_TRAINER_HILL_ENTRANCE)));
}

TEST("Regional travel neutral source and non-entry destinations preserve the earlier capture")
{
    u32 map, before;
    PARAMETRIZE { map = MAP_REGION_HUB; }
    PARAMETRIZE { map = MAP_SS_TIDAL_CORRIDOR; }
    PARAMETRIZE { map = MAP_SLATEPORT_CITY; }
    PARAMETRIZE { map = MAP_SLATEPORT_CITY_BATTLE_TENT_CORRIDOR; }
    ResetTravel();
    MakePartyMon(0, SPECIES_PIKACHU);
    ASSUME(RegionalTravel_RecordDeparture(REGION_JOHTO));
    MakePartyMon(1, SPECIES_BULBASAUR);
    gMapHeader.regionMapSectionId = MAPSEC_NEW_BARK_TOWN;
    before = TravelStateHash();
    EXPECT(RegionalTravel_TryEnterWalkInFacility(MAP_GROUP(map), MAP_NUM(map)));
    EXPECT_EQ(TravelStateHash(), before);
    gMapHeader.regionMapSectionId = MAPSEC_TRAINER_TOWER;
    before = TravelStateHash();
    EXPECT(RegionalTravel_TryEnterWalkInFacility(MAP_GROUP(MAP_TRAINER_HILL_ENTRANCE), MAP_NUM(MAP_TRAINER_HILL_ENTRANCE)));
    EXPECT_EQ(TravelStateHash(), before);
}
