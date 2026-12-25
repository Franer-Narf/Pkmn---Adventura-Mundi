#ifndef GUARD_POKEATHLON_H
#define GUARD_POKEATHLON_H

struct ScriptContext;

#define HURDLE_DASH_CANCELLED 3

// Hurdle Dash. In: VAR_RESULT = rival level (0-2), VAR_0x8005 = party slot to start the choice at.
// The caller fades the screen out first and waits with waitstate.
// Out: VAR_RESULT = final place, 0 to 2, or HURDLE_DASH_CANCELLED; VAR_0x8005 = chosen slot.
void Pokeathlon_ScrHurdleDash(struct ScriptContext *ctx);

#endif // GUARD_POKEATHLON_H
