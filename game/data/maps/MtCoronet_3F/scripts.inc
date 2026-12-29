MtCoronet_3F_MapScripts::
	.byte 0

MtCoronet_3F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_VALERIE_1, MtCoronet_3F_Text_GruntIntro, MtCoronet_3F_Text_GruntDefeat
	msgbox MtCoronet_3F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_3F_Text_GruntIntro:
	.string "Nobody gets through here.\p"
	.string "Don't ask me why.\n"
	.string "Nobody has told me either.$"

MtCoronet_3F_Text_GruntDefeat:
	.string "Go through, then. It was cold anyway.$"

MtCoronet_3F_Text_GruntPost:
	.string "They promised us the whole world.\n"
	.string "So far, I've been given a cave.$"

MtCoronet_3F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_VALERIE_2, MtCoronet_3F_Text_Grunt2Intro, MtCoronet_3F_Text_Grunt2Defeat
	msgbox MtCoronet_3F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_3F_Text_Grunt2Intro:
	.string "You look as if you knew\n"
	.string "where you're going.\p"
	.string "I haven't felt like that for a while.$"

MtCoronet_3F_Text_Grunt2Defeat:
	.string "So that's the difference.$"

MtCoronet_3F_Text_Grunt2Post:
	.string "I joined because a friend of mine did.\p"
	.string "He left after a month.\n"
	.string "I was too ashamed to do the same.$"
