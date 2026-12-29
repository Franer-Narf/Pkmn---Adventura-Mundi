GalacticHQ_Hall_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_Hall_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GalacticHQ_Hall_OnFrame
	.byte 0

GalacticHQ_Hall_OnTransition:
	setflag FLAG_SINNOH_HIDE_HQ_SPEECH
	goto_if_set FLAG_SINNOH_HQ_SPEECH_DONE, GalacticHQ_Hall_OnTransitionEnd
	goto_if_ne VAR_SINNOH_STORY, 31, GalacticHQ_Hall_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_HQ_SPEECH
	setvar VAR_TEMP_1, 1
GalacticHQ_Hall_OnTransitionEnd:
	end

GalacticHQ_Hall_OnFrame:
	map_script_2 VAR_TEMP_1, 1, GalacticHQ_Hall_EventScript_Speech
	.2byte 0

GalacticHQ_Hall_EventScript_Oscar::
	msgbox GalacticHQ_Hall_Text_Audience, MSGBOX_SIGN
	end

GalacticHQ_Hall_EventScript_Audience::
	msgbox GalacticHQ_Hall_Text_Audience, MSGBOX_SIGN
	end

@ The man from MT. CORONET. What he adds depends on what has happened in Kanto and Johto.
GalacticHQ_Hall_EventScript_Speech:
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 19, 13, SN_SPEED_NORMAL, DIR_WEST
	waitmovement 0
	delay 20
	msgbox GalacticHQ_Hall_Text_PlayerRecognizes, MSGBOX_DEFAULT
	msgbox GalacticHQ_Hall_Text_OscarNumbers, MSGBOX_DEFAULT
	call Sinnoh_EventScript_RocketDefeats
	copyvar VAR_TEMP_2, VAR_RESULT
	call_if_eq VAR_TEMP_2, 0, GalacticHQ_Hall_EventScript_OscarNone
	call_if_eq VAR_TEMP_2, 1, GalacticHQ_Hall_EventScript_OscarKanto
	call_if_eq VAR_TEMP_2, 2, GalacticHQ_Hall_EventScript_OscarJohto
	call_if_eq VAR_TEMP_2, 3, GalacticHQ_Hall_EventScript_OscarBoth
	closemessage
	sn_walkto LOCALID_HALL_OSCAR, 18, 4, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	setflag FLAG_SINNOH_HQ_SPEECH_DONE
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HALL_OSCAR
	removeobject LOCALID_HALL_GRUNT_1
	removeobject LOCALID_HALL_GRUNT_2
	removeobject LOCALID_HALL_GRUNT_3
	removeobject LOCALID_HALL_GRUNT_4
	removeobject LOCALID_HALL_GRUNT_5
	removeobject LOCALID_HALL_GRUNT_6
	removeobject LOCALID_HALL_GRUNT_7
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

GalacticHQ_Hall_EventScript_OscarNone:
	msgbox GalacticHQ_Hall_Text_OscarNone, MSGBOX_DEFAULT
	return

GalacticHQ_Hall_EventScript_OscarKanto:
	msgbox GalacticHQ_Hall_Text_OscarKanto, MSGBOX_DEFAULT
	return

GalacticHQ_Hall_EventScript_OscarJohto:
	msgbox GalacticHQ_Hall_Text_OscarJohto, MSGBOX_DEFAULT
	return

GalacticHQ_Hall_EventScript_OscarBoth:
	msgbox GalacticHQ_Hall_Text_OscarBoth, MSGBOX_DEFAULT
	return

GalacticHQ_Hall_Text_PlayerRecognizes:
	.string "The man on the platform is\n"
	.string "the one from Mt. Coronet.$"

GalacticHQ_Hall_Text_Audience:
	.string "Shh!$"

GalacticHQ_Hall_Text_OscarNumbers:
	.string "Óscar: Others promised you the world.\n"
	.string "I promised you that the numbers\l"
	.string "would add up. Today they do.$"

GalacticHQ_Hall_Text_OscarNone:
	.string "Óscar: In Kanto and in Johto,\n"
	.string "everything is going well. Sinnoh\l"
	.string "will be the third column in the book.$"

GalacticHQ_Hall_Text_OscarKanto:
	.string "Óscar: Kanto was a loss.\n"
	.string "Losses are made up for.$"

GalacticHQ_Hall_Text_OscarJohto:
	.string "Óscar: Johto was a loss.\n"
	.string "Losses are made up for.$"

GalacticHQ_Hall_Text_OscarBoth:
	.string "Óscar: They call us remnants.\n"
	.string "Remember what we were!\p"
	.string "We will recover our glory,\n"
	.string "and the day Giovanni returns he\l"
	.string "will find the accounts in order.$"
