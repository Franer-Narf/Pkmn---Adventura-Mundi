GalacticHQ_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_3F_OnTransition
	.byte 0

GalacticHQ_3F_OnTransition:
	setflag FLAG_SINNOH_HIDE_HQ_CELIA
	goto_if_defeated TRAINER_SINNOH_ROCKET_CELIA_HQ, GalacticHQ_3F_OnTransitionEnd
	goto_if_ge VAR_SINNOH_STORY, 32, GalacticHQ_3F_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_HQ_CELIA
GalacticHQ_3F_OnTransitionEnd:
	end

GalacticHQ_3F_EventScript_Celia::
	lockall
	applymovement LOCALID_HQ_CELIA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox GalacticHQ_3F_Text_CeliaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_CELIA_HQ, GalacticHQ_3F_Text_CeliaDefeat
	msgbox GalacticHQ_3F_Text_CeliaAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HQ_CELIA
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

GalacticHQ_3F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_GRUNT_MT_PYRE_2, GalacticHQ_3F_Text_GruntIntro, GalacticHQ_3F_Text_GruntDefeat
	msgbox GalacticHQ_3F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

GalacticHQ_3F_Text_GruntIntro:
	.string "Halt! I've been waiting\n"
	.string "all year to say that.$"

GalacticHQ_3F_Text_GruntDefeat:
	.string "It was worth it.$"

GalacticHQ_3F_Text_GruntPost:
	.string "Nothing ever happens in this\n"
	.string "corridor. I count the tiles. There\l"
	.string "are two hundred and eighty-nine.$"

GalacticHQ_3F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_GRUNT_MT_PYRE_3, GalacticHQ_3F_Text_Grunt2Intro, GalacticHQ_3F_Text_Grunt2Defeat
	msgbox GalacticHQ_3F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

GalacticHQ_3F_Text_Grunt2Intro:
	.string "Did you enjoy the visit?\n"
	.string "This is the end of it.$"

GalacticHQ_3F_Text_Grunt2Defeat:
	.string "All right, there's a little left.$"

GalacticHQ_3F_Text_Grunt2Post:
	.string "You can keep the building.\n"
	.string "What I'd like to keep is the salary,\l"
	.string "but I suppose they go together.$"

GalacticHQ_3F_EventScript_Grunt3::
	trainerbattle_single TRAINER_SINNOH_GRUNT_WEATHER_INST_4, GalacticHQ_3F_Text_Grunt3Intro, GalacticHQ_3F_Text_Grunt3Defeat
	msgbox GalacticHQ_3F_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	end

GalacticHQ_3F_Text_Grunt3Intro:
	.string "Your photograph is on\n"
	.string "the board downstairs.\l"
	.string "They've caught your bad side.$"

GalacticHQ_3F_Text_Grunt3Defeat:
	.string "I don't think you have a bad one.$"

GalacticHQ_3F_Text_Grunt3Post:
	.string "What have you got that we haven't?\n"
	.string "And don't tell me friends.\l"
	.string "I had some too.$"

GalacticHQ_3F_EventScript_Grunt4::
	trainerbattle_single TRAINER_SINNOH_GRUNT_AQUA_HIDEOUT_5, GalacticHQ_3F_Text_Grunt4Intro, GalacticHQ_3F_Text_Grunt4Defeat
	msgbox GalacticHQ_3F_Text_Grunt4Post, MSGBOX_AUTOCLOSE
	end

GalacticHQ_3F_Text_Grunt4Intro:
	.string "I believe in all this. Somebody has to.$"

GalacticHQ_3F_Text_Grunt4Defeat:
	.string "And if I'm the only one?$"

GalacticHQ_3F_Text_Grunt4Post:
	.string "I'm not going to change my mind over\n"
	.string "one battle. Ask me again tomorrow.$"

GalacticHQ_3F_Text_PtNpc1_0:
	.string "I've been looking for the way out for\n"
	.string "a while. I don't want to go anywhere.\l"
	.string "I only want to know that there is one.$"

GalacticHQ_3F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GalacticHQ_3F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_3F_EventScript_PtSign1::
	msgbox GalacticHQ_3F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_3F_Text_PtSign1:
	.string "House rules.\p"
	.string "1. Nothing is lost. 2. Nothing is given\n"
	.string "away. 3. Everything is written down.$"

GalacticHQ_3F_Text_CeliaIntro:
	.string "Celia: In Eterna City I asked\n"
	.string "you why you came. I've thought\l"
	.string "about it more than I'd like.\p"
	.string "Now answer me.$"

GalacticHQ_3F_Text_CeliaDefeat:
	.string "They follow you because\n"
	.string "they could leave.$"

GalacticHQ_3F_Text_CeliaAfter:
	.string "Celia: Such a simple thing,\n"
	.string "and such an expensive one.$"
