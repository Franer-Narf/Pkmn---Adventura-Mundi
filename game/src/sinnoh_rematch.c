#include "global.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "regions.h"
#include "sinnoh_rematch.h"
#include "constants/battle_ai.h"
#include "constants/opponents.h"

// The route Trainers of Sinnoh bring a better team to their rematches with 3, 5 and 7 badges of the region.
// The teams are chosen by the badges alone, so they need no Trainer ids or flags of their own.
#define SINNOH_REMATCH_STEPS 3

struct SinnohRematch
{
    u16 trainerId;
    u8 teams[SINNOH_REMATCH_STEPS];
};

#include "data/sinnoh_rematch_table.h"

#define TRAINERPROC_ROSTER_NORMAL 1
#define TRAINERPROC_ROSTER_HARD 2
#define TRAINERPROC_ROSTER TRAINERPROC_ROSTER_NORMAL
static const struct Trainer sTeams[SINNOH_REMATCH_COUNT] =
{
#include "data/sinnoh_rematches.h"
};
#undef TRAINERPROC_ROSTER
#undef TRAINERPROC_ROSTER_HARD
#undef TRAINERPROC_ROSTER_NORMAL

STATIC_ASSERT(SINNOH_REMATCH_COUNT <= UCHAR_MAX, SinnohRematchIdsFitInAByte);

// Returns NULL when the Trainer brings their usual team. Only the party of the result is meaningful.
const struct Trainer *SinnohRematch_GetTeam(u16 trainerId)
{
    u32 badges = 0;

    if (trainerId < SINNOH_TRAINER_ID_OFFSET || trainerId >= TRAINERS_COUNT || !HasTrainerBeenFought(trainerId))
        return NULL;

    for (u32 i = 0; i < NUM_BADGES; i++)
        badges += HasBadge(REGION_SINNOH, i) != FALSE;
    if (badges < 3)
        return NULL;

    for (u32 i = 0; i < ARRAY_COUNT(sSinnohRematches); i++)
        if (sSinnohRematches[i].trainerId == trainerId)
            return &sTeams[sSinnohRematches[i].teams[(badges >= 5) + (badges >= 7)]];
    return NULL;
}
