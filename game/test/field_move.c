#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "field_move.h"
#include "move.h"
#include "pokemon.h"

TEST("Field moves use their native learnsets and form-specific compatibility")
{
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_ABRA, FIELD_MOVE_TELEPORT));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_PICHU, FIELD_MOVE_SURF));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_DIGLETT, FIELD_MOVE_DIG));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_DIGLETT_ALOLA, FIELD_MOVE_DIG));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_DIGLETT_ALOLA, FIELD_MOVE_SURF));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_CHANSEY, FIELD_MOVE_SOFT_BOILED));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_MILTANK, FIELD_MOVE_MILK_DRINK));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_SANDSLASH, FIELD_MOVE_ROCK_CLIMB));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_MAGIKARP, FIELD_MOVE_SURF));
    EXPECT(!FieldMove_SpeciesCanUse(NUM_SPECIES + 1, FIELD_MOVE_FLY));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_EGG, FIELD_MOVE_SURF));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_NONE, FIELD_MOVE_SURF));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_LATIOS, FIELD_MOVES_COUNT));
}

TEST("The Lati twins retain native field abilities in addition to the three exceptions")
{
    enum Species species[] = { SPECIES_LATIAS, SPECIES_LATIOS };
    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
    {
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_FLY));
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_SURF));
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_WATERFALL));
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_DIVE));
    }
}

TEST("The field registry is complete and Smeargle can Sketch every registered move")
{
    for (u32 i = 0; i < FIELD_MOVES_COUNT; i++)
    {
        EXPECT_NE(FieldMove_GetMoveId(i), MOVE_NONE);
        EXPECT(!IsMoveSketchBanned(FieldMove_GetMoveId(i)));
        EXPECT(FieldMove_SpeciesCanUse(SPECIES_SMEARGLE, i));
        for (u32 j = 0; j < i; j++)
            EXPECT_NE(FieldMove_GetMoveId(i), FieldMove_GetMoveId(j));
    }
}

TEST("Field users ignore combat moves, PP and HP but skip eggs, empty and disabled entries")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    ZeroPlayerPartyMons();
    CreateMon(&party[0], SPECIES_LATIOS, 5, 0, OTID_STRUCT_PRESET(0));
    bool8 egg = TRUE;
    SetMonData(&party[0], MON_DATA_IS_EGG, &egg);
    CreateMon(&party[2], SPECIES_LATIAS, 5, 0, OTID_STRUCT_PRESET(0));
    u16 zero = 0;
    u16 tackle = MOVE_TACKLE;
    SetMonData(&party[2], MON_DATA_HP, &zero);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        SetMonData(&party[2], MON_DATA_MOVE1 + i, &tackle);
        SetMonData(&party[2], MON_DATA_PP1 + i, &zero);
    }
    EXPECT_EQ(FieldMove_FindUser(FIELD_MOVE_SURF), 2);
    EXPECT_EQ(FieldMove_FindUser(FIELD_MOVE_MILK_DRINK), PARTY_SIZE);
    ZeroPlayerPartyMons();
}
