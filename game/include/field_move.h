#ifndef GUARD_FIELD_MOVE_H
#define GUARD_FIELD_MOVE_H

#include "global.h"
#include "constants/field_move.h"
#include "constants/regions.h"

struct FieldMoveInfo
{
    bool32 (*fieldMoveFunc)(void);
    u16 moveID;
    u8 partyMsgID;
};

extern const struct FieldMoveInfo gFieldMoveInfo[FIELD_MOVES_COUNT];

struct Pokemon;
struct ScriptContext;

bool32 IsFieldMoveUnlocked(enum FieldMove fieldMove);
bool32 FieldMove_SpeciesCanUse(enum Species species, enum FieldMove fieldMove);
bool32 FieldMove_MonCanUse(struct Pokemon *mon, enum FieldMove fieldMove);
u32 FieldMove_FindUser(enum FieldMove fieldMove);
void FieldMove_ScrCheckWhirlpoolContext(struct ScriptContext *ctx);

bool32 IsFieldMoveUnlockedInRegion(enum Region region, enum FieldMove fieldMove);

static inline bool32 SetUpFieldMove(enum FieldMove fieldMove)
{
    return gFieldMoveInfo[fieldMove].fieldMoveFunc();
}

static inline u32 FieldMove_GetMoveId(enum FieldMove fieldMove)
{
    return gFieldMoveInfo[fieldMove].moveID;
}

static inline u32 FieldMove_GetPartyMsgID(enum FieldMove fieldMove)
{
    return gFieldMoveInfo[fieldMove].partyMsgID;
}

#endif //GUARD_FIELD_MOVE_H
