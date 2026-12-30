#include "global.h"
#include "move_relearner.h"
#include "test/test.h"

// porymoves' za.json files a regional form's learnset under its base species, so the generated
// tables gave the Kanto forms moves only the Alolan or Galarian form learns.

TEST("Kanto Marowak does not learn Alolan Marowak's TM moves")
{
    EXPECT(!CanLearnTeachableMove(SPECIES_MAROWAK, MOVE_SHADOW_BALL));
    EXPECT(!CanLearnTeachableMove(SPECIES_MAROWAK, MOVE_THUNDER));
    EXPECT(!CanLearnTeachableMove(SPECIES_MAROWAK, MOVE_THUNDERBOLT));
    EXPECT(CanLearnTeachableMove(SPECIES_MAROWAK, MOVE_EARTHQUAKE));
    EXPECT(CanLearnTeachableMove(SPECIES_MAROWAK_ALOLA, MOVE_SHADOW_BALL));
}

TEST("Kanto Meowth does not learn Galarian Meowth's TM moves")
{
    EXPECT(!CanLearnTeachableMove(SPECIES_MEOWTH, MOVE_BRICK_BREAK));
    EXPECT(!CanLearnTeachableMove(SPECIES_MEOWTH, MOVE_METRONOME));
    EXPECT(!CanLearnTeachableMove(SPECIES_MEOWTH, MOVE_SWORDS_DANCE));
    EXPECT(CanLearnTeachableMove(SPECIES_MEOWTH, MOVE_BULK_UP));
}

TEST("Kanto Slowbro and Slowking do not learn their Galarian forms' TM moves")
{
    EXPECT(!CanLearnTeachableMove(SPECIES_SLOWBRO, MOVE_SLUDGE_BOMB));
    EXPECT(!CanLearnTeachableMove(SPECIES_SLOWKING, MOVE_SLUDGE_BOMB));
    EXPECT(!CanLearnTeachableMove(SPECIES_SLOWKING, MOVE_TAUNT));
    EXPECT(CanLearnTeachableMove(SPECIES_SLOWBRO, MOVE_FIRE_PUNCH));
}

// The relearner's Tutor page keeps its moves behind each list. Nothing else may read them: trainers
// and the overworld's tutors go by the first part.
TEST("The moves of the relearner's Tutor page stay out of the teachable learnsets")
{
    EXPECT(!CanLearnTeachableMove(SPECIES_CHARIZARD, MOVE_DRAGON_RAGE));
    EXPECT(!CanLearnTeachableMove(SPECIES_RAICHU, MOVE_VOLT_TACKLE));
    EXPECT(!CanLearnTeachableMove(SPECIES_MEW, MOVE_SKY_ATTACK));
    EXPECT(CanLearnTeachableMove(SPECIES_CHARIZARD, MOVE_DOUBLE_EDGE));
}

TEST("The relearner's Tutor page unlocks moves at their average natural level")
{
    // Bubble, at level 7, is the first move of the page for Lotad.
    struct Pokemon mon;
    CreateRandomMon(&mon, SPECIES_LOTAD, 6);
    EXPECT(!HasMoveToRelearn(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
    CreateRandomMon(&mon, SPECIES_LOTAD, 7);
    EXPECT(HasMoveToRelearn(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
    SetMonMoveSlot(&mon, MOVE_BUBBLE, 0);
    EXPECT(!HasMoveToRelearn(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
}
