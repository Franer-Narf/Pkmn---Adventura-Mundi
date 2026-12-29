#ifndef GUARD_SINNOH_SITES_H
#define GUARD_SINNOH_SITES_H

#include "constants/sinnoh_sites.h"

void SinnohSites_OnMapLoad(void);
u32 SinnohSites_GetPartner(void);
bool32 SinnohSites_IsCallDue(void);
void SinnohSites_BufferCall(u8 *dest);
bool32 SinnohSites_GetSpouseTeam(bool32 isMale, enum Species *species);

#endif // GUARD_SINNOH_SITES_H
