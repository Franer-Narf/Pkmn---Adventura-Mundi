EternaCity_GalacticBuilding_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaCity_GalacticBuilding_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EternaCity_GalacticBuilding_1F_OnFrame
	.byte 0

EternaCity_GalacticBuilding_1F_OnFrame:
	map_script_2 VAR_TEMP_E, 1, SinnohSites_EventScript_Arrive
	.2byte 0

EternaCity_GalacticBuilding_1F_OnTransition:
	goto_if_lt VAR_SINNOH_STORY, 28, EternaCity_GalacticBuilding_1F_OnTransitionEnd
	setflag FLAG_SINNOH_HIDE_ETERNA_GALACTIC
EternaCity_GalacticBuilding_1F_OnTransitionEnd:
	end

EternaCity_GalacticBuilding_1F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_CLARENCE, EternaCity_GalacticBuilding_1F_Text_GruntIntro, EternaCity_GalacticBuilding_1F_Text_GruntDefeat
	msgbox EternaCity_GalacticBuilding_1F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_1F_Text_GruntIntro:
	.string "Grunt: How did you get in?\n"
	.string "The front door has two locks!$"

EternaCity_GalacticBuilding_1F_Text_GruntDefeat:
	.string "We should have thought\n"
	.string "about the other one.$"

EternaCity_GalacticBuilding_1F_Text_GruntPost:
	.string "Grunt: I'm in charge of the locks.\n"
	.string "Of two of them, as you can see.$"

EternaCity_GalacticBuilding_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_TERRY, EternaCity_GalacticBuilding_1F_Text_Grunt2Intro, EternaCity_GalacticBuilding_1F_Text_Grunt2Defeat
	msgbox EternaCity_GalacticBuilding_1F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_1F_Text_Grunt2Intro:
	.string "Grunt: If you've come to claim a\n"
	.string "POKéMON, the forms are upstairs.\l"
	.string "If you've come without a form,\l"
	.string "it's worse.$"

EternaCity_GalacticBuilding_1F_Text_Grunt2Defeat:
	.string "Now I'm the one who'll\n"
	.string "have to fill one in.$"

EternaCity_GalacticBuilding_1F_Text_Grunt2Post:
	.string "Grunt: Nobody reads the forms,\n"
	.string "you know. I asked once where they're\l"
	.string "kept, and they showed me the bin.$"
