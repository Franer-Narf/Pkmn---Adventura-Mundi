#ifndef GUARD_COMPETITION_DESK_H
#define GUARD_COMPETITION_DESK_H

struct Trainer;
bool32 IsCompetitionDeskBattle(void);
const struct Trainer *GetCompetitionDeskTrainer(u16 trainerId);
void BattleSetup_StartCompetitionDeskBattle(u16 trainerId, void (*onEnd)(void));

#endif
