#ifndef GUARD_TRAINER_SCALING_H
#define GUARD_TRAINER_SCALING_H

struct Pokemon;

u32 GetTrainerLevelReference(void);
u32 RollTrainerLevel(u32 reference);
void ScaleTrainerParty(struct Pokemon *party, u32 reference);

#endif
