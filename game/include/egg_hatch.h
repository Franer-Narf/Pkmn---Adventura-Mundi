#ifndef GUARD_EGG_HATCH_H
#define GUARD_EGG_HATCH_H

#define ADVENTURA_STARTER_EGG_STEPS 100

struct BoxPokemon;

void MarkAdventuraStarterEgg(struct BoxPokemon *egg);
void MigrateAdventuraStarterEgg(void);
void ScriptHatchMon(void);
bool8 CheckDaycareMonReceivedMail(void);
void EggHatch(void);
u8 GetEggCyclesToSubtract(void);
u16 CountPartyAliveNonEggMons(void);

#endif // GUARD_EGG_HATCH_H
