#include "global.h"
#include "berry.h"
#include "clock.h"
#include "play_time.h"
#include "private_garden.h"
#include "private_island.h"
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
static void UpdatePerMinute(bool32 updateRegionalTrees);

void InitTimeBasedEvents(void)
{
    FlagSet(FLAG_SYS_CLOCK_SET);
    RtcCalcLocalTime();
    gSaveBlock2Ptr->adventuraLastBerryMinute = AdventuraTime_GetElapsedSeconds() / 60;
    VarSet(VAR_DAYS, (u16)AdventuraTime_GetDay());
    gSaveBlock2Ptr->adventuraLastDailyDay = (u32)AdventuraTime_GetDay();
}

void DoTimeBasedEvents(void)
{
    bool32 clockSet;

    if (InPokemonCenter())
        return;

    clockSet = FlagGet(FLAG_SYS_CLOCK_SET);
    if (clockSet)
    {
        RtcCalcLocalTime();
        UpdatePerDay(&gLocalTime);
    }

    // Older homeowners may never have set the bedroom clock. The private
    // garden still runs on played minutes, with the original regional gate intact.
    if (clockSet || PrivateIsland_HasChalet())
        UpdatePerMinute(clockSet);
}

void UpdateDailySeed(void)
{
    gSaveBlock1Ptr->dailySeed = Random32();
}

static void UpdatePerDay(struct Time *localTime)
{
    u16 *days = GetVarPointer(VAR_DAYS);
    u32 currentDay = (u32)AdventuraTime_GetDay();
    u32 remaining = currentDay - gSaveBlock2Ptr->adventuraLastDailyDay;

    if (remaining != 0)
    {
        ClearDailyFlags();
        UpdateDailySeed();
        // The inherited consumers accept u16. Feed the entire elapsed span in
        // bounded chunks: saturation at 65535 changes cyclic weather, Birch,
        // Mirage and Frontier state, while truncation can suppress the event.
        while (remaining != 0)
        {
            u16 span = remaining > 1000 ? 1000 : remaining;
            UpdateDewfordTrendPerDay(span);
            UpdateTVShowsPerDay(span);
            UpdateWeatherPerDay(span);
            UpdatePartyPokerusTime(span);
            UpdateMirageRnd(span);
            UpdateBirchState(span);
            UpdateFrontierManiac(span);
            UpdateFrontierGambler(span);
            UpdateDaysPassedSinceFormChange(span);
            SetRandomLotteryNumber(span);
            remaining -= span;
        }
        SetShoalItemFlag(1);
        DailyResetApricornTrees();
        gSaveBlock2Ptr->adventuraLastDailyDay = currentDay;
    }
    *days = (u16)currentDay;
}

static void UpdatePerMinute(bool32 updateRegionalTrees)
{
    u32 now = AdventuraTime_GetElapsedSeconds() / 60;
    u32 last = gSaveBlock2Ptr->adventuraLastBerryMinute;

    // Berry growth keeps its original minute-of-play pacing. The virtual day
    // governs daily events, not a 48x acceleration of existing crops.
    if (now > last)
    {
        u32 elapsed = now - last;
        s32 span = elapsed > 0x7FFFFFFF ? 0x7FFFFFFF : elapsed;
        if (updateRegionalTrees)
            BerryTreeTimeUpdate(span);
        PrivateGarden_CropTimeUpdate(span);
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

// The clock follows play time, so nobody is asked for an hour: the first look only shows it running.
void StartWallClock(void)
{
    SetMainCallback2(CB2_ViewWallClock);
    gMain.savedCallback = ReturnFromStartWallClock;
}
