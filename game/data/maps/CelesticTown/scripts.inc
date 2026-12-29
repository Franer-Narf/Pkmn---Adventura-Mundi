CelesticTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CelesticTown_OnTransition
	.byte 0

CelesticTown_OnTransition:
	setflag FLAG_SINNOH_HIDE_CEL_ELDER_OUT
	setflag FLAG_SINNOH_HIDE_CEL_GRUNT
	goto_if_defeated TRAINER_SINNOH_ELLIOT_1, CelesticTown_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_CEL_ELDER_OUT
	clearflag FLAG_SINNOH_HIDE_CEL_GRUNT
	setvar VAR_TEMP_1, 1
CelesticTown_OnTransitionEnd:
	end

CelesticTown_EventScript_Elder::
	lockall
	goto_if_defeated TRAINER_SINNOH_ELLIOT_1, CelesticTown_EventScript_ElderAgain
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 18, 17, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox CelesticTown_Text_GruntPole, MSGBOX_DEFAULT
	msgbox CelesticTown_Text_ElderRoad, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CELESTIC_GRUNT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CelesticTown_Text_GruntIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ELLIOT_1, CelesticTown_Text_GruntDefeat
	sn_walkto LOCALID_CELESTIC_GRUNT, 24, 18, SN_SPEED_FAST
	waitmovement 0
	removeobject LOCALID_CELESTIC_GRUNT
	applymovement LOCALID_CELESTIC_ELDER, Common_Movement_FacePlayer
	sn_playerface LOCALID_CELESTIC_ELDER
	waitmovement 0
	msgbox CelesticTown_Text_ElderSmallTown, MSGBOX_DEFAULT
	msgbox CelesticTown_Text_ElderDance, MSGBOX_DEFAULT
	giveitem ITEM_TM75
	msgbox CelesticTown_Text_ElderDanceWait, MSGBOX_DEFAULT
	releaseall
	end

CelesticTown_EventScript_ElderAgain:
	applymovement LOCALID_CELESTIC_ELDER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CelesticTown_Text_ElderRuins, MSGBOX_DEFAULT
	releaseall
	end

CelesticTown_EventScript_PtNpc1::
	msgbox CelesticTown_Text_PtNpc1, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc1:
	.string "Howdy! Studying up on local history?$"

CelesticTown_EventScript_PtNpc2::
	msgbox CelesticTown_Text_PtNpc2, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc2:
	.string "…$"

CelesticTown_EventScript_PtNpc3::
	msgbox CelesticTown_Text_PtNpc3, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc3:
	.string "There's no POKéMON Mart in this town…\p"
	.string "Instead, you can buy and sell items in\n"
	.string "this house here.$"

CelesticTown_EventScript_PtSign1::
	msgbox CelesticTown_Text_PtSign1, MSGBOX_SIGN
	end

CelesticTown_Text_PtSign1:
	.string "CELESTIC TOWN The Past Lives$"

CelesticTown_Text_GruntPole:
	.string "It's a pole, ma'am.\n"
	.string "The town will be paid rent, and\l"
	.string "nobody will notice that it's there.$"

CelesticTown_Text_ElderRoad:
	.string "They said the same about the road,\n"
	.string "and half the young people left by it.\p"
	.string "I'm not saying it was bad.\n"
	.string "I'm saying we did notice.$"

CelesticTown_Text_GruntIntro:
	.string "And you? Do you have an\n"
	.string "opinion about the pole too?$"

CelesticTown_Text_GruntDefeat:
	.string "I'll put down that the\n"
	.string "ground wasn't suitable.$"

CelesticTown_Text_ElderSmallTown:
	.string "This town is small because we all know\n"
	.string "each other. Come back whenever you\l"
	.string "like, and it will be a little bigger.$"

CelesticTown_Text_ElderDance:
	.string "Take this. Here it's a dance for\n"
	.string "the feast days. People practice\l"
	.string "it for years to dance it only once.$"

CelesticTown_Text_ElderDanceWait:
	.string "Teach it to someone\n"
	.string "who knows how to wait.\p"
	.string "When you've caught your breath, come\n"
	.string "down to the ruins. I have something\l"
	.string "there that you'll need on the water.$"

CelesticTown_Text_ElderRuins:
	.string "Come down to the ruins when you like.\n"
	.string "The cave is in the\l"
	.string "middle of the square.$"
