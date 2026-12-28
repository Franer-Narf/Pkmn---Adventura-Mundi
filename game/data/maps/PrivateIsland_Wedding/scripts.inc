@ The wedding of the player and the partner. Only the proposal leads here (data/scripts/companions.inc), and the
@ game is not saved until they are back home, so this scene never starts halfway.
PrivateIsland_Wedding_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PrivateIsland_Wedding_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PrivateIsland_Wedding_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PrivateIsland_Wedding_OnFrame
	.byte 0

PrivateIsland_Wedding_OnTransition:
	setflag FLAG_TEMP_HIDE_FOLLOWER
	end

PrivateIsland_Wedding_OnWarp:
	map_script_2 VAR_TEMP_0, 0, PrivateIsland_Wedding_EventScript_HidePlayer
	.2byte 0

@ The player is only the camera here. Both newlyweds are objects of the map.
PrivateIsland_Wedding_EventScript_HidePlayer:
	hideplayer
	end

PrivateIsland_Wedding_OnFrame:
	map_script_2 VAR_TEMP_0, 0, PrivateIsland_Wedding_EventScript_Wedding
	.2byte 0

PrivateIsland_Wedding_EventScript_Wedding:
	lockall
	delay 90
	setvar VAR_0x8004, (COMPANION_LINES_COUNT + COMPANION_TEXT_LATER)
	callnative Companion_ScrGetText
	callstd MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, PrivateIsland_Wedding_Movement_PanToAltar
	waitmovement 0
	delay 30
	setvar VAR_0x8004, (COMPANION_LINES_COUNT + COMPANION_TEXT_VOWS)
	callnative Companion_ScrGetText
	callstd MSGBOX_DEFAULT
	msgbox PrivateIsland_Wedding_Text_Married
	closemessage
	playse SE_SUCCESS
	applymovement LOCALID_WEDDING_BRIDE, Companion_Movement_Heart
	applymovement LOCALID_WEDDING_GROOM, Companion_Movement_Heart
	waitmovement 0
	applymovement LOCALID_WEDDING_BRIDE, Common_Movement_FaceDown
	applymovement LOCALID_WEDDING_GROOM, Common_Movement_FaceDown
	waitmovement 0
	delay 60
	applymovement LOCALID_CAMERA, PrivateIsland_Wedding_Movement_PanToLastPews
	waitmovement 0
	delay 60
	fadescreen FADE_TO_BLACK
	special RemoveCameraObject
	callnative Companion_ScrGoHomeMarried
	warpsilent MAP_PRIVATE_ISLAND_CHALET1F, 15, 4
	waitstate
	releaseall
	end

@ From the stained glass to the couple, who stay above the message box.
PrivateIsland_Wedding_Movement_PanToAltar:
	.rept 7
	walk_slow_down
	.endr
	step_end

PrivateIsland_Wedding_Movement_PanToLastPews:
	.rept 13
	walk_slow_down
	.endr
	step_end

@ The texts of Franer and Ari. The others are in data/text/wedding.inc.
PrivateIsland_Wedding_Text_Later:
	.string "Some time later, in a church full\n"
	.string "of flowers…$"

PrivateIsland_Wedding_Text_Vows:
	.string "PRIEST: Dear friends, we are gathered\n"
	.string "here today to celebrate the love of\l"
	.string "FRANER and ARI.\p"
	.string "You traveled all over the world and\n"
	.string "found each other right next door.\p"
	.string "FRANER, ARI, do you promise to love\n"
	.string "and take care of each other in every\l"
	.string "adventure to come?\p"
	.string "FRANER: I do!\p"
	.string "ARI: I do!$"

PrivateIsland_Wedding_Text_Married:
	.string "PRIEST: Then I now pronounce you\n"
	.string "husband and wife.\p"
	.string "Three cheers for the newlyweds!$"
