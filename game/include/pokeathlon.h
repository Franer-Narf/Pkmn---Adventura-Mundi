#ifndef GUARD_POKEATHLON_H
#define GUARD_POKEATHLON_H

struct ScriptContext;

// Hurdle Dash. In: VAR_RESULT = rival level (0-2). The caller fades the screen out first and
// waits with waitstate. Out: VAR_RESULT = final place, 0 to 3.
void Pokeathlon_ScrHurdleDash(struct ScriptContext *ctx);
// VAR_RESULT = TRUE if at least three Pokémon in the party can run.
void Pokeathlon_ScrCanEnter(struct ScriptContext *ctx);

#endif // GUARD_POKEATHLON_H
