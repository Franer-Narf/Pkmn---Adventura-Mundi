#include "global.h"
#include "bank.h"
#include "play_time.h"
#include "field_player_avatar.h"
#include "event_data.h"
#include "rtc.h"
#include "constants/vars.h"

enum
{
    STOPPED,
    RUNNING,
    MAXED_OUT
};

static u8 sPlayTimeCounterState;

#define ADVENTURA_TIME_MARKER_WIP 0x4D41
#define ADVENTURA_TIME_MARKER 0x4D42
#define ADVENTURA_ROLLOVER_HOURS 378

static void AdventuraTime_Init(void)
{
    u16 oldMarker = gSaveBlock2Ptr->adventuraTimeMarker;

    if (oldMarker == ADVENTURA_TIME_MARKER)
        return;

    if (oldMarker != ADVENTURA_TIME_MARKER_WIP)
    {
        // Pre-2.1 own v16 saves have no rollovers. The former RTC offset and
        // berry timestamp cannot be interpreted as Adventura time state.
        gSaveBlock2Ptr->adventuraTime.rollovers = 0;
        gSaveBlock2Ptr->adventuraTime.rolloverHigh = 0;
        gSaveBlock2Ptr->adventuraLastBerryMinute = AdventuraTime_GetElapsedSeconds() / 60;
        // A claimed weekly TM retains its cooldown in the new virtual calendar.
        if (FlagGet(FLAG_RECEIVED_FANCLUB_TM_THIS_WEEK))
            VarSet(VAR_PACIFIDLOG_TM_RECEIVED_DAY, (u16)AdventuraTime_GetDay());
    }

    // WIP 2.1 used marker 0x4D41 and left 0xA4 reserved. Never read its
    // contents as a processed day. Anchor both old variants without awarding
    // daily progress that their old calendar cannot determine safely.
    gSaveBlock2Ptr->adventuraLastDailyDay = (u32)AdventuraTime_GetDay();
    VarSet(VAR_DAYS, (u16)AdventuraTime_GetDay());
    RtcCalcLocalTime();
    gSaveBlock2Ptr->adventuraTimeMarker = ADVENTURA_TIME_MARKER;
}

u64 AdventuraTime_GetElapsedSeconds(void)
{
    const u64 rollovers = ((u64)gSaveBlock2Ptr->adventuraTime.rolloverHigh << 32)
                        | gSaveBlock2Ptr->adventuraTime.rollovers;
    const u64 hours = rollovers * ADVENTURA_ROLLOVER_HOURS + gSaveBlock2Ptr->playTimeHours;
    return (hours * 60 + gSaveBlock2Ptr->playTimeMinutes) * 60 + gSaveBlock2Ptr->playTimeSeconds;
}

u16 AdventuraTime_GetElapsedHours16(void)
{
    return (u16)(AdventuraTime_GetElapsedSeconds() / 3600);
}

u64 AdventuraTime_GetDay(void)
{
    return AdventuraTime_GetElapsedSeconds() / ADVENTURA_DAY_SECONDS;
}

u16 AdventuraTime_GetCycleSecond(void)
{
    return AdventuraTime_GetElapsedSeconds() % ADVENTURA_DAY_SECONDS;
}

bool8 AdventuraTime_IsDay(void)
{
    return AdventuraTime_GetCycleSecond() < ADVENTURA_NIGHT_START_SECOND;
}

// The first part of the day.
bool8 AdventuraTime_IsDawn(void)
{
    return AdventuraTime_GetCycleSecond() < ADVENTURA_DAWN_END_SECOND;
}

// The last part of the day.
bool8 AdventuraTime_IsSunset(void)
{
    return AdventuraTime_IsDay() && AdventuraTime_GetCycleSecond() >= ADVENTURA_SUNSET_START_SECOND;
}

static void AdventuraTime_WrapVisibleHours(void)
{
    if (gSaveBlock2Ptr->playTimeHours < 998)
        return;

    gSaveBlock2Ptr->playTimeHours -= ADVENTURA_ROLLOVER_HOURS;
    if (++gSaveBlock2Ptr->adventuraTime.rollovers == 0)
        gSaveBlock2Ptr->adventuraTime.rolloverHigh++;
}


void PlayTimeCounter_Reset(void)
{
    sPlayTimeCounterState = STOPPED;

    gSaveBlock2Ptr->playTimeHours = 0;
    gSaveBlock2Ptr->playTimeMinutes = 0;
    gSaveBlock2Ptr->playTimeSeconds = 0;
    gSaveBlock2Ptr->playTimeVBlanks = 0;
    gSaveBlock2Ptr->adventuraTime.rollovers = 0;
    gSaveBlock2Ptr->adventuraTime.rolloverHigh = 0;
    gSaveBlock2Ptr->adventuraTimeMarker = ADVENTURA_TIME_MARKER;
    gSaveBlock2Ptr->adventuraLastBerryMinute = 0;
    gSaveBlock2Ptr->adventuraLastDailyDay = 0;
}

void PlayTimeCounter_Start(void)
{
    sPlayTimeCounterState = RUNNING;

    AdventuraTime_Init();
    AdventuraTime_WrapVisibleHours();
    Bank_OpenAccount(); // Files from before v1.4 may still have it closed. Also settles the interest.
}

void PlayTimeCounter_Stop(void)
{
    sPlayTimeCounterState = STOPPED;
}

void PlayTimeCounter_Update(void)
{
    if (sPlayTimeCounterState != RUNNING)
        return;

    gSaveBlock2Ptr->playTimeVBlanks++;
    UpdateSpinData();

    if (gSaveBlock2Ptr->playTimeVBlanks < 60)
        return;

    gSaveBlock2Ptr->playTimeVBlanks = 0;
    gSaveBlock2Ptr->playTimeSeconds++;

    if (gSaveBlock2Ptr->playTimeSeconds < 60)
        return;

    gSaveBlock2Ptr->playTimeSeconds = 0;
    gSaveBlock2Ptr->playTimeMinutes++;

    if (gSaveBlock2Ptr->playTimeMinutes == 60)
    {
        gSaveBlock2Ptr->playTimeMinutes = 0;
        gSaveBlock2Ptr->playTimeHours++;
        AdventuraTime_WrapVisibleHours();
    }
    if (gSaveBlock2Ptr->playTimeMinutes == 0 || gSaveBlock2Ptr->playTimeMinutes == ADVENTURA_DAY_SECONDS / 60)
        Bank_UpdateInterest();
}

void PlayTimeCounter_SetToMax(void)
{
    sPlayTimeCounterState = MAXED_OUT;

    gSaveBlock2Ptr->playTimeHours = 999;
    gSaveBlock2Ptr->playTimeMinutes = 59;
    gSaveBlock2Ptr->playTimeSeconds = 59;
    gSaveBlock2Ptr->playTimeVBlanks = 59;
}
