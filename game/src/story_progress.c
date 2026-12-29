#include "global.h"
#include "story_progress.h"
#include "event_data.h"
#include "regions.h"
#include "item.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"

// All conditions read absolute regional flag/var IDs. No bank/context switch,
// script side effect, quest history, save write or clock read belongs here.
#define F(flag) FlagGet(flag)
#define V(var) VarGet(var)
#define B(region, index) HasBadge(region, index)
#define I(item) CheckBagHasItem(item, 1)
#define STORY_PIN(section) {STORY_DESTINATION_PIN, MAPSEC_##section}
#define STORY_NO_PIN(reason) {STORY_DESTINATION_##reason, MAPSEC_NONE}
#define STORY_OBJECTIVE(name, stableId, destinationData, chapterText, recapText, actionText, whereText, whyText) \
    static const struct StoryObjective name = { \
        .id = stableId, .destination = destinationData, .chapter = COMPOUND_STRING(chapterText), \
        .recap = COMPOUND_STRING(recapText), .action = COMPOUND_STRING(actionText), \
        .where = COMPOUND_STRING(whereText), .why = COMPOUND_STRING(whyText) }

STORY_OBJECTIVE(sKantoNotStarted, "kanto.not_started", STORY_PIN(LITTLEROOT_TOWN), "Not started",
    "Kanto comes after Hoenn.", "Win the Hoenn League.",
    "Then see Prof. Birch with\n106 Hoenn Pokemon caught.", "He clears your trip to Kanto.");
STORY_OBJECTIVE(sKantoReady, "kanto.ready", STORY_NO_PIN(HUB), "Not started",
    "Your Kanto journey awaits.", "Visit the Kanto gate.",
    "World Transit: Kanto attendant", "The gate takes you to Pallet.");
STORY_OBJECTIVE(sJohtoNotStarted, "johto.not_started", STORY_PIN(PALLET_TOWN), "Not started",
    "Johto comes after Kanto.", "Win the Kanto League.",
    "Then see Prof. Oak at his Lab\nin Pallet Town.", "He recommends you to Prof. Elm.");
STORY_OBJECTIVE(sJohtoReady, "johto.ready", STORY_NO_PIN(HUB), "Not started",
    "Your Johto journey awaits.", "Visit the Johto gate.",
    "World Transit: Johto attendant", "The gate takes you to New Bark.");
STORY_OBJECTIVE(sHoennNotStarted, "hoenn.not_started", STORY_NO_PIN(HUB), "Not started",
    "Your Hoenn journey awaits.", "Visit the Hoenn gate.",
    "World Transit: Hoenn attendant", "The gate takes you home.");
STORY_OBJECTIVE(sSinnohNotStarted, "sinnoh.not_started", STORY_PIN(BATTLE_FRONTIER), "Not started",
    "Sinnoh comes after Hoenn.", "Win the Hoenn League.",
    "Then visit the Battle Frontier.", "Its Battle Tower is well known\nin Sinnoh.");
STORY_OBJECTIVE(sSinnohReady, "sinnoh.ready", STORY_PIN(BATTLE_FRONTIER), "Not started",
    "Somebody from Sinnoh is about.", "Visit the Battle Tower.",
    "Battle Frontier\nBarry", "Win there, or talk to him\noutside.");

static bool8 HasStarted(enum Region region, u8 badges);

#include "data/story_progress/kanto.inc"
#include "data/story_progress/johto.inc"
#include "data/story_progress/hoenn.inc"
#include "data/story_progress/sinnoh.inc"

static bool8 HasStarted(enum Region region, u8 badges)
{
    if (GetActiveRegion() == region || badges || IsRegionChampion(region))
        return TRUE;
    // Intro bits are not guaranteed in older saves. The opening's own state
    // supplies positive evidence; initial HIDE flags and shared Dex/HMs don't.
    switch (region)
    {
    case REGION_KANTO:
        return gSaveBlock2Ptr->kantoIntroDone || F(FLAG_VISITED_OAKS_LAB)
            || V(VAR_MAP_SCENE_PALLET_TOWN_OAK)
            || V(VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB)
            || F(FLAG_HELPED_BILL_IN_SEA_COTTAGE) || F(FLAG_RESCUED_MR_FUJI)
            || V(VAR_MAP_SCENE_SILPH_CO_11F)
            || V(VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F);
    case REGION_JOHTO:
        return gSaveBlock2Ptr->johtoIntroDone || F(FLAG_JOHTO_STARTER_CHOSEN)
            || V(VAR_NEWBARKTOWN_LABSTATE) || F(FLAG_JOHTO_ADVENTURE_STARTED)
            || V(VAR_VIOLET_CITY_STATE) || V(VAR_SPROUT_TOWER)
            || V(VAR_AZALEA_TOWN_STATE) || V(VAR_GOLDENROD_CITY_STATE)
            || V(VAR_OLIVINE_CITY_STATE) || V(VAR_MAHOGANY_TOWN_STATE)
            || V(VAR_BLACKTHORN_CITY_STATE);
    case REGION_HOENN:
        return gSaveBlock2Ptr->hoennIntroDone || F(FLAG_RESCUED_BIRCH)
            || F(FLAG_RECEIVED_POKEDEX_FROM_BIRCH) || V(VAR_BIRCH_LAB_STATE)
            || V(VAR_LITTLEROOT_INTRO_STATE) || F(FLAG_RECEIVED_POKENAV)
            || F(FLAG_MET_ARCHIE_METEOR_FALLS) || V(VAR_MT_PYRE_STATE)
            || V(VAR_WEATHER_INSTITUTE_STATE) || V(VAR_SOOTOPOLIS_CITY_STATE)
            || F(FLAG_DEFEATED_MAGMA_SPACE_CENTER);
    case REGION_SINNOH:
        return V(VAR_SINNOH_ACCESS) != SINNOH_ACCESS_LOCKED || V(VAR_SINNOH_STORY);
    default:
        return FALSE;
    }
}

void StoryProgress_Resolve(enum Region region, struct StoryProgress *progress)
{
    u8 i;
    if (region < REGION_KANTO || region > REGION_SINNOH)
        region = REGION_KANTO;
    progress->badges = 0;
    progress->optional = NULL;
    for (i = 0; i < NUM_BADGES; i++)
        progress->badges += B(region, i) != FALSE;
    if (!HasStarted(region, progress->badges))
    {
        progress->status = STORY_NOT_STARTED;
        switch (region)
        {
        case REGION_JOHTO: progress->objective = Adventura_GetJohtoAccess() == JOHTO_ACCESS_LOCKED ? &sJohtoNotStarted : &sJohtoReady; break;
        case REGION_HOENN: progress->objective = &sHoennNotStarted; break;
        case REGION_SINNOH: progress->objective = IsRegionChampion(REGION_HOENN) ? &sSinnohReady : &sSinnohNotStarted; break;
        default: progress->objective = Adventura_InternationalTravelUnlocked() ? &sKantoReady : &sKantoNotStarted; break;
        }
        return;
    }
    progress->status = IsRegionChampion(region) ? STORY_COMPLETE : STORY_IN_PROGRESS;
    switch (region)
    {
    case REGION_KANTO:
        progress->objective = ResolveKanto();
        progress->optional = ResolveKantoOptional();
        break;
    case REGION_JOHTO:
        progress->objective = ResolveJohto();
        progress->optional = ResolveJohtoOptional();
        break;
    case REGION_SINNOH:
        progress->objective = ResolveSinnoh();
        progress->optional = ResolveSinnohOptional();
        break;
    default:
        progress->objective = ResolveHoenn();
        progress->optional = ResolveHoennOptional();
        break;
    }
    progress->onward = progress->status == STORY_COMPLETE && progress->objective != &sHoennComplete
        && progress->objective != &sKantoChampion && progress->objective != &sJohtoPostgame
        && progress->objective != &sSinnohComplete;
}

enum Region StoryProgress_DefaultRegion(void)
{
    enum Region region = GetActiveRegion();
    return region >= REGION_KANTO && region <= REGION_SINNOH ? region : REGION_KANTO;
}

const struct StoryDestination *StoryProgress_GetDestination(const struct StoryObjective *objective)
{
    static const struct StoryDestination unknown = STORY_NO_PIN(DYNAMIC);
    return objective == NULL ? &unknown : &objective->destination;
}
