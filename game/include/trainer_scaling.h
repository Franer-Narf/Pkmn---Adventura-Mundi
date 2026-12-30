#ifndef GUARD_TRAINER_SCALING_H
#define GUARD_TRAINER_SCALING_H

#include "constants/trainers.h"

struct Pokemon;

struct TrainerLevelRange
{
    u8 lower;
    u8 upper;
};

#define MAX_TRAINER_EXTRA_MONS 4

struct TrainerTraining
{
    u8 ivLower;
    u8 ivUpper;
    u8 ev; // In each stat
};

enum TrainerTier
{
    TRAINER_TIER_VILLAIN,
    TRAINER_TIER_ORDINARY,
    TRAINER_TIER_RIVAL,
    // From here on, the teams written for them don't evolve.
    TRAINER_TIER_LEADER,
    TRAINER_TIER_ELITE_FOUR,
    TRAINER_TIER_CHAMPION,
    TRAINER_TIER_ULTRA_ELITE,
};

bool32 IsMoveNaturalAtLevel(enum Move move, u32 level);
u32 GetTrainerLevelReference(bool32 isBoss);
u32 RollTrainerLevel(u32 reference, const struct TrainerLevelRange *range);
enum TrainerTier GetTrainerClassTier(enum TrainerClassID trainerClass);
enum TrainerTier GetTrainerTier(u16 trainerId);
bool32 IsBossTrainerClass(enum TrainerClassID trainerClass);
bool32 IsCompanionTrainer(u16 trainerId);
bool32 IsBossTrainer(u16 trainerId);
bool32 IsFirstRivalBattle(u16 trainerId);
void SetTrainerMonLevel(struct Pokemon *mon, u32 level);
void ScaleTrainerParty(struct Pokemon *party, u32 reference, bool32 isBoss);
struct TrainerTraining GetTrainerTierTraining(enum TrainerTier tier, u32 aceLevel);
void TrainTrainerParty(struct Pokemon *party, enum TrainerTier tier);
enum Species GetGrownSpecies(enum Species species, u32 level, u32 personality);
u32 AddExtraTrainerMons(struct Pokemon *party, u16 trainerId);
void GiveWildMonMoves(struct Pokemon *mon);
void GrowTrainerMon(struct Pokemon *mon, u32 authoredLevel, bool32 hasInitialMoveset, bool32 isLeader);
void ScaleOpponentParty(struct Pokemon *party, u16 trainerId);
void ScalePartnerParty(struct Pokemon *party, u16 trainerId);

#endif
