PokmonLeague_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PokmonLeague_OnTransition
	.byte 0

@ BARRY waits by VICTORY ROAD. He has walked all the way here.
PokmonLeague_OnTransition:
	setflag FLAG_SINNOH_HIDE_LEAGUE_BARRY
	goto_if_lt VAR_SINNOH_STORY, 33, PokmonLeague_OnTransitionEnd
	goto_if_unset FLAG_SINNOH_BADGE_8, PokmonLeague_OnTransitionEnd
	goto_if_set FLAG_SINNOH_LEAGUE_BARRY_DONE, PokmonLeague_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_LEAGUE_BARRY
	setvar VAR_TEMP_1, 1
PokmonLeague_OnTransitionEnd:
	end

PokmonLeague_EventScript_Barry::
	lockall
	setvar VAR_TEMP_1, 2
	sn_playerface LOCALID_LEAGUE_BARRY
	waitmovement 0
	msgbox PokmonLeague_Text_BarryWalked, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_BarryFather, MSGBOX_DEFAULT
	msgbox PokmonLeague_Text_BarryReady, MSGBOX_DEFAULT
	closemessage
	switch VAR_SINNOH_STARTER_MON
	case 0, PokmonLeague_EventScript_BarryChimchar
	case 1, PokmonLeague_EventScript_BarryPiplup
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_LEAGUE_TURTWIG, PokmonLeague_Text_BarryDefeat
	goto PokmonLeague_EventScript_BarryLeaves

PokmonLeague_EventScript_BarryChimchar:
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_LEAGUE_CHIMCHAR, PokmonLeague_Text_BarryDefeat
	goto PokmonLeague_EventScript_BarryLeaves

PokmonLeague_EventScript_BarryPiplup:
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_LEAGUE_PIPLUP, PokmonLeague_Text_BarryDefeat
PokmonLeague_EventScript_BarryLeaves:
	setflag FLAG_SINNOH_LEAGUE_BARRY_DONE
	msgbox PokmonLeague_Text_BarryAfter, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	sn_walkto LOCALID_LEAGUE_BARRY, 11, 59, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	playse SE_DOOR
	removeobject LOCALID_LEAGUE_BARRY
	releaseall
	end

PokmonLeague_EventScript_PtSign1::
	msgbox PokmonLeague_Text_PtSign1, MSGBOX_SIGN
	end

PokmonLeague_Text_PtSign1:
	.string "Victory Road Ahead$"

PokmonLeague_EventScript_PtSign2::
	msgbox PokmonLeague_Text_PtSign2, MSGBOX_SIGN
	end

PokmonLeague_Text_PtSign2:
	.string "POKéMON LEAGUE Ahead$"

PokmonLeague_Text_BarryWalked:
	.string "Barry: I came on foot.\n"
	.string "It took me two days. I saw places\l"
	.string "I'd been through twenty times.$"

PokmonLeague_Text_BarryFather:
	.string "I told my father about the lake. He\n"
	.string "said he lost his first final because\l"
	.string "he wouldn't listen to anybody.\p"
	.string "He'd never told me.\n"
	.string "And I'd never asked him.$"

PokmonLeague_Text_BarryReady:
	.string "You're the last thing between\n"
	.string "me and that cave. And I'm the\l"
	.string "last thing between it and you.\p"
	.string "Let's take our time.$"

PokmonLeague_Text_BarryDefeat:
	.string "It hurts just as much as it should.$"

PokmonLeague_Text_BarryAfter:
	.string "Barry: Go and find Cynthia.\p"
	.string "And if you see my father, tell him\n"
	.string "that this time I wasn't in a hurry.$"
