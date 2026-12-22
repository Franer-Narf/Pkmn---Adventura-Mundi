#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "pokemon.h"
#include "private_garden.h"
#include "constants/battle.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"

static const struct Coords16 sStartingPositions[PARTY_SIZE] =
{
    {12, 13}, {17, 13}, {14, 12},
    {17, 16}, {13, 16}, {15, 14},
};

bool32 PrivateGarden_IsCurrentMap(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_PRIVATE_ISLAND_GARDEN)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_PRIVATE_ISLAND_GARDEN);
}

bool32 PrivateGarden_IsResident(const struct ObjectEvent *objectEvent)
{
    return objectEvent->mapGroup == MAP_GROUP(MAP_PRIVATE_ISLAND_GARDEN)
        && objectEvent->mapNum == MAP_NUM(MAP_PRIVATE_ISLAND_GARDEN)
        && (u32)(objectEvent->localId - PRIVATE_GARDEN_RESIDENT_FIRST) < PARTY_SIZE;
}

struct Pokemon *PrivateGarden_GetResidentMon(const struct ObjectEvent *objectEvent)
{
    struct Pokemon *mon;
    u32 slot;
    u16 graphicsId;

    if (!objectEvent->active || !PrivateGarden_IsResident(objectEvent) || !PrivateGarden_IsCurrentMap())
        return NULL;

    slot = objectEvent->localId - PRIVATE_GARDEN_RESIDENT_FIRST;
    if (slot >= gPartiesCount[B_TRAINER_PLAYER])
        return NULL;

    mon = &gParties[B_TRAINER_PLAYER][slot];
    graphicsId = GetOverworldGraphicsIdForMon(mon);
    if (graphicsId == OBJ_EVENT_GFX_SPECIES(NONE) || graphicsId != objectEvent->graphicsId)
        return NULL;
    return mon;
}

static bool32 IsFreeResidentTile(s16 x, s16 y)
{
    u32 i;

    x += MAP_OFFSET;
    y += MAP_OFFSET;
    if (MapGridGetCollisionAt(x, y) || MapGridGetElevationAt(x, y) != 3)
        return FALSE;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *object = &gObjectEvents[i];
        if (object->active
         && ((object->currentCoords.x == x && object->currentCoords.y == y)
          || (object->previousCoords.x == x && object->previousCoords.y == y)))
            return FALSE;
    }
    return TRUE;
}

static bool32 SetStartingPosition(struct ObjectEventTemplate *template, u32 slot)
{
    s16 x, y;

    template->x = sStartingPositions[slot].x;
    template->y = sStartingPositions[slot].y;
    if (IsFreeResidentTile(template->x, template->y))
        return TRUE;

    // Continue may put the player on a preferred tile. Find another free tile
    // in the same meadow without occupying the paths or crop approaches.
    for (y = PRIVATE_GARDEN_MEADOW_TOP; y <= PRIVATE_GARDEN_MEADOW_BOTTOM; y++)
    {
        for (x = PRIVATE_GARDEN_MEADOW_LEFT; x <= PRIVATE_GARDEN_MEADOW_RIGHT; x++)
        {
            if (IsFreeResidentTile(x, y))
            {
                template->x = x;
                template->y = y;
                return TRUE;
            }
        }
    }
    return FALSE;
}

void PrivateGarden_UpdateResidents(void)
{
    u16 graphicsIds[PARTY_SIZE];
    u32 slot, i;
    u32 liveSlots = 0;

    // The local ID is the party slot, even when two mons share all display traits.
    // Read the actual mons only on field entry, menu return and follower refresh.
    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (slot < gPartiesCount[B_TRAINER_PLAYER])
            graphicsIds[slot] = GetOverworldGraphicsIdForMon(&gParties[B_TRAINER_PLAYER][slot]);
        else
            graphicsIds[slot] = OBJ_EVENT_GFX_SPECIES(NONE);
    }

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *object = &gObjectEvents[i];
        if (!object->active || !PrivateGarden_IsResident(object))
            continue;

        slot = object->localId - PRIVATE_GARDEN_RESIDENT_FIRST;
        if (graphicsIds[slot] == OBJ_EVENT_GFX_SPECIES(NONE) || object->graphicsId != graphicsIds[slot])
            RemoveObjectEvent(object);
        else
            liveSlots |= 1u << slot;
    }

    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct ObjectEventTemplate template =
        {
            .localId = PRIVATE_GARDEN_RESIDENT_FIRST + slot,
            .graphicsId = graphicsIds[slot],
            .elevation = 3,
            .movementType = MOVEMENT_TYPE_WANDER_AROUND,
        };

        if (!(liveSlots & (1u << slot))
         && template.graphicsId != OBJ_EVENT_GFX_SPECIES(NONE)
         && SetStartingPosition(&template, slot))
            SpawnSpecialObjectEvent(&template);
    }
}
