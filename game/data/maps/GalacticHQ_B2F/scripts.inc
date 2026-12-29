GalacticHQ_B2F_MapScripts::
	.byte 0

GalacticHQ_B2F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_ROSE_1, GalacticHQ_B2F_Text_GruntIntro, GalacticHQ_B2F_Text_GruntDefeat
	msgbox GalacticHQ_B2F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

GalacticHQ_B2F_Text_GruntIntro:
	.string "You're lost, aren't you?\n"
	.string "So am I, but I'm paid for it.$"

GalacticHQ_B2F_Text_GruntDefeat:
	.string "Not enough,\n"
	.string "now that I think about it.$"

GalacticHQ_B2F_Text_GruntPost:
	.string "Down here you lose track of\n"
	.string "whether it's day or night.\l"
	.string "I suppose they do too.$"

GalacticHQ_B2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_ROSE_2, GalacticHQ_B2F_Text_Grunt2Intro, GalacticHQ_B2F_Text_Grunt2Defeat
	msgbox GalacticHQ_B2F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

GalacticHQ_B2F_Text_Grunt2Intro:
	.string "Every crate that comes through\n"
	.string "here weighs what it should.\l"
	.string "Except for the ones that breathe.$"

GalacticHQ_B2F_Text_Grunt2Defeat:
	.string "Put that one down as damaged.$"

GalacticHQ_B2F_Text_Grunt2Post:
	.string "Beyond that door there's the\n"
	.string "warehouse. Two years of my life\l"
	.string "have gone through it, on wheels.$"

GalacticHQ_B2F_Text_PtNpc1_0:
	.string "The speech is in the large hall. You go\n"
	.string "in by the panel on the second floor.\p"
	.string "I'm not going. I already know how\n"
	.string "it makes me feel, and afterward\l"
	.string "it takes me a week to get over it.$"

GalacticHQ_B2F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GalacticHQ_B2F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_B2F_Text_PtNpc2_0:
	.string "I check that the water in the\n"
	.string "tanks is at the right temperature.\l"
	.string "If I don't do it, nobody does.\p"
	.string "That's why I don't leave.\n"
	.string "Or that's what I tell myself.$"

GalacticHQ_B2F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox GalacticHQ_B2F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end
