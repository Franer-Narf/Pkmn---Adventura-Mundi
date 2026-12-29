@ Entry results from CompetitionEntry. The desk also reports 6 for resume.
.set COMPETITION_DESK_OPEN, 0
.set COMPETITION_DESK_LOCKED, 2
.set COMPETITION_DESK_OTHER_ACTIVE, 3
.set COMPETITION_DESK_PRIZE_PENDING, 4
.set COMPETITION_DESK_USED, 5
.set COMPETITION_DESK_RESUME, 6

RegionalTournament_EventScript_SinnohTerminal::
	lock
	multichoice 0, 0, MULTI_LEAGUE_TERMINAL, FALSE
	goto_if_eq VAR_RESULT, 0, RegionalTournament_EventScript_OpenBattleNet
	goto_if_ne VAR_RESULT, 1, RegionalTournament_EventScript_Exit
	specialvar VAR_RESULT, Special_CompetitionDeskEntry
	goto_if_eq VAR_RESULT, COMPETITION_DESK_LOCKED, RegionalTournament_EventScript_Locked
	msgbox RegionalTournament_Text_SinnohIntro, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_LeagueTerminal::
	lock
	multichoice 0, 0, MULTI_LEAGUE_TERMINAL, FALSE
	goto_if_eq VAR_RESULT, 0, RegionalTournament_EventScript_OpenBattleNet
	goto_if_eq VAR_RESULT, 1, RegionalTournament_EventScript_Open
	goto RegionalTournament_EventScript_Exit

RegionalTournament_EventScript_OpenBattleNet:
	release
	goto BattleNet_EventScript_Terminal

RegionalTournament_EventScript_Open::
	specialvar VAR_RESULT, Special_CompetitionDeskEntry
	goto_if_eq VAR_RESULT, COMPETITION_DESK_LOCKED, RegionalTournament_EventScript_Locked
	specialvar VAR_RESULT, Special_CompetitionDeskIsWorld
	goto_if_eq VAR_RESULT, TRUE, RegionalTournament_EventScript_WorldIntro
	msgbox RegionalTournament_Text_Intro, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_WorldIntro:
	msgbox RegionalTournament_Text_WorldIntro, MSGBOX_DEFAULT
RegionalTournament_EventScript_Menu:
	closemessage
	multichoice 0, 0, MULTI_REGIONAL_TOURNAMENT, FALSE
	switch VAR_RESULT
	case 0, RegionalTournament_EventScript_Play
	case 1, RegionalTournament_EventScript_Bracket
	case 2, RegionalTournament_EventScript_Withdraw
	case 3, RegionalTournament_EventScript_Claim
RegionalTournament_EventScript_Exit:
	release
	end

RegionalTournament_EventScript_Locked:
	specialvar VAR_RESULT, Special_CompetitionDeskIsWorld
	goto_if_eq VAR_RESULT, TRUE, RegionalTournament_EventScript_WorldLocked
	msgbox RegionalTournament_Text_Locked, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Exit

RegionalTournament_EventScript_WorldLocked:
	call BattleFrontier_BattleDomeLobby_EventScript_ClaimChampionshipPrizes
	msgbox RegionalTournament_Text_WorldLocked, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Exit

RegionalTournament_EventScript_Play:
	specialvar VAR_RESULT, Special_CompetitionDeskEntry
	switch VAR_RESULT
	case COMPETITION_DESK_OPEN, RegionalTournament_EventScript_ConfirmEntry
	case COMPETITION_DESK_RESUME, RegionalTournament_EventScript_Next
	case COMPETITION_DESK_OTHER_ACTIVE, RegionalTournament_EventScript_OtherActive
	case COMPETITION_DESK_PRIZE_PENDING, RegionalTournament_EventScript_Pending
	case COMPETITION_DESK_USED, RegionalTournament_EventScript_Used
	goto RegionalTournament_EventScript_Locked

RegionalTournament_EventScript_ConfirmEntry:
	special Special_CompetitionDeskPrizeAmount
	msgbox RegionalTournament_Text_Confirm, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, RegionalTournament_EventScript_Menu
	specialvar VAR_RESULT, Special_CompetitionDeskStart
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_Unavailable

RegionalTournament_EventScript_Next:
	specialvar VAR_RESULT, Special_CompetitionDeskNext
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_Unavailable
	msgbox RegionalTournament_Text_Opponent, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, RegionalTournament_EventScript_Menu
	closemessage
	specialvar VAR_RESULT, Special_CompetitionDeskLaunch
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_Unavailable
	waitstate
	specialvar VAR_RESULT, Special_CompetitionDeskStatus
	goto_if_eq VAR_RESULT, 3, RegionalTournament_EventScript_Victory
	goto_if_eq VAR_RESULT, 1, RegionalTournament_EventScript_RoundWon
	msgbox RegionalTournament_Text_Defeat, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_RoundWon:
	msgbox RegionalTournament_Text_RoundWon, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_Victory:
	specialvar VAR_RESULT, Special_CompetitionDeskIsWorld
	call_if_eq VAR_RESULT, TRUE, RegionalTournament_EventScript_WorldAwards
	special Special_CompetitionDeskPrizeAmount
	specialvar VAR_RESULT, Special_CompetitionDeskPrizePending
	goto_if_eq VAR_RESULT, TRUE, RegionalTournament_EventScript_VictoryPending
	msgbox RegionalTournament_Text_VictoryPaid, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_WorldAwards:
	msgbox RegionalTournament_Text_WorldAwards, MSGBOX_DEFAULT
	return

RegionalTournament_EventScript_VictoryPending:
	msgbox RegionalTournament_Text_VictoryPending, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_Bracket:
	specialvar VAR_RESULT, Special_CompetitionDeskStatus
	switch VAR_RESULT
	case 0, RegionalTournament_EventScript_NoBracket
	case 1, RegionalTournament_EventScript_ShowRoundStatus
	case 2, RegionalTournament_EventScript_ShowLostStatus
	msgbox RegionalTournament_Text_WonStatus, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_SelectRound

RegionalTournament_EventScript_ShowRoundStatus:
	msgbox RegionalTournament_Text_RoundStatus, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_SelectRound

RegionalTournament_EventScript_ShowLostStatus:
	msgbox RegionalTournament_Text_LostStatus, MSGBOX_DEFAULT
RegionalTournament_EventScript_SelectRound:
	closemessage
	specialvar VAR_RESULT, Special_CompetitionDeskIsWorld
	goto_if_eq VAR_RESULT, TRUE, RegionalTournament_EventScript_SelectWorldRound
	multichoice 0, 0, MULTI_REGIONAL_TOURNAMENT_ROUNDS, FALSE
	goto_if_ge VAR_RESULT, 3, RegionalTournament_EventScript_Menu
	goto RegionalTournament_EventScript_BeginRound

RegionalTournament_EventScript_SelectWorldRound:
	multichoice 0, 0, MULTI_WORLD_TOURNAMENT_ROUNDS, FALSE
	goto_if_ge VAR_RESULT, 5, RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_BeginRound:
	copyvar VAR_0x8006, VAR_RESULT
	setvar VAR_0x8007, 0
RegionalTournament_EventScript_ReadMatch:
	specialvar VAR_RESULT, Special_CompetitionDeskBracket
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_SelectRound
	msgbox RegionalTournament_Text_Match, MSGBOX_DEFAULT
	addvar VAR_0x8007, 1
	goto RegionalTournament_EventScript_ReadMatch

RegionalTournament_EventScript_Withdraw:
	specialvar VAR_RESULT, Special_CompetitionDeskEntry
	goto_if_ne VAR_RESULT, COMPETITION_DESK_RESUME, RegionalTournament_EventScript_NoEntry
	msgbox RegionalTournament_Text_Withdraw, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, RegionalTournament_EventScript_Menu
	specialvar VAR_RESULT, Special_CompetitionDeskWithdraw
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_NoEntry
	msgbox RegionalTournament_Text_Withdrawn, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_Claim:
	specialvar VAR_RESULT, Special_CompetitionDeskIsWorld
	goto_if_eq VAR_RESULT, TRUE, RegionalTournament_EventScript_WorldClaims

RegionalTournament_EventScript_BankClaim:
	special Special_CompetitionDeskPrizeAmount
	specialvar VAR_RESULT, Special_CompetitionDeskClaim
	switch VAR_RESULT
	case 0, RegionalTournament_EventScript_Paid
	case 1, RegionalTournament_EventScript_AccountClosed
	case 2, RegionalTournament_EventScript_AccountFull
	msgbox RegionalTournament_Text_NothingToClaim, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_WorldClaims:
	multichoice 0, 0, MULTI_WORLD_TOURNAMENT_PRIZES, FALSE
	switch VAR_RESULT
	case 0, RegionalTournament_EventScript_BankClaim
	case 1, RegionalTournament_EventScript_ClaimCap
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_ClaimCap:
	specialvar VAR_RESULT, Special_CompetitionDeskClaimCap
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_NoCap
	msgbox RegionalTournament_Text_CapDelivered, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_NoCap:
	msgbox RegionalTournament_Text_CapUnavailable, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_NoBracket:
	msgbox RegionalTournament_Text_NoBracket, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_NoEntry:
	msgbox RegionalTournament_Text_NoEntry, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_OtherActive:
	msgbox RegionalTournament_Text_OtherActive, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_Pending:
	msgbox RegionalTournament_Text_Pending, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_Used:
	msgbox RegionalTournament_Text_Used, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_Unavailable:
	msgbox RegionalTournament_Text_Unavailable, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_Paid:
	msgbox RegionalTournament_Text_Paid, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_AccountClosed:
	msgbox RegionalTournament_Text_AccountClosed, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu
RegionalTournament_EventScript_AccountFull:
	msgbox RegionalTournament_Text_AccountFull, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_Text_SinnohIntro:
	.string "SINNOH CUP\n"
	.string "8 TRAINERS. Singles. 3 rounds.$"
RegionalTournament_Text_Intro:
	.string "REGIONAL CUP\n"
	.string "8 TRAINERS. Singles. 3 rounds.$"
RegionalTournament_Text_WorldIntro:
	.string "WORLD CHAMPIONSHIP\n"
	.string "32 TRAINERS. Singles. 5 rounds.$"
RegionalTournament_Text_WorldLocked:
	.string "Win all three POKéMON LEAGUES\n"
	.string "to enter the WORLD CHAMPIONSHIP.$"
RegionalTournament_Text_WorldAwards:
	.string "You earned the world title, BP\n"
	.string "and a PP MAX!\p"
	.string "A PP MAX that won't fit in your BAG\n"
	.string "can be collected here later.$"
RegionalTournament_Text_CapDelivered:
	.string "You received a PP MAX.$"
RegionalTournament_Text_CapUnavailable:
	.string "Either no prize is owed, or your\n"
	.string "BAG has no room.$"
RegionalTournament_Text_Locked:
	.string "Win this region's POKéMON LEAGUE\n"
	.string "to enter its REGIONAL CUP.$"
RegionalTournament_Text_Confirm:
	.string "Use today's entry for this tournament?\n"
	.string "The prize is ¥{STR_VAR_2}.$"
RegionalTournament_Text_Opponent:
	.string "Round {STR_VAR_1} of {STR_VAR_3}\n"
	.string "Your opponent is {STR_VAR_2}.\p"
	.string "Are you ready to battle?$"
RegionalTournament_Text_Defeat:
	.string "Your tournament run ends here.\n"
	.string "Your team has been healed.$"
RegionalTournament_Text_RoundWon:
	.string "You advanced to the next round!\n"
	.string "Your team has been healed.$"
RegionalTournament_Text_VictoryPaid:
	.string "You've won the tournament!\p"
	.string "¥{STR_VAR_2} went to your bank.$"
RegionalTournament_Text_VictoryPending:
	.string "You've won the tournament!\p"
	.string "Your ¥{STR_VAR_2} prize is pending.\n"
	.string "Claim it here when your bank is ready.$"
RegionalTournament_Text_RoundStatus:
	.string "Round: {STR_VAR_1} of {STR_VAR_3}.\n"
	.string "Which round will you view?$"
RegionalTournament_Text_LostStatus:
	.string "This run ended in round {STR_VAR_1}.\n"
	.string "Which round will you view?$"
RegionalTournament_Text_WonStatus:
	.string "This edition has a champion.\n"
	.string "Which round will you view?$"
RegionalTournament_Text_Match:
	.string "{STR_VAR_1} vs. {STR_VAR_2}\n"
	.string "Winner: {STR_VAR_3}$"
RegionalTournament_Text_Withdraw:
	.string "Withdraw from this tournament?\n"
	.string "Today's entry will be used up.$"
RegionalTournament_Text_Withdrawn:
	.string "You withdrew from the tournament.$"
RegionalTournament_Text_NothingToClaim:
	.string "There is no prize to claim here.$"
RegionalTournament_Text_NoBracket:
	.string "There is no bracket to view here.$"
RegionalTournament_Text_NoEntry:
	.string "You have no active entry here.$"
RegionalTournament_Text_OtherActive:
	.string "Finish your current tournament before\n"
	.string "entering a different one.$"
RegionalTournament_Text_Pending:
	.string "Claim your previous prize before\n"
	.string "entering again.$"
RegionalTournament_Text_Used:
	.string "Today's entry has been used.\n"
	.string "Try again on the next game day.$"
RegionalTournament_Text_Unavailable:
	.string "A battle-ready POKéMON is needed\n"
	.string "to compete in this tournament.$"
RegionalTournament_Text_Paid:
	.string "¥{STR_VAR_2} went to your bank.$"
RegionalTournament_Text_AccountClosed:
	.string "Open a bank account at a PC,\n"
	.string "then come back for your prize.$"
RegionalTournament_Text_AccountFull:
	.string "Your bank needs room for the full\n"
	.string "¥{STR_VAR_2}. Your prize is safe.$"
