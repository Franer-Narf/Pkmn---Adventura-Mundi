LakeAcuity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeAcuity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LakeAcuity_OnFrame
	.byte 0

LakeAcuity_OnFrame:
	map_script_2 VAR_TEMP_1, 1, LakeAcuity_EventScript_Barry
	.2byte 0

@ The player arrives when it is over.
LakeAcuity_EventScript_Barry::
	lockall
	setvar VAR_TEMP_1, 2
	delay 30
	msgbox LakeAcuity_Text_CeliaToBarry, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_LAKE_ACUITY_CELIA, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_LAKE_ACUITY_CELIA
	waitmovement 0
	msgbox LakeAcuity_Text_CeliaLate, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_PIPLUP, CRY_MODE_WEAK
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAKE_ACUITY_CELIA
	removeobject LOCALID_LAKE_ACUITY_MON_1
	removeobject LOCALID_LAKE_ACUITY_MON_2
	removeobject LOCALID_LAKE_ACUITY_MON_3
	waitmoncry
	fadescreenswapbuffers FADE_FROM_BLACK
	sn_walkto OBJ_EVENT_ID_PLAYER, 8, 45, SN_SPEED_SLOW, DIR_NORTH
	waitmovement 0
	msgbox LakeAcuity_Text_BarryNotThere, MSGBOX_DEFAULT
	closemessage
	sn_walkto OBJ_EVENT_ID_PLAYER, 7, 44, SN_SPEED_SLOW, DIR_SOUTH
	waitmovement 0
	delay 60
	msgbox LakeAcuity_Text_PlayerSits, MSGBOX_DEFAULT
	msgbox LakeAcuity_Text_BarryPiplup, MSGBOX_DEFAULT
	msgbox LakeAcuity_Text_BarryGoOn, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SINNOH_HIDE_ACUITY_MAXIE
	addobject LOCALID_LAKE_ACUITY_MAXIE
	sn_walkto LOCALID_LAKE_ACUITY_MAXIE, 7, 45, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox LakeAcuity_Text_MaxieStays, MSGBOX_DEFAULT
	setflag FLAG_SINNOH_LAKE_ACUITY_DONE
	call Sinnoh_EventScript_AfterLake
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAKE_ACUITY_MAXIE
	removeobject LOCALID_LAKE_ACUITY_BARRY
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

LakeAcuity_OnTransition:
	setflag FLAG_SINNOH_HIDE_ACUITY_TEAM
	setflag FLAG_SINNOH_HIDE_ACUITY_MAXIE
	goto_if_ne VAR_SINNOH_STORY, 31, LakeAcuity_OnTransitionEnd
	goto_if_set FLAG_SINNOH_LAKE_ACUITY_DONE, LakeAcuity_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_ACUITY_TEAM
	setvar VAR_TEMP_1, 1
LakeAcuity_OnTransitionEnd:
	end

LakeAcuity_Text_CeliaToBarry:
	.string "Celia: You don't battle badly.\n"
	.string "You battle against the image of your\l"
	.string "father, and I was only passing by.$"

LakeAcuity_Text_CeliaLate:
	.string "Celia: You're late.\n"
	.string "Don't blame yourself: somebody\l"
	.string "thought of three lakes at once so\l"
	.string "that this would happen. It was me.$"

LakeAcuity_Text_BarryNotThere:
	.string "Barry: I've been running all my life,\n"
	.string "and today, when it mattered,\l"
	.string "I didn't get there.$"

LakeAcuity_Text_PlayerSits:
	.string "{PLAYER} sat down in\n"
	.string "the snow beside him.$"

LakeAcuity_Text_BarryPiplup:
	.string "Barry: The Piplup were looking at me.\n"
	.string "They thought I was going to win.$"

LakeAcuity_Text_BarryGoOn:
	.string "Barry: You go on.\n"
	.string "I need to heal my Pokémon. I'll catch\l"
	.string "up with you again, don't doubt it.$"

LakeAcuity_Text_MaxieStays:
	.string "Maxie: I'll stay with him.\n"
	.string "I won't tell him it wasn't his fault,\l"
	.string "because he wouldn't believe me.\p"
	.string "I'll tell him what one\n"
	.string "does the day after.$"
