GalacticHQ_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_2F_OnTransition
	.byte 0

GalacticHQ_2F_OnTransition:
	setflag FLAG_SINNOH_HIDE_HQ_JUAN
	goto_if_defeated TRAINER_SINNOH_ROCKET_JUAN_HQ, GalacticHQ_2F_OnTransitionEnd
	goto_if_ge VAR_SINNOH_STORY, 32, GalacticHQ_2F_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_HQ_JUAN
GalacticHQ_2F_OnTransitionEnd:
	end

GalacticHQ_2F_EventScript_Juan::
	lockall
	applymovement LOCALID_HQ_JUAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox GalacticHQ_2F_Text_JuanIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_JUAN_HQ, GalacticHQ_2F_Text_JuanDefeat
	msgbox GalacticHQ_2F_Text_JuanAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_HQ_JUAN
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

GalacticHQ_2F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_GRUNT_SEAFLOOR_CAVERN_4, GalacticHQ_2F_Text_GruntIntro, GalacticHQ_2F_Text_GruntDefeat
	msgbox GalacticHQ_2F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

GalacticHQ_2F_Text_GruntIntro:
	.string "If I stop you, they'll make me a\n"
	.string "supervisor. I'd have my own chair.$"

GalacticHQ_2F_Text_GruntDefeat:
	.string "Standing up isn't so bad.$"

GalacticHQ_2F_Text_GruntPost:
	.string "Do you know what the supervisor\n"
	.string "does? He watches the rest\l"
	.string "of us wanting his chair.$"

GalacticHQ_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_GRUNT_WEATHER_INST_2, GalacticHQ_2F_Text_Grunt2Intro, GalacticHQ_2F_Text_Grunt2Defeat
	msgbox GalacticHQ_2F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

GalacticHQ_2F_Text_Grunt2Intro:
	.string "You're making a lot of noise for\n"
	.string "someone who's going to lose.$"

GalacticHQ_2F_Text_Grunt2Defeat:
	.string "The noise was me.$"

GalacticHQ_2F_Text_Grunt2Post:
	.string "At night you can hear them in the\n"
	.string "laboratory. During the day you can\l"
	.string "too, but there are more of us talking.$"

GalacticHQ_2F_EventScript_Grunt3::
	trainerbattle_single TRAINER_SINNOH_GRUNT_WEATHER_INST_3, GalacticHQ_2F_Text_Grunt3Intro, GalacticHQ_2F_Text_Grunt3Defeat
	msgbox GalacticHQ_2F_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	end

GalacticHQ_2F_Text_Grunt3Intro:
	.string "I've had three coffees and no\n"
	.string "explanations. Let's battle.$"

GalacticHQ_2F_Text_Grunt3Defeat:
	.string "I needed to sit down anyway.$"

GalacticHQ_2F_Text_Grunt3Post:
	.string "Do they really matter that\n"
	.string "much to you? No, don't answer.\l"
	.string "I can see how they look at you.$"

GalacticHQ_2F_EventScript_Darrius::
	trainerbattle_single TRAINER_SINNOH_GRUNT_MUSEUM_2, GalacticHQ_2F_Text_DarriusIntro, GalacticHQ_2F_Text_DarriusDefeat
	msgbox GalacticHQ_2F_Text_DarriusPost, MSGBOX_AUTOCLOSE
	end

GalacticHQ_2F_Text_DarriusIntro:
	.string "You can't come in here!\n"
	.string "This experiment has taken\l"
	.string "me two years of my life!$"

GalacticHQ_2F_Text_DarriusDefeat:
	.string "Two years…$"

GalacticHQ_2F_Text_DarriusPost:
	.string "I kept telling myself that I'd look\n"
	.string "at what it was for when I finished it.$"

GalacticHQ_2F_EventScript_PtSign1::
	msgbox GalacticHQ_2F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign1:
	.string "A bed made with great care. There's\n"
	.string "a photograph under the pillow.$"

GalacticHQ_2F_EventScript_PtSign2::
	msgbox GalacticHQ_2F_Text_PtSign2, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign2:
	.string "Dormitory. Shifts of six hours.\n"
	.string "Please, don't talk about work.$"

GalacticHQ_2F_EventScript_PtSign3::
	msgbox GalacticHQ_2F_Text_PtSign3, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign3:
	.string "Television room.\n"
	.string "The news is not to be turned on.$"

GalacticHQ_2F_EventScript_PtSign4::
	msgbox GalacticHQ_2F_Text_PtSign4, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign4:
	.string "House rules.\p"
	.string "1. Nothing is lost. 2. Nothing is given\n"
	.string "away. 3. Everything is written down.$"

GalacticHQ_2F_EventScript_PtSign5::
	msgbox GalacticHQ_2F_Text_PtSign5, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign5:
	.string "A note on the refrigerator:\n"
	.string "“Whoever ate my yogurt,\l"
	.string "I'm not angry. I only want to know.”$"

GalacticHQ_2F_EventScript_PtSign6::
	msgbox GalacticHQ_2F_Text_PtSign6, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign6:
	.string "There's a cup for each one,\n"
	.string "with the name written on it.\l"
	.string "Two of them say Manu and María.$"

GalacticHQ_2F_EventScript_PtSign7::
	msgbox GalacticHQ_2F_Text_PtSign7, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign7:
	.string "The dishes have been\n"
	.string "piling up for days.\l"
	.string "Somebody has washed only their own.$"

GalacticHQ_2F_EventScript_PtSign8::
	msgbox GalacticHQ_2F_Text_PtSign8, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign8:
	.string "An unmade bed. The alarm clock\n"
	.string "says five in the morning.$"

GalacticHQ_2F_EventScript_PtSign9::
	msgbox GalacticHQ_2F_Text_PtSign9, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign9:
	.string "A bed with a uniform folded on top.\n"
	.string "There's a letter of resignation\l"
	.string "in the pocket, unsigned.$"

GalacticHQ_2F_EventScript_PtSign10::
	msgbox GalacticHQ_2F_Text_PtSign10, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign10:
	.string "An empty bed. The name has\n"
	.string "been taken off the headboard.$"

GalacticHQ_2F_Text_JuanIntro:
	.string "Juan: I used to sleep in the street.\n"
	.string "Team Rocket gave me\l"
	.string "a roof and a trade.\p"
	.string "Tell me who else was going to do it,\n"
	.string "and I'll open the door for you.$"

GalacticHQ_2F_Text_JuanDefeat:
	.string "Go up. He'll listen to you.$"

GalacticHQ_2F_Text_JuanAfter:
	.string "Juan: It's the best thing about him,\n"
	.string "and what ought to worry you most.$"
