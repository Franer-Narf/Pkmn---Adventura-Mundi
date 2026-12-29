#ifndef GUARD_EGG_HATCH_H
#define GUARD_EGG_HATCH_H

#define ADVENTURA_STARTER_EGG_STEPS 100
// These Eggs count in groups of steps, because the counter is a u8. See IsFixedStepsEgg.
#define FIXED_EGG_STEPS 1000
#define FIXED_EGG_STEPS_PER_COUNT 4

struct BoxPokemon;

void MarkAdventuraStarterEgg(struct BoxPokemon *egg);
void MigrateAdventuraStarterEgg(void);
void TeachStarterDragonBreath(struct BoxPokemon *starter);
void MigrateStarterDragonBreath(void);
bool32 IsFixedStepsEgg(const struct BoxPokemon *stored);
void ScriptHatchMon(void);
bool8 CheckDaycareMonReceivedMail(void);
void EggHatch(void);
u8 GetEggCyclesToSubtract(void);
u16 CountPartyAliveNonEggMons(void);

#endif // GUARD_EGG_HATCH_H
