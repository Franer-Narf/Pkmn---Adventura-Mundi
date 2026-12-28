CelesticTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CelesticTown_OnTransitionSN
	.byte 0

CelesticTown_EventScript_PtNpc1::
	msgbox CelesticTown_Text_PtNpc1, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc1:
	.string "Howdy! Studying up on local history?$"

CelesticTown_EventScript_PtNpc2::
	msgbox CelesticTown_Text_PtNpc2, MSGBOX_NPC
	end

CelesticTown_Text_PtNpc2:
	.string "Hey, do you know what they say?\p"
	.string "They say a POKéMON created the\n"
	.string "SINNOH region.$"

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

CelesticTown_OnTransitionSN:
	call CelesticTown_EventScript_SNVis_CEL_CYNTHIA
	call CelesticTown_EventScript_SNVis_CEL_GRUNT
	end

CelesticTown_EventScript_SNVis_CEL_GRUNT:
	setflag FLAG_SINNOH_HIDE_CEL_ELDER_OUT
	goto_if_unset FLAG_SINNOH_BADGE_5, CelesticTown_EventScript_SNVis_CEL_GRUNT_End
	goto_if_defeated TRAINER_SINNOH_ELLIOT_1, CelesticTown_EventScript_SNVis_CEL_GRUNT_End
	clearflag FLAG_SINNOH_HIDE_CEL_ELDER_OUT
CelesticTown_EventScript_SNVis_CEL_GRUNT_End:
	return

CelesticTown_EventScript_SNVis_CEL_CYNTHIA:
	goto_if_not_defeated TRAINER_SINNOH_ELLIOT_2, CelesticTown_EventScript_SNVis_CEL_CYNTHIA_End
	goto_if_set FLAG_SINNOH_BADGE_6, CelesticTown_EventScript_SNVis_CEL_CYNTHIA_End
CelesticTown_EventScript_SNVis_CEL_CYNTHIA_End:
	return

CelesticTown_EventScript_SNElderOutScene::
	goto_if_set FLAG_SINNOH_HIDE_CEL_ELDER_OUT, CelesticTown_EventScript_SNElderOutScene_End
	lockall
	setvar VAR_TEMP_F, 1
	applymovement LOCALID_SN_CEL_ELDER_OUT, Common_Movement_FaceRight
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox CelesticTown_Text_SNOddSpaceman, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SN_CEL_ELDER_OUT, Common_Movement_FaceUp
	waitmovement 0
	releaseall
CelesticTown_EventScript_SNElderOutScene_End:
	end

CelesticTown_EventScript_SNElderOut::
	msgbox CelesticTown_Text_SNOddSpaceman, MSGBOX_NPC
	end

CelesticTown_Text_SNOddSpaceman:
	.string "There’s an odd spaceman in front of\n"
	.string "the ruins.\p"
	.string "There isn’t anything there, but that\n"
	.string "only seemed to make him get angry.\p"
	.string "He’s saying he will blow the town up\n"
	.string "with a bomb…\p"
	.string "The nerve of it all…\p"
	.string "If only I were younger, I’d punish that\n"
	.string "spaceman with my POKéMON…$"
