MtCoronet_1F_South_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtCoronet_1F_South_OnTransition
	.byte 0

@ ÓSCAR does not say who he is.
MtCoronet_1F_South_OnTransition:
	setflag FLAG_SINNOH_HIDE_CORONET_CYRUS
	goto_if_lt VAR_SINNOH_STORY, 27, MtCoronet_1F_South_OnTransitionEnd
	goto_if_set FLAG_SINNOH_MET_CYRUS_CORONET, MtCoronet_1F_South_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_CORONET_CYRUS
	setvar VAR_TEMP_1, 1
MtCoronet_1F_South_OnTransitionEnd:
	end

MtCoronet_1F_South_EventScript_OscarSeen::
	lockall
	sn_walkto OBJ_EVENT_ID_PLAYER, 18, 18, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	goto MtCoronet_1F_South_EventScript_OscarTalks

MtCoronet_1F_South_EventScript_Oscar::
	lockall
MtCoronet_1F_South_EventScript_OscarTalks:
	setvar VAR_TEMP_1, 2
	delay 30
	msgbox MtCoronet_1F_South_Text_OscarOnFoot, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORONET_OSCAR, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MtCoronet_1F_South_Text_OscarAsks, MSGBOX_DEFAULT
	message MtCoronet_1F_South_Text_OscarDoYouKnow
	waitmessage
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, MtCoronet_1F_South_Text_AnswerWorthIt, MtCoronet_1F_South_Text_AnswerSilence
	goto_if_eq VAR_RESULT, 0, MtCoronet_1F_South_EventScript_OscarWorthIt
	msgbox MtCoronet_1F_South_Text_OscarPrudent, MSGBOX_DEFAULT
	goto MtCoronet_1F_South_EventScript_OscarLeaves

MtCoronet_1F_South_EventScript_OscarWorthIt:
	msgbox MtCoronet_1F_South_Text_OscarHowMuch, MSGBOX_DEFAULT
MtCoronet_1F_South_EventScript_OscarLeaves:
	msgbox MtCoronet_1F_South_Text_OscarSnow, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_MET_CYRUS_CORONET
	sn_walkto LOCALID_CORONET_OSCAR, 12, 23, SN_SPEED_NORMAL
	waitmovement 0
	removeobject LOCALID_CORONET_OSCAR
	releaseall
	end

MtCoronet_1F_South_Text_OscarOnFoot:
	.string "Are you crossing with your\n"
	.string "team on foot? Admirable.\l"
	.string "And hardly profitable.$"

MtCoronet_1F_South_Text_OscarAsks:
	.string "It isn't a criticism.\n"
	.string "Nearly everything we do out of\l"
	.string "affection is a poor investment,\l"
	.string "and people insist all the same.$"

MtCoronet_1F_South_Text_OscarDoYouKnow:
	.string "Do you know why?$"

MtCoronet_1F_South_Text_AnswerWorthIt:
	.string "It's worth it$"

MtCoronet_1F_South_Text_AnswerSilence:
	.string "(Say nothing)$"

MtCoronet_1F_South_Text_OscarHowMuch:
	.string "That's what they all say.\n"
	.string "Nobody tells me how much it's worth.$"

MtCoronet_1F_South_Text_OscarPrudent:
	.string "A prudent answer.\n"
	.string "Hardly anyone dares to give it.$"

MtCoronet_1F_South_Text_OscarSnow:
	.string "Keep warm. The snow doesn't\n"
	.string "tell one of us from another.$"
