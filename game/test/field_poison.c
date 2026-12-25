#include "global.h"
#include "field_poison.h"
#include "pokemon.h"
#include "task.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/field_poison.h"

static void MakeStatusParty(u32 status, u32 hp)
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_PIKACHU, 20, 12345, OTID_STRUCT_PRESET(54321));
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_STATUS, &status);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP, &hp);
    CalculatePlayerPartyCount();
}

// The screen flash is a task that never gets to finish here.
static s32 WalkFieldStatusTurn(bool32 hurtBurned)
{
    s32 result = DoPoisonFieldEffect(hurtBurned);

    ResetTasks();
    return result;
}

TEST("Poison and toxic poison take 1 HP in the field on every poison turn")
{
    u32 status, hurtBurned;
    PARAMETRIZE { status = STATUS1_POISON; hurtBurned = FALSE; }
    PARAMETRIZE { status = STATUS1_POISON; hurtBurned = TRUE; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; hurtBurned = FALSE; }
    MakeStatusParty(status, 10);
    EXPECT_EQ(WalkFieldStatusTurn(hurtBurned), FLDPSN_PSN);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), 9);
}

TEST("Burns take 1 HP in the field only on burn turns")
{
    MakeStatusParty(STATUS1_BURN, 10);
    EXPECT_EQ(WalkFieldStatusTurn(FALSE), FLDPSN_NONE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), 10);
    EXPECT_EQ(WalkFieldStatusTurn(TRUE), FLDPSN_PSN);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), 9);
}

TEST("Poison and burns never take the last HP in the field")
{
    u32 status, hp;
    PARAMETRIZE { status = STATUS1_POISON; hp = 2; }
    PARAMETRIZE { status = STATUS1_POISON; hp = 1; }
    PARAMETRIZE { status = STATUS1_BURN; hp = 2; }
    PARAMETRIZE { status = STATUS1_BURN; hp = 1; }
    MakeStatusParty(status, hp);
    EXPECT_EQ(WalkFieldStatusTurn(TRUE), FLDPSN_FNT);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), 1);
}

TEST("A fainted Pokémon that kept its status stays fainted in the field")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_BURN; }
    MakeStatusParty(status, 0);
    EXPECT_EQ(WalkFieldStatusTurn(TRUE), FLDPSN_NONE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), 0);
}

TEST("Sleep, paralysis and freeze do not hurt in the field")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(3); }
    PARAMETRIZE { status = STATUS1_PARALYSIS; }
    PARAMETRIZE { status = STATUS1_FREEZE; }
    MakeStatusParty(status, 10);
    EXPECT_EQ(WalkFieldStatusTurn(TRUE), FLDPSN_NONE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), 10);
}
