#ifndef GUARD_SINNOH_FLY_H
#define GUARD_SINNOH_FLY_H

#include "constants/heal_locations.h"
#include "constants/region_map_sections.h"

void SinnohFly_OnMapLoad(void);
bool32 SinnohFly_IsDestination(mapsec_u16_t mapSec);
bool32 SinnohFly_IsVisited(mapsec_u16_t mapSec);
u32 SinnohFly_GetHealLocation(mapsec_u16_t mapSec);
void SinnohFly_SetAllVisited(bool32 visited);
bool32 SinnohFly_AreAllVisited(void);

#endif // GUARD_SINNOH_FLY_H
