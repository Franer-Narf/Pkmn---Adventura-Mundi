#ifndef GUARD_CONSTANTS_SINNOH_SITES_H
#define GUARD_CONSTANTS_SINNOH_SITES_H

// The four places that TEAM ROCKET and its rivals fight over once the story of Sinnoh is over.
#define SINNOH_SITE_WINDWORKS 0
#define SINNOH_SITE_ETERNA    1
#define SINNOH_SITE_WAREHOUSE 2
#define SINNOH_SITE_HQ        3
#define SINNOH_SITES_COUNT    4

// VAR_SINNOH_SITE_PHASE
#define SINNOH_SITE_NOT_STARTED 0
#define SINNOH_SITE_BATTLE      1 // Day N, still undecided.
#define SINNOH_SITE_DECIDED     2 // Day N, after the player's victory.
#define SINNOH_SITE_OCCUPIED    3 // Day N + 1.

// VAR_SINNOH_SITE_SIDES
#define SINNOH_SIDE_AQUA  1
#define SINNOH_SIDE_MAGMA 2
#define SINNOH_SIDE_BOTH  (SINNOH_SIDE_AQUA | SINNOH_SIDE_MAGMA)

// VAR_SINNOH_SITE_SCENE
#define SINNOH_SITE_SCENE_NEW     0
#define SINNOH_SITE_SCENE_GREETED 1
#define SINNOH_SITE_SCENE_CLEAR   2 // The GRUNTS are out of the way.
#define SINNOH_SITE_SCENE_LOST    0x10 // Set along with one of the above when the player loses.

// VAR_SINNOH_SITE_PARTNER
#define SINNOH_SITE_PARTNER_NONE   0
#define SINNOH_SITE_PARTNER_ALONE  1
#define SINNOH_SITE_PARTNER_LEADER 2
#define SINNOH_SITE_PARTNER_SPOUSE 3

// What the people of the place do, in VAR_TEMP_4.
#define SINNOH_SITE_QUIET_ALLIES 0
#define SINNOH_SITE_QUIET_ROCKET 1
#define SINNOH_SITE_FIGHT        2

// SinnohSites_ScrReport
#define SINNOH_SITE_REPORT_ROCKET_ATTACKS 0
#define SINNOH_SITE_REPORT_ALLIES_ATTACK  1
#define SINNOH_SITE_REPORT_WON            2
#define SINNOH_SITE_REPORT_ALLIES_STAY    3
#define SINNOH_SITE_REPORT_ROCKET_STAYS   4

#define SINNOH_SITE_SPOUSE_HEALS 3
#define SINNOH_SITE_REWARD       13000
#define SINNOH_SITE_POKEBLOCKS   3
#define SINNOH_SITES_STORY       40 // VAR_SINNOH_STORY from which they fight.

#endif // GUARD_CONSTANTS_SINNOH_SITES_H
