#include "global.h"
#include "berry.h"
#include "clock.h"
#include "play_time.h"
#include "dewford_trend.h"
#include "event_data.h"
#include "field_specials.h"
#include "field_weather.h"
#include "lottery_corner.h"
#include "main.h"
#include "overworld.h"
#include "pokerus.h"
#include "random.h"
#include "rtc.h"
#include "time_events.h"
#include "tv.h"
#include "wallclock.h"
#include "constants/form_change_types.h"
#include "apricorn_tree.h"

static void UpdatePerDay(struct Time *localTime);
static void UpdatePerMinute(struct Time *localTime);

void InitTimeBasedEvents(void)
{
    FlagSet(FLAG_SYS_CLOCK_SET);
    RtcCalcLocalTime();
    gSaveBlock2Ptr->adventuraLastBerryMinute = AdventuraTime_GetElapsedSeconds() / 60;
    VarSet(VAR_DAYS, (u16)AdventuraTime_GetDay());
}

void DoTimeBasedEvents(void)
{
    if (FlagGet(FLAG_SYS_CLOCK_SET) && !InPokemonCenter())
    {
        RtcCalcLocalTime();
        UpdatePerDay(&gLocalTime);
        UpdatePerMinute(&gLocalTime);
    }
}

void UpdateDailySeed(void)
{
    gSaveBlock1Ptr->dailySeed = Random32();
}

static void UpdatePerDay(struct Time *localTime)
{
    u16 *days = GetVarPointer(VAR_DAYS);
    u16 daysSince;
    u16 currentDay = (u16)AdventuraTime_GetDay();

    if (*days != currentDay)
    {
        daysSince = currentDay - *days;
        ClearDailyFlags();
        UpdateDailySeed();
        UpdateDewfordTrendPerDay(daysSince);
        UpdateTVShowsPerDay(daysSince);
        UpdateWeatherPerDay(daysSince);
        UpdatePartyPokerusTime(daysSince);
        UpdateMirageRnd(daysSince);
        UpdateBirchState(daysSince);
        UpdateFrontierManiac(daysSince);
        UpdateFrontierGambler(daysSince);
        SetShoalItemFlag(daysSince);
        SetRandomLotteryNumber(daysSince);
        UpdateDaysPassedSinceFormChange(daysSince);
        DailyResetApricornTrees();
        *days = currentDay;
    }
}

static void UpdatePerMinute(struct Time *localTime)
{
    u32 now = AdventuraTime_GetElapsedSeconds() / 60;
    u32 elapsed = now - gSaveBlock2Ptr->adventuraLastBerryMinute;

    // Berry growth keeps its original minute-of-play pacing. The virtual day
    // governs daily events, not a 48x acceleration of existing crops.
    if (elapsed != 0)
    {
        BerryTreeTimeUpdate(elapsed > 0x7FFFFFFF ? 0x7FFFFFFF : elapsed);
        gSaveBlock2Ptr->adventuraLastBerryMinute = now;
    }
}

void FormChangeTimeUpdate()
{
    s32 i;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        TryFormChange(&gParties[B_TRAINER_PLAYER][i], FORM_CHANGE_TIME_OF_DAY, B_TRAINER_PLAYER);
    }
}

static void ReturnFromStartWallClock(void)
{
    InitTimeBasedEvents();
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void StartWallClock(void)
{
    SetMainCallback2(CB2_StartWallClock);
    gMain.savedCallback = ReturnFromStartWallClock;
}
