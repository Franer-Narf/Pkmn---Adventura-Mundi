#ifndef GUARD_CONSTANTS_REGIONS_H
#define GUARD_CONSTANTS_REGIONS_H

// Core-series regions
enum Region
{
    REGION_NONE,
    REGION_KANTO,
    REGION_JOHTO,
    REGION_HOENN,
    REGION_SINNOH,
    REGION_UNOVA,
    REGION_KALOS,
    REGION_ALOLA,
    REGION_GALAR,
    REGION_HISUI,
    REGION_PALDEA,
    REGIONS_COUNT,
};

enum KantoSubRegion
{
    KANTO_SUBREGION_KANTO,
    KANTO_SUBREGION_SEVII123,
    KANTO_SUBREGION_SEVII45,
    KANTO_SUBREGION_SEVII67,
    KANTO_SUBREGION_COUNT
};

// Adventura_ScrJohtoAccess
#define JOHTO_ACCESS_LOCKED  0
#define JOHTO_ACCESS_OPEN    1 // Oak has recommended the player, who has not been there yet
#define JOHTO_ACCESS_VISITED 2

// VAR_SINNOH_ACCESS, Adventura_GetSinnohAccess
#define SINNOH_ACCESS_LOCKED 0
#define SINNOH_ACCESS_ISLAND 1 // Barry has invited the player to the Battle Zone
#define SINNOH_ACCESS_OPEN   2 // Rowan has invited the player to Sandgem Town

// Species of the Sinnoh dex to catch, also before the trip, for that second invitation
#define SINNOH_ISLAND_SPECIES 30

// Where Sinnoh's ferries sail, SinnohPorts_EventScript_Choose
#define SINNOH_PORT_FRONTIER   0
#define SINNOH_PORT_FIGHT_AREA 1
#define SINNOH_PORT_SANDGEM    2
#define SINNOH_PORT_CANALAVE   3
#define SINNOH_PORT_SNOWPOINT  4
#define SINNOH_PORTS_COUNT     5

#endif  // GUARD_CONSTANTS_REGIONS_H
