#ifndef GUARD_VS_SEEKER_H
#define GUARD_VS_SEEKER_H

#include "global.h"

struct ScriptContext;

void Task_InitVsSeekerAndCheckForTrainersOnScreen(u8 taskId);
bool8 UpdateVsSeekerStepCounter(void);
void MapResetTrainerRematches(u16 mapGroup, u16 mapNum);
void InitVsSeekerCharge(void);
bool32 IsValidLocationForVsSeeker(void);
void ClearVsSeekerOffers(void);
bool32 VsSeekerCanTalkForRematch(u8 localId);
bool32 VsSeekerHasTrainerOffer(u16 trainer);
void VsSeekerFinishBattle(u8 localId);
void VsSeekerRecordVariantDefeated(u16 trainer);
u16 GetRematchTrainerIdVSSeeker(u16 trainer);
bool32 IsVsSeekerEnabled(void);
void PrepareVsSeekerRematch(struct ScriptContext *ctx);
void StartVsSeekerRematch(struct ScriptContext *ctx);
void NativeVsSeekerRematchId(struct ScriptContext *ctx);

#if TESTING
bool32 RollVsSeekerResponse(void);
#endif

#define VSSEEKER_RECHARGE_STEPS 100

#endif //GUARD_VS_SEEKER_H
