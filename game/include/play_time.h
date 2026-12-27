#ifndef GUARD_PLAY_TIME_H
#define GUARD_PLAY_TIME_H

#define ADVENTURA_CALENDAR_DAYS 30000 // RtcCalcLocalTime wraps the save menu calendar here.
#define ADVENTURA_DAY_SECONDS 1800 // Play time of a game day: 20 minutes of day and 10 of night
#define ADVENTURA_NIGHT_START_SECOND 1200 // 22:00
// Dawn and sunset only change the light: the rules still see day.
#define ADVENTURA_DAWN_END_SECOND 60 // From 06:00: the first minute of play of the day
#define ADVENTURA_SUNSET_START_SECOND 975 // 19:00

void PlayTimeCounter_Reset(void);
void PlayTimeCounter_Start(void);
void PlayTimeCounter_Stop(void);
void PlayTimeCounter_Update(void);
void PlayTimeCounter_SetToMax(void);

// The visible counter wraps at 998h; these accessors retain its logical elapsed time.
u64 AdventuraTime_GetElapsedSeconds(void);
u64 AdventuraTime_GetDay(void);
u16 AdventuraTime_GetElapsedHours16(void);
u16 AdventuraTime_GetCycleSecond(void);
bool8 AdventuraTime_IsDay(void);
bool8 AdventuraTime_IsDawn(void);
bool8 AdventuraTime_IsSunset(void);

#endif // GUARD_PLAY_TIME_H
