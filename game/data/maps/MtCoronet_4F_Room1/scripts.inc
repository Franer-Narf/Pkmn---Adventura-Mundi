MtCoronet_4F_Room1_MapScripts::
	.byte 0

MtCoronet_4F_Room1_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_VALERIE_3, MtCoronet_4F_Room1_Text_GruntIntro, MtCoronet_4F_Room1_Text_GruntDefeat
	msgbox MtCoronet_4F_Room1_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_4F_Room1_Text_GruntIntro:
	.string "Strength is the only thing that\n"
	.string "counts. That's what they teach us.$"

MtCoronet_4F_Room1_Text_GruntDefeat:
	.string "Then, by my own rule,\n"
	.string "you're the one who's right.$"

MtCoronet_4F_Room1_Text_GruntPost:
	.string "If being strong makes you right, you\n"
	.string "stop being right the day you lose.\p"
	.string "I need a better rule.$"

MtCoronet_4F_Room1_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_VALERIE_4, MtCoronet_4F_Room1_Text_Grunt2Intro, MtCoronet_4F_Room1_Text_Grunt2Defeat
	msgbox MtCoronet_4F_Room1_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_4F_Room1_Text_Grunt2Intro:
	.string "Somebody else out for a walk in the\n"
	.string "mountains. And I'm the one working.$"

MtCoronet_4F_Room1_Text_Grunt2Defeat:
	.string "I can't even do that well.$"

MtCoronet_4F_Room1_Text_Grunt2Post:
	.string "My Pokémon battle for me, even\n"
	.string "though they don't like what we do.\p"
	.string "I've seen it in their eyes.\n"
	.string "And I've looked the other way.$"
