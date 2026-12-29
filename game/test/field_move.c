#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "event_data.h"
#include "field_move.h"
#include "move.h"
#include "pokemon.h"
#include "regions.h"
#include "constants/flags.h"
#include "constants/region_flags.h"

TEST("Field moves use their native learnsets and form-specific compatibility")
{
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_ABRA, FIELD_MOVE_TELEPORT));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_PICHU, FIELD_MOVE_SURF));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_DIGLETT, FIELD_MOVE_DIG));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_DIGLETT_ALOLA, FIELD_MOVE_DIG));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_DIGLETT_ALOLA, FIELD_MOVE_SURF));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_CHANSEY, FIELD_MOVE_SOFT_BOILED));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_MILTANK, FIELD_MOVE_MILK_DRINK));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_SANDSLASH, FIELD_MOVE_ROCK_CLIMB));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_MAGIKARP, FIELD_MOVE_SURF));
    EXPECT(!FieldMove_SpeciesCanUse(NUM_SPECIES + 1, FIELD_MOVE_FLY));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_EGG, FIELD_MOVE_SURF));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_NONE, FIELD_MOVE_SURF));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_LATIOS, FIELD_MOVES_COUNT));
}

TEST("Whirlpool works for every Surf user and not for land Pokemon")
{
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_GYARADOS, FIELD_MOVE_WHIRLPOOL));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_KINGDRA, FIELD_MOVE_WHIRLPOOL));
    EXPECT(FieldMove_SpeciesCanUse(SPECIES_FERALIGATR, FIELD_MOVE_WHIRLPOOL));
    EXPECT(!FieldMove_SpeciesCanUse(SPECIES_DIGLETT, FIELD_MOVE_WHIRLPOOL));
}

TEST("The Lati twins retain native field abilities in addition to the three exceptions")
{
    enum Species species[] = { SPECIES_LATIAS, SPECIES_LATIOS };
    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
    {
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_FLY));
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_SURF));
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_WATERFALL));
        EXPECT(FieldMove_SpeciesCanUse(species[i], FIELD_MOVE_DIVE));
    }
}

TEST("The field registry is complete and Smeargle can Sketch every registered move")
{
    for (u32 i = 0; i < FIELD_MOVES_COUNT; i++)
    {
        EXPECT_NE(FieldMove_GetMoveId(i), MOVE_NONE);
        EXPECT(!IsMoveSketchBanned(FieldMove_GetMoveId(i)));
        EXPECT(FieldMove_SpeciesCanUse(SPECIES_SMEARGLE, i));
        for (u32 j = 0; j < i; j++)
            EXPECT_NE(FieldMove_GetMoveId(i), FieldMove_GetMoveId(j));
    }
}

TEST("Field users ignore combat moves, PP and HP but skip eggs, empty and disabled entries")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    ZeroPlayerPartyMons();
    CreateMon(&party[0], SPECIES_LATIOS, 5, 0, OTID_STRUCT_PRESET(0));
    bool8 egg = TRUE;
    SetMonData(&party[0], MON_DATA_IS_EGG, &egg);
    CreateMon(&party[2], SPECIES_LATIAS, 5, 0, OTID_STRUCT_PRESET(0));
    u16 zero = 0;
    u16 tackle = MOVE_TACKLE;
    SetMonData(&party[2], MON_DATA_HP, &zero);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        SetMonData(&party[2], MON_DATA_MOVE1 + i, &tackle);
        SetMonData(&party[2], MON_DATA_PP1 + i, &zero);
    }
    EXPECT_EQ(FieldMove_FindUser(FIELD_MOVE_SURF), 2);
    EXPECT_EQ(FieldMove_FindUser(FIELD_MOVE_MILK_DRINK), PARTY_SIZE);
    ZeroPlayerPartyMons();
}


static void SetCampaignBadges(enum Region region, bool32 earned)
{
    for (u32 badge = 0; badge < NUM_BADGES; badge++)
    {
        u16 flag = GetBadgeFlag(region, badge);
        if (earned)
            FlagSet(flag);
        else
            FlagClear(flag);
    }
}

TEST("The seven traditional local field moves require the exact regional badge")
{
    static const u16 badgeFlags[][FIELD_MOVE_WATERFALL + 1] = {
        [REGION_KANTO] = { FLAG_KANTO_BADGE_2, FLAG_KANTO_BADGE_1, FLAG_KANTO_BADGE_6, FLAG_KANTO_BADGE_4,
                           FLAG_KANTO_BADGE_5, FLAG_KANTO_BADGE_3, FLAG_KANTO_BADGE_7, FLAG_KANTO_BADGE_7 },
        [REGION_JOHTO] = { FLAG_JOHTO_BADGE_2, FLAG_JOHTO_BADGE_1, FLAG_JOHTO_BADGE_1, FLAG_JOHTO_BADGE_3,
                           FLAG_JOHTO_BADGE_4, FLAG_JOHTO_BADGE_5, FLAG_JOHTO_BADGE_7, FLAG_JOHTO_BADGE_8 },
        [REGION_HOENN] = { FLAG_BADGE01_GET, FLAG_BADGE02_GET, FLAG_BADGE03_GET, FLAG_BADGE04_GET,
                           FLAG_BADGE05_GET, FLAG_BADGE06_GET, FLAG_BADGE07_GET, FLAG_BADGE08_GET },
        [REGION_SINNOH] = { FLAG_SINNOH_BADGE(1), FLAG_SINNOH_BADGE(0), FLAG_SINNOH_BADGE(0), FLAG_SINNOH_BADGE(5),
                            FLAG_SINNOH_BADGE(4), FLAG_SINNOH_BADGE(2), FLAG_SINNOH_BADGE(6), FLAG_SINNOH_BADGE(7) },
    };

    for (enum Region region = REGION_KANTO; region <= REGION_SINNOH; region++)
    {
        for (u32 move = 0; move <= FIELD_MOVE_WATERFALL; move++)
        {
            if (move == FIELD_MOVE_FLY)
                continue;
            for (enum Region other = REGION_KANTO; other <= REGION_SINNOH; other++)
                SetCampaignBadges(other, TRUE);
            FlagClear(badgeFlags[region][move]);
            EXPECT(!IsFieldMoveUnlockedInRegion(region, move));
            SetCampaignBadges(region, FALSE);
            FlagSet(badgeFlags[region][move]);
            EXPECT(IsFieldMoveUnlockedInRegion(region, move));
        }
    }
}

TEST("Each of the four Fly badges unlocks Fly in all four regions independently")
{
    static const u16 flyFlags[] = { FLAG_BADGE06_GET, FLAG_JOHTO_BADGE_5, FLAG_KANTO_BADGE_3, FLAG_SINNOH_BADGE(2) };

    // All unrelated badges are insufficient, including Johto's sixth and Kanto's fifth.
    for (enum Region region = REGION_KANTO; region <= REGION_SINNOH; region++)
        SetCampaignBadges(region, TRUE);
    for (u32 source = 0; source < ARRAY_COUNT(flyFlags); source++)
        FlagClear(flyFlags[source]);
    for (enum Region region = REGION_KANTO; region <= REGION_SINNOH; region++)
    {
        EXPECT(!IsFieldMoveUnlockedInRegion(region, FIELD_MOVE_FLY));
        SetCampaignBadges(region, FALSE);
    }
    for (u32 source = 0; source < ARRAY_COUNT(flyFlags); source++)
    {
        FlagSet(flyFlags[source]);
        for (enum Region region = REGION_KANTO; region <= REGION_SINNOH; region++)
            EXPECT(IsFieldMoveUnlockedInRegion(region, FIELD_MOVE_FLY));
        for (u32 other = 0; other < ARRAY_COUNT(flyFlags); other++)
            EXPECT_EQ(FlagGet(flyFlags[other]), source == other);
        FlagClear(flyFlags[source]);
    }
}

TEST("Whirlpool keeps its Johto badge and Headbutt and the other field moves need none")
{
    for (enum Region region = REGION_KANTO; region <= REGION_SINNOH; region++)
    {
        SetCampaignBadges(region, FALSE);
        for (u32 move = FIELD_MOVE_TELEPORT; move <= FIELD_MOVE_DEFOG; move++)
            EXPECT(IsFieldMoveUnlockedInRegion(region, move));
        FlagClear(FLAG_GET_HEADBUTT);
        EXPECT(IsFieldMoveUnlockedInRegion(region, FIELD_MOVE_HEADBUTT));
        EXPECT(!IsFieldMoveUnlockedInRegion(region, FIELD_MOVES_COUNT));
    }
    SetCampaignBadges(REGION_HOENN, TRUE);
    SetCampaignBadges(REGION_KANTO, TRUE);
    EXPECT(!IsFieldMoveUnlockedInRegion(REGION_JOHTO, FIELD_MOVE_WHIRLPOOL));
    FlagSet(FLAG_JOHTO_BADGE_7);
    EXPECT(IsFieldMoveUnlockedInRegion(REGION_JOHTO, FIELD_MOVE_WHIRLPOOL));
    EXPECT(!IsFieldMoveUnlockedInRegion(REGION_HOENN, FIELD_MOVE_WHIRLPOOL));
    EXPECT(!IsFieldMoveUnlockedInRegion(REGION_KANTO, FIELD_MOVE_WHIRLPOOL));
    EXPECT(!IsFieldMoveUnlockedInRegion(REGION_NONE, FIELD_MOVE_SURF));
    EXPECT(!IsFieldMoveUnlockedInRegion(REGION_NONE, FIELD_MOVE_FLY));
}

TEST("Field badges follow the map through mixed campaign contexts")
{
    FlagSet(FLAG_BADGE05_GET);
    FlagSet(FLAG_BADGE06_GET);
    FlagClear(FLAG_JOHTO_BADGE_4);
    FlagClear(FLAG_KANTO_BADGE_5);
    gCurrentRegion = REGION_HOENN;
    gMapHeader.regionMapSectionId = MAPSEC_TOHJO_FALLS;
    EXPECT_EQ(GetCurrentRegion(), REGION_JOHTO);
    EXPECT(!IsFieldMoveUnlocked(FIELD_MOVE_SURF));
    EXPECT(IsFieldMoveUnlocked(FIELD_MOVE_FLY));

    gMapHeader.regionMapSectionId = MAPSEC_ONE_ISLAND;
    EXPECT_EQ(GetCurrentRegion(), REGION_KANTO);
    EXPECT(!IsFieldMoveUnlocked(FIELD_MOVE_SURF));

    gCurrentRegion = REGION_JOHTO;
    gMapHeader.regionMapSectionId = MAPSEC_BATTLE_FRONTIER;
    EXPECT_EQ(GetCurrentRegion(), REGION_HOENN);
    EXPECT(IsFieldMoveUnlocked(FIELD_MOVE_SURF));
    EXPECT(IsFieldMoveUnlocked(FIELD_MOVE_FLY));
}
