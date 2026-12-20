#ifndef GUARD_REGIONAL_TOURNAMENT_H
#define GUARD_REGIONAL_TOURNAMENT_H

struct Trainer;
bool32 IsRegionalCompetitionBattle(void);
const struct Trainer *GetRegionalCompetitionTrainer(u16 trainerId);
void BattleSetup_StartRegionalCompetitionBattle(u16 trainerId, void (*onEnd)(void));

#endif
