#ifndef GUARD_COMPETITION_H
#define GUARD_COMPETITION_H

#include "bank.h"

#define COMPETITION_MAX_PARTICIPANTS 32
#define COMPETITION_UNDECIDED 0xFFFE
#define COMPETITION_PLAYER 0xFFFF

enum CompetitionId
{
    COMPETITION_HOENN,
    COMPETITION_JOHTO,
    COMPETITION_KANTO,
    COMPETITION_WORLD,
    COMPETITION_SINNOH,
    COMPETITION_COUNT,
};

enum CompetitionStatus
{
    COMPETITION_NONE,
    COMPETITION_ACTIVE,
    COMPETITION_LOST,
    COMPETITION_WON,
};

enum CompetitionEntry
{
    COMPETITION_ENTRY_OK,
    COMPETITION_ENTRY_INVALID,
    COMPETITION_ENTRY_LOCKED,
    COMPETITION_ENTRY_ACTIVE,
    COMPETITION_ENTRY_PENDING,
    COMPETITION_ENTRY_USED,
};

struct CompetitionMatch
{
    u16 left;
    u16 right;
    u16 winner;
};

struct CompetitionBattle
{
    u64 day;
    u16 catalogId;
    u16 opponent;
    u8 competition;
    u8 round;
};

// Catalog indices must be distinct stable entrants. Keep the order and version
// immutable while a save can refer to the catalog. Only resolve a team for a player match.
bool32 Competition_HasQualified(enum CompetitionId id);
enum CompetitionEntry Competition_CanEnter(enum CompetitionId id);
enum CompetitionEntry Competition_Start(enum CompetitionId id, u16 catalogId, u16 catalogCount, u32 seed);
enum CompetitionStatus Competition_GetStatus(void);
// Round numbers start at zero. Output room for up to 16 matches is required.
u32 Competition_GetRound(u32 round, struct CompetitionMatch *out);
bool32 Competition_GetNextBattle(struct CompetitionBattle *battle);
// Use the ticket captured before combat. The same ticket cannot settle another round.
bool32 Competition_RecordResult(const struct CompetitionBattle *battle, bool32 won);
// Forfeit is the same transition as recording a loss with the current ticket.

bool32 Competition_HasPendingPrize(enum CompetitionId id);
enum BankPrizeResult Competition_ClaimPrize(enum CompetitionId id);
bool32 Competition_ClaimWorldCap(void);

#endif // GUARD_COMPETITION_H
