#ifndef GUARD_SINNOH_SPECIALS_H
#define GUARD_SINNOH_SPECIALS_H

void SinnohPartyHasSpecies(void);
void SinnohPartyHasRotom(void);
void SinnohRotomAppliance(void);
void SinnohRandomFossil(void);
void SinnohHoneySlather(void);
void SinnohHoneyReady(void);
void SinnohHoneyTreeMon(void);

void SinnohAddBattleTurns(void);
void SinnohBattlegroundMsgSet(void);
void SinnohBattlegroundSelect(void);
u16 SinnohCountAllMons(void);
void SinnohDailyOutbreak(void);
void SinnohDayOfWeek(void);
void SinnohLeadMonIsCute(void);
void SinnohMaidTarget(void);
void SinnohMarshBinoculars(void);
void SinnohNewsPressPick(void);
void SinnohPartyMaxRibbons(void);
void SinnohRestaurantCouple(void);
void SinnohRestaurantSetup(void);
void SinnohRestaurantVariant(void);
void SinnohSpaTreatment(void);
void SinnohTrophyGardenPick(void);
u16 SinnohUnownFormsCount(void);

struct WildPokemonInfo;
const struct WildPokemonInfo *SinnohLandMons(u16 map, const struct WildPokemonInfo *info);

#endif // GUARD_SINNOH_SPECIALS_H
