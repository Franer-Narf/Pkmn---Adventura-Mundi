#include "global.h"
#include "vs_seeker.h"
#include "clock.h"
#include "new_game.h"
#include "bank.h"
#include "random.h"
#include "renewable_hidden_items.h"
#include "pokemon.h"
#include "daycare.h"
#include "egg_hatch.h"
#include "roamer.h"
#include "pokemon_size_record.h"
#include "script.h"
#include "lottery_corner.h"
#include "play_time.h"
#include "mauville_old_man.h"
#include "match_call.h"
#include "lilycove_lady.h"
#include "load_save.h"
#include "pokeblock.h"
#include "dewford_trend.h"
#include "berry.h"
#include "private_garden.h"
#include "rtc.h"
#include "easy_chat.h"
#include "event_data.h"
#include "money.h"
#include "trainer_hill.h"
#include "trainer_tower.h"
#include "tv.h"
#include "coins.h"
#include "text.h"
#include "overworld.h"
#include "mail.h"
#include "battle_records.h"
#include "item.h"
#include "pokedex.h"
#include "apprentice.h"
#include "frontier_util.h"
#include "pokedex.h"
#include "save.h"
#include "link_rfu.h"
#include "main.h"
#include "contest.h"
#include "item_menu.h"
#include "pokemon_storage_system.h"
#include "pokemon_jump.h"
#include "decoration_inventory.h"
#include "secret_base.h"
#include "string_util.h"
#include "player_pc.h"
#include "field_specials.h"
#include "berry_powder.h"
#include "mystery_gift.h"
#include "union_room_chat.h"
#include "constants/map_groups.h"
#include "constants/items.h"
#include "follower_npc.h"
#include "regions.h"
#include "rival_variant.h"
#include "constants/johto_flags.h"

extern const u8 EventScript_ResetAllMapFlags[];
extern const u8 EventScript_ResetAllMapFlagsFrlg[];

static void ClearFrontierRecord(void);
static void WarpToTruck(void);
static void ResetMiniGamesRecords(void);
static void ResetItemFlags(void);
static void ResetDexNav(void);
static void CreateAdventuraStarterEgg(void);

EWRAM_DATA bool8 gDifferentSaveFile = FALSE;
EWRAM_DATA bool8 gEnableContestDebugging = FALSE;

static const struct ContestWinner sContestWinnerPicDummy =
{
    .monName = _(""),
    .trainerName = _("")
};

void SetTrainerId(u32 trainerId, u8 *dst)
{
    dst[0] = trainerId;
    dst[1] = trainerId >> 8;
    dst[2] = trainerId >> 16;
    dst[3] = trainerId >> 24;
}

u32 GetTrainerId(u8 *trainerId)
{
    return (trainerId[3] << 24) | (trainerId[2] << 16) | (trainerId[1] << 8) | (trainerId[0]);
}

void CopyTrainerId(u8 *dst, u8 *src)
{
    s32 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        dst[i] = src[i];
}

static void InitPlayerTrainerId(void)
{
    u32 trainerId = (Random() << 16) | GetGeneratedTrainerIdLower();
    SetTrainerId(trainerId, gSaveBlock2Ptr->playerTrainerId);
}

// L=A isnt set here for some reason.
static void SetDefaultOptions(void)
{
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_MID;
    gSaveBlock2Ptr->optionsWindowFrameType = 0;
    // Sound (stereo) and Battle Scene (animations ON) are baked: both left the Options menu,
    // so force the correct value here for every new game.
    gSaveBlock2Ptr->optionsSound = OPTIONS_SOUND_STEREO;
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
    gSaveBlock2Ptr->optionsAutosave = FALSE;
    gSaveBlock2Ptr->optionsRunShortcut = OPTIONS_RUN_SHORTCUT_CURSOR;
    gSaveBlock2Ptr->optionsExpMultiplier = OPTIONS_EXP_MULT_1X;
    gSaveBlock2Ptr->optionsCatchMultiplier = OPTIONS_CATCH_MULT_1X;
    gSaveBlock2Ptr->optionsEncounterRate = OPTIONS_RATE_1X;
    gSaveBlock2Ptr->optionsMoneyLoss = OPTIONS_RATE_1X;
    gSaveBlock2Ptr->optionsNicknames = OPTIONS_NICKNAMES_ON;
    gSaveBlock2Ptr->optionsAreaMusic = FALSE;
    gSaveBlock2Ptr->regionMapZoom = FALSE;
}

static void ClearPokedexFlags(void)
{
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));
}

void ClearAllContestWinnerPics(void)
{
    s32 i;

    ClearContestWinnerPicsInContestHall();

    // Clear Museum paintings
    for (i = MUSEUM_CONTEST_WINNERS_START; i < NUM_CONTEST_WINNERS; i++)
        gSaveBlock1Ptr->contestWinners[i] = sContestWinnerPicDummy;
}

static void ClearFrontierRecord(void)
{
    CpuFill32(0, &gSaveBlock2Ptr->frontier, sizeof(gSaveBlock2Ptr->frontier));

    gSaveBlock2Ptr->frontier.opponentNames[0][0] = EOS;
    gSaveBlock2Ptr->frontier.opponentNames[1][0] = EOS;
}

static void WarpToTruck(void)
{
    // Begin in Hoenn's original moving truck; the international hub unlocks later.
    SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK),
                       WARP_ID_NONE, 2, 2);
    WarpIntoMap();
}

void Sav2_ClearSetDefault(void)
{
    ClearSav2();
    SetDefaultOptions();
}

void ResetMenuAndMonGlobals(void)
{
    gDifferentSaveFile = FALSE;
    ResetPokedexScrollPositions();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetBagScrollPositions();
    ResetPokeblockScrollPositions();
}

void NewGameInitData(void)
{
    u8 rivalName[PLAYER_NAME_LENGTH + 1];
    // The Oak intro's outfit picker sets VAR_PLAYER_PALETTE, but ClearSav1() below wipes all
    // SaveBlock1 vars. Carry the pick across (like rivalName) so the chosen outfit actually
    // reaches the overworld/battle player sprites.
    u16 playerOutfit = VarGet(VAR_PLAYER_PALETTE);
    if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
        RtcReset();

    // {RIVAL} is derived from the current region at text-expand time now (see string_util.c),
    // so no fixed rival name is stored here. The old per-region copy keyed on GetStartRegion(),
    // which was always REGION_HOENN (startRegion was never set), so only this EOS path ever ran.
    rivalName[0] = EOS;
    gDifferentSaveFile = TRUE;
    gSaveBlock2Ptr->encryptionKey = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetPokedex();
    ClearFrontierRecord();
    ClearSav1();
    ClearSav3();
    ClearAllMail();
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;
    gSaveBlock2Ptr->gcnLinkFlags = 0;
    // Keep the own save contract and separate regional progress banks.
    // The truck script marks the Hoenn arrival complete when the player exits it.
    gSaveBlock2Ptr->saveVersion = SAVE_FORMAT_VERSION;
    memcpy(gSaveBlock2Ptr->adventuraMagic, ADVENTURA_SAVE_MAGIC, ADVENTURA_SAVE_MAGIC_SIZE);
    // New Game over a loaded save keeps SaveBlock2 (options, by design), but these bytes belong
    // to the old file: its campaign region, its first-visit intros and its follower choice. Left
    // in place they skip the arrival scenes and route the hub as if the regions were visited.
    gSaveBlock2Ptr->currentRegion = REGION_HOENN;
    gSaveBlock2Ptr->kantoIntroDone = FALSE;
    gSaveBlock2Ptr->johtoIntroDone = FALSE;
    gSaveBlock2Ptr->hoennIntroDone = FALSE;
    gSaveBlock2Ptr->friendshipObedienceReady = TRUE; // nothing to migrate
    gSaveBlock2Ptr->regionBitsUnused = 0;
    gSaveBlock2Ptr->followerSlot = 0;
    gCurrentRegion = REGION_HOENN;
    // Stamp the obstacle table hash NOW, not on the first load. ClearSav3() just zeroed it, and
    // the hash check only runs on load — so without this, every tree cut and rock smashed during
    // the FIRST session would be wiped the first time the player reloads, as the 0 hash read as
    // "table changed". Bits are already zero here; this only records which table they belong to.
    ResyncClearedObstacleTable();
    InitPlayerTrainerId();
    PlayTimeCounter_Reset();
    ClearPokedexFlags();
    InitEventData();
    VarSet(VAR_PLAYER_PALETTE, playerOutfit); // restore the intro outfit pick wiped by ClearSav1
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    PlantSinnohBerryTrees();
    PrivateGarden_InitCrops();
    SetMoney(&gSaveBlock1Ptr->money, 3000);
    Bank_StartNewGame();
    SetCoins(0);
    ResetLinkContestBoolean();
    ResetGameStats();
    ClearAllContestWinnerPics();
    ClearPlayerLinkBattleRecords();
    InitSeedotSizeRecord();
    InitLotadSizeRecord();
    gPartiesCount[B_TRAINER_PLAYER] = 0;
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    DeactivateAllRoamers();
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
#if I_KEY_ITEM_WHEEL
    memset(gSaveBlock1Ptr->registeredItemsExtra, 0, sizeof(gSaveBlock1Ptr->registeredItemsExtra));
#endif //I_KEY_ITEM_WHEEL
    ClearBag();
    AddBagItem(ITEM_VS_SEEKER, 1);
    InitVsSeekerCharge();
    NewGameInitPCItems();
    ClearPokeblocks();
    ClearDecorationInventories();
    InitEasyChatPhrases();
    SetMauvilleOldMan();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    UpdateDailySeed();
    SetAllRenewableItemFlags();
    WarpToTruck();
    // All three regional banks coexist in one save, so initialize their map flags
    // even though the playable opening now starts only in Hoenn.
    RunScriptImmediately(EventScript_ResetAllMapFlags);
    RunScriptImmediately(EventScript_ResetAllMapFlagsFrlg);
    FlagSet(FLAG_GOT_VS_SEEKER);
    // Fixed per-region rival name (set above); restore for all regions (empty = Hoenn fallback).
    StringCopy(gSaveBlock1Ptr->rivalName, rivalName);
    // Initialize the reserved decor bit. The maps no longer contain those objects.
    FlagSet(FLAG_HIDE_JOHTO_DECOR);
    // Hide Silver until the Mr. Pokemon visit and the second Mr. Pokemon until the egg scene.
    FlagSet(FLAG_HIDE_SILVER_CHERRYGROVE);
    FlagSet(FLAG_HIDE_MRPOKEMON);
    // The Ilex Forest shrine cast is spawned by the Celebi cutscene (addobject) and by the
    // Hall of Fame second-chance clear - never at new game. None of the three flags was
    // registered here, so all three objects rendered from the first minute of a fresh save:
    // Celebi and Kurt loitering in the forest, and the post-game second Celebi standing one
    // tile below the shrine sign, fightable with no GS Ball, badge or story gate at all.
    FlagSet(FLAG_HIDE_CELEBI);
    FlagSet(FLAG_HIDE_ILEX_FOREST_KURT);
    FlagSet(FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI);
    // Seed these objects as hidden before their route-entry flagheaps run. The Radio Tower
    // grunt should appear during the takeover, not on an early visit; defeating him would
    // otherwise clear the stairs. Route 27 already hides Oak/Mary on the normal League route.
    FlagSet(FLAG_HIDE_ROCKET_GOLDENROD_RADIOTOWER_1);
    FlagSet(FLAG_HIDE_INDIGO_PLATEAU_MARY_OAK);
    // Goldenrod's flagheap sets these, but it runs only from Route 34's coord events. The rest
    // of its set must start hidden too: the Rockets, Bill (who would hand out Eevee early), the
    // Underground Kimono Girl and Silver, Petrel and the second Director.
    FlagSet(FLAG_HIDE_GOLDENROD_ROCKETS);
    FlagSet(FLAG_HIDE_GOLDENROD_BILL);
    FlagSet(FLAG_HIDE_GOLDENROD_UNDERGROUND_KIMONO);
    FlagSet(FLAG_HIDE_GOLDENROD_UNDERGROUND_SILVER);
    FlagSet(FLAG_HIDE_GOLDENROD_RADIOTOWER_PETREL);
    FlagSet(FLAG_HIDE_GOLDENROD_RADIOTOWER_DIRECTOR_2);
    // Mom's friend stands in the player's house until the lab scene swaps her home
    // (NewBarkTown_Lab clears this one and hides the other), so her own house starts empty.
    FlagSet(FLAG_HIDE_MOMS_FRIEND2);
    // Azalea's flagheap sets these six, which is the authors' statement that they must start
    // hidden - but it is reached only from Route 33's coord events, so a player who comes into
    // Ilex Forest from the Route 34 (Goldenrod) side meets all six. Three of the Farfetch'd sit
    // in one-tile-wide corridors of the maze, where an elevation-0 object blocks outright.
    FlagSet(FLAG_HIDE_ILEX_FOREST_MASTER);
    FlagSet(FLAG_HIDE_ILEX_FOREST_APPRENTICE);
    FlagSet(FLAG_HIDE_ILEX_FOREST_FARFETCHD_1);
    FlagSet(FLAG_HIDE_ILEX_FOREST_FARFETCHD_2);
    FlagSet(FLAG_HIDE_ILEX_FOREST_FARFETCHD_3);
    FlagSet(FLAG_HIDE_ILEX_FOREST_FARFETCHD_4);
    // HnS's new-game reset hides the gym leaders' post-League cameos too; the Johto Hall of Fame
    // shows them (JohtoPokemonLeague_HallOfFame_EventScript_SetFirstGameClearFlags). Unregistered,
    // all seven stood in the world from turn one with their after-the-League lines.
    FlagSet(FLAG_HIDE_DEPTSTORE_WHITNEY);
    FlagSet(FLAG_HIDE_BELLCHIME_MORTY);
    FlagSet(FLAG_HIDE_CAFE_JASMINE);
    FlagSet(FLAG_HIDE_OLIVINE_SABRINA);
    FlagSet(FLAG_HIDE_LAKE_PRYCE);
    FlagSet(FLAG_HIDE_DEN_CLAIR);
    FlagSet(FLAG_HIDE_ROUTE22_JANINE);
    ResetMiniGamesRecords();
    InitUnionRoomChatRegisteredTexts();
    InitLilycoveLady();
    ResetAllApprenticeData();
    ClearRankingHallRecords();
    InitMatchCallCounters();
    ClearMysteryGift();
    WipeTrainerNameRecords();
    ResetTrainerHillResults();
    ResetTrainerTowerResults();
    ResetContestLinkResults();
    ResetItemFlags();
    ResetDexNav();
    ClearFollowerNPCData();
    CreateAdventuraStarterEgg();
}

// Only a girl named Ari or a boy named Franer starts with the Egg. Anyone else starts with an empty party.
static void CreateAdventuraStarterEgg(void)
{
    enum Species species = gSaveBlock2Ptr->playerGender == FEMALE ? SPECIES_LATIAS : SPECIES_LATIOS;
    struct Pokemon *egg = &gParties[B_TRAINER_PLAYER][0];

    // A new file never needs the migrations for older Eggs, whether or not it has one.
    gSaveBlock2Ptr->starterEggStepsInitialized = TRUE;
    gSaveBlock2Ptr->starterLearnedDragonBreath = TRUE;
    if (RivalVariant_Get() == RIVAL_VARIANT_NONE)
        return;

    CreateEggWithStarterStats(egg, species, FALSE);
    MarkAdventuraStarterEgg(&egg->box);
    TeachStarterDragonBreath(&egg->box);
    gPartiesCount[B_TRAINER_PLAYER] = 1;
}

// The nature, IVs and EVs of the starter Egg. The 100 steps are its own: see MarkAdventuraStarterEgg.
void CreateEggWithStarterStats(struct Pokemon *egg, enum Species species, bool8 setHotSpringsLocation)
{
    u32 personality = GetMonPersonality(species, MON_GENDER_RANDOM, NATURE_SERIOUS, RANDOM_UNOWN_LETTER);
    u8 ev = ADVENTURA_STARTER_EGG_EV;
    u8 i;

    CreateEggWithPersonalityAndIVs(egg, species, setHotSpringsLocation, personality, ADVENTURA_STARTER_EGG_IV);
    for (i = 0; i < NUM_STATS; i++)
        SetMonData(egg, MON_DATA_HP_EV + i, &ev);
    CalculateMonStats(egg);
}

static void ResetMiniGamesRecords(void)
{
    CpuFill16(0, &gSaveBlock2Ptr->berryCrush, sizeof(struct BerryCrush));
    SetBerryPowder(&gSaveBlock2Ptr->berryCrush.berryPowderAmount, 0);
    ResetPokemonJumpRecords();
    CpuFill16(0, &gSaveBlock2Ptr->berryPick, sizeof(struct BerryPickingResults));
}

static void ResetItemFlags(void)
{
#if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_FIRST_TIME
    memset(&gSaveBlock3Ptr->itemFlags, 0, sizeof(gSaveBlock3Ptr->itemFlags));
#endif
}

static void ResetDexNav(void)
{
#if USE_DEXNAV_SEARCH_LEVELS == TRUE
    memset(gSaveBlock3Ptr->dexNavSearchLevels, 0, sizeof(gSaveBlock3Ptr->dexNavSearchLevels));
#endif
    gSaveBlock3Ptr->dexNavChain = 0;
}
