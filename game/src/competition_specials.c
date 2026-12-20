#include "global.h"
#include "competition.h"
#include "event_data.h"

// No maps call these specials in 8.2. They are the bridge for later tournament scripts.
static EWRAM_DATA struct CompetitionBattle sBattleTicket = {0};

u16 Special_CompetitionCanEnter(void)
{
    return Competition_CanEnter(gSpecialVar_0x8004);
}

u16 Special_CompetitionStart(void)
{
    u32 seed = ((u32)gSpecialVar_0x8008 << 16) | gSpecialVar_0x8007;

    return Competition_Start(gSpecialVar_0x8004, gSpecialVar_0x8005, gSpecialVar_0x8006, seed);
}

// Returns catalog/version and trainer index. Capture just before launching a battle.
u16 Special_CompetitionNextBattle(void)
{
    if (!Competition_GetNextBattle(&sBattleTicket))
        return FALSE;
    gSpecialVar_0x8005 = sBattleTicket.catalogId;
    gSpecialVar_0x8006 = sBattleTicket.opponent;
    gSpecialVar_0x8007 = sBattleTicket.round;
    gSpecialVar_0x8008 = sBattleTicket.competition;
    return TRUE;
}

// Input: round and match index. Output: bracket slots and winner.
u16 Special_CompetitionReadMatch(void)
{
    struct CompetitionMatch matches[COMPETITION_MAX_PARTICIPANTS / 2];
    u32 count = Competition_GetRound(gSpecialVar_0x8004, matches);
    u32 index = gSpecialVar_0x8005;

    if (index >= count)
        return FALSE;
    gSpecialVar_0x8006 = matches[index].left;
    gSpecialVar_0x8007 = matches[index].right;
    gSpecialVar_0x8008 = matches[index].winner;
    return TRUE;
}

u16 Special_CompetitionRecordResult(void)
{
    // Zero also represents abandoning an active competition.
    return Competition_RecordResult(&sBattleTicket, gSpecialVar_0x8004 != 0);
}

u16 Special_CompetitionClaimPrize(void)
{
    return Competition_ClaimPrize(gSpecialVar_0x8004);
}

u16 Special_CompetitionClaimWorldCap(void)
{
    return Competition_ClaimWorldCap();
}
