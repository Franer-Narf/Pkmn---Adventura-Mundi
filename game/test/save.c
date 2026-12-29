#include "global.h"
#include "agb_flash.h"
#include "battle_setup.h"
#include "berry.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "main.h"
#include "malloc.h"
#include "pokemon_storage_system.h"
#include "private_island.h"
#include "save.h"
#include "gba/flash_internal.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/region_flags.h"
#include "constants/region_vars.h"
#include "constants/trainers.h"
#include "test/test.h"

static u32 IndexOfByteNotEqual(const void *buf, u8 value, u32 size)
{
    const u8 *bytes = buf;
    u32 i;

    for (i = 0; i < size; i++)
    {
        if (bytes[i] != value)
            return i;
    }
    return size;
}

static void WriteCraftedOutOfRangeIdSector(u16 flashSector)
{
    memset(&gSaveDataBuffer, 0xFF, sizeof(gSaveDataBuffer));
    gSaveDataBuffer.id = 0xFFFF;
    gSaveDataBuffer.signature = SECTOR_SIGNATURE;
    gSaveDataBuffer.checksum = 0;
    gSaveDataBuffer.counter = 0;
    ASSUME(ProgramFlashSectorAndVerify(flashSector, (u8 *)&gSaveDataBuffer) == 0);
}

// Slot 1 with every logical id present and an odd counter so CopySaveSlotData
// reads flash sectors 14-27 (save slot 2).
static void WriteValidSlot1WithOddCounter(void)
{
    u32 i;

    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        memset(&gSaveDataBuffer, 0, sizeof(gSaveDataBuffer));
        gSaveDataBuffer.id = i;
        gSaveDataBuffer.signature = SECTOR_SIGNATURE;
        gSaveDataBuffer.counter = 1;
        gSaveDataBuffer.checksum = 0;
        ASSUME(ProgramFlashSectorAndVerify(i, (u8 *)&gSaveDataBuffer) == 0);
    }
}

// Pin the save ABI. SavePatch also reads these constants for its sector checks.
#define T_SAVEBLOCK1_SIZE 15560
#define T_SAVEBLOCK2_SIZE 3924
#define T_SAVEBLOCK3_SIZE 1408
#define T_POKEMONSTORAGE_SIZE 35032

TEST("SaveBlock1 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock1), T_SAVEBLOCK1_SIZE);
}

TEST("SaveBlock2 keeps the Adventura Mundi marker and bank data")
{
    EXPECT_EQ(sizeof(struct SaveBlock2), T_SAVEBLOCK2_SIZE);
}

TEST("SaveBlock3 is backwards compatible")
{
    EXPECT_EQ(sizeof(struct SaveBlock3), T_SAVEBLOCK3_SIZE);
}

TEST("PokemonStorage is backwards compatible")
{
    EXPECT_EQ(sizeof(struct PokemonStorage), T_POKEMONSTORAGE_SIZE);
}

#undef T_SAVEBLOCK1_SIZE
#undef T_SAVEBLOCK2_SIZE
#undef T_SAVEBLOCK3_SIZE
#undef T_POKEMONSTORAGE_SIZE

// The runner owns timer 2. Sharing it with flash programming can trip the
// watchdog during a write, especially after other tests in the same worker.
static void BeginFlashTest(void)
{
    if (!gFlashMemoryPresent)
        CheckForFlashMemory();
    ASSUME(gFlashMemoryPresent);
    SetFlashTimerIntr(3, &gIntrTable[2]); // Serial link is idle in these tests.
    ClearSaveData();
}

static void EndFlashTest(void)
{
    IntrFunc unused;
    SetFlashTimerIntr(2, &unused); // Restore the flash driver without replacing the watchdog.
    RestoreSerialTimer3IntrHandlers();
}

// A sector with SECTOR_SIGNATURE and id 0xFFFF used to index locations[] and
// 1 << id past gRamSaveSectorLocations (NUM_SECTORS_PER_SLOT == 14).
TEST("LoadGameSave ignores flash sectors with out-of-range ids")
{
    u32 slot = 0;

    PARAMETRIZE { slot = 0; } // GetSaveValidStatus + CopySaveSlotData on slot 1
    PARAMETRIZE { slot = 1; } // GetSaveValidStatus + CopySaveSlotData on slot 2

    BeginFlashTest();
    if (slot == 1)
        WriteValidSlot1WithOddCounter();
    WriteCraftedOutOfRangeIdSector(slot * NUM_SECTORS_PER_SLOT);
    if (slot == 0)
        WriteCraftedOutOfRangeIdSector(NUM_SECTORS_PER_SLOT);

    memset(gSaveBlock1Ptr, 0xA5, sizeof(struct SaveBlock1));
    memset(gSaveBlock2Ptr, 0x5A, sizeof(struct SaveBlock2));
    memset(gPokemonStoragePtr, 0x3C, sizeof(struct PokemonStorage));

    LoadGameSave(SAVE_NORMAL);

    EXPECT_EQ(IndexOfByteNotEqual(gSaveBlock1Ptr, 0xA5, sizeof(struct SaveBlock1)), sizeof(struct SaveBlock1));
    EXPECT_EQ(IndexOfByteNotEqual(gSaveBlock2Ptr, 0x5A, sizeof(struct SaveBlock2)), sizeof(struct SaveBlock2));
    EXPECT_EQ(IndexOfByteNotEqual(gPokemonStoragePtr, 0x3C, sizeof(struct PokemonStorage)), sizeof(struct PokemonStorage));
    EndFlashTest();
}

// Recreate the historical long SaveBlock1 tail using a nonzero word beyond
// today's final chunk. The same cartridge is then tested with a torn write,
// a duplicate ID, or a damaged checksum; none should receive a version verdict.
TEST("Save version refusal distinguishes intact older layouts from damaged slots")
{
    enum { INTACT, MIXED_COUNTER, DUPLICATE_ID, DAMAGED };
    const u32 flagOffset = offsetof(struct SaveBlock1, flags) + FLAG_QOL_SHARED_EXP / 8;
    const u8 flagMask = 1u << (FLAG_QOL_SHARED_EXP % 8);
    u32 version = 3, fault = INTACT, expected = SAVE_STATUS_EMPTY, reason = SAVE_VERSION_REFUSAL_TOO_OLD;
    PARAMETRIZE { }
    PARAMETRIZE { version = SAVE_FORMAT_LAYOUT_MIN - 1; }
    PARAMETRIZE { version = SAVE_FORMAT_LAYOUT_MIN; expected = SAVE_STATUS_OK; reason = SAVE_VERSION_REFUSAL_NONE; }
    PARAMETRIZE { version = SAVE_FORMAT_VERSION + 1; reason = SAVE_VERSION_REFUSAL_TOO_NEW; }
    PARAMETRIZE { version = 15; }
    PARAMETRIZE { fault = MIXED_COUNTER; expected = SAVE_STATUS_CORRUPT; reason = SAVE_VERSION_REFUSAL_NONE; }
    PARAMETRIZE { fault = DUPLICATE_ID; expected = SAVE_STATUS_CORRUPT; reason = SAVE_VERSION_REFUSAL_NONE; }
    PARAMETRIZE { fault = DAMAGED; expected = SAVE_STATUS_CORRUPT; reason = SAVE_VERSION_REFUSAL_NONE; }
    PARAMETRIZE { version = SAVE_FORMAT_VERSION; fault = DAMAGED; expected = SAVE_STATUS_CORRUPT; reason = SAVE_VERSION_REFUSAL_NONE; }

    BeginFlashTest();
    for (u32 i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        memset(&gSaveDataBuffer, 0, sizeof(gSaveDataBuffer));
        gSaveDataBuffer.signature = SECTOR_SIGNATURE;
        gSaveDataBuffer.id = i;
        if (i == SECTOR_ID_SAVEBLOCK2)
        {
            gSaveDataBuffer.data[offsetof(struct SaveBlock2, saveVersion)] = version;
            gSaveDataBuffer.checksum = version << 8;
            if (version >= SAVE_FORMAT_LAYOUT_MIN)
            {
                const u32 magicWord = 'A' | ('M' << 8) | ('N' << 16) | ('D' << 24);
                memcpy(&gSaveDataBuffer.data[offsetof(struct SaveBlock2, adventuraMagic)], ADVENTURA_SAVE_MAGIC, ADVENTURA_SAVE_MAGIC_SIZE);
                gSaveDataBuffer.checksum += (magicWord & 0xFFFF) + (magicWord >> 16);
            }
        }
        if (i == SECTOR_ID_SAVEBLOCK1_START + flagOffset / SECTOR_DATA_SIZE)
        {
            gSaveDataBuffer.data[flagOffset % SECTOR_DATA_SIZE] = flagMask;
            u32 word = (u32)flagMask << (8 * (flagOffset % 4));
            gSaveDataBuffer.checksum = word + (word >> 16);
        }
        if (version == 3 && i == SECTOR_ID_SAVEBLOCK1_END)
        {
            gSaveDataBuffer.data[SECTOR_DATA_SIZE - 4] = 1;
            gSaveDataBuffer.checksum = 1;
        }
        if (i == SECTOR_ID_PKMN_STORAGE_END)
        {
            if (fault == MIXED_COUNTER)
                gSaveDataBuffer.counter = 2;
            if (fault == DUPLICATE_ID)
                gSaveDataBuffer.id = SECTOR_ID_PKMN_STORAGE_START;
            if (fault == DAMAGED)
                gSaveDataBuffer.checksum++;
        }
        ASSUME(ProgramFlashSectorAndVerify(i, (u8 *)&gSaveDataBuffer) == 0);
    }
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), expected);
    EXPECT_EQ(gSaveVersionRefusal, reason);
    if (reason != SAVE_VERSION_REFUSAL_NONE || expected == SAVE_STATUS_OK)
        EXPECT_EQ(gSaveBlock1Ptr->flags[FLAG_QOL_SHARED_EXP / 8] & flagMask,
                  expected == SAVE_STATUS_OK ? flagMask : 0);
    EndFlashTest();
}

TEST("Original v14 saves are refused without migration")
{
    struct Pokemon mon;
    struct BoxPokemon *records[] = {
        &GetSavedPlayerPartyMon(PARTY_SIZE - 1)->box,
        GetBoxedMonPtr(TOTAL_BOXES_COUNT - 1, IN_BOX_COUNT - 1),
        &gPokemonStoragePtr->fusions[MAX_FUSION_STORAGE - 1].box,
        &gSaveBlock1Ptr->daycare.mons[DAYCARE_MON_COUNT - 1].mon,
        &gSaveBlock3Ptr->region.route5DayCareMon.mon,
    };

    BeginFlashTest();
    CreateMon(&mon, SPECIES_CHANSEY, 100, 12345, OTID_STRUCT_PRESET(54321));
    SetMonData(&mon, MON_DATA_NICKNAME, COMPOUND_STRING("ABCDEFGHIJKL"));
    SetMonData(&mon, MON_DATA_WORLD_RIBBON, &(u8){TRUE});
    SetMonData(&mon, MON_DATA_REGIONAL_ID, &(u32){0xFFFFF});
    mon.hp -= 99;
    SetBoxMonData(&mon.box, MON_DATA_HP_LOST, &(u16){99});

    // Write the v14 header by byte offset: the two unused bits were unspecified.
    // Also seed both upper hpLost bits to detect migration missing a container.
    ((u8 *)&mon.box)[0x13] |= 0x80;
    ((u8 *)&mon.box)[0x1F] |= 0xB0;
    for (u32 i = 1; i < ARRAY_COUNT(records); i++)
        *records[i] = mon.box;
    gParties[B_TRAINER_PLAYER][PARTY_SIZE - 1] = mon;
    gSaveBlock2Ptr->saveVersion = 14;
    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_EMPTY);
    EXPECT_EQ(gSaveVersionRefusal, SAVE_VERSION_REFUSAL_TOO_OLD);
    EndFlashTest();
}

static void StartOwnSave(u32 version)
{
    BeginFlashTest();
    ClearSav1();
    gSaveBlock2Ptr->saveVersion = version;
    memcpy(gSaveBlock2Ptr->adventuraMagic, ADVENTURA_SAVE_MAGIC, ADVENTURA_SAVE_MAGIC_SIZE);
    memset(&gPokemonStoragePtr->sinnohBerries, 0, sizeof(gPokemonStoragePtr->sinnohBerries));
}

TEST("A v16 save loads with an empty Sinnoh and becomes v17")
{
    StartOwnSave(16);
    FlagSet(FLAG_BADGE01_GET);
    VarSet(VAR_HOENN_BASE, 1234);
    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    ClearSav1();
    memset(&gSaveBlock1Ptr->sinnoh, 0xA5, sizeof(gSaveBlock1Ptr->sinnoh));
    gPokemonStoragePtr->sinnohBerries.trees[0].berry = BERRY_ID_ENIGMA;

    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(gSaveVersionRefusal, SAVE_VERSION_REFUSAL_NONE);
    EXPECT_EQ(gSaveBlock2Ptr->saveVersion, SAVE_FORMAT_VERSION);
    EXPECT(FlagGet(FLAG_BADGE01_GET));
    EXPECT_EQ(VarGet(VAR_HOENN_BASE), 1234);
    EXPECT_EQ(IndexOfByteNotEqual(&gSaveBlock1Ptr->sinnoh, 0, sizeof(gSaveBlock1Ptr->sinnoh)), sizeof(gSaveBlock1Ptr->sinnoh));
    // new_game.inc does not run for this player, so loading plants the trees.
    EXPECT_EQ(GetBerryTypeByBerryTreeId(BERRY_TREE_SINNOH_FLOAROMATOWN_1), BERRY_ID_ORAN);
    EXPECT_EQ(GetStageByBerryTreeId(BERRY_TREE_SINNOH_FLOAROMATOWN_1), BERRY_STAGE_BERRIES);
    EndFlashTest();
}

TEST("A new day clears the daily flags of Sinnoh and nothing else in its bank")
{
    memset(gSaveBlock1Ptr->sinnoh.flags, 0xFF, sizeof(gSaveBlock1Ptr->sinnoh.flags));
    ClearDailyFlags();
    EXPECT(!FlagGet(SINNOH_DAILY_FLAGS_START));
    EXPECT(!FlagGet(SINNOH_DAILY_FLAGS_START + SINNOH_DAILY_FLAGS_SIZE * 8 - 1));
    EXPECT(FlagGet(SINNOH_DAILY_FLAGS_START + SINNOH_DAILY_FLAGS_SIZE * 8));
    EXPECT(FlagGet(FLAG_SINNOH_BADGE_8));
    memset(gSaveBlock1Ptr->sinnoh.flags, 0, sizeof(gSaveBlock1Ptr->sinnoh.flags));
}

// v2.4 adds up fewer bytes of the last sector of SaveBlock1 and of PokemonStorage. The checksum
// must match there too, or that build calls the save damaged instead of newer.
static bool32 OldBuildReadsSector(u32 sectorId, u32 oldChunkSize)
{
    for (u32 i = 0; i < NUM_SECTORS_PER_SLOT * NUM_SAVE_SLOTS; i++)
    {
        u32 checksum = 0;

        ReadFlash(i, 0, (u8 *)&gSaveDataBuffer, SECTOR_SIZE);
        if (gSaveDataBuffer.signature != SECTOR_SIGNATURE || gSaveDataBuffer.id != sectorId)
            continue;
        for (u32 j = 0; j < oldChunkSize; j += sizeof(u32))
            checksum += *(u32 *)&gSaveDataBuffer.data[j];
        return (u16)((checksum >> 16) + checksum) == gSaveDataBuffer.checksum;
    }
    return FALSE;
}

TEST("The TM pocket of a v16 save moves to its new place")
{
    StartOwnSave(16);
    gSaveBlock2Ptr->encryptionKey = 0x12345678;
    SetBagItemsPointers();
    struct ItemSlot old[BAG_TMHM_COUNT_V16] = {{ITEM_TM_FOCUS_PUNCH, 1 ^ 0x5678}, {ITEM_HM_DIVE, 1 ^ 0x5678}};
    old[BAG_TMHM_COUNT_V16 - 1] = (struct ItemSlot){ITEM_TM_DARK_PULSE, 1 ^ 0x5678};
    memcpy(gSaveBlock1Ptr->bag.firstTMsHMs, old, sizeof(old));
    memset(gSaveBlock1Ptr->sinnoh.TMsHMs, 0, sizeof(gSaveBlock1Ptr->sinnoh.TMsHMs));

    CopyPartyAndObjectsFromSave();
    EXPECT_EQ(gSaveBlock2Ptr->saveVersion, SAVE_FORMAT_VERSION);
    EXPECT(CheckBagHasItem(ITEM_TM_FOCUS_PUNCH, 1));
    EXPECT(CheckBagHasItem(ITEM_HM_DIVE, 1));
    EXPECT(CheckBagHasItem(ITEM_TM_DARK_PULSE, 1));
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_TM_FOCUS_PUNCH), 1);
    EndFlashTest();
}

TEST("Every machine fits in the pocket and survives a reload")
{
    StartOwnSave(SAVE_FORMAT_VERSION);
    SetBagItemsPointers();
    ClearBag();
    for (u32 i = 1; i <= NUM_ALL_MACHINES; i++)
        EXPECT(AddBagItem(GetTMHMItemId(i), 1));
    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    // An older build finds the first ones where it looks for them.
    EXPECT_EQ(memcmp(gSaveBlock1Ptr->bag.firstTMsHMs, gSaveBlock1Ptr->sinnoh.TMsHMs, sizeof(gSaveBlock1Ptr->bag.firstTMsHMs)), 0);
    EXPECT(OldBuildReadsSector(SECTOR_ID_SAVEBLOCK1_END, 14752 - 3 * SECTOR_DATA_SIZE));
    ClearSav1();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    for (u32 i = 1; i <= NUM_ALL_MACHINES; i++)
        EXPECT_EQ(CountTotalItemQuantityInBag(GetTMHMItemId(i)), 1);

    // The copy of the bag that link rooms keep has them too, under another key.
    LoadPlayerBag();
    ClearBag();
    SavePlayerBag();
    EXPECT(CheckBagHasItem(GetTMHMItemId(NUM_ALL_MACHINES), 1));
    ClearBag();
    EndFlashTest();
}

TEST("Sinnoh progress survives a reload and older builds still read the sector")
{
    StartOwnSave(SAVE_FORMAT_VERSION);
    FlagSet(FLAG_SINNOH_BASE);
    FlagSet(FLAG_SINNOH_BADGE_8);
    FlagSet(TrainerIdToDefeatFlag(SINNOH_TRAINER_ID_OFFSET));
    FlagSet(TrainerIdToDefeatFlag(MAX_TRAINERS_COUNT - 1));
    VarSet(VAR_SINNOH_BASE, 0xFFFF);
    VarSet(VAR_SINNOH_END, 31);
    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);

    EXPECT(OldBuildReadsSector(SECTOR_ID_SAVEBLOCK1_END, 14752 - 3 * SECTOR_DATA_SIZE));

    ClearSav1();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT(FlagGet(FLAG_SINNOH_BASE));
    EXPECT(HasBadge(REGION_SINNOH, 7));
    EXPECT(!HasBadge(REGION_HOENN, 7));
    EXPECT(FlagGet(FLAG_SINNOH_TRAINER_BASE));
    EXPECT(FlagGet(FLAG_SINNOH_TRAINER_END));
    EXPECT(!FlagGet(FLAG_SINNOH_TRAINER_BASE + 1));
    EXPECT_EQ(VarGet(VAR_SINNOH_BASE), 0xFFFF);
    EXPECT_EQ(VarGet(VAR_SINNOH_END), 31);
    EndFlashTest();
}

TEST("Sinnoh berry trees grow, survive a reload and are not planted twice")
{
    const u32 picked = BERRY_TREE_SINNOH_FLOAROMATOWN_1, grown = BERRY_TREE_SINNOH_FLOAROMATOWN_2;

    StartOwnSave(SAVE_FORMAT_VERSION);
    ClearBerryTrees();
    PlantSinnohBerryTrees();
    struct BerryTree *hoenn = Alloc(sizeof(gSaveBlock1Ptr->berryTrees));
    memcpy(hoenn, gSaveBlock1Ptr->berryTrees, sizeof(gSaveBlock1Ptr->berryTrees));
    for (u32 i = 0; i < SINNOH_BERRY_TREES_COUNT; i++)
        EXPECT_EQ(GetStageByBerryTreeId(SINNOH_BERRY_TREE_ID_OFFSET + i), BERRY_STAGE_BERRIES);

    RemoveBerryTree(picked);
    RemoveBerryTree(grown);
    PlantBerryTree(grown, BERRY_ID_PECHA, BERRY_STAGE_PLANTED, TRUE);
    BerryTreeTimeUpdate(GetBerryTreeInfo(grown)->minutesUntilNextStage);
    EXPECT_EQ(GetStageByBerryTreeId(grown), BERRY_STAGE_SPROUTED);
    EXPECT_EQ(memcmp(hoenn, gSaveBlock1Ptr->berryTrees, sizeof(gSaveBlock1Ptr->berryTrees)), 0);
    Free(hoenn);

    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    EXPECT(OldBuildReadsSector(SECTOR_ID_PKMN_STORAGE_END, 34144 - 8 * SECTOR_DATA_SIZE));
    memset(&gPokemonStoragePtr->sinnohBerries, 0, sizeof(gPokemonStoragePtr->sinnohBerries));
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(GetStageByBerryTreeId(picked), BERRY_STAGE_NO_BERRY);
    EXPECT_EQ(GetBerryTypeByBerryTreeId(grown), BERRY_ID_PECHA);
    EXPECT_EQ(GetStageByBerryTreeId(grown), BERRY_STAGE_SPROUTED);
    EndFlashTest();
}

// Writing every Sinnoh id must leave the rest of the save alone, and the other way round.
TEST("Sinnoh flags and variables share no bytes with the other regions")
{
    ClearSav1();
    ClearSav3();
    struct SaveBlock1 *before = Alloc(sizeof(*before));
    *before = *gSaveBlock1Ptr;
    for (u32 flag = FLAG_SINNOH_BASE; flag <= FLAG_SINNOH_TRAINER_END; flag++)
        FlagSet(flag);
    for (u32 var = VAR_SINNOH_BASE; var <= VAR_SINNOH_END; var++)
        VarSet(var, 0xFFFF);
    EXPECT_EQ(memcmp(before, gSaveBlock1Ptr, offsetof(struct SaveBlock1, sinnoh)), 0);
    EXPECT_EQ(IndexOfByteNotEqual(&gSaveBlock3Ptr->region, 0, sizeof(gSaveBlock3Ptr->region)), sizeof(gSaveBlock3Ptr->region));
    const u32 banks = offsetof(struct SinnohSave, clearedObstacleBits) - offsetof(struct SinnohSave, vars);
    EXPECT_EQ(IndexOfByteNotEqual(gSaveBlock1Ptr->sinnoh.vars, 0xFF, banks), banks);
    EXPECT_EQ(IndexOfByteNotEqual(gSaveBlock1Ptr->sinnoh.clearedObstacleBits, 0, SINNOH_OBSTACLE_BYTES), SINNOH_OBSTACLE_BYTES);
    Free(before);
}

TEST("Ribbon titles set and clear on a boxed Pokemon across a flash reload")
{
    u8 selected;
    struct Pokemon mon;
    PARAMETRIZE { selected = 12; }
    PARAMETRIZE { selected = 0; }
    BeginFlashTest();
    gSaveBlock2Ptr->saveVersion = SAVE_FORMAT_VERSION;
    memcpy(gSaveBlock2Ptr->adventuraMagic, ADVENTURA_SAVE_MAGIC, ADVENTURA_SAVE_MAGIC_SIZE);
    CreateMon(&mon, SPECIES_CHANSEY, 20, 12345, OTID_STRUCT_PRESET(54321));
    SetMonData(&mon, MON_DATA_WORLD_RIBBON, &(u8){TRUE});
    SetMonData(&mon, MON_DATA_REGIONAL_ID, &(u32){0xFFFFF});
    struct BoxPokemon *pc = GetBoxedMonPtr(0, 0);
    *pc = mon.box;
    SetBoxMonData(pc, MON_DATA_ASSIGNED_TITLE, &(u8){12});
    if (!selected)
        SetBoxMonData(pc, MON_DATA_ASSIGNED_TITLE, &selected);
    ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
    *pc = (struct BoxPokemon){};
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
    EXPECT_EQ(GetBoxMonData(pc, MON_DATA_ASSIGNED_TITLE), selected);
    SetBoxMonData(pc, MON_DATA_ASSIGNED_TITLE, &(u8){0});
    EXPECT_EQ(memcmp(pc, &mon.box, sizeof(mon.box)), 0);
    EndFlashTest();
}

TEST("Regio access, option and existing EXP survive v16 migration and v17 reload")
{
    struct Pokemon *lead = &gParties[B_TRAINER_PLAYER][0];
    const u32 exp = 125123;

    StartOwnSave(16);
    FlagSet(FLAG_HOENN_CHAMPION);
    FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED);
    FlagSet(FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET);
    gSaveBlock2Ptr->optionsExpMultiplier = OPTIONS_EXP_MULT_1_5X;
    CreateMon(lead, SPECIES_SHUCKLE, 50, 0, OTID_STRUCT_PRESET(0));
    SetMonData(lead, MON_DATA_EXP, &exp);
    gPartiesCount[B_TRAINER_PLAYER] = 1;

    for (u32 pass = 0; pass < 2; pass++)
    {
        ASSUME(TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK);
        ClearSav1();
        gSaveBlock2Ptr->optionsExpMultiplier = OPTIONS_EXP_MULT_1X;
        ZeroPartyMons(gParties[B_TRAINER_PLAYER]);
        EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
        LoadPlayerParty();
        EXPECT_EQ(gSaveBlock2Ptr->saveVersion, SAVE_FORMAT_VERSION);
        EXPECT(PrivateIsland_CanTravel());
        EXPECT(PrivateIsland_HasChalet());
        EXPECT_EQ((u32)gSaveBlock2Ptr->optionsExpMultiplier, OPTIONS_EXP_MULT_1_5X);
        EXPECT_EQ(GetMonData(lead, MON_DATA_EXP), exp);
        EXPECT_EQ(GetMonData(lead, MON_DATA_LEVEL), 50);
    }
    EndFlashTest();
}
