
#ifndef GUARD_CONSTANTS_BATTLE_PARTNERS_H
#define GUARD_CONSTANTS_BATTLE_PARTNERS_H

#define PARTNER_NONE 0
#define PARTNER_STEVEN 1
#define PARTNER_LANCE 2
// Their teams grow with the player's (ScalePartnerParty).
#define PARTNER_LEON 3
#define PARTNER_MAYA 4
#define PARTNER_ARCHIE 5
#define PARTNER_MAXIE 6
#define PARTNER_BUCK 7
// Whoever married the player, in the order of the companions in companions.c.
#define PARTNER_SPOUSE_MAY 8
#define PARTNER_SPOUSE_LEAF 9
#define PARTNER_SPOUSE_LYRA 10
#define PARTNER_SPOUSE_DAWN 11
#define PARTNER_SPOUSE_BRENDAN 12
#define PARTNER_SPOUSE_RED 13
#define PARTNER_SPOUSE_ETHAN 14
#define PARTNER_SPOUSE_LUCAS 15
#define PARTNER_RILEY 16 // Iron Island
#define PARTNER_COUNT 17

// Only for scripts: becomes one of the PARTNER_SPOUSE_* above when the battle is set up.
#define PARTNER_SPOUSE 0xFF
#define PARTNER_SINNOH_SITE 0xFE // Whoever helps in the battles for the four places, see SinnohSites_GetPartner.

#endif  // GUARD_CONSTANTS_BATTLE_PARTNERS_H
