GalacticHQ_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_4F_OnTransition
	.byte 0

GalacticHQ_4F_OnTransition:
	setflag FLAG_SINNOH_HIDE_HQ_OSCAR
	goto_if_ne VAR_SINNOH_STORY, 31, GalacticHQ_4F_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_HQ_OSCAR
	setvar VAR_TEMP_1, 1
GalacticHQ_4F_OnTransitionEnd:
	end

@ There is no shouting in this office.
GalacticHQ_4F_EventScript_Oscar::
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 8, 8, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox GalacticHQ_4F_Text_OscarSigns, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HQ_OSCAR, Common_Movement_FaceDown
	waitmovement 0
	msgbox GalacticHQ_4F_Text_OscarPlan, MSGBOX_DEFAULT
	message GalacticHQ_4F_Text_OscarWhereIsTheError
	waitmessage
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, GalacticHQ_4F_Text_AnswerNobodyAsked, GalacticHQ_4F_Text_AnswerSilence
	copyvar VAR_TEMP_2, VAR_RESULT
	call_if_eq VAR_TEMP_2, 0, GalacticHQ_4F_EventScript_OscarNobodyAsked
	call_if_ne VAR_TEMP_2, 0, GalacticHQ_4F_EventScript_OscarSilence
	call Sinnoh_EventScript_RocketDefeats
	copyvar VAR_TEMP_2, VAR_RESULT
	call_if_ne VAR_TEMP_2, 3, GalacticHQ_4F_EventScript_OscarGiovanniWants
	call_if_eq VAR_TEMP_2, 3, GalacticHQ_4F_EventScript_OscarGiovanniWanted
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_OSCAR, GalacticHQ_4F_Text_OscarDefeat
	setvar VAR_SINNOH_STORY, 32
	msgbox GalacticHQ_4F_Text_OscarMasterBall, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_HQ_OSCAR, 9, 4, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	playse SE_WARP_IN
	removeobject LOCALID_HQ_OSCAR
	call GalacticHQ_4F_EventScript_TakeMasterBall
	releaseall
	end

@ With no room in the BAG it stays on the desk, beside the account book.
GalacticHQ_4F_EventScript_TakeMasterBall:
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, GalacticHQ_4F_EventScript_MasterBallStays
	setflag FLAG_SINNOH_HQ_MASTER_BALL
	return

GalacticHQ_4F_EventScript_MasterBallStays:
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	return

GalacticHQ_4F_EventScript_OscarNobodyAsked:
	msgbox GalacticHQ_4F_Text_OscarNobodyAsked, MSGBOX_DEFAULT
	return

GalacticHQ_4F_EventScript_OscarSilence:
	msgbox GalacticHQ_4F_Text_OscarSilence, MSGBOX_DEFAULT
	return

GalacticHQ_4F_EventScript_OscarGiovanniWants:
	msgbox GalacticHQ_4F_Text_OscarGiovanniWants, MSGBOX_DEFAULT
	return

GalacticHQ_4F_EventScript_OscarGiovanniWanted:
	msgbox GalacticHQ_4F_Text_OscarGiovanniWanted, MSGBOX_DEFAULT
	return

GalacticHQ_4F_EventScript_PtSign1::
	msgbox GalacticHQ_4F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_4F_Text_PtSign1:
	.string "This panel goes down to the ground\n"
	.string "floor, beside the east exit.$"

GalacticHQ_4F_EventScript_PtSign2::
	lockall
	msgbox GalacticHQ_4F_Text_PtSign2, MSGBOX_DEFAULT
	call_if_ge VAR_SINNOH_STORY, 32, GalacticHQ_4F_EventScript_DeskMasterBall
	releaseall
	end

GalacticHQ_4F_EventScript_DeskMasterBall:
	call_if_unset FLAG_SINNOH_HQ_MASTER_BALL, GalacticHQ_4F_EventScript_TakeMasterBall
	return

GalacticHQ_4F_Text_PtSign2:
	.string "An account book,\n"
	.string "written in a very neat hand.\p"
	.string "On the last page there's a column\n"
	.string "with no title. It has only one entry:\l"
	.string "“Persian. Lost. I was nine years old.”$"

GalacticHQ_4F_Text_OscarSigns:
	.string "Óscar is signing papers. He puts\n"
	.string "down the pen and offers a chair.$"

GalacticHQ_4F_Text_OscarPlan:
	.string "Óscar: Every year thousands of\n"
	.string "Pokémon are lost or abandoned.\p"
	.string "I would gather them all\n"
	.string "without chasing them,\l"
	.string "without a single one hurt, and hand\l"
	.string "them over to whoever can keep them.$"

GalacticHQ_4F_Text_OscarWhereIsTheError:
	.string "Óscar: Tell me where the error is.$"

GalacticHQ_4F_Text_AnswerNobodyAsked:
	.string "Nobody asked them$"

GalacticHQ_4F_Text_AnswerSilence:
	.string "(Say nothing)$"

GalacticHQ_4F_Text_OscarNobodyAsked:
	.string "Óscar: You didn't ask yours either.\n"
	.string "I say it without malice.\l"
	.string "Even so, I'm missing something.$"

GalacticHQ_4F_Text_OscarSilence:
	.string "Óscar: A pity. I was hoping\n"
	.string "that somebody would know.$"

GalacticHQ_4F_Text_OscarGiovanniWants:
	.string "Óscar: Giovanni wants to be feared.\n"
	.string "Let's not deceive ourselves,\l"
	.string "I'm not like him.\l"
	.string "I only want the accounts to balance.$"

GalacticHQ_4F_Text_OscarGiovanniWanted:
	.string "Óscar: Giovanni wanted to be feared.\n"
	.string "Let's not deceive ourselves, I'm not\l"
	.string "like him. I only want the accounts\l"
	.string "to balance, and for him to come back.$"

GalacticHQ_4F_Text_OscarDefeat:
	.string "You don't call them,\n"
	.string "and still they come with you. That…\l"
	.string "I don't know where to write it down.$"

GalacticHQ_4F_Text_OscarMasterBall:
	.string "Óscar: A Poké Ball that never fails.\n"
	.string "I ordered it because I believed\l"
	.string "that was what I was missing. Keep it.$"
