MtCoronet_5F_MapScripts::
	.byte 0

MtCoronet_5F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_VALERIE_5, MtCoronet_5F_Text_GruntIntro, MtCoronet_5F_Text_GruntDefeat
	msgbox MtCoronet_5F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_5F_Text_GruntIntro:
	.string "Listen.\p"
	.string "You can't hear a thing.\n"
	.string "It was perfect until you got here.$"

MtCoronet_5F_Text_GruntDefeat:
	.string "You don't make much noise.\n"
	.string "I'll give you that.$"

MtCoronet_5F_Text_GruntPost:
	.string "Down there,\n"
	.string "everybody gives me orders.\p"
	.string "Up here I've found out\n"
	.string "that I had ideas of my own.$"

MtCoronet_5F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_CINDY_1, MtCoronet_5F_Text_Grunt2Intro, MtCoronet_5F_Text_Grunt2Defeat
	msgbox MtCoronet_5F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_5F_Text_Grunt2Intro:
	.string "Turn around. I won't say it twice.$"

MtCoronet_5F_Text_Grunt2Defeat:
	.string "There was no need to say it twice.\n"
	.string "You didn't listen the first time.$"

MtCoronet_5F_Text_Grunt2Post:
	.string "Do you know the hardest\n"
	.string "part of leaving?\p"
	.string "Deciding who you'll be the day after.$"
