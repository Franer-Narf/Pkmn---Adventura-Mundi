#ifndef GUARD_TRAINER_SCALING_H
#define GUARD_TRAINER_SCALING_H

#include "constants/trainers.h"

struct Pokemon;

struct TrainerLevelRange
{
    u8 lower;
    u8 upper;
};

u32 GetTrainerLevelReference(bool32 isBoss);
u32 RollTrainerLevel(u32 reference, const struct TrainerLevelRange *range);
bool32 IsBossTrainerClass(enum TrainerClassID trainerClass);
bool32 IsBossTrainer(u16 trainerId);
bool32 IsFirstRivalBattle(u16 trainerId);
void SetTrainerMonLevel(struct Pokemon *mon, u32 level);
void ScaleTrainerParty(struct Pokemon *party, u32 reference, bool32 isBoss);
void ScaleOpponentParty(struct Pokemon *party, u16 trainerId);

#endif
