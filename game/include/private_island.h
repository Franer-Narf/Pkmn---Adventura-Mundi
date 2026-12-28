#ifndef GUARD_PRIVATE_ISLAND_H
#define GUARD_PRIVATE_ISLAND_H

#include "constants/private_island.h"

bool32 PrivateIsland_CanTravel(void);
bool32 PrivateIsland_HasChalet(void);
bool32 PrivateIsland_IsWildArea(void);
u16 PrivateIsland_TryPurchase(void);
u16 PrivateIsland_TryPurchaseChalet(void);
void PrivateIsland_TryRefreshJirachi(void);
bool32 PrivateIsland_CanFlyTo(void);
bool32 PrivateIsland_HasFixedLayout(void);
bool32 PrivateIsland_TryUpdateSavedMap(void);

#endif
