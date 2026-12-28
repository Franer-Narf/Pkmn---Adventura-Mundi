EternaCity_GalacticBuilding_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaCity_GalacticBuilding_1F_OnTransition
	.byte 0

EternaCity_GalacticBuilding_1F_OnTransition:
	setvar VAR_TEMP_3, 1
	goto_if_set FLAG_SINNOH_HIDE_ETERNA_GALACTIC, EternaCity_GalacticBuilding_1F_OnTransition_End
	goto_if_set FLAG_SINNOH_ETERNA_LOOKER_MET, EternaCity_GalacticBuilding_1F_OnTransition_Met
	setvar VAR_TEMP_3, 0
	end
EternaCity_GalacticBuilding_1F_OnTransition_Met:
EternaCity_GalacticBuilding_1F_OnTransition_End:
	end

EternaCity_GalacticBuilding_1F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_CLARENCE, EternaCity_GalacticBuilding_1F_Text_GruntIntro, EternaCity_GalacticBuilding_1F_Text_GruntDefeat
	msgbox EternaCity_GalacticBuilding_1F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_1F_Text_GruntIntro:
	.string "We are acquiring POKéMON for a most\n"
	.string "astonishing undertaking!\p"
	.string "Your meddling won't be tolerated!$"

EternaCity_GalacticBuilding_1F_Text_GruntDefeat:
	.string "I feel like I got meddled with…$"

EternaCity_GalacticBuilding_1F_Text_GruntPost:
	.string "Our astonishing undertaking is most\n"
	.string "certainly breathtaking.\p"
	.string "If you ever hope to see its glorious\n"
	.string "unveiling, then don't meddle with us!$"

EternaCity_GalacticBuilding_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_TERRY, EternaCity_GalacticBuilding_1F_Text_Grunt2Intro, EternaCity_GalacticBuilding_1F_Text_Grunt2Defeat
	msgbox EternaCity_GalacticBuilding_1F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_1F_Text_Grunt2Intro:
	.string "So sorry, sweetie. TEAM GALACTIC has\n"
	.string "no room for kiddies!$"

EternaCity_GalacticBuilding_1F_Text_Grunt2Defeat:
	.string "B-but, deary, you're just a kid!$"

EternaCity_GalacticBuilding_1F_Text_Grunt2Post:
	.string "You wanted to go up? Well, why didn't\n"
	.string "you?$"
