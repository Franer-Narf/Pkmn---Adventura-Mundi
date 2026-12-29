EternaCity_GalacticBuilding_3F_MapScripts::
	.byte 0

EternaCity_GalacticBuilding_3F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_BRENDAN_RUSTBORO_TREECKO, EternaCity_GalacticBuilding_3F_Text_GruntIntro, EternaCity_GalacticBuilding_3F_Text_GruntDefeat
	msgbox EternaCity_GalacticBuilding_3F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_3F_Text_GruntIntro:
	.string "Grunt: Did you come to\n"
	.string "donate a POKéMON? No?\l"
	.string "Everybody says no at first.$"

EternaCity_GalacticBuilding_3F_Text_GruntDefeat:
	.string "And you say no at the end, too.$"

EternaCity_GalacticBuilding_3F_Text_GruntPost:
	.string "Grunt: We put “donated” on the label.\n"
	.string "It takes up less room than the truth.$"

EternaCity_GalacticBuilding_3F_EventScript_Travon::
	trainerbattle_single TRAINER_SINNOH_BRENDAN_RUSTBORO_MUDKIP, EternaCity_GalacticBuilding_3F_Text_TravonIntro, EternaCity_GalacticBuilding_3F_Text_TravonDefeat
	msgbox EternaCity_GalacticBuilding_3F_Text_TravonPost, MSGBOX_AUTOCLOSE
	end

EternaCity_GalacticBuilding_3F_Text_TravonIntro:
	.string "Scientist: I measure how long a\n"
	.string "POKéMON takes to stop calling its\l"
	.string "Trainer. Please don't ruin my series.$"

EternaCity_GalacticBuilding_3F_Text_TravonDefeat:
	.string "There go three weeks of data.$"

EternaCity_GalacticBuilding_3F_Text_TravonPost:
	.string "Scientist: You want to know the\n"
	.string "result? None of them has stopped.\l"
	.string "I wrote “inconclusive”.$"
