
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
#define PARTNER_COUNT 16

// Only for scripts: becomes one of the PARTNER_SPOUSE_* above when the battle is set up.
#define PARTNER_SPOUSE 0xFF

#endif  // GUARD_CONSTANTS_BATTLE_PARTNERS_H
