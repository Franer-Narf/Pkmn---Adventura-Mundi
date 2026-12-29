#include "global.h"
#include "daycare.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "pokeblock.h"
#include "pokemon.h"
#include "sinnoh_sites.h"
#include "test/test.h"
#include "constants/region_vars.h"
#include "constants/sinnoh_ids.h"

struct ScriptContext;

void SinnohSites_ScrWin(struct ScriptContext *ctx);
void SinnohSites_ScrGiveEgg(struct ScriptContext *ctx);
void SinnohSites_ScrGivePokeblocks(struct ScriptContext *ctx);

static void GoToDay(u32 day)
{
    u32 minutes = day * 30;

    gSaveBlock2Ptr->playTimeHours = minutes / 60;
    gSaveBlock2Ptr->playTimeMinutes = minutes % 60;
    gSaveBlock2Ptr->playTimeSeconds = 0;
    SinnohSites_OnMapLoad();
}

static void StartSites(void)
{
    for (u32 var = VAR_SINNOH_SITE_DAY; var <= VAR_SINNOH_SITE_CALL; var++)
        VarSet(var, 0);
    VarSet(VAR_SINNOH_STORY, SINNOH_SITES_STORY);
    GoToDay(0);
}

TEST("Sinnoh sites: the battle, the occupation and a new battle somewhere else")
{
    u32 battles[SINNOH_SITES_COUNT] = {0}, wins[2] = {0}, total[2] = {0};

    StartSites();
    EXPECT_EQ(VarGet(VAR_SINNOH_SITE_OWNERS), 1 << SINNOH_SITE_HQ);
    for (u32 day = 0; day < 700; day += 2)
    {
        u32 site = VarGet(VAR_SINNOH_SITE_ACTIVE);
        u32 isBoth = VarGet(VAR_SINNOH_SITE_SIDES) == SINNOH_SIDE_BOTH;

        EXPECT_EQ(VarGet(VAR_SINNOH_SITE_PHASE), SINNOH_SITE_BATTLE);
        battles[site]++;
        GoToDay(day + 1);
        EXPECT_EQ(VarGet(VAR_SINNOH_SITE_PHASE), SINNOH_SITE_OCCUPIED);
        EXPECT_EQ(VarGet(VAR_SINNOH_SITE_ACTIVE), site);
        total[isBoth]++;
        wins[isBoth] += (VarGet(VAR_SINNOH_SITE_OWNERS) >> site) & 1;
        GoToDay(day + 2);
        EXPECT_NE(VarGet(VAR_SINNOH_SITE_ACTIVE), site);
    }
    for (u32 site = 0; site < SINNOH_SITES_COUNT; site++)
        EXPECT_GT(battles[site], 50);
    // 70 % against one team, 40 % against both.
    EXPECT_GT(wins[0] * 100, total[0] * 62);
    EXPECT_LT(wins[0] * 100, total[0] * 78);
    EXPECT_GT(wins[1] * 100, total[1] * 30);
    EXPECT_LT(wins[1] * 100, total[1] * 50);
}

TEST("Sinnoh sites: many days at once end like one by one")
{
    u32 owners, site;

    StartSites();
    for (u32 day = 1; day <= 75; day++)
        GoToDay(day);
    owners = VarGet(VAR_SINNOH_SITE_OWNERS);
    site = VarGet(VAR_SINNOH_SITE_ACTIVE);
    StartSites();
    GoToDay(75);
    EXPECT_EQ(VarGet(VAR_SINNOH_SITE_OWNERS), owners);
    EXPECT_EQ(VarGet(VAR_SINNOH_SITE_ACTIVE), site);
}

TEST("Sinnoh sites: the player's victory always counts, and only once a day")
{
    StartSites();
    for (u32 day = 0; day < 40; day += 2)
    {
        u32 site = VarGet(VAR_SINNOH_SITE_ACTIVE);

        SinnohSites_ScrWin(NULL);
        EXPECT_EQ(VarGet(VAR_SINNOH_SITE_PHASE), SINNOH_SITE_DECIDED);
        GoToDay(day + 1);
        EXPECT_EQ((VarGet(VAR_SINNOH_SITE_OWNERS) >> site) & 1, FALSE);
        EXPECT(!SinnohSites_IsCallDue());
        GoToDay(day + 2);
        EXPECT_EQ(VarGet(VAR_SINNOH_SITE_PHASE), SINNOH_SITE_BATTLE);
    }
}

TEST("Sinnoh sites: every Egg is shiny, enabled and of a first stage")
{
    u32 legendary = 0;
    enum Species last = SPECIES_NONE;
    u32 different = 0;

    StartSites();
    for (u32 day = 0; day < 150; day++)
    {
        struct Pokemon *egg = &gParties[B_TRAINER_PLAYER][0];
        enum Species species;

        ZeroPlayerPartyMons();
        VarSet(VAR_SINNOH_SITE_DAY, day);
        SinnohSites_ScrGiveEgg(NULL);
        EXPECT_EQ(gSpecialVar_Result, MON_GIVEN_TO_PARTY);
        species = GetMonData(egg, MON_DATA_SPECIES);
        EXPECT(GetMonData(egg, MON_DATA_IS_EGG));
        EXPECT(GetMonData(egg, MON_DATA_IS_SHINY));
        EXPECT(IsFixedStepsEgg(&egg->box));
        EXPECT_EQ(GetMonData(egg, MON_DATA_FRIENDSHIP) * FIXED_EGG_STEPS_PER_COUNT, 1000);
        EXPECT(IsSpeciesEnabled(species));
        EXPECT_EQ(GetSpeciesPreEvolution(species), SPECIES_NONE);
        legendary += gSpeciesInfo[species].isRestrictedLegendary || gSpeciesInfo[species].isSubLegendary || gSpeciesInfo[species].isMythical;
        different += species != last;
        last = species;
    }
    EXPECT_GT(legendary, 0);
    EXPECT_GT(different, 140);
}

TEST("Sinnoh sites: the food is rare and stops when the case is full")
{
    StartSites();
    ClearPokeblocks();
    for (u32 i = 0; i < POKEBLOCKS_COUNT / SINNOH_SITE_POKEBLOCKS; i++)
    {
        VarSet(VAR_SINNOH_SITE_DAY, i);
        SinnohSites_ScrGivePokeblocks(NULL);
        EXPECT_EQ(gSpecialVar_Result, SINNOH_SITE_POKEBLOCKS);
    }
    SinnohSites_ScrGivePokeblocks(NULL);
    EXPECT_EQ(gSpecialVar_Result, POKEBLOCKS_COUNT % SINNOH_SITE_POKEBLOCKS);
    SinnohSites_ScrGivePokeblocks(NULL);
    EXPECT_EQ(gSpecialVar_Result, 0);
    for (u32 i = 0; i < POKEBLOCKS_COUNT; i++)
    {
        const struct Pokeblock *pokeblock = &gSaveBlock1Ptr->pokeblocks[i];

        EXPECT(pokeblock->color == PBLOCK_CLR_GOLD || pokeblock->color == PBLOCK_CLR_WHITE || pokeblock->color == PBLOCK_CLR_GRAY);
        EXPECT_GT(GetHighestPokeblocksFlavorLevel(pokeblock), 25);
    }
}

TEST("Sinnoh sites: the Egg hatches after exactly 1000 steps, also with an ordinary Egg beside it")
{
    u32 steps = 0;

    StartSites();
    ZeroPlayerPartyMons();
    gSaveBlock1Ptr->daycare.stepCounter = 51;
    CreateEgg(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, FALSE);
    gPartiesCount[B_TRAINER_PLAYER] = 1;
    SinnohSites_ScrGiveEgg(NULL);
    while (steps < 3000)
    {
        steps++;
        if (ShouldEggHatch())
            break;
    }
    EXPECT_EQ(steps, 1000);
    EXPECT_EQ(gSpecialVar_0x8004, 1);
}
