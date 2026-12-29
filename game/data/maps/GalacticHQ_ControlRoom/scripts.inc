GalacticHQ_ControlRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_ControlRoom_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GalacticHQ_ControlRoom_OnFrame
	.byte 0

GalacticHQ_ControlRoom_OnTransition:
	setflag FLAG_SINNOH_HIDE_ANTENNA_TEAM
	setflag FLAG_SINNOH_HIDE_ANTENNA_ALLIES
	goto_if_ne VAR_SINNOH_STORY, 32, GalacticHQ_ControlRoom_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_ANTENNA_TEAM
	setvar VAR_TEMP_1, 1
GalacticHQ_ControlRoom_OnTransitionEnd:
	end

GalacticHQ_ControlRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 1, GalacticHQ_ControlRoom_EventScript_Pair
	.2byte 0

@ The signal goes off. MANU and MARÍA had started without waiting for anybody.
GalacticHQ_ControlRoom_EventScript_Pair::
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 9, 6, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox GalacticHQ_ControlRoom_Text_TurnOff, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_OFF
	waitse
	delay 40
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	sn_walkto LOCALID_ANTENNA_MARIA, 10, 7, SN_SPEED_NORMAL, DIR_WEST, 0, 0
	sn_walkto LOCALID_ANTENNA_MANU, 8, 7, SN_SPEED_NORMAL, DIR_EAST, 0, 1
	waitmovement LOCALID_ANTENNA_MARIA
	waitmovement LOCALID_ANTENNA_MANU
	msgbox GalacticHQ_ControlRoom_Text_MariaSum, MSGBOX_DEFAULT
	msgbox GalacticHQ_ControlRoom_Text_ManuPiplup, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_PIPLUP, CRY_MODE_NORMAL
	sn_walkto LOCALID_ANTENNA_MON_1, 9, 12, SN_SPEED_NORMAL, 0, 0, 0
	sn_walkto LOCALID_ANTENNA_MON_2, 9, 12, SN_SPEED_FAST, 0, 0, 1
	sn_walkto LOCALID_ANTENNA_MON_3, 10, 12, SN_SPEED_NORMAL, 0, 0, 2
	sn_walkto LOCALID_ANTENNA_MON_4, 10, 12, SN_SPEED_FAST, 0, 0, 3
	waitmovement LOCALID_ANTENNA_MON_2
	removeobject LOCALID_ANTENNA_MON_2
	waitmovement LOCALID_ANTENNA_MON_4
	removeobject LOCALID_ANTENNA_MON_4
	waitmovement LOCALID_ANTENNA_MON_1
	removeobject LOCALID_ANTENNA_MON_1
	waitmovement LOCALID_ANTENNA_MON_3
	removeobject LOCALID_ANTENNA_MON_3
	waitmoncry
	clearflag FLAG_SINNOH_HIDE_ANTENNA_ALLIES
	addobject LOCALID_ANTENNA_LOOKER
	addobject LOCALID_ANTENNA_MAXIE
	addobject LOCALID_ANTENNA_ARCHIE
	sn_walkto LOCALID_ANTENNA_LOOKER, 9, 8, SN_SPEED_FAST, DIR_NORTH, 0, 0
	sn_walkto LOCALID_ANTENNA_MAXIE, 7, 8, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	sn_walkto LOCALID_ANTENNA_ARCHIE, 11, 8, SN_SPEED_NORMAL, DIR_NORTH, 0, 2
	waitmovement LOCALID_ANTENNA_LOOKER
	waitmovement LOCALID_ANTENNA_MAXIE
	waitmovement LOCALID_ANTENNA_ARCHIE
	msgbox GalacticHQ_ControlRoom_Text_LookerFourMinutes, MSGBOX_DEFAULT
	msgbox GalacticHQ_ControlRoom_Text_MariaStillHere, MSGBOX_DEFAULT
	msgbox GalacticHQ_ControlRoom_Text_LookerFirstTime, MSGBOX_DEFAULT
	msgbox GalacticHQ_ControlRoom_Text_MaxieWokeUp, MSGBOX_DEFAULT
	checkplayergender
	call_if_eq VAR_RESULT, MALE, GalacticHQ_ControlRoom_EventScript_ArchieThanksM
	call_if_eq VAR_RESULT, FEMALE, GalacticHQ_ControlRoom_EventScript_ArchieThanksF
	closemessage
	setvar VAR_SINNOH_STORY, 33
	setflag FLAG_SINNOH_GALACTIC_LEFT_LAKE_VALOR
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_ANTENNA_MANU
	removeobject LOCALID_ANTENNA_MARIA
	removeobject LOCALID_ANTENNA_LOOKER
	removeobject LOCALID_ANTENNA_MAXIE
	removeobject LOCALID_ANTENNA_ARCHIE
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

GalacticHQ_ControlRoom_EventScript_ArchieThanksM:
	msgbox GalacticHQ_ControlRoom_Text_ArchieThanksM, MSGBOX_DEFAULT
	setvar VAR_RESULT, 2
	return

GalacticHQ_ControlRoom_EventScript_ArchieThanksF:
	msgbox GalacticHQ_ControlRoom_Text_ArchieThanksF, MSGBOX_DEFAULT
	return

GalacticHQ_ControlRoom_EventScript_PtSign1::
	msgbox GalacticHQ_ControlRoom_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign1:
	.string "A map of Sinnoh with\n"
	.string "pins at the three lakes,\l"
	.string "the Great Marsh and a meadow.$"

GalacticHQ_ControlRoom_EventScript_PtSign2::
	msgbox GalacticHQ_ControlRoom_Text_PtSign2, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign2:
	.string "An open cage. There's a bowl of\n"
	.string "food beside it. It's still warm.$"

GalacticHQ_ControlRoom_EventScript_PtSign3::
	msgbox GalacticHQ_ControlRoom_Text_PtSign3, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign3:
	.string "A list of cages, all crossed out.\n"
	.string "The last lines are in two\l"
	.string "different handwritings.$"

GalacticHQ_ControlRoom_EventScript_PtSign4::
	msgbox GalacticHQ_ControlRoom_Text_PtSign4, MSGBOX_SIGN
	end

GalacticHQ_ControlRoom_Text_PtSign4:
	.string "The signal is off. The screen\n"
	.string "shows an empty map of Sinnoh.$"

GalacticHQ_ControlRoom_Text_TurnOff:
	.string "{PLAYER} turned off the signal.$"

GalacticHQ_ControlRoom_Text_MariaSum:
	.string "María: I've added up what we've\n"
	.string "earned and what we've done.\l"
	.string "It doesn't come out.$"

GalacticHQ_ControlRoom_Text_ManuPiplup:
	.string "Manu: That Piplup hasn't\n"
	.string "eaten for two days.\l"
	.string "I got into this because I owed money.\l"
	.string "It didn't owe anybody anything.$"

GalacticHQ_ControlRoom_Text_LookerFourMinutes:
	.string "Looker: Óscar and the other three\n"
	.string "left by the roof four minutes ago.\l"
	.string "In my report, it will be three.$"

GalacticHQ_ControlRoom_Text_MariaStillHere:
	.string "María: We're still here.\n"
	.string "You can start with that.$"

GalacticHQ_ControlRoom_Text_LookerFirstTime:
	.string "Looker: In all these years,\n"
	.string "it's the first time that\l"
	.string "anyone has waited for me.$"

GalacticHQ_ControlRoom_Text_MaxieWokeUp:
	.string "Maxie: Nobody convinced them.\n"
	.string "They woke up by themselves.$"

GalacticHQ_ControlRoom_Text_ArchieThanksM:
	.string "Archie: We learned what our sin was\n"
	.string "too late. Today, for once, we've\l"
	.string "arrived in time. Thank you, my friend.$"

GalacticHQ_ControlRoom_Text_ArchieThanksF:
	.string "Archie: We learned what our\n"
	.string "sin was too late. Today,\l"
	.string "for once, we've arrived in time.\l"
	.string "Thank you, my dear friend.$"
