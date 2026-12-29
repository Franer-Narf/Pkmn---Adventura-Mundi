#include "global.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "fieldmap.h"
#include "item.h"
#include "load_save.h"
#include "main.h"
#include "match_call.h"
#include "regions.h"
#include "sinnoh_rematch.h"
#include "vs_seeker.h"
#include "test/test.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

// Every region uses the VS Seeker: its battery needs no badges, and the rematch stage counts the
// badges of the trainer's own region.

static void ResetRematchSave(u32 mapsec)
{
    memset(gSaveBlock1Ptr, 0, sizeof(*gSaveBlock1Ptr));
    memset(gSaveBlock2Ptr, 0, sizeof(*gSaveBlock2Ptr));
    memset(gSaveBlock3Ptr, 0, sizeof(*gSaveBlock3Ptr));
    gMapHeader.regionMapSectionId = mapsec;
}

static void GiveBadges(enum Region region, u32 count)
{
    for (u32 i = 0; i < count; i++)
        FlagSet(GetBadgeFlag(region, i));
}

TEST("VS Seeker battery charges in every region without badges, only with the item")
{
    u32 mapsec = 0, hasItem = 0, steps = 0;
    PARAMETRIZE { mapsec = MAPSEC_ROUTE_101; hasItem = TRUE; steps = 3; }
    PARAMETRIZE { mapsec = MAPSEC_PALLET_TOWN; hasItem = TRUE; steps = 3; }
    PARAMETRIZE { mapsec = MAPSEC_NEW_BARK_TOWN; hasItem = TRUE; steps = 3; }
    PARAMETRIZE { mapsec = MAPSEC_ROUTE_101; hasItem = FALSE; steps = 0; }
    ResetRematchSave(mapsec);
    if (hasItem)
        ASSUME(AddBagItem(ITEM_VS_SEEKER, 1));
    for (u32 i = 0; i < 3; i++)
        UpdateVsSeekerStepCounter();
    EXPECT_EQ(GetTrainerRematchStepCounter() & 0xFF, steps);
}

TEST("Hoenn VS Seeker rematch stage counts Hoenn badges, not Kanto or Johto ones")
{
    u32 region = 0, count = 0, expected = 0;
    PARAMETRIZE { region = REGION_KANTO; count = 8; expected = TRAINER_CALVIN_1; }
    PARAMETRIZE { region = REGION_JOHTO; count = 8; expected = TRAINER_CALVIN_1; }
    PARAMETRIZE { region = REGION_HOENN; count = 4; expected = TRAINER_CALVIN_1; }
    PARAMETRIZE { region = REGION_HOENN; count = 5; expected = TRAINER_CALVIN_2; }
    ResetRematchSave(MAPSEC_ROUTE_101);
    GiveBadges(region, count);
    SetTrainerFlag(TRAINER_CALVIN_1);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_CALVIN_1), expected);
}

TEST("Kanto VS Seeker rematch stage counts Kanto badges, not Hoenn ones")
{
    u32 region = 0, count = 0, expected = 0;
    PARAMETRIZE { region = REGION_HOENN; count = 8; expected = TRAINER_YOUNGSTER_BEN; }
    PARAMETRIZE { region = REGION_KANTO; count = 3; expected = TRAINER_YOUNGSTER_BEN_2; }
    ResetRematchSave(MAPSEC_PALLET_TOWN);
    GiveBadges(region, count);
    SetTrainerFlag(TRAINER_YOUNGSTER_BEN);
    EXPECT_EQ(GetRematchTrainerIdVSSeeker(TRAINER_YOUNGSTER_BEN), expected);
}

TEST("Sinnoh route trainers bring a better team with 3, 5 and 7 Sinnoh badges")
{
    u32 region = 0, count = 0, species = 0;
    PARAMETRIZE { region = REGION_SINNOH; count = 2; species = SPECIES_NONE; }
    PARAMETRIZE { region = REGION_HOENN; count = 8; species = SPECIES_NONE; }
    PARAMETRIZE { region = REGION_SINNOH; count = 3; species = SPECIES_STARAVIA; }
    PARAMETRIZE { region = REGION_SINNOH; count = 5; species = SPECIES_STARAPTOR; }
    PARAMETRIZE { region = REGION_SINNOH; count = 8; species = SPECIES_STARAPTOR; }
    ResetRematchSave(MAPSEC_ROUTE_202);
    GiveBadges(region, count);
    EXPECT_EQ(SinnohRematch_GetTeam(TRAINER_SINNOH_BILLY), NULL); // the first battle
    SetTrainerFlag(TRAINER_SINNOH_BILLY);
    const struct Trainer *team = SinnohRematch_GetTeam(TRAINER_SINNOH_BILLY);
    if (species == SPECIES_NONE)
        EXPECT_EQ(team, NULL);
    else
        EXPECT_EQ(team->party[0].species, species);
    SetTrainerFlag(TRAINER_CALVIN_1);
    EXPECT_EQ(SinnohRematch_GetTeam(TRAINER_CALVIN_1), NULL);
    SetTrainerFlag(TRAINER_SINNOH_CYNTHIA);
    EXPECT_EQ(SinnohRematch_GetTeam(TRAINER_SINNOH_CYNTHIA), NULL);
}
