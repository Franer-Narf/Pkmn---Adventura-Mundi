EternaCity_GalacticBuilding_2F_MapScripts::
	.byte 0

EternaCity_GalacticBuilding_2F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_GRUNT_SPACE_CENTER_6, EternaCity_GalacticBuilding_2F_Text_GruntIntro, EternaCity_GalacticBuilding_2F_Text_GruntDefeat
	msgbox EternaCity_GalacticBuilding_2F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_2F_Text_GruntIntro:
	.string "Grunt: I don't know what the plan is,\n"
	.string "but it's a very good plan.\l"
	.string "Celia says so.$"

EternaCity_GalacticBuilding_2F_Text_GruntDefeat:
	.string "Come to think of it,\n"
	.string "she never told us what it was.$"

EternaCity_GalacticBuilding_2F_Text_GruntPost:
	.string "Grunt: You have to\n"
	.string "admit it's comfortable.\l"
	.string "When somebody thinks for you,\l"
	.string "you're never the one who's wrong.$"

EternaCity_GalacticBuilding_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_GRUNT_SPACE_CENTER_7, EternaCity_GalacticBuilding_2F_Text_Grunt2Intro, EternaCity_GalacticBuilding_2F_Text_Grunt2Defeat
	msgbox EternaCity_GalacticBuilding_2F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_2F_Text_Grunt2Intro:
	.string "Grunt: This POKéMON was\n"
	.string "somebody else's until Tuesday.\l"
	.string "Let's see if it obeys me.$"

EternaCity_GalacticBuilding_2F_Text_Grunt2Defeat:
	.string "It obeys. It just doesn't look at me.$"

EternaCity_GalacticBuilding_2F_Text_Grunt2Post:
	.string "Grunt: At night it sits facing\n"
	.string "the door. I haven't told anyone.$"
