#ifndef GUARD_PRIVATE_GARDEN_H
#define GUARD_PRIVATE_GARDEN_H

#include "global.h"
#include "constants/maps.h"

struct ObjectEvent;
struct Pokemon;

// Map-local IDs 128..133 are temporary. Each ID denotes one active-party slot.
#define PRIVATE_GARDEN_RESIDENT_FIRST 128
#define PRIVATE_GARDEN_MEADOW_LEFT 7
#define PRIVATE_GARDEN_MEADOW_RIGHT 12
#define PRIVATE_GARDEN_MEADOW_TOP 8
#define PRIVATE_GARDEN_MEADOW_BOTTOM 11

bool32 PrivateGarden_IsCurrentMap(void);
bool32 PrivateGarden_IsResident(const struct ObjectEvent *objectEvent);
struct Pokemon *PrivateGarden_GetResidentMon(const struct ObjectEvent *objectEvent);
void PrivateGarden_UpdateResidents(void);

#endif // GUARD_PRIVATE_GARDEN_H
