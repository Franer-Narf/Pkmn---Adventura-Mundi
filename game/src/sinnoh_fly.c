#include "global.h"
#include "event_data.h"
#include "sinnoh_fly.h"
#include "constants/map_types.h"
#include "constants/sinnoh_ids.h"

// The towns of Sinnoh that Fly can reach. Arriving at one outdoors, by any way, marks it as visited.
struct SinnohFlyDestination
{
    mapsec_u16_t mapSec;
    u16 flag;
    u8 healLocation; // where Fly lands
};

static const struct SinnohFlyDestination sDestinations[] =
{
    {MAPSEC_TWINLEAF_TOWN,         FLAG_SINNOH_VISITED_TWINLEAF_TOWN,  HEAL_LOCATION_TWINLEAF_TOWN},
    {MAPSEC_SANDGEM_TOWN,          FLAG_SINNOH_VISITED_SANDGEM_TOWN,   HEAL_LOCATION_SANDGEM_TOWN},
    {MAPSEC_JUBILIFE_CITY,         FLAG_SINNOH_VISITED_JUBILIFE_CITY,  HEAL_LOCATION_JUBILIFE_CITY},
    {MAPSEC_OREBURGH_CITY,         FLAG_SINNOH_VISITED_OREBURGH_CITY,  HEAL_LOCATION_OREBURGH_CITY},
    {MAPSEC_FLOAROMA_TOWN,         FLAG_SINNOH_VISITED_FLOAROMA_TOWN,  HEAL_LOCATION_FLOAROMA_TOWN},
    {MAPSEC_ETERNA_CITY,           FLAG_SINNOH_VISITED_ETERNA_CITY,    HEAL_LOCATION_ETERNA_CITY},
    {MAPSEC_HEARTHOME_CITY,        FLAG_SINNOH_VISITED_HEARTHOME_CITY, HEAL_LOCATION_HEARTHOME_CITY},
    {MAPSEC_SOLACEON_TOWN,         FLAG_SINNOH_VISITED_SOLACEON_TOWN,  HEAL_LOCATION_SOLACEON_TOWN},
    {MAPSEC_VEILSTONE_CITY,        FLAG_SINNOH_VISITED_VEILSTONE_CITY, HEAL_LOCATION_VEILSTONE_CITY},
    {MAPSEC_PASTORIA_CITY,         FLAG_SINNOH_VISITED_PASTORIA_CITY,  HEAL_LOCATION_PASTORIA_CITY},
    {MAPSEC_CELESTIC_TOWN,         FLAG_SINNOH_VISITED_CELESTIC_TOWN,  HEAL_LOCATION_CELESTIC_TOWN},
    {MAPSEC_CANALAVE_CITY,         FLAG_SINNOH_VISITED_CANALAVE_CITY,  HEAL_LOCATION_CANALAVE_CITY},
    {MAPSEC_SNOWPOINT_CITY,        FLAG_SINNOH_VISITED_SNOWPOINT_CITY, HEAL_LOCATION_SNOWPOINT_CITY},
    {MAPSEC_SUNYSHORE_CITY,        FLAG_SINNOH_VISITED_SUNYSHORE_CITY, HEAL_LOCATION_SUNYSHORE_CITY},
    {MAPSEC_SINNOH_POKEMON_LEAGUE, FLAG_SINNOH_VISITED_POKEMON_LEAGUE, HEAL_LOCATION_POKEMON_LEAGUE_SOUTH_POKEMON_CENTER_1F},
    {MAPSEC_FIGHT_AREA,            FLAG_SINNOH_VISITED_FIGHT_AREA,     HEAL_LOCATION_FIGHT_AREA},
    {MAPSEC_SURVIVAL_AREA,         FLAG_SINNOH_VISITED_SURVIVAL_AREA,  HEAL_LOCATION_SURVIVAL_AREA},
    {MAPSEC_RESORT_AREA,           FLAG_SINNOH_VISITED_RESORT_AREA,    HEAL_LOCATION_RESORT_AREA},
};

static const struct SinnohFlyDestination *GetDestination(mapsec_u16_t mapSec)
{
    for (u32 i = 0; i < ARRAY_COUNT(sDestinations); i++)
    {
        if (sDestinations[i].mapSec == mapSec)
            return &sDestinations[i];
    }
    return NULL;
}

void SinnohFly_OnMapLoad(void)
{
    const struct SinnohFlyDestination *destination;

    // Houses and Pokémon Centers share the section of their town.
    if (gMapHeader.mapType != MAP_TYPE_TOWN && gMapHeader.mapType != MAP_TYPE_CITY)
        return;
    destination = GetDestination(gMapHeader.regionMapSectionId);
    if (destination != NULL)
        FlagSet(destination->flag);
}

bool32 SinnohFly_IsDestination(mapsec_u16_t mapSec)
{
    return GetDestination(mapSec) != NULL;
}

bool32 SinnohFly_IsVisited(mapsec_u16_t mapSec)
{
    const struct SinnohFlyDestination *destination = GetDestination(mapSec);

    return destination != NULL && FlagGet(destination->flag);
}

u32 SinnohFly_GetHealLocation(mapsec_u16_t mapSec)
{
    const struct SinnohFlyDestination *destination = GetDestination(mapSec);

    return destination != NULL ? destination->healLocation : HEAL_LOCATION_NONE;
}

void SinnohFly_SetAllVisited(bool32 visited)
{
    for (u32 i = 0; i < ARRAY_COUNT(sDestinations); i++)
    {
        if (visited)
            FlagSet(sDestinations[i].flag);
        else
            FlagClear(sDestinations[i].flag);
    }
}

bool32 SinnohFly_AreAllVisited(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sDestinations); i++)
    {
        if (!FlagGet(sDestinations[i].flag))
            return FALSE;
    }
    return TRUE;
}
