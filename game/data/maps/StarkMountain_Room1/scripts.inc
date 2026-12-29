StarkMountain_Room1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, StarkMountain_Room1_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, StarkMountain_Room1_OnFrame
	.byte 0

StarkMountain_Room1_OnTransition:
	setflag FLAG_SINNOH_HIDE_STARK_TEAM
	setflag FLAG_SINNOH_HIDE_STARK_ROCKETS
	goto_if_lt VAR_SINNOH_STORY, 36, StarkMountain_Room1_OnTransitionEnd
	goto_if_ge VAR_SINNOH_STORY, 39, StarkMountain_Room1_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_STARK_TEAM
	goto_if_ne VAR_SINNOH_STORY, 36, StarkMountain_Room1_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_STARK_ROCKETS
StarkMountain_Room1_OnTransitionEnd:
	end

StarkMountain_Room1_OnFrame:
	map_script_2 VAR_SINNOH_STORY, 36, StarkMountain_Room1_EventScript_Guards
	.2byte 0

StarkMountain_Room1_EventScript_Guards::
	lockall
	sn_walkto LOCALID_PLAYER, 17, 28, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	sn_walkto LOCALID_STARK1_ARCHIE, 18, 28, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_STARK1_ARCHIE
	msgbox StarkMountain_Room1_Text_GuardClosed, MSGBOX_DEFAULT
	msgbox StarkMountain_Room1_Text_GuardUniform, MSGBOX_DEFAULT
	msgbox StarkMountain_Room1_Text_ArchieUniform, MSGBOX_DEFAULT
	call Sinnoh_EventScript_ChooseTeam
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_STARK_1, StarkMountain_Room1_Text_Guard1Defeat, TRAINER_SINNOH_ROCKET_STARK_2, StarkMountain_Room1_Text_Guard2Defeat, PARTNER_ARCHIE
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	setvar VAR_SINNOH_STORY, 37
	msgbox StarkMountain_Room1_Text_GuardAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_STARK1_GRUNT_1
	removeobject LOCALID_STARK1_GRUNT_2
	setflag FLAG_SINNOH_HIDE_STARK_ROCKETS
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_STARK1_ARCHIE, Common_Movement_FacePlayer
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox StarkMountain_Room1_Text_ArchieStays, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	sn_walkto LOCALID_STARK1_ARCHIE, 16, 29, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	releaseall
	end

StarkMountain_Room1_EventScript_Archie::
	lock
	faceplayer
	msgbox StarkMountain_Room1_Text_ArchieHeals, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end

StarkMountain_Room1_Text_GuardClosed:
	.string "Grunt: Stop right there.\n"
	.string "The mountain is closed.\p"
	.string "We don't know why.\n"
	.string "We only know that it's closed.$"

StarkMountain_Room1_Text_GuardUniform:
	.string "Grunt: Wait, that's the leader of\n"
	.string "Team Aqua. And without his uniform.$"

StarkMountain_Room1_Text_ArchieUniform:
	.string "Archie: I used to think that\n"
	.string "I needed one, too. It saved\l"
	.string "me from asking myself things.$"

StarkMountain_Room1_Text_Guard1Defeat:
	.string "And now it's open?$"

StarkMountain_Room1_Text_Guard2Defeat:
	.string "Nobody told us what to do if we lost.$"

StarkMountain_Room1_Text_GuardAfter:
	.string "Grunt: We get paid to watch a door.\n"
	.string "We never asked what was behind it.$"

StarkMountain_Room1_Text_ArchieStays:
	.string "Archie: I'll stay and watch the\n"
	.string "way out. If anyone runs down,\l"
	.string "they'll run into me.\p"
	.string "Come back here if you need a rest.$"

StarkMountain_Room1_Text_ArchieHeals:
	.string "Archie: Sit down for a moment.\n"
	.string "The mountain has been here\l"
	.string "longer than us, and it will wait.$"
