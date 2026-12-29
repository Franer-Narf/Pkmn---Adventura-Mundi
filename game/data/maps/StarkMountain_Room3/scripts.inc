StarkMountain_Room3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, StarkMountain_Room3_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, StarkMountain_Room3_OnFrame
	.byte 0

StarkMountain_Room3_OnTransition:
	setflag FLAG_SINNOH_HIDE_STARK_TEAM
	setflag FLAG_SINNOH_HIDE_STARK_SPOUSE
	setflag FLAG_SINNOH_HIDE_STARK_ROCKETS
	setflag FLAG_SINNOH_HIDE_STARK_LOOKER
	call StarkMountain_Room3_EventScript_SNVis_HEATRAN
	goto_if_ne VAR_SINNOH_STORY, 38, StarkMountain_Room3_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_STARK_TEAM
	clearflag FLAG_SINNOH_HIDE_STARK_ROCKETS
	callnative Companion_ScrGetSpouse
	goto_if_eq VAR_RESULT, 0, StarkMountain_Room3_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_STARK_SPOUSE
StarkMountain_Room3_OnTransitionEnd:
	end

StarkMountain_Room3_OnFrame:
	map_script_2 VAR_SINNOH_STORY, 38, StarkMountain_Room3_EventScript_Juan
	.2byte 0

@ JUAN wants the heat of the volcano for another antenna. VAR_TEMP_1 is 0 for a single player, who fights
@ beside BUCK. The spouse, or BUCK, heals the team first.
StarkMountain_Room3_EventScript_Juan::
	lockall
	call StarkMountain_Room3_EventScript_Shake
	sn_walkto LOCALID_PLAYER, 6, 9, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	callnative Companion_ScrGetSpouse
	copyvar VAR_TEMP_1, VAR_RESULT
	call_if_eq VAR_TEMP_1, 0, StarkMountain_Room3_EventScript_BuckHeals
	call_if_ne VAR_TEMP_1, 0, StarkMountain_Room3_EventScript_SpouseHeals
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	sn_walkto LOCALID_PLAYER, 6, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	waitmovement LOCALID_PLAYER
	sn_walkto LOCALID_STARK3_BUCK, 5, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	waitmovement LOCALID_STARK3_BUCK
	call_if_ne VAR_TEMP_1, 0, StarkMountain_Room3_EventScript_SpouseSteps
	applymovement LOCALID_STARK3_JUAN, Common_Movement_FaceDown
	applymovement LOCALID_STARK3_GRUNT, Common_Movement_FaceDown
	waitmovement 0
	msgbox StarkMountain_Room3_Text_JuanBelieves, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_BuckAsleep, MSGBOX_DEFAULT
	call Sinnoh_EventScript_ChooseTeam
	goto_if_eq VAR_TEMP_1, 0, StarkMountain_Room3_EventScript_BattleWithBuck
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_JUAN_STARK, StarkMountain_Room3_Text_JuanDefeat, TRAINER_SINNOH_ROCKET_STARK_3, StarkMountain_Room3_Text_GruntDefeat, PARTNER_SPOUSE
	goto StarkMountain_Room3_EventScript_AfterBattle

StarkMountain_Room3_EventScript_BattleWithBuck:
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_JUAN_STARK, StarkMountain_Room3_Text_JuanDefeat, TRAINER_SINNOH_ROCKET_STARK_3, StarkMountain_Room3_Text_GruntDefeat, PARTNER_BUCK
StarkMountain_Room3_EventScript_AfterBattle:
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	msgbox StarkMountain_Room3_Text_JuanCounting, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SINNOH_HIDE_STARK_LOOKER
	addobject LOCALID_STARK3_MAXIE
	sn_walkto LOCALID_STARK3_MAXIE, 5, 8, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	waitmovement LOCALID_STARK3_MAXIE
	msgbox StarkMountain_Room3_Text_MaxieStopped, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_STARK3_LOOKER
	sn_walkto LOCALID_STARK3_LOOKER, 7, 8, SN_SPEED_FASTER, DIR_NORTH, 0, 0
	waitmovement LOCALID_STARK3_LOOKER
	msgbox StarkMountain_Room3_Text_LookerArrest, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_JuanHands, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_LookerOnTime, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_JuanWinters, MSGBOX_DEFAULT
	msgbox StarkMountain_Room3_Text_MaxieHelpThem, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_STARK3_JUAN
	removeobject LOCALID_STARK3_GRUNT
	removeobject LOCALID_STARK3_LOOKER
	setflag FLAG_SINNOH_HIDE_STARK_ROCKETS
	playse SE_PC_OFF
	waitse
	fadescreen FADE_FROM_BLACK
	delay 30
	playmoncry SPECIES_HEATRAN, CRY_MODE_WEAK
	msgbox StarkMountain_Room3_Text_HeatranSleeps, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setvar VAR_SINNOH_STORY, 39
	warp MAP_STARK_MOUNTAIN, WARP_ID_NONE, 15, 8
	waitstate
	releaseall
	end

StarkMountain_Room3_EventScript_Shake:
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	return

StarkMountain_Room3_EventScript_BuckHeals:
	msgbox StarkMountain_Room3_Text_BuckHeals, MSGBOX_DEFAULT
	return

StarkMountain_Room3_EventScript_SpouseHeals:
	msgbox StarkMountain_Room3_Text_SpouseHeals, MSGBOX_DEFAULT
	return

StarkMountain_Room3_EventScript_SpouseSteps:
	sn_walkto LOCALID_STARK3_SPOUSE, 7, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 2
	waitmovement LOCALID_STARK3_SPOUSE
	return

StarkMountain_Room3_EventScript_SNVis_HEATRAN:
	setflag FLAG_SINNOH_HIDE_HEATRAN
	goto_if_lt VAR_SINNOH_STORY, 38, StarkMountain_Room3_EventScript_SNVis_HEATRAN_End
	goto_if_set FLAG_SINNOH_DONE_HEATRAN, StarkMountain_Room3_EventScript_SNVis_HEATRAN_End
	clearflag FLAG_SINNOH_HIDE_HEATRAN
StarkMountain_Room3_EventScript_SNVis_HEATRAN_End:
	return

StarkMountain_Room3_EventScript_SNHEATRAN::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_HEATRAN, 50
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	setflag FLAG_SINNOH_BATTLED_STARK_MOUNTAIN_ROOM_3_HEATRAN
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, StarkMountain_Room3_EventScript_SNHEATRAN_Retry
	setflag FLAG_SINNOH_DONE_HEATRAN
	setflag FLAG_SINNOH_HIDE_HEATRAN
	goto Common_EventScript_RemoveStaticPokemon

StarkMountain_Room3_EventScript_SNHEATRAN_Retry:
	setvar VAR_0x8004, SPECIES_HEATRAN
	goto Common_EventScript_LegendaryFlewAway

StarkMountain_Room3_Text_BuckHeals:
	.string "Buck: You made it. First,\n"
	.string "your team. It's no use hurrying\l"
	.string "if they can't stand up.$"

StarkMountain_Room3_Text_SpouseHeals:
	.string "{STR_VAR_1}: Give me your team.\n"
	.string "And breathe for a moment,\l"
	.string "because you count too.$"

StarkMountain_Room3_Text_JuanBelieves:
	.string "Juan: Óscar has doubts. Sara makes\n"
	.string "jokes. Celia is thinking it over.\p"
	.string "Somebody has to believe to the end,\n"
	.string "or none of this will\l"
	.string "have made any sense.$"

StarkMountain_Room3_Text_BuckAsleep:
	.string "Buck: Somebody is asleep in there.\n"
	.string "Waking him up won't prove you right.$"

StarkMountain_Room3_Text_JuanDefeat:
	.string "I did all the sums right.$"

StarkMountain_Room3_Text_GruntDefeat:
	.string "It's too hot in here to go on.$"

StarkMountain_Room3_Text_JuanCounting:
	.string "Juan: I never asked myself\n"
	.string "what I was counting.$"

StarkMountain_Room3_Text_MaxieStopped:
	.string "Maxie: I also thought that,\n"
	.string "if I stopped, everything before\l"
	.string "would have been for nothing.\p"
	.string "It already was, Juan. Stopping was\n"
	.string "the first thing that was worth it.$"

StarkMountain_Room3_Text_LookerArrest:
	.string "Looker: Here at last. Stop!\n"
	.string "YOU'RE UNDER ARREST!$"

StarkMountain_Room3_Text_JuanHands:
	.string "Juan holds out his hands.\n"
	.string "He doesn't resist.$"

StarkMountain_Room3_Text_LookerOnTime:
	.string "Looker: I've arrived on time.\n"
	.string "Give me a moment, I'm not used to it.$"

StarkMountain_Room3_Text_JuanWinters:
	.string "Juan: What I said about\n"
	.string "the winters was true.$"

StarkMountain_Room3_Text_MaxieHelpThem:
	.string "Maxie: Then, when you get out,\n"
	.string "help them get through them.$"

StarkMountain_Room3_Text_HeatranSleeps:
	.string "The mountain stops shaking.\n"
	.string "Heatran goes back to sleep.$"
