#include "global.h"
#include "battle.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "battle_setup.h"
#include "bug_contest.h"
#include "data.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "item_menu.h"
#include "item_use.h"
#include "link.h"
#include "menu.h"
#include "random.h"
#include "regions.h"
#include "safari_zone.h"
#include "script.h"
#include "script_movement.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "trainer_hill.h"
#include "vs_seeker.h"
#include "constants/battle_setup.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/region_flags.h"
#include "constants/script_commands.h"
#include "constants/songs.h"

#define DOUBLE_REMATCH (1 << 15)

struct ScriptedRematch
{
    const u8 *script;
    u16 trainerA;
    u16 trainerBAndFormat;
    const u8 *introText;
    const u8 *defeatTextA;
    const u8 *defeatTextB;
};

struct RematchSpeech
{
    const u8 *script;
    const u8 *introText;
    const u8 *defeatText;
};

struct RematchOffer
{
    u32 trainerA:12;
    u32 trainerB:12;
    u32 localId:7; // only map trainers get an offer, never the player
    u32 doubles:1;
};

STATIC_ASSERT(MAX_TRAINERS_COUNT <= (1 << 12), TrainersMustFitInRematchOffer);
STATIC_ASSERT(OBJECT_EVENT_TEMPLATES_COUNT < (1 << 7), LocalIdsMustFitInRematchOffer);
STATIC_ASSERT(sizeof(struct RematchOffer) == 4, RematchOfferMustStayCompact);

extern const struct ScriptedRematch gVsSeekerScriptedRematches[];
extern const struct RematchSpeech gVsSeekerRematchSpeeches[];

static EWRAM_DATA struct RematchOffer sOffers[OBJECT_EVENTS_COUNT];
static EWRAM_DATA u8 sOfferCount;
static EWRAM_DATA u16 sOfferMap;

static const u8 sWaitForResponses[] = {
    MOVEMENT_ACTION_DELAY_16,
    MOVEMENT_ACTION_DELAY_16,
    MOVEMENT_ACTION_DELAY_16,
    MOVEMENT_ACTION_STEP_END
};
static const u8 sAccept[] = {MOVEMENT_ACTION_EMOTE_DOUBLE_EXCL_MARK, MOVEMENT_ACTION_STEP_END};
static const u8 sDecline[] = {MOVEMENT_ACTION_EMOTE_X, MOVEMENT_ACTION_STEP_END};
static const u8 sUnfought[] = {MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK, MOVEMENT_ACTION_STEP_END};

static bool32 ValidTrainer(u32 trainer)
{
    return trainer != TRAINER_NONE && trainer < TRAINERS_COUNT && GetTrainerPartySizeFromId(trainer) != 0;
}

static bool32 WasTrainerDefeated(u16 trainer)
{
    if (HasTrainerBeenFought(trainer))
        return TRUE;

    // Lorelei’s League can reset individual results. The Kanto title still proves
    // her defeat when the original house event makes her available in the field.
    if (trainer == TRAINER_ELITE_FOUR_LORELEI)
        return HasTrainerBeenFought(TRAINER_ELITE_FOUR_LORELEI_2) || FlagGet(FLAG_KANTO_CHAMPION);
    if (trainer == TRAINER_LEADER_KOGA)
        return HasTrainerBeenFought(TRAINER_KOGA_1) || HasTrainerBeenFought(TRAINER_KOGA_2)
            || FlagGet(FLAG_JOHTO_CHAMPION);
    return FALSE;
}

static bool32 ResolveTrainer(const u8 *script, struct RematchOffer *offer)
{
    if (script == NULL)
        return FALSE;

    if (*script == SCR_OP_TRAINERBATTLE)
    {
        const TrainerBattleParameter *battle = (const TrainerBattleParameter *)(script + 1);
        offer->trainerA = battle->params.opponentA;
        offer->trainerB = battle->params.opponentB;
        offer->doubles = battle->params.isDoubleBattle || battle->params.mode == TRAINER_BATTLE_REMATCH_DOUBLE;
        return ValidTrainer(offer->trainerA);
    }

    // Only the original battle arguments are read. Never run dialogue or story code to
    // identify a trainer: branches may already be past the original battle on this save.
    for (const struct ScriptedRematch *entry = gVsSeekerScriptedRematches; entry->script != NULL; entry++)
    {
        if (entry->script == script && ValidTrainer(entry->trainerA))
        {
            offer->trainerA = entry->trainerA;
            offer->trainerB = entry->trainerBAndFormat & ~DOUBLE_REMATCH;
            offer->doubles = (entry->trainerBAndFormat & DOUBLE_REMATCH) != 0;
            if (WasTrainerDefeated(offer->trainerA)
             && (offer->trainerB == TRAINER_NONE || WasTrainerDefeated(offer->trainerB)))
                return TRUE;
        }
    }
    return ValidTrainer(offer->trainerA);
}

static u16 GetOriginalTrainer(u16 trainer)
{
    // The same interviewers rotate through six original rosters and three routes.
    if (trainer >= TRAINER_GABBY_AND_TY_1 && trainer <= TRAINER_GABBY_AND_TY_6)
        return TRAINER_GABBY_AND_TY_1;

    s32 family = TrainerIdToRematchTableId(gRematchTable, trainer);
    return family >= 0 ? gRematchTable[family].trainerIds[0] : trainer;
}

static u32 CountRegionBadges(enum Region region)
{
    u32 badges = 0;
    for (u32 i = 0; i < NUM_BADGES; i++)
        badges += HasBadge(region, i) != FALSE;
    return badges;
}

u16 GetRematchTrainerIdVSSeeker(u16 trainer)
{
    if (trainer == TRAINER_ELITE_FOUR_LORELEI && FlagGet(FLAG_KANTO_CHAMPION))
        return TRAINER_ELITE_FOUR_LORELEI_2;

    s32 family = TrainerIdToRematchTableId(gRematchTable, trainer);
    if (family < 0)
        return trainer;

    const u16 *teams = gRematchTable[family].trainerIds;
    u32 unlocked = REMATCHES_COUNT - 1;
    if (trainer >= SINNOH_TRAINER_ID_OFFSET || family >= REMATCH_KANTO_START)
    {
        bool32 sinnoh = trainer >= SINNOH_TRAINER_ID_OFFSET;
        u32 badges = CountRegionBadges(sinnoh ? REGION_SINNOH : REGION_KANTO);
        unlocked = (badges >= 3) + (badges >= 5) + (badges >= 7)
                 + (FlagGet(sinnoh ? FLAG_SINNOH_CHAMPION : FLAG_KANTO_CHAMPION) != FALSE);
    }
    else if (family < REMATCH_SPECIAL_TRAINER_START && CountRegionBadges(REGION_HOENN) < OW_REMATCH_BADGE_COUNT)
        unlocked = 0;
    else if (family >= REMATCH_SPECIAL_TRAINER_START && family < REMATCH_ELITE_FOUR_ENTRIES)
    {
        if (!FlagGet(FLAG_HOENN_CHAMPION) || (family == REMATCH_WATTSON && !FlagGet(FLAG_WATTSON_REMATCH_AVAILABLE)))
            unlocked = 0;
        else if (!FlagGet(FLAG_WATTSON_REMATCH_AVAILABLE))
            unlocked = 1;
    }
    else if (family == REMATCH_WALLY_VR && !FlagGet(FLAG_DEFEATED_WALLY_VICTORY_ROAD))
        unlocked = 0;

    u16 team = teams[0];
    for (u32 i = 1; i <= unlocked && teams[i] != TRAINER_NONE; i++)
    {
        if (!HasTrainerBeenFought(team))
            break;
        team = teams[i];
    }
    return team;
}

bool32 IsVsSeekerEnabled(void)
{
    return I_VS_SEEKER_CHARGING != 0 && CheckBagHasItem(ITEM_VS_SEEKER, 1);
}

void InitVsSeekerCharge(void)
{
#if FREE_MATCH_CALL == FALSE
    gSaveBlock1Ptr->trainerRematchStepCounter = VSSEEKER_RECHARGE_STEPS;
#endif
}

static u32 GetCharge(void)
{
#if FREE_MATCH_CALL == FALSE
    return (u8)gSaveBlock1Ptr->trainerRematchStepCounter;
#else
    return 0;
#endif
}

void ClearVsSeekerOffers(void)
{
    sOfferCount = 0;
}

bool8 UpdateVsSeekerStepCounter(void)
{
#if FREE_MATCH_CALL == FALSE
    u32 charge = GetCharge();
    if (charge != VSSEEKER_RECHARGE_STEPS && IsVsSeekerEnabled())
    {
        gSaveBlock1Ptr->trainerRematchStepCounter = min(charge + 1, VSSEEKER_RECHARGE_STEPS);
        if (charge < VSSEEKER_RECHARGE_STEPS && charge + 1 == VSSEEKER_RECHARGE_STEPS)
        {
            ClearVsSeekerOffers();
            return TRUE;
        }
    }
#endif
    return FALSE;
}

void MapResetTrainerRematches(u16 mapGroup, u16 mapNum)
{
    if (((mapGroup << 8) | mapNum) != sOfferMap)
        ClearVsSeekerOffers();
}

static bool32 InPokemonLeague(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    return (map >= MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM && map <= MAP_EVER_GRANDE_CITY_HALL5)
        || map == MAP_EVER_GRANDE_CITY_HALL_OF_FAME
        || (map >= MAP_POKEMON_LEAGUE_AARON_ROOM && map <= MAP_POKEMON_LEAGUE_HALL_OF_FAME_ROOM)
        || (map >= MAP_JOHTO_POKEMON_LEAGUE_WILLS_ROOM && map <= MAP_JOHTO_POKEMON_LEAGUE_HALL_OF_FAME)
        || (map >= MAP_POKEMON_LEAGUE_LORELEIS_ROOM && map <= MAP_POKEMON_LEAGUE_HALL_OF_FAME);
}

bool32 IsValidLocationForVsSeeker(void)
{
    return I_VS_SEEKER_CHARGING != 0 && !InPokemonLeague() && !InUnionRoom() && !InTrainerHillChallenge()
        && !InBattlePike() && CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE
        && !GetSafariZoneFlag() && !GetBugContestFlag();
}

static bool32 OnScreen(const struct ObjectEvent *object)
{
    if (!object->active || object->isPlayer || object->invisible || object->offScreen
     || object->mapGroup != gSaveBlock1Ptr->location.mapGroup || object->mapNum != gSaveBlock1Ptr->location.mapNum
     || object->spriteId >= MAX_SPRITES)
        return FALSE;

    s16 x, y;
    PlayerGetDestCoords(&x, &y);
    return abs(x - object->currentCoords.x) <= 7 && abs(y - object->currentCoords.y) <= 5
        && gSprites[object->spriteId].inUse && !gSprites[object->spriteId].invisible
        && gSprites[object->spriteId].data[0] == object - gObjectEvents;
}

static const struct RematchOffer *FindOffer(u32 localId)
{
    for (u32 i = 0; i < sOfferCount; i++)
        if (sOffers[i].localId == localId)
            return &sOffers[i];
    return NULL;
}

bool32 VsSeekerHasTrainerOffer(u16 trainer)
{
    if (trainer == TRAINER_NONE || sOfferCount == 0)
        return FALSE;

    trainer = GetOriginalTrainer(trainer);
    for (u32 i = 0; i < sOfferCount; i++)
    {
        if (GetOriginalTrainer(sOffers[i].trainerA) == trainer
         || GetOriginalTrainer(sOffers[i].trainerB) == trainer)
            return TRUE;
    }
    return FALSE;
}

static bool32 CanFightOffer(const struct RematchOffer *offer)
{
    u32 usable = 0;
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
        if (mon->hp != 0 && GetValidBattlePartySpecies(mon) != SPECIES_NONE)
            usable++;
    }
    bool32 doubles = offer->doubles || offer->trainerB != TRAINER_NONE
        || GetTrainerBattleType(GetRematchTrainerIdVSSeeker(offer->trainerA)) == TRAINER_BATTLE_TYPE_DOUBLES;
    return usable >= (doubles ? 2 : 1);
}

static void PlayResponse(u8 localId, const u8 *movement)
{
    ScriptMovement_StartObjectMovementScript(localId, gSaveBlock1Ptr->location.mapNum,
                                             gSaveBlock1Ptr->location.mapGroup, movement);
}

#if !TESTING
static
#endif
bool32 RollVsSeekerResponse(void)
{
    return Random() & 1;
}

static void CollectResponses(void)
{
    // Keep rejected candidates in a local list too, so another object representing the
    // same combat never gets a second roll.
    u32 seen[OBJECT_EVENTS_COUNT];
    u32 count = 0;

    for (u8 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *object = &gObjectEvents[i];
        struct RematchOffer offer = {.localId = object->localId};

        if (!OnScreen(object) || !ResolveTrainer(GetObjectEventScriptPointerByObjectEventId(i), &offer))
            continue;

        u16 first = GetOriginalTrainer(offer.trainerA);
        u16 second = offer.trainerB == TRAINER_NONE ? TRAINER_NONE : GetOriginalTrainer(offer.trainerB);
        if (!WasTrainerDefeated(first) || (second != TRAINER_NONE && !WasTrainerDefeated(second)))
        {
            UnfreezeObjectEvent(&gObjectEvents[i]);
            PlayResponse(offer.localId, sUnfought);
            continue;
        }
        if (!CanFightOffer(&offer))
            continue;

        u32 key = (min(first, second) << 11) | max(first, second);
        u32 index;
        for (index = 0; index < count && seen[index] != key; index++)
            ;
        if (index != count)
            continue;
        seen[count++] = key;
        UnfreezeObjectEvent(&gObjectEvents[i]);

        if (RollVsSeekerResponse())
        {
            sOffers[sOfferCount++] = offer;
            PlayResponse(offer.localId, sAccept);
        }
        else
        {
            PlayResponse(offer.localId, sDecline);
        }
    }
}

static void Task_ShowVsSeekerResponses(u8 taskId)
{
    if (!ScriptMovement_IsObjectMovementFinished(LOCALID_PLAYER, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup))
        return;

    if (sOfferCount == 0)
    {
        DisplayItemMessageOnField(taskId, VSSeeker_Text_TrainersNotReady, Task_ItemUse_CloseMessageBoxAndReturnToField_VsSeeker);
    }
    else
    {
        ClearDialogWindowAndFrame(0, TRUE);
        ScriptUnfreezeObjectEvents();
        UnlockPlayerFieldControls();
        DestroyTask(taskId);
    }
}

static void Task_PollVsSeekerEffect(u8 taskId)
{
    if (++gTasks[taskId].data[0] == 31 || gTasks[taskId].data[0] == 42)
        PlaySE(SE_CONTEST_MONS_TURN);

    if (FieldEffectActiveListContains(FLDEFF_USE_VS_SEEKER))
        return;

    CollectResponses();
    if (sOfferCount != 0)
        PlaySE(SE_PIN);
    PlayResponse(LOCALID_PLAYER, sWaitForResponses);
    gTasks[taskId].func = Task_ShowVsSeekerResponses;
}

void Task_InitVsSeekerAndCheckForTrainersOnScreen(u8 taskId)
{
    u32 charge = GetCharge();
    if (charge < VSSEEKER_RECHARGE_STEPS)
    {
        ConvertIntToDecimalStringN(gStringVar1, VSSEEKER_RECHARGE_STEPS - charge, STR_CONV_MODE_LEFT_ALIGN, 3);
        DisplayItemMessageOnField(taskId, VSSeeker_Text_BatteryNotChargedNeedXSteps, Task_ItemUse_CloseMessageBoxAndReturnToField_VsSeeker);
        return;
    }

#if FREE_MATCH_CALL == FALSE
    gSaveBlock1Ptr->trainerRematchStepCounter = 0;
#endif
    ClearVsSeekerOffers();
    sOfferMap = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    FieldEffectStart(FLDEFF_USE_VS_SEEKER);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].func = Task_PollVsSeekerEffect;
}

bool32 VsSeekerCanTalkForRematch(u8 localId)
{
    return sOfferCount != 0 && FindOffer(localId) != NULL && IsValidLocationForVsSeeker();
}

void VsSeekerFinishBattle(u8 localId)
{
    const struct RematchOffer *offer = FindOffer(localId);
    if (offer != NULL)
        sOffers[offer - sOffers] = sOffers[--sOfferCount];
}

void VsSeekerRecordVariantDefeated(u16 trainer)
{
    // The League uses its own flags to track the active run. A standalone replay
    // must not advance that run or cause its script to skip the original battle.
    if (trainer != TRAINER_NONE && trainer != GetOriginalTrainer(trainer)
     && TrainerIdToRematchTableId(gRematchTable, trainer) >= 0)
        SetTrainerFlag(trainer);
}

// Loads the lines said before the battle and on defeat. As when identifying the trainer,
// the original script is only read: it may already be past the battle on this save.
static void LoadRematchSpeech(const u8 *script, const struct RematchOffer *offer)
{
    if (script == NULL)
        return;

    if (*script == SCR_OP_TRAINERBATTLE)
    {
        const TrainerBattleParameter *battle = (const TrainerBattleParameter *)(script + 1);
        TRAINER_BATTLE_PARAM.introTextA = battle->params.introTextA;
        TRAINER_BATTLE_PARAM.defeatTextA = battle->params.defeatTextA;
        TRAINER_BATTLE_PARAM.defeatTextB = battle->params.defeatTextB;
        for (const struct RematchSpeech *entry = gVsSeekerRematchSpeeches; entry->script != NULL; entry++)
        {
            if (entry->script == script)
            {
                TRAINER_BATTLE_PARAM.introTextA = (u8 *)entry->introText;
                TRAINER_BATTLE_PARAM.defeatTextA = (u8 *)entry->defeatText;
                break;
            }
        }
        return;
    }

    for (const struct ScriptedRematch *entry = gVsSeekerScriptedRematches; entry->script != NULL; entry++)
    {
        if (entry->script == script && entry->trainerA == offer->trainerA)
        {
            TRAINER_BATTLE_PARAM.introTextA = (u8 *)entry->introText;
            TRAINER_BATTLE_PARAM.defeatTextA = (u8 *)entry->defeatTextA;
            TRAINER_BATTLE_PARAM.defeatTextB = (u8 *)entry->defeatTextB;
            break;
        }
    }
}

void PrepareVsSeekerRematch(struct ScriptContext *ctx)
{
    const struct RematchOffer *offer = FindOffer(gSpecialVar_LastTalked);
    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);
    gSpecialVar_Result = FALSE;

    if (offer == NULL || !CanFightOffer(offer))
        return;

    InitTrainerBattleParameter();
    TRAINER_BATTLE_PARAM.objEventLocalIdA = offer->localId;
    TRAINER_BATTLE_PARAM.opponentA = GetRematchTrainerIdVSSeeker(offer->trainerA);
    u16 second = offer->trainerB;
    if (second != TRAINER_NONE)
        TRAINER_BATTLE_PARAM.opponentB = GetRematchTrainerIdVSSeeker(second);
    TRAINER_BATTLE_PARAM.isDoubleBattle = offer->doubles;
    LoadRematchSpeech(GetObjectEventScriptPointerByObjectEventId(gSelectedObjectEvent), offer);
    gSpecialVar_Result = TRUE;
}

void StartVsSeekerRematch(struct ScriptContext *ctx)
{
    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);
    BattleSetup_StartVsSeekerBattle();
    ctx->waitAfterCallNative = TRUE;
}

// Retain special ids used by the original charging script.
void VsSeekerFreezeObjectsAfterChargeComplete(void)
{
    ScriptContext_Enable();
}

void VsSeekerResetObjectMovementAfterChargeComplete(void)
{
}

void NativeVsSeekerRematchId(struct ScriptContext *ctx)
{
    u16 trainer = ScriptReadHalfword(ctx);
    if (ctx->breakOnTrainerBattle && HasTrainerBeenFought(trainer))
        StopScript(ctx);
}
