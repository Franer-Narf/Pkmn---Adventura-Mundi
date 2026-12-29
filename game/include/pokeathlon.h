#ifndef GUARD_POKEATHLON_H
#define GUARD_POKEATHLON_H

#include "constants/pokeathlon.h"

struct ScriptContext;

// Starts a race. In: VAR_RESULT = rival level (0-2), VAR_0x8005 = party slot to start the choice at,
// VAR_0x8006 = the race, from POKEATHLON_HURDLE_DASH on. POKEATHLON_RELAY_RUN needs three Pokémon.
// The caller fades the screen out first and waits with waitstate.
// Out: VAR_RESULT = final place, 0 to 2, or POKEATHLON_CANCELLED; VAR_0x8005 = chosen slot.
void Pokeathlon_ScrStart(struct ScriptContext *ctx);

// Out: VAR_RESULT = Pokémon in the party that can run.
void Pokeathlon_ScrCountRunners(struct ScriptContext *ctx);

// In: VAR_0x8006 = one of the races held there, whose rivals they are.
// Out: VAR_OBJ_GFX_ID_0 to 3 = random Pokémon for the map of the stands.
void Pokeathlon_ScrPickStandsMons(struct ScriptContext *ctx);

// Out: VAR_RESULT and STR_VAR_1 = species and name of the last one.
void Pokeathlon_ScrBufferCheeringMon(struct ScriptContext *ctx);

#endif // GUARD_POKEATHLON_H
