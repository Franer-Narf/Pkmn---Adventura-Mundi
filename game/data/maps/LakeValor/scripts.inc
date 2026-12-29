LakeValor_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeValor_OnTransition
	.byte 0

LakeValor_EventScript_Archie::
	msgbox LakeValor_Text_ArchieShore, MSGBOX_NPC
	end

LakeValor_EventScript_Aqua::
	msgbox LakeValor_Text_Aqua, MSGBOX_SIGN
	end

LakeValor_EventScript_Busy::
	msgbox LakeValor_Text_Busy, MSGBOX_SIGN
	end

LakeValor_EventScript_Caged::
	lock
	playmoncry SPECIES_CHIMCHAR, CRY_MODE_WEAK
	msgbox LakeValor_Text_Caged, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ The three grunts can still be walked past, so JUAN is the one who counts.
LakeValor_EventScript_Juan::
	lockall
	applymovement LOCALID_LAKE_VALOR_JUAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LakeValor_Text_JuanIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_JUAN_LAKE, LakeValor_Text_JuanDefeat
	setflag FLAG_SINNOH_LAKE_VALOR_DONE
	msgbox LakeValor_Text_JuanAfter, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAKE_VALOR_JUAN
	removeobject LOCALID_LAKE_VALOR_GRUNT_1
	removeobject LOCALID_LAKE_VALOR_GRUNT_2
	removeobject LOCALID_LAKE_VALOR_GRUNT_3
	removeobject LOCALID_LAKE_VALOR_ROCKET
	removeobject LOCALID_LAKE_VALOR_AQUA
	playse SE_UNLOCK
	waitse
	fadescreenswapbuffers FADE_FROM_BLACK
	playmoncry SPECIES_CHIMCHAR, CRY_MODE_NORMAL
	sn_walkto LOCALID_LAKE_VALOR_MON_1, 31, 3, SN_SPEED_FAST, 0, 0, 0
	sn_walkto LOCALID_LAKE_VALOR_MON_2, 32, 3, SN_SPEED_FAST, 0, 0, 1
	sn_walkto LOCALID_LAKE_VALOR_MON_3, 33, 3, SN_SPEED_FAST, 0, 0, 2
	waitmovement LOCALID_LAKE_VALOR_MON_1
	waitmovement LOCALID_LAKE_VALOR_MON_2
	waitmovement LOCALID_LAKE_VALOR_MON_3
	removeobject LOCALID_LAKE_VALOR_MON_1
	removeobject LOCALID_LAKE_VALOR_MON_2
	removeobject LOCALID_LAKE_VALOR_MON_3
	sn_walktoplayer LOCALID_LAKE_VALOR_ARCHIE, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_LAKE_VALOR_ARCHIE
	waitmovement 0
	msgbox LakeValor_Text_ArchieWinters, MSGBOX_DEFAULT
	call Sinnoh_EventScript_AfterLake
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAKE_VALOR_ARCHIE
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

LakeValor_EventScript_Grunt3::
	trainerbattle_single TRAINER_SINNOH_ROCKET_VALOR_3, LakeValor_Text_Grunt3Intro, LakeValor_Text_Grunt3Defeat
	msgbox LakeValor_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	end

LakeValor_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_ROCKET_VALOR_2, LakeValor_Text_Grunt2Intro, LakeValor_Text_Grunt2Defeat
	msgbox LakeValor_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

LakeValor_EventScript_Grunt1::
	trainerbattle_single TRAINER_SINNOH_ROCKET_VALOR_1, LakeValor_Text_Grunt1Intro, LakeValor_Text_Grunt1Defeat
	msgbox LakeValor_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	end

LakeValor_OnTransition:
	setflag FLAG_SINNOH_HIDE_VALOR_TEAM
	goto_if_ne VAR_SINNOH_STORY, 31, LakeValor_OnTransitionEnd
	goto_if_set FLAG_SINNOH_LAKE_VALOR_DONE, LakeValor_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_VALOR_TEAM
LakeValor_OnTransitionEnd:
	end

LakeValor_Text_ArchieShore:
	.string "Archie: We're holding the shore. Juan\n"
	.string "is at the far end, counting cages.$"

LakeValor_Text_Aqua:
	.string "Don't mind me. I've been waiting years\n"
	.string "to use this for something decent.$"

LakeValor_Text_Busy:
	.string "I'm busy losing. Come back later.$"

LakeValor_Text_Caged:
	.string "The Chimchar is inside a cage.\n"
	.string "It has stopped trying to open it.$"

LakeValor_Text_Grunt1Intro:
	.string "They told us it would be an\n"
	.string "hour's work. That was yesterday.$"

LakeValor_Text_Grunt1Defeat:
	.string "Now I really can go home.$"

LakeValor_Text_Grunt1Post:
	.string "Nobody has asked me whether\n"
	.string "I liked this job until today.\l"
	.string "Well, you haven't asked either.$"

LakeValor_Text_Grunt2Intro:
	.string "Don't look at the cages. I try not to.$"

LakeValor_Text_Grunt2Defeat:
	.string "I looked.$"

LakeValor_Text_Grunt2Post:
	.string "One of them offered me\n"
	.string "its tail to warm my hands.\l"
	.string "What am I supposed to do with that?$"

LakeValor_Text_Grunt3Intro:
	.string "Forty-one, forty-two…\n"
	.string "You've made me lose count!$"

LakeValor_Text_Grunt3Defeat:
	.string "Zero. That one is easy.$"

LakeValor_Text_Grunt3Post:
	.string "Juan counts them again at night.\n"
	.string "He says it's to be sure.\l"
	.string "I think he can't sleep.$"

LakeValor_Text_JuanIntro:
	.string "Juan: In the wild, one out of every\n"
	.string "three Chimchar doesn't reach its\l"
	.string "second winter. With us, they all would.\p"
	.string "Are you sure that you're\n"
	.string "the one protecting them?$"

LakeValor_Text_JuanDefeat:
	.string "You've won the battle,\n"
	.string "not the argument.$"

LakeValor_Text_JuanAfter:
	.string "Juan: I wish there were time for both.$"

LakeValor_Text_ArchieWinters:
	.string "Archie: What he said about the\n"
	.string "winters is true. Juan doesn't lie.\p"
	.string "He only keeps quiet about one thing:\n"
	.string "those cages don't\l"
	.string "open in spring either.$"
