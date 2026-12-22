#ifndef GUARD_NEW_GAME_H
#define GUARD_NEW_GAME_H

#define ADVENTURA_STARTER_EGG_IV 31
#define ADVENTURA_STARTER_EGG_EV 85
#define ADVENTURA_STARTER_HATCH_FRIENDSHIP 191

extern bool8 gDifferentSaveFile;
// Shortcuts some randomness in berry_blender.c, and enables debug printing
// in contest.c.
extern bool8 gEnableContestDebugging;

void SetTrainerId(u32 trainerId, u8 *dst);
u32 GetTrainerId(u8 *trainerId);
void CopyTrainerId(u8 *dst, u8 *src);
void NewGameInitData(void);
void ResetMenuAndMonGlobals(void);
void Sav2_ClearSetDefault(void);
void CreateEggWithStarterStats(struct Pokemon *egg, enum Species species, bool8 setHotSpringsLocation);

#endif // GUARD_NEW_GAME_H
