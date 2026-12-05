#include "global.h"
#include "test/battle.h"

// The approved overworld snow starts hail, which must not grant modern Snow's Ice Defense boost.
SINGLE_BATTLE_TEST("Adventura hail does not boost Ice-type Defense", s16 damage)
{
    enum Move setup;
    PARAMETRIZE { setup = MOVE_HAIL; }
    PARAMETRIZE { setup = MOVE_CELEBRATE; }
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_GLALIE, 0) == TYPE_ICE);
        ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GLALIE);
    } WHEN {
        TURN { MOVE(opponent, setup); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Adventura Rain Dance replaces hail during battle")
{
    GIVEN {
        PLAYER(SPECIES_GLALIE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HAIL); }
        TURN { MOVE(player, MOVE_RAIN_DANCE); }
    } SCENE {
        MESSAGE("The hail is crashing down.");
        MESSAGE("Rain continues to fall.");
    } THEN {
        EXPECT_EQ(gBattleWeather, B_WEATHER_RAIN_NORMAL);
    }
}
