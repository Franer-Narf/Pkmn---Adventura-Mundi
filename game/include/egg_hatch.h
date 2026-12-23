#ifndef GUARD_EGG_HATCH_H
#define GUARD_EGG_HATCH_H

#define ADVENTURA_STARTER_EGG_STEPS 100
// The rival's Egg counts in groups of steps, because the counter is a u8.
#define RIVAL_EGG_STEPS 1000
#define RIVAL_EGG_STEPS_PER_COUNT 4

struct BoxPokemon;

void MarkAdventuraStarterEgg(struct BoxPokemon *egg);
void MigrateAdventuraStarterEgg(void);
void TeachStarterDragonBreath(struct BoxPokemon *starter);
void MigrateStarterDragonBreath(void);
bool32 IsRivalEgg(const struct BoxPokemon *stored);
void ScriptHatchMon(void);
bool8 CheckDaycareMonReceivedMail(void);
void EggHatch(void);
u8 GetEggCyclesToSubtract(void);
u16 CountPartyAliveNonEggMons(void);

#endif // GUARD_EGG_HATCH_H
