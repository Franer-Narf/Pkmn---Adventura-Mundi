#include "global.h"
#include "event_data.h"
#include "heal_location.h"
#include "overworld.h"
#include "sinnoh_fly.h"
#include "test/test.h"
#include "constants/map_types.h"
#include "constants/sinnoh_ids.h"

TEST("Every Fly destination of Sinnoh lands outdoors in its own town")
{
    u32 count = 0;

    for (u32 mapSec = 0; mapSec < MAPSEC_COUNT; mapSec++)
    {
        if (!SinnohFly_IsDestination(mapSec))
            continue;
        const struct HealLocation *location = GetHealLocation(SinnohFly_GetHealLocation(mapSec));
        ASSUME(location != NULL);
        const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(location->mapGroup, location->mapNum);

        EXPECT_EQ(header->regionMapSectionId, mapSec);
        EXPECT(header->mapType == MAP_TYPE_TOWN || header->mapType == MAP_TYPE_CITY);
        EXPECT_LT(location->x, header->mapLayout->width);
        EXPECT_LT(location->y, header->mapLayout->height);
        count++;
    }
    EXPECT_EQ(count, 18);
}

TEST("Only being outdoors in a town of Sinnoh marks it as visited")
{
    SinnohFly_SetAllVisited(FALSE);
    gMapHeader.regionMapSectionId = MAPSEC_JUBILIFE_CITY;
    gMapHeader.mapType = MAP_TYPE_INDOOR;
    SinnohFly_OnMapLoad();
    EXPECT(!SinnohFly_IsVisited(MAPSEC_JUBILIFE_CITY));

    gMapHeader.mapType = MAP_TYPE_CITY;
    SinnohFly_OnMapLoad();
    EXPECT(SinnohFly_IsVisited(MAPSEC_JUBILIFE_CITY));
    EXPECT(!SinnohFly_IsVisited(MAPSEC_SANDGEM_TOWN));
    EXPECT(!SinnohFly_AreAllVisited());

    // A city of another region, and a place that is no destination
    EXPECT(!SinnohFly_IsVisited(MAPSEC_PETALBURG_CITY));
    EXPECT_EQ(SinnohFly_GetHealLocation(MAPSEC_PETALBURG_CITY), HEAL_LOCATION_NONE);

    SinnohFly_SetAllVisited(TRUE);
    EXPECT(SinnohFly_AreAllVisited());
}
