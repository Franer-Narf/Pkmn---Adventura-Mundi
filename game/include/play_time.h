#ifndef GUARD_PLAY_TIME_H
#define GUARD_PLAY_TIME_H

#define ADVENTURA_DAY_SECONDS 1800 // Play time of a game day: 20 minutes of day and 10 of night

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

#endif // GUARD_PLAY_TIME_H
