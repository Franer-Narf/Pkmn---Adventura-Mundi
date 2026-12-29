StarkMountain_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, StarkMountain_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, StarkMountain_OnFrame
	.byte 0

StarkMountain_OnTransition:
	setflag FLAG_SINNOH_HIDE_STARK_TEAM
	setflag FLAG_SINNOH_HIDE_STARK_SPOUSE
	call_if_eq VAR_SINNOH_STORY, 35, StarkMountain_EventScript_PlaceEntrance
	call_if_eq VAR_SINNOH_STORY, 39, StarkMountain_EventScript_PlaceView
	end

StarkMountain_EventScript_PlaceEntrance:
	clearflag FLAG_SINNOH_HIDE_STARK_TEAM
	setvar VAR_TEMP_1, 1
	return

@ Everyone comes out of the mountain and looks at the sea.
StarkMountain_EventScript_PlaceView:
	clearflag FLAG_SINNOH_HIDE_STARK_TEAM
	setobjectmovementtype LOCALID_STARK_MAXIE, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_STARK_ARCHIE, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_STARK_BUCK, MOVEMENT_TYPE_FACE_DOWN
	callnative Companion_ScrGetSpouse
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_STARK_SPOUSE, 16, 8
	setobjectmovementtype LOCALID_STARK_SPOUSE, MOVEMENT_TYPE_FACE_DOWN
	clearflag FLAG_SINNOH_HIDE_STARK_SPOUSE
	return

StarkMountain_OnFrame:
	map_script_2 VAR_SINNOH_STORY, 39, StarkMountain_EventScript_View
	.2byte 0

@ MAXIE has seen a mountain smoke like this one before. The spouse, if any, catches up from behind.
StarkMountain_EventScript_Entrance::
	lockall
	setvar VAR_TEMP_1, 2
	msgbox StarkMountain_Text_MaxieSmoke, MSGBOX_DEFAULT
	applymovement LOCALID_STARK_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox StarkMountain_Text_MaxieAsleep, MSGBOX_DEFAULT
	msgbox StarkMountain_Text_ArchieComes, MSGBOX_DEFAULT
	closemessage
	callnative Companion_ScrGetSpouse
	call_if_ne VAR_RESULT, 0, StarkMountain_EventScript_SpouseArrives
	msgbox StarkMountain_Text_BuckInside, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SINNOH_STORY, 36
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_STARK_MAXIE
	removeobject LOCALID_STARK_ARCHIE
	removeobject LOCALID_STARK_BUCK
	removeobject LOCALID_STARK_SPOUSE
	playse SE_EXIT
	waitse
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

StarkMountain_EventScript_SpouseArrives:
	copyvar VAR_0x8009, VAR_RESULT
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_lt VAR_0x8004, 12, StarkMountain_EventScript_SpouseFromTheLeft
	clearflag FLAG_SINNOH_HIDE_STARK_SPOUSE
	addobject LOCALID_STARK_SPOUSE
	sn_walktoplayer LOCALID_STARK_SPOUSE, SN_SPEED_FAST
	waitmovement 0
	sn_playerface LOCALID_STARK_SPOUSE
	waitmovement 0
	call_if_eq VAR_0x8009, 1, StarkMountain_EventScript_SpouseLine
	call_if_eq VAR_0x8009, 2, StarkMountain_EventScript_SpouseLineSinnoh
	closemessage
	return

StarkMountain_EventScript_SpouseFromTheLeft:
	setobjectxyperm LOCALID_STARK_SPOUSE, 6, 13
	return

StarkMountain_EventScript_SpouseLine:
	msgbox StarkMountain_Text_Spouse, MSGBOX_DEFAULT
	return

@ PROF. ROWAN's assistants were at the party.
StarkMountain_EventScript_SpouseLineSinnoh:
	msgbox StarkMountain_Text_SpouseSinnoh, MSGBOX_DEFAULT
	return

StarkMountain_EventScript_View::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	delay 60
	msgbox StarkMountain_Text_ViewArchie, MSGBOX_DEFAULT
	msgbox StarkMountain_Text_ViewMaxie, MSGBOX_DEFAULT
	closemessage
	delay 40
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_STARK_MAXIE
	removeobject LOCALID_STARK_ARCHIE
	removeobject LOCALID_STARK_BUCK
	fadescreenswapbuffers FADE_FROM_BLACK
	callnative Companion_ScrGetSpouse
	call_if_ne VAR_RESULT, 0, StarkMountain_EventScript_ViewTogether
	setvar VAR_SINNOH_STORY, 40
	releaseall
	end

StarkMountain_EventScript_ViewTogether:
	msgbox StarkMountain_Text_ViewSpouse, MSGBOX_DEFAULT
	closemessage
	delay 90
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_STARK_SPOUSE
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	return

StarkMountain_EventScript_Darien::
	trainerbattle_single TRAINER_SINNOH_FERNANDO_1, StarkMountain_Text_DarienIntro, StarkMountain_Text_DarienDefeat
	msgbox StarkMountain_Text_DarienPost, MSGBOX_AUTOCLOSE
	end

StarkMountain_Text_DarienIntro:
	.string "My POKéMON and I seek only victory!$"

StarkMountain_Text_DarienDefeat:
	.string "Arrrgh! My POKéMON…$"

StarkMountain_Text_DarienPost:
	.string "I failed my POKéMON! I wasn’t prepared\n"
	.string "enough to lead it!\p"
	.string "I don’t ever want my precious POKéMON\n"
	.string "to be humiliated again!$"

StarkMountain_Text_MaxieSmoke:
	.string "Maxie watches the\n"
	.string "smoke for a long while.$"

StarkMountain_Text_MaxieAsleep:
	.string "Maxie: I wanted to wake a volcano\n"
	.string "once. Let me be the one who asks\l"
	.string "for this one to stay asleep.$"

StarkMountain_Text_ArchieComes:
	.string "Archie: I'm coming with you.\n"
	.string "Nobody should have to go back alone\l"
	.string "to the place where he was wrong.$"

StarkMountain_Text_Spouse:
	.string "{STR_VAR_1}: Everyone in the port\n"
	.string "knew where you were going except me.\l"
	.string "I've come to help you.\p"
	.string "I'm with you, eternally.$"

StarkMountain_Text_SpouseSinnoh:
	.string "{STR_VAR_1}: You left the port\n"
	.string "before I could say a word.\l"
	.string "I've come to help you.\p"
	.string "I'm with you, eternally.$"

StarkMountain_Text_BuckInside:
	.string "Buck: I know the way down.\n"
	.string "I'll look for a path to the bottom.\p"
	.string "There are two rooms before the heart\n"
	.string "of the mountain. Be careful in both.$"

StarkMountain_Text_ViewArchie:
	.string "Archie: The volcano asleep and the\n"
	.string "sea calm. Who would have thought it.$"

StarkMountain_Text_ViewMaxie:
	.string "Maxie: They were always like that. We\n"
	.string "were the ones who couldn't keep still.$"

StarkMountain_Text_ViewSpouse:
	.string "{STR_VAR_1}: What a beautiful view,\n"
	.string "with you beside me.\p"
	.string "Let's stay like this for a while,\n"
	.string "and then go home.$"
