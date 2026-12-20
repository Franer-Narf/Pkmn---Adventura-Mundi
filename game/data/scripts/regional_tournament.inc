@ Entry results from CompetitionEntry. The regional adapter also reports 6 for resume.
.set REGIONAL_ENTRY_OPEN, 0
.set REGIONAL_ENTRY_LOCKED, 2
.set REGIONAL_ENTRY_OTHER_ACTIVE, 3
.set REGIONAL_ENTRY_PRIZE_PENDING, 4
.set REGIONAL_ENTRY_USED, 5
.set REGIONAL_ENTRY_RESUME, 6

RegionalTournament_EventScript_LeagueTerminal::
	lock
	multichoice 0, 0, MULTI_LEAGUE_TERMINAL, FALSE
	goto_if_eq VAR_RESULT, 0, RegionalTournament_EventScript_OpenBattleNet
	goto_if_eq VAR_RESULT, 1, RegionalTournament_EventScript_Open
	goto RegionalTournament_EventScript_Exit

RegionalTournament_EventScript_OpenBattleNet:
	release
	goto BattleNet_EventScript_Terminal

RegionalTournament_EventScript_Open:
	specialvar VAR_RESULT, Special_RegionalTournamentEntry
	goto_if_eq VAR_RESULT, REGIONAL_ENTRY_LOCKED, RegionalTournament_EventScript_Locked
	msgbox RegionalTournament_Text_Intro, MSGBOX_DEFAULT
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
	msgbox RegionalTournament_Text_Locked, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Exit

RegionalTournament_EventScript_Play:
	specialvar VAR_RESULT, Special_RegionalTournamentEntry
	switch VAR_RESULT
	case REGIONAL_ENTRY_OPEN, RegionalTournament_EventScript_ConfirmEntry
	case REGIONAL_ENTRY_RESUME, RegionalTournament_EventScript_Next
	case REGIONAL_ENTRY_OTHER_ACTIVE, RegionalTournament_EventScript_OtherActive
	case REGIONAL_ENTRY_PRIZE_PENDING, RegionalTournament_EventScript_Pending
	case REGIONAL_ENTRY_USED, RegionalTournament_EventScript_Used
	goto RegionalTournament_EventScript_Locked

RegionalTournament_EventScript_ConfirmEntry:
	msgbox RegionalTournament_Text_Confirm, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, RegionalTournament_EventScript_Menu
	specialvar VAR_RESULT, Special_RegionalTournamentStart
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_Unavailable

RegionalTournament_EventScript_Next:
	specialvar VAR_RESULT, Special_RegionalTournamentNext
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_Unavailable
	msgbox RegionalTournament_Text_Opponent, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, RegionalTournament_EventScript_Menu
	closemessage
	specialvar VAR_RESULT, Special_RegionalTournamentLaunch
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_Unavailable
	waitstate
	specialvar VAR_RESULT, Special_RegionalTournamentStatus
	goto_if_eq VAR_RESULT, 3, RegionalTournament_EventScript_Victory
	goto_if_eq VAR_RESULT, 1, RegionalTournament_EventScript_RoundWon
	msgbox RegionalTournament_Text_Defeat, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_RoundWon:
	msgbox RegionalTournament_Text_RoundWon, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_Victory:
	specialvar VAR_RESULT, Special_RegionalTournamentPrizePending
	goto_if_eq VAR_RESULT, TRUE, RegionalTournament_EventScript_VictoryPending
	msgbox RegionalTournament_Text_VictoryPaid, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_VictoryPending:
	msgbox RegionalTournament_Text_VictoryPending, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_Bracket:
	specialvar VAR_RESULT, Special_RegionalTournamentStatus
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
	multichoice 0, 0, MULTI_REGIONAL_TOURNAMENT_ROUNDS, FALSE
	goto_if_ge VAR_RESULT, 3, RegionalTournament_EventScript_Menu
	copyvar VAR_0x8006, VAR_RESULT
	setvar VAR_0x8007, 0
RegionalTournament_EventScript_ReadMatch:
	specialvar VAR_RESULT, Special_RegionalTournamentBracket
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_SelectRound
	msgbox RegionalTournament_Text_Match, MSGBOX_DEFAULT
	addvar VAR_0x8007, 1
	goto RegionalTournament_EventScript_ReadMatch

RegionalTournament_EventScript_Withdraw:
	specialvar VAR_RESULT, Special_RegionalTournamentEntry
	goto_if_ne VAR_RESULT, REGIONAL_ENTRY_RESUME, RegionalTournament_EventScript_NoEntry
	msgbox RegionalTournament_Text_Withdraw, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, RegionalTournament_EventScript_Menu
	specialvar VAR_RESULT, Special_RegionalTournamentWithdraw
	goto_if_eq VAR_RESULT, FALSE, RegionalTournament_EventScript_NoEntry
	msgbox RegionalTournament_Text_Withdrawn, MSGBOX_DEFAULT
	goto RegionalTournament_EventScript_Menu

RegionalTournament_EventScript_Claim:
	specialvar VAR_RESULT, Special_RegionalTournamentClaim
	switch VAR_RESULT
	case 0, RegionalTournament_EventScript_Paid
	case 1, RegionalTournament_EventScript_AccountClosed
	case 2, RegionalTournament_EventScript_AccountFull
	msgbox RegionalTournament_Text_NothingToClaim, MSGBOX_DEFAULT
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

RegionalTournament_Text_Intro:
	.string "REGIONAL CUP\n"
	.string "8 TRAINERS. Singles. 3 rounds.$"
RegionalTournament_Text_Locked:
	.string "Win this region's POKéMON LEAGUE\n"
	.string "to enter its REGIONAL CUP.$"
RegionalTournament_Text_Confirm:
	.string "Use today's entry for this CUP?\n"
	.string "The prize is ¥10,000,000.$"
RegionalTournament_Text_Opponent:
	.string "Round {STR_VAR_1} of 3\n"
	.string "Your opponent is {STR_VAR_2}.\p"
	.string "Are you ready to battle?$"
RegionalTournament_Text_Defeat:
	.string "Your CUP run ends here.\n"
	.string "Your team has been healed.$"
RegionalTournament_Text_RoundWon:
	.string "You advanced to the next round!\n"
	.string "Your team has been healed.$"
RegionalTournament_Text_VictoryPaid:
	.string "You're the REGIONAL CUP champion!\p"
	.string "¥10,000,000 went to your bank.$"
RegionalTournament_Text_VictoryPending:
	.string "You're the REGIONAL CUP champion!\p"
	.string "Your ¥10,000,000 prize is pending.\n"
	.string "Claim it here when your bank is ready.$"
RegionalTournament_Text_RoundStatus:
	.string "Current round: {STR_VAR_1} of 3.\n"
	.string "Which round will you view?$"
RegionalTournament_Text_LostStatus:
	.string "This run ended in round {STR_VAR_1}.\n"
	.string "Which round will you view?$"
RegionalTournament_Text_WonStatus:
	.string "This CUP has a champion.\n"
	.string "Which round will you view?$"
RegionalTournament_Text_Match:
	.string "{STR_VAR_1} vs. {STR_VAR_2}\n"
	.string "Winner: {STR_VAR_3}$"
RegionalTournament_Text_Withdraw:
	.string "Withdraw from this CUP?\n"
	.string "Today's entry will be used up.$"
RegionalTournament_Text_Withdrawn:
	.string "You withdrew from the CUP.$"
RegionalTournament_Text_NothingToClaim:
	.string "There is no prize to claim here.$"
RegionalTournament_Text_NoBracket:
	.string "There is no bracket to view here.$"
RegionalTournament_Text_NoEntry:
	.string "You have no active entry here.$"
RegionalTournament_Text_OtherActive:
	.string "Finish your current CUP before\n"
	.string "entering a different one.$"
RegionalTournament_Text_Pending:
	.string "Claim your previous prize before\n"
	.string "entering this CUP again.$"
RegionalTournament_Text_Used:
	.string "Today's entry has been used.\n"
	.string "Try again on the next game day.$"
RegionalTournament_Text_Unavailable:
	.string "A battle-ready POKéMON is needed\n"
	.string "to compete in this CUP.$"
RegionalTournament_Text_Paid:
	.string "¥10,000,000 went to your bank.$"
RegionalTournament_Text_AccountClosed:
	.string "Open a bank account at a PC,\n"
	.string "then come back for your prize.$"
RegionalTournament_Text_AccountFull:
	.string "Your bank needs room for the full\n"
	.string "¥10,000,000. Your prize is safe.$"
