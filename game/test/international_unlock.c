#include "global.h"
#include "event_data.h"
#include "load_save.h"
#include "pokemon.h"
#include "pokedex.h"
#include "regional_travel.h"
#include "regions.h"
#include "test/test.h"
#include "constants/flags.h"

static void ResetInternational(void)
{
    memset(gSaveBlock1Ptr, 0, sizeof(*gSaveBlock1Ptr));
    memset(gSaveBlock2Ptr, 0, sizeof(*gSaveBlock2Ptr));
    memset(gSaveBlock3Ptr, 0, sizeof(*gSaveBlock3Ptr));
    ResetPokedex();
    ZeroPlayerPartyMons();
    SetCurrentRegion(REGION_HOENN);
}

static void MarkHoennDex(u16 count, u8 action)
{
    u16 i;
    for (i = 1; i <= count; i++)
        GetSetPokedexFlag(HoennToNationalOrder(i), action);
}

TEST("International threshold is ceil half of the effective Hoenn Dex")
{
    EXPECT_EQ(HOENN_DEX_COUNT - 1, 214);
    EXPECT_EQ(HOENN_DEX_COUNT / 2, 107);
}

TEST("International requirements need Hoenn League and caught species")
{
    ResetInternational();
    EXPECT_EQ(Adventura_InternationalRequirementsMet(), FALSE);
    MarkHoennDex(107, FLAG_SET_CAUGHT);
    EXPECT_EQ(GetHoennPokedexCount(FLAG_GET_CAUGHT), 107);
    EXPECT_EQ(Adventura_InternationalRequirementsMet(), FALSE);
    FlagSet(FLAG_HOENN_CHAMPION);
    EXPECT_EQ(Adventura_InternationalRequirementsMet(), TRUE);
    ResetInternational();
    FlagSet(FLAG_HOENN_CHAMPION);
    MarkHoennDex(106, FLAG_SET_CAUGHT);
    EXPECT_EQ(Adventura_InternationalRequirementsMet(), FALSE);
    MarkHoennDex(107, FLAG_SET_CAUGHT);
    EXPECT_EQ(Adventura_InternationalRequirementsMet(), TRUE);
    MarkHoennDex(108, FLAG_SET_CAUGHT);
    EXPECT_EQ(Adventura_InternationalRequirementsMet(), TRUE);
}

TEST("Seen species never count as caught for international travel")
{
    ResetInternational();
    FlagSet(FLAG_HOENN_CHAMPION);
    MarkHoennDex(214, FLAG_SET_SEEN);
    EXPECT_EQ(GetHoennPokedexCount(FLAG_GET_SEEN), 214);
    EXPECT_EQ(GetHoennPokedexCount(FLAG_GET_CAUGHT), 0);
    EXPECT_EQ(Adventura_InternationalRequirementsMet(), FALSE);
}

TEST("Birch authorization is persistent and core travel rejects without it")
{
    struct RegionalTravelRequest request = {REGION_JOHTO, REGIONAL_TEAM_KEEP, FALSE, FALSE};
    struct RegionalTravelPreview preview;
    ResetInternational();
    FlagSet(FLAG_HOENN_CHAMPION);
    MarkHoennDex(107, FLAG_SET_CAUGHT);
    EXPECT_EQ(Adventura_InternationalTravelUnlocked(), FALSE);
    EXPECT_EQ(RegionalTravel_Preview(&request, &preview), REGIONAL_TRAVEL_INTERNATIONAL_LOCKED);
    FlagSet(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED);
    EXPECT_EQ(Adventura_InternationalTravelUnlocked(), TRUE);
    EXPECT_EQ(FlagGet(FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED), TRUE);
    FlagClear(FLAG_HOENN_CHAMPION);
    EXPECT_EQ(Adventura_InternationalTravelUnlocked(), FALSE);
    EXPECT_EQ(RegionalTravel_Preview(&request, &preview), REGIONAL_TRAVEL_INTERNATIONAL_LOCKED);
}
