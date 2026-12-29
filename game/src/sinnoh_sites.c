#include "global.h"
#include "battle_setup.h"
#include "companions.h"
#include "daycare.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "new_game.h"
#include "overworld.h"
#include "play_time.h"
#include "pokeblock.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "rival_variant.h"
#include "script.h"
#include "sinnoh_sites.h"
#include "string_util.h"
#include "constants/battle_partner.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/region_vars.h"
#include "constants/sinnoh_ids.h"
#include "constants/species.h"

// Once the story of Sinnoh is over, TEAM ROCKET and its rivals fight over four places, one at a time.
// Each cycle takes two days of AdventuraTime_GetDay(): the battle and the occupation. Whatever the
// player does not decide comes from the trainer ID, the place and the day, so it is the same after
// loading. Everything lives in the Sinnoh variables.

enum
{
    DRAW_NEXT_SITE,
    DRAW_SIDES,
    DRAW_WINNER,
    DRAW_BOSS,
    DRAW_EEVEE,
    DRAW_CALLER,
    DRAW_EGG,
    DRAW_POKEBLOCKS, // One for each.
};

enum
{
    ROLE_MEMBER_1,
    ROLE_MEMBER_2,
    ROLE_BOSS,
    ROLE_LEADER_1,
    ROLE_LEADER_2,
    ROLE_SPOUSE,
    ROLES_COUNT
};

struct Site
{
    u16 map;
    u8 roles[ROLES_COUNT];
    const u8 *name;
    const u8 *nameTo;
    const u8 *nameList;
};

extern const u8 SinnohSites_Text_NameWindworks[], SinnohSites_Text_ToWindworks[], SinnohSites_Text_ListWindworks[];
extern const u8 SinnohSites_Text_NameEterna[], SinnohSites_Text_ToEterna[], SinnohSites_Text_ListEterna[];
extern const u8 SinnohSites_Text_NameWarehouse[], SinnohSites_Text_ToWarehouse[], SinnohSites_Text_ListWarehouse[];
extern const u8 SinnohSites_Text_NameHQ[], SinnohSites_Text_ToHQ[], SinnohSites_Text_ListHQ[];
extern const u8 SinnohSites_Text_Aqua[], SinnohSites_Text_Magma[], SinnohSites_Text_AquaAndMagma[], SinnohSites_Text_Rocket[];
extern const u8 SinnohSites_Text_ArchieCallsRaid[], SinnohSites_Text_ArchieCallsReturn[], SinnohSites_Text_ArchieCallsHeld[], SinnohSites_Text_ArchieCallsLost[];
extern const u8 SinnohSites_Text_MaxieCallsRaid[], SinnohSites_Text_MaxieCallsReturn[], SinnohSites_Text_MaxieCallsHeld[], SinnohSites_Text_MaxieCallsLost[];

#define SITE_ROLES(place)                               \
    {                                                   \
        [ROLE_MEMBER_1] = LOCALID_##place##_MEMBER_1,   \
        [ROLE_MEMBER_2] = LOCALID_##place##_MEMBER_2,   \
        [ROLE_BOSS]     = LOCALID_##place##_BOSS,       \
        [ROLE_LEADER_1] = LOCALID_##place##_LEADER_1,   \
        [ROLE_LEADER_2] = LOCALID_##place##_LEADER_2,   \
        [ROLE_SPOUSE]   = LOCALID_##place##_SPOUSE,     \
    }

static const struct Site sSites[SINNOH_SITES_COUNT] =
{
    [SINNOH_SITE_WINDWORKS] = {MAP_VALLEY_WINDOWORKS_INDOOR, SITE_ROLES(SITE_WINDWORKS), SinnohSites_Text_NameWindworks, SinnohSites_Text_ToWindworks, SinnohSites_Text_ListWindworks},
    [SINNOH_SITE_ETERNA]    = {MAP_ETERNA_CITY_GALACTIC_BUILDING_1F, SITE_ROLES(SITE_ETERNA), SinnohSites_Text_NameEterna, SinnohSites_Text_ToEterna, SinnohSites_Text_ListEterna},
    [SINNOH_SITE_WAREHOUSE] = {MAP_VEILSTONE_CITY_GALACTIC_WAREHOUSE, SITE_ROLES(SITE_WAREHOUSE), SinnohSites_Text_NameWarehouse, SinnohSites_Text_ToWarehouse, SinnohSites_Text_ListWarehouse},
    [SINNOH_SITE_HQ]        = {MAP_GALACTIC_HQ_1F, SITE_ROLES(SITE_HQ), SinnohSites_Text_NameHQ, SinnohSites_Text_ToHQ, SinnohSites_Text_ListHQ},
};

// The headquarters are the only place with more people inside. They fight again each time it does.
static const u16 sHQTrainers[] =
{
    TRAINER_SINNOH_GRUNT_SEAFLOOR_CAVERN_3, TRAINER_SINNOH_GRUNT_SEAFLOOR_CAVERN_4, TRAINER_SINNOH_GRUNT_AQUA_HIDEOUT_5,
    TRAINER_SINNOH_GRUNT_MT_PYRE_2, TRAINER_SINNOH_GRUNT_MT_PYRE_3, TRAINER_SINNOH_GRUNT_MUSEUM_2,
    TRAINER_SINNOH_GRUNT_WEATHER_INST_2, TRAINER_SINNOH_GRUNT_WEATHER_INST_3, TRAINER_SINNOH_GRUNT_WEATHER_INST_4,
    TRAINER_SINNOH_ROSE_1, TRAINER_SINNOH_ROSE_2,
};

static u32 Draw(u32 day, u32 salt)
{
    u32 hash = day * 0x9E3779B1 + GetTrainerId(gSaveBlock2Ptr->playerTrainerId) + (salt + 0x51) * 0x85EBCA77;

    hash = (hash ^ (hash >> 15)) * 0x2C1B3C6D;
    hash = (hash ^ (hash >> 12)) * 0x297A2D39;
    return hash ^ (hash >> 15);
}

static u32 GetSite(void)
{
    return VarGet(VAR_SINNOH_SITE_ACTIVE) % SINNOH_SITES_COUNT;
}

static u32 GetPhase(void)
{
    return VarGet(VAR_SINNOH_SITE_PHASE);
}

static bool32 IsRocketOwner(u32 site)
{
    return (VarGet(VAR_SINNOH_SITE_OWNERS) >> site) & 1;
}

static void SetRocketOwner(u32 site, bool32 rocket)
{
    u32 owners = VarGet(VAR_SINNOH_SITE_OWNERS) & ~(1 << site);

    VarSet(VAR_SINNOH_SITE_OWNERS, owners | (rocket << site));
}

// The day of the battle, which is also that of everything drawn for the current cycle.
static u32 GetBattleDay(void)
{
    u32 day = VarGet(VAR_SINNOH_SITE_DAY);

    return GetPhase() == SINNOH_SITE_OCCUPIED ? (u16)(day - 1) : day;
}

static bool32 CanFight(void)
{
    return GetPhase() == SINNOH_SITE_BATTLE || (GetPhase() == SINNOH_SITE_OCCUPIED && IsRocketOwner(GetSite()));
}

static void StartMission(void)
{
    VarSet(VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_NEW);
    VarSet(VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_NONE);
    VarSet(VAR_SINNOH_SITE_HEALS, 0);
    if (GetSite() == SINNOH_SITE_HQ)
    {
        for (u32 i = 0; i < ARRAY_COUNT(sHQTrainers); i++)
            ClearTrainerFlag(sHQTrainers[i]);
    }
}

static void StartBattle(u32 day, u32 site)
{
    VarSet(VAR_SINNOH_SITE_DAY, day);
    VarSet(VAR_SINNOH_SITE_ACTIVE, site);
    VarSet(VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_AQUA + Draw(day, DRAW_SIDES) % 3);
    VarSet(VAR_SINNOH_SITE_PHASE, SINNOH_SITE_BATTLE);
    StartMission();
}

static void AdvanceDay(void)
{
    u32 day = VarGet(VAR_SINNOH_SITE_DAY);
    u32 site = GetSite();

    switch (GetPhase())
    {
    case SINNOH_SITE_BATTLE:
        // Nobody helped, or the player lost.
        SetRocketOwner(site, Draw(day, DRAW_WINNER) % 100 < (VarGet(VAR_SINNOH_SITE_SIDES) == SINNOH_SIDE_BOTH ? 40 : 70));
        // fallthrough
    case SINNOH_SITE_DECIDED:
        VarSet(VAR_SINNOH_SITE_DAY, day + 1);
        VarSet(VAR_SINNOH_SITE_PHASE, SINNOH_SITE_OCCUPIED);
        StartMission();
        break;
    default:
        day = (u16)(day + 1);
        StartBattle(day, (site + 1 + Draw(day, DRAW_NEXT_SITE) % (SINNOH_SITES_COUNT - 1)) % SINNOH_SITES_COUNT);
        break;
    }
}

static void Update(void)
{
    u16 today = AdventuraTime_GetDay();

    if (GetPhase() == SINNOH_SITE_NOT_STARTED)
    {
        // TEAM ROCKET only keeps its headquarters.
        VarSet(VAR_SINNOH_SITE_OWNERS, 1 << SINNOH_SITE_HQ);
        StartBattle(today, Draw(today, DRAW_NEXT_SITE) % SINNOH_SITES_COUNT);
    }
    while (VarGet(VAR_SINNOH_SITE_DAY) != today)
        AdvanceDay();
}

static void SetHidden(u32 flag, bool32 hidden)
{
    if (hidden)
        FlagSet(flag);
    else
        FlagClear(flag);
}

static u32 GetBoss(void)
{
    u32 draw = Draw(GetBattleDay(), DRAW_BOSS);

    if (GetSite() == SINNOH_SITE_HQ && draw % 2 == 0)
        return TRAINER_SINNOH_ROCKET_OSCAR_SITE;
    return (draw >> 8) % 2 == 0 ? TRAINER_SINNOH_ROCKET_SARA_SITE : TRAINER_SINNOH_ROCKET_CELIA_SITE;
}

static void SetUpSite(u32 site)
{
    const struct Site *place = &sSites[site];
    bool32 isFight = site == GetSite() && CanFight();
    bool32 isRocket = isFight || IsRocketOwner(site);
    u32 sides = VarGet(VAR_SINNOH_SITE_SIDES);
    u32 scene = VarGet(VAR_SINNOH_SITE_SCENE);
    u32 boss = GetBoss();

    for (u32 role = 0; role < ROLES_COUNT; role++)
        VarSet(VAR_TEMP_6 + role, place->roles[role]);
    VarSet(VAR_TEMP_4, isFight ? SINNOH_SITE_FIGHT : isRocket ? SINNOH_SITE_QUIET_ROCKET : SINNOH_SITE_QUIET_ALLIES);
    VarSet(VAR_OBJ_GFX_ID_0, isRocket ? OBJ_EVENT_GFX_ROCKET_M : OBJ_EVENT_GFX_AQUA_MEMBER_M);
    VarSet(VAR_OBJ_GFX_ID_1, isRocket ? OBJ_EVENT_GFX_ROCKET_F : OBJ_EVENT_GFX_MAGMA_MEMBER_F);
    SetHidden(FLAG_SINNOH_HIDE_SITE_MEMBERS, isFight && (scene & 0xF) == SINNOH_SITE_SCENE_CLEAR);
    // The headquarters have two doors. The people stand by the one the player came through.
    if (site == SINNOH_SITE_HQ && gSaveBlock1Ptr->pos.x < 20)
    {
        for (u32 role = 0; role < ROLES_COUNT; role++)
        {
            for (u32 i = 0; i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
            {
                struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[i];

                if (template->localId == place->roles[role])
                    template->x -= 21;
            }
        }
    }
    if (!isFight)
        return;

    VarSet(VAR_TEMP_3, boss);
    VarSet(VAR_OBJ_GFX_ID_2, boss == TRAINER_SINNOH_ROCKET_SARA_SITE ? OBJ_EVENT_GFX_ROCKET_SARA
                           : boss == TRAINER_SINNOH_ROCKET_CELIA_SITE ? OBJ_EVENT_GFX_ROCKET_CELIA : OBJ_EVENT_GFX_ROCKET_OSCAR);
    VarSet(VAR_OBJ_GFX_ID_3, sides == SINNOH_SIDE_MAGMA ? OBJ_EVENT_GFX_MAXIE : OBJ_EVENT_GFX_ARCHIE);
    FlagClear(FLAG_SINNOH_HIDE_SITE_BOSS);
    FlagClear(FLAG_SINNOH_HIDE_SITE_LEADER_1);
    SetHidden(FLAG_SINNOH_HIDE_SITE_LEADER_2, sides != SINNOH_SIDE_BOTH);
    if (scene != SINNOH_SITE_SCENE_NEW)
    {
        // They are already here.
        Companion_ScrGetSpouse(NULL);
        SetHidden(FLAG_SINNOH_HIDE_SITE_SPOUSE, gSpecialVar_Result == 0);
        if (!(scene & SINNOH_SITE_SCENE_LOST))
            return;
    }
    // The scene is only for those who come in from the street.
    if (site != SINNOH_SITE_HQ || (gSaveBlock1Ptr->pos.y > 20 && gSaveBlock1Ptr->pos.x < 38))
        VarSet(VAR_TEMP_E, 1);
}

void SinnohSites_OnMapLoad(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    bool32 isOver = VarGet(VAR_SINNOH_STORY) >= SINNOH_SITES_STORY;

    FlagSet(FLAG_SINNOH_HIDE_SITE_BOSS);
    FlagSet(FLAG_SINNOH_HIDE_SITE_MEMBERS);
    FlagSet(FLAG_SINNOH_HIDE_SITE_LEADER_1);
    FlagSet(FLAG_SINNOH_HIDE_SITE_LEADER_2);
    FlagSet(FLAG_SINNOH_HIDE_SITE_SPOUSE);
    SetHidden(FLAG_SINNOH_HIDE_SITE_INFORMANT, !isOver);
    SetHidden(FLAG_SINNOH_HIDE_WEEKLY_BARRY, !isOver);
    FlagClear(FLAG_SINNOH_HIDE_HQ_ROCKETS);
    if (!isOver)
        return;

    Update();
    SetHidden(FLAG_SINNOH_HIDE_HQ_ROCKETS, !IsRocketOwner(SINNOH_SITE_HQ) && !(GetSite() == SINNOH_SITE_HQ && CanFight()));
    for (u32 site = 0; site < SINNOH_SITES_COUNT; site++)
    {
        if (sSites[site].map == map)
            SetUpSite(site);
    }
}

// The leader who fights beside the player. When both have come, each takes one battle.
u32 SinnohSites_GetPartner(void)
{
    u32 sides = VarGet(VAR_SINNOH_SITE_SIDES);

    if (VarGet(VAR_SINNOH_SITE_PARTNER) == SINNOH_SITE_PARTNER_SPOUSE)
        return PARTNER_SPOUSE;
    if (sides == SINNOH_SIDE_BOTH)
        return (VarGet(VAR_SINNOH_SITE_SCENE) & 0xF) == SINNOH_SITE_SCENE_CLEAR ? PARTNER_MAXIE : PARTNER_ARCHIE;
    return sides == SINNOH_SIDE_AQUA ? PARTNER_ARCHIE : PARTNER_MAXIE;
}

// The two POKéMON that the spouse borrows for these battles.
bool32 SinnohSites_GetSpouseTeam(bool32 isMale, enum Species *species)
{
    static const u16 sEevees[] =
    {
        SPECIES_EEVEE, SPECIES_VAPOREON, SPECIES_JOLTEON, SPECIES_FLAREON, SPECIES_ESPEON, SPECIES_UMBREON, SPECIES_LEAFEON, SPECIES_GLACEON,
    };

    if (VarGet(VAR_SINNOH_STORY) < SINNOH_SITES_STORY || VarGet(VAR_SINNOH_SITE_PARTNER) != SINNOH_SITE_PARTNER_SPOUSE)
        return FALSE;
    species[0] = isMale ? SPECIES_LATIOS : SPECIES_LATIAS;
    switch (RivalVariant_Get())
    {
    case RIVAL_VARIANT_ARI:
        species[1] = SPECIES_LAPRAS;
        break;
    case RIVAL_VARIANT_FRANER:
        species[1] = SPECIES_LATIAS;
        break;
    default:
        species[1] = sEevees[Draw(GetBattleDay(), DRAW_EEVEE) % ARRAY_COUNT(sEevees)];
        break;
    }
    return TRUE;
}

// The place belongs to its defenders again.
void SinnohSites_ScrWin(struct ScriptContext *ctx)
{
    bool32 isBattleDay = GetPhase() == SINNOH_SITE_BATTLE;

    SetRocketOwner(GetSite(), FALSE);
    if (isBattleDay)
        VarSet(VAR_SINNOH_SITE_PHASE, SINNOH_SITE_DECIDED);
    // The player was there, so nobody calls about it, not even tomorrow.
    VarSet(VAR_SINNOH_SITE_CALL, VarGet(VAR_SINNOH_SITE_DAY) + 1 + isBattleDay);
}

// The first stage of any POKéMON in the game, legendary ones too. All of them are equally likely.
// Looking up a previous stage reads the whole table, so this tries species instead of listing them all.
static enum Species GetRandomEggSpecies(u32 draw)
{
    for (u32 tries = 0; tries < 500; tries++)
    {
        enum Species species = 1 + (draw >> 8) % (NUM_SPECIES - 1);

        if (IsSpeciesEnabled(species)
         && gSpeciesInfo[species].natDexNum != NATIONAL_DEX_NONE
         && GET_BASE_SPECIES_ID(species) == species
         && GetSpeciesPreEvolution(species) == SPECIES_NONE)
            return species;
        draw = ISO_RANDOMIZE1(draw);
    }
    return SPECIES_EEVEE;
}

// A shiny Egg of any POKéMON, which hatches after FIXED_EGG_STEPS. VAR_RESULT = MON_GIVEN_TO_PARTY, MON_GIVEN_TO_PC or MON_CANT_GIVE.
void SinnohSites_ScrGiveEgg(struct ScriptContext *ctx)
{
    struct Pokemon egg;
    bool32 isShiny = TRUE;
    bool32 isFixedSteps = TRUE;
    u8 count = FIXED_EGG_STEPS / FIXED_EGG_STEPS_PER_COUNT;

    CreateEgg(&egg, GetRandomEggSpecies(Draw(VarGet(VAR_SINNOH_SITE_DAY), DRAW_EGG)), FALSE);
    SetMonData(&egg, MON_DATA_IS_SHINY, &isShiny);
    SetMonData(&egg, MON_DATA_MODERN_FATEFUL_ENCOUNTER, &isFixedSteps);
    SetMonData(&egg, MON_DATA_FRIENDSHIP, &count);
    // Start a group of steps now, so that they are exactly FIXED_EGG_STEPS.
    gSaveBlock1Ptr->daycare.stepCounter -= gSaveBlock1Ptr->daycare.stepCounter % FIXED_EGG_STEPS_PER_COUNT;
    gSpecialVar_Result = GiveCapturedMonToPlayer(&egg);
}

// Rare POKéBLOCKS: gold, white and gray, with the flavors that give them their color at the BERRY BLENDER.
// VAR_RESULT = how many fit in the case, also in STR_VAR_1.
void SinnohSites_ScrGivePokeblocks(struct ScriptContext *ctx)
{
    static const struct { u8 color; u8 flavors; u8 level; } sKinds[] =
    {
        {PBLOCK_CLR_GOLD, 2, 55},
        {PBLOCK_CLR_WHITE, 4, 28},
        {PBLOCK_CLR_GRAY, 3, 38},
    };
    u32 given = 0;

    for (u32 i = 0; i < SINNOH_SITE_POKEBLOCKS; i++)
    {
        u32 draw = Draw(VarGet(VAR_SINNOH_SITE_DAY), DRAW_POKEBLOCKS + i);
        u32 kind = draw % ARRAY_COUNT(sKinds);
        u32 first = (draw >> 8) % FLAVOR_COUNT;
        u8 flavors[FLAVOR_COUNT] = {0};
        struct Pokeblock pokeblock;

        for (u32 j = 0; j < sKinds[kind].flavors; j++)
            flavors[(first + j) % FLAVOR_COUNT] = sKinds[kind].level + (draw >> (12 + 4 * j)) % 16;
        pokeblock.color = sKinds[kind].color;
        pokeblock.spicy = flavors[FLAVOR_SPICY];
        pokeblock.dry = flavors[FLAVOR_DRY];
        pokeblock.sweet = flavors[FLAVOR_SWEET];
        pokeblock.bitter = flavors[FLAVOR_BITTER];
        pokeblock.sour = flavors[FLAVOR_SOUR];
        pokeblock.feel = 20;
        if (AddPokeblock(&pokeblock))
            given++;
    }
    ConvertIntToDecimalStringN(gStringVar1, given, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = given;
}

static bool32 IsInSite(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (u32 site = 0; site < SINNOH_SITES_COUNT; site++)
    {
        if (sSites[site].map == map)
            return TRUE;
    }
    return FALSE;
}

// ARCHIE or MAXIE calls once about each raid and once about how it ended. Not inside the four places: the day does
// not change there until the player leaves.
bool32 SinnohSites_IsCallDue(void)
{
    if (VarGet(VAR_SINNOH_STORY) < SINNOH_SITES_STORY || IsInSite())
        return FALSE;
    Update();
    return GetPhase() != SINNOH_SITE_DECIDED
        && VarGet(VAR_SINNOH_SITE_SCENE) == SINNOH_SITE_SCENE_NEW
        && VarGet(VAR_SINNOH_SITE_CALL) != (u16)(VarGet(VAR_SINNOH_SITE_DAY) + 1);
}

void SinnohSites_BufferCall(u8 *dest)
{
    static const u8 *const sCalls[][2] =
    {
        {SinnohSites_Text_ArchieCallsRaid, SinnohSites_Text_MaxieCallsRaid},
        {SinnohSites_Text_ArchieCallsReturn, SinnohSites_Text_MaxieCallsReturn},
        {SinnohSites_Text_ArchieCallsHeld, SinnohSites_Text_MaxieCallsHeld},
        {SinnohSites_Text_ArchieCallsLost, SinnohSites_Text_MaxieCallsLost},
    };
    u32 sides = VarGet(VAR_SINNOH_SITE_SIDES);
    u32 call = (GetPhase() == SINNOH_SITE_OCCUPIED) * 2 + IsRocketOwner(GetSite());
    bool32 isMaxie = sides == SINNOH_SIDE_BOTH ? Draw(VarGet(VAR_SINNOH_SITE_DAY), DRAW_CALLER) % 2 : sides == SINNOH_SIDE_MAGMA;

    VarSet(VAR_SINNOH_SITE_CALL, VarGet(VAR_SINNOH_SITE_DAY) + 1);
    StringCopy(gStringVar1, sSites[GetSite()].name);
    StringExpandPlaceholders(dest, sCalls[call][isMaxie]);
}

// VAR_0x8004 = place. VAR_RESULT: whether TEAM ROCKET holds it.
void SinnohSites_ScrIsRocketOwner(struct ScriptContext *ctx)
{
    gSpecialVar_Result = VarGet(VAR_SINNOH_STORY) >= SINNOH_SITES_STORY && IsRocketOwner(gSpecialVar_0x8004);
}

// VAR_RESULT = SINNOH_SITE_REPORT_*, STR_VAR_1 = the place, STR_VAR_2 = the place after «to»,
// STR_VAR_3 = who comes to fight.
void SinnohSites_ScrReport(struct ScriptContext *ctx)
{
    u32 site = GetSite();
    u32 sides = VarGet(VAR_SINNOH_SITE_SIDES);

    StringCopy(gStringVar1, sSites[site].name);
    StringCopy(gStringVar2, sSites[site].nameTo);
    StringCopy(gStringVar3, sides == SINNOH_SIDE_BOTH ? SinnohSites_Text_AquaAndMagma : sides == SINNOH_SIDE_AQUA ? SinnohSites_Text_Aqua : SinnohSites_Text_Magma);
    if (GetPhase() == SINNOH_SITE_BATTLE)
        gSpecialVar_Result = IsRocketOwner(site) ? SINNOH_SITE_REPORT_ALLIES_ATTACK : SINNOH_SITE_REPORT_ROCKET_ATTACKS;
    else if (GetPhase() == SINNOH_SITE_DECIDED)
        gSpecialVar_Result = SINNOH_SITE_REPORT_WON;
    else
        gSpecialVar_Result = IsRocketOwner(site) ? SINNOH_SITE_REPORT_ROCKET_STAYS : SINNOH_SITE_REPORT_ALLIES_STAY;
}

// gStringVar4 = who holds each place.
void SinnohSites_ScrListOwners(struct ScriptContext *ctx)
{
    u8 *end = gStringVar4;

    for (u32 site = 0; site < SINNOH_SITES_COUNT; site++)
    {
        end = StringCopy(end, sSites[site].nameList);
        *end++ = CHAR_SPACE;
        end = StringCopy(end, IsRocketOwner(site) ? SinnohSites_Text_Rocket : SinnohSites_Text_AquaAndMagma);
        if (site != SINNOH_SITES_COUNT - 1)
        {
            *end++ = site == 1 ? CHAR_PROMPT_CLEAR : CHAR_NEWLINE;
            *end = EOS;
        }
    }
}

// VAR_RESULT: whether BARRY can battle again this week. VAR_0x8005: what he talks about.
void SinnohSites_ScrIsNewWeek(struct ScriptContext *ctx)
{
    gSpecialVar_0x8005 = AdventuraTime_GetDay() / 7 % 3;
    gSpecialVar_Result = VarGet(VAR_SINNOH_BARRY_WEEK) != (u16)(AdventuraTime_GetDay() / 7 + 1);
}

void SinnohSites_ScrEndWeek(struct ScriptContext *ctx)
{
    VarSet(VAR_SINNOH_BARRY_WEEK, AdventuraTime_GetDay() / 7 + 1);
}
