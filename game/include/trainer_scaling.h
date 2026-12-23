#ifndef GUARD_TRAINER_SCALING_H
#define GUARD_TRAINER_SCALING_H

#include "constants/trainers.h"

struct Pokemon;

struct TrainerLevelRange
{
    u8 lower;
    u8 upper;
};

struct TrainerTraining
{
    u8 ivLower;
    u8 ivUpper;
    u8 ev; // In each stat
};

u32 GetTrainerLevelReference(bool32 isBoss);
u32 RollTrainerLevel(u32 reference, const struct TrainerLevelRange *range);
bool32 IsBossTrainerClass(enum TrainerClassID trainerClass);
bool32 IsBossTrainer(u16 trainerId);
bool32 IsFirstRivalBattle(u16 trainerId);
void SetTrainerMonLevel(struct Pokemon *mon, u32 level);
void ScaleTrainerParty(struct Pokemon *party, u32 reference, bool32 isBoss);
struct TrainerTraining GetTrainerClassTraining(enum TrainerClassID trainerClass, u32 aceLevel);
void TrainTrainerParty(struct Pokemon *party, enum TrainerClassID trainerClass);
void ScaleOpponentParty(struct Pokemon *party, u16 trainerId);

#endif
