SurvivalArea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SurvivalArea_OnTransitionSN
	.byte 0

SurvivalArea_EventScript_PtNpc1::
	msgbox SurvivalArea_Text_PtNpc1, MSGBOX_NPC
	end

SurvivalArea_Text_PtNpc1:
	.string "I take the boat to Hoenn to try\n"
	.string "my luck at the Battle Frontier.$"

SurvivalArea_EventScript_PtNpc2::
	msgbox SurvivalArea_Text_PtNpc2, MSGBOX_NPC
	end

SurvivalArea_Text_PtNpc2:
	.string "Trainers who lose at Hoenn's\n"
	.string "Battle Frontier come here to train.$"

SurvivalArea_EventScript_PtNpc3::
	msgbox SurvivalArea_Text_PtNpc3, MSGBOX_NPC
	end

SurvivalArea_Text_PtNpc3:
	.string "Hey, traveling Trainer. Is your big Bag\n"
	.string "full of items?\p"
	.string "Or is it full of dreams?$"

SurvivalArea_EventScript_PtNpc4::
	msgbox SurvivalArea_Text_PtNpc4, MSGBOX_NPC
	end

SurvivalArea_Text_PtNpc4:
	.string "I'm a Cameraman, obviously.\p"
	.string "Have you seen that TV program,\n"
	.string "“Search for the Red GYARADOS!”?\p"
	.string "Yeah, that outstanding documentary!\n"
	.string "I filmed that!$"

SurvivalArea_EventScript_PtSign1::
	msgbox SurvivalArea_Text_PtSign1, MSGBOX_SIGN
	end

SurvivalArea_Text_PtSign1:
	.string "Survival Area Staging Point$"

SurvivalArea_OnTransitionSN:
	call SurvivalArea_EventScript_SNVis_SURV_BUCK
	end

SurvivalArea_EventScript_SNVis_SURV_BUCK:
	setflag FLAG_SINNOH_HIDE_SURV_BUCK
	goto_if_set FLAG_SINNOH_SURVIVAL_BUCK, SurvivalArea_EventScript_SNVis_SURV_BUCK_End
	clearflag FLAG_SINNOH_HIDE_SURV_BUCK
SurvivalArea_EventScript_SNVis_SURV_BUCK_End:
	return

SurvivalArea_EventScript_SNBuck::
	lock
	faceplayer
	msgbox SurvivalArea_Text_SNBuck, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_SURVIVAL_BUCK
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_SURV_BUCK
	setflag FLAG_SINNOH_HIDE_SURV_BUCK
	fadescreen FADE_FROM_BLACK
	release
	end

SurvivalArea_Text_SNBuck:
	.string "Buck: Yo, if it isn’t {PLAYER}!\p"
	.string "This! It’s my place! Drop in, hey?$"
