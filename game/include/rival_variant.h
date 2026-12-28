#ifndef GUARD_RIVAL_VARIANT_H
#define GUARD_RIVAL_VARIANT_H

#include "script.h"
#include "constants/rival_variant.h"
#include "constants/trainers.h"

u32 RivalVariant_Get(void);
const u8 *RivalVariant_GetText(const u8 *text);
struct Pokemon;
struct Trainer;
struct TrainerMon;
const struct Trainer *RivalVariant_AddSignatureMons(u32 variant, const struct Trainer *trainer, struct Trainer *copy, struct TrainerMon *party, u32 maxSize);
const struct Trainer *RivalVariant_GetTrainer(u16 trainerId, struct Trainer *copy, struct TrainerMon *party, u32 maxSize);
void RivalVariant_TrainSignatureMons(struct Pokemon *party, u16 trainerId);
const u8 *RivalVariant_GetTrainerName(enum TrainerPicID pic, const u8 *name);
enum TrainerPicID RivalVariant_GetTrainerPic(enum TrainerPicID pic);
u32 RivalVariant_GetGraphicsId(u32 graphicsId);
void RivalVariant_ScrGet(struct ScriptContext *ctx);
void RivalVariant_ScrGiveEgg(struct ScriptContext *ctx);
bool32 RivalVariant_ShouldCallToMuseum(void);
bool32 RivalVariant_IsWaitingInMuseum(void);

#endif // GUARD_RIVAL_VARIANT_H
