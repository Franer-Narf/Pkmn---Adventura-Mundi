LakeVerity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeVerity_OnTransition
	.byte 0

LakeVerity_EventScript_Caged::
	lock
	playmoncry SPECIES_TURTWIG, CRY_MODE_WEAK
	msgbox LakeVerity_Text_Caged, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ LUCAS and DAWN hold the last cage.
LakeVerity_EventScript_Sara::
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 44, 29, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox LakeVerity_Text_MayaTwoLeft, MSGBOX_DEFAULT
	msgbox LakeVerity_Text_LeonHalfHour, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAKE_VERITY_SARA, Common_Movement_FaceDown
	waitmovement 0
	msgbox LakeVerity_Text_SaraIntro, MSGBOX_DEFAULT
	msgbox LakeVerity_Text_LeonDifference, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_SARA_LAKE, LakeVerity_Text_SaraDefeat
	setflag FLAG_SINNOH_LAKE_VERITY_DONE
	msgbox LakeVerity_Text_SaraSarcasm, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAKE_VERITY_SARA
	removeobject LOCALID_LAKE_VERITY_GRUNT_1
	removeobject LOCALID_LAKE_VERITY_GRUNT_2
	removeobject LOCALID_LAKE_VERITY_GRUNT_3
	removeobject LOCALID_LAKE_VERITY_GRUNT_4
	playse SE_UNLOCK
	waitse
	fadescreenswapbuffers FADE_FROM_BLACK
	playmoncry SPECIES_TURTWIG, CRY_MODE_NORMAL
	sn_walkto LOCALID_LAKE_VERITY_MON_1, 47, 29, SN_SPEED_NORMAL, 0, 0, 0
	sn_walkto LOCALID_LAKE_VERITY_MON_2, 47, 30, SN_SPEED_NORMAL, 0, 0, 1
	sn_walkto LOCALID_LAKE_VERITY_MON_3, 47, 28, SN_SPEED_NORMAL, 0, 0, 2
	waitmovement LOCALID_LAKE_VERITY_MON_1
	waitmovement LOCALID_LAKE_VERITY_MON_2
	waitmovement LOCALID_LAKE_VERITY_MON_3
	removeobject LOCALID_LAKE_VERITY_MON_1
	removeobject LOCALID_LAKE_VERITY_MON_2
	removeobject LOCALID_LAKE_VERITY_MON_3
	sn_walktoplayer LOCALID_LAKE_VERITY_MAYA, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_LAKE_VERITY_MAYA
	waitmovement 0
	call_if_unset FLAG_SINNOH_LAKE_ACUITY_DONE, LakeVerity_EventScript_MayaGoOn
	call_if_set FLAG_SINNOH_LAKE_ACUITY_DONE, LakeVerity_EventScript_MayaBarryCalled
	call Sinnoh_EventScript_AfterLake
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAKE_VERITY_LEON
	removeobject LOCALID_LAKE_VERITY_MAYA
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

LakeVerity_EventScript_MayaGoOn:
	msgbox LakeVerity_Text_MayaGoOn, MSGBOX_DEFAULT
	return

LakeVerity_EventScript_MayaBarryCalled:
	msgbox LakeVerity_Text_MayaBarryCalled, MSGBOX_DEFAULT
	return

LakeVerity_EventScript_Grunt4::
	trainerbattle_single TRAINER_SINNOH_ROCKET_VERITY_4, LakeVerity_Text_Grunt4Intro, LakeVerity_Text_Grunt4Defeat
	msgbox LakeVerity_Text_Grunt4Post, MSGBOX_AUTOCLOSE
	end

LakeVerity_EventScript_Grunt3::
	trainerbattle_single TRAINER_SINNOH_ROCKET_VERITY_3, LakeVerity_Text_Grunt3Intro, LakeVerity_Text_Grunt3Defeat
	msgbox LakeVerity_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	end

LakeVerity_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_ROCKET_VERITY_2, LakeVerity_Text_Grunt2Intro, LakeVerity_Text_Grunt2Defeat
	msgbox LakeVerity_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

LakeVerity_EventScript_Grunt1::
	trainerbattle_single TRAINER_SINNOH_ROCKET_VERITY_1, LakeVerity_Text_Grunt1Intro, LakeVerity_Text_Grunt1Defeat
	msgbox LakeVerity_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	end

LakeVerity_OnTransition:
	setflag FLAG_SINNOH_HIDE_VERITY_TEAM
	goto_if_ne VAR_SINNOH_STORY, 31, LakeVerity_OnTransitionEnd
	goto_if_set FLAG_SINNOH_LAKE_VERITY_DONE, LakeVerity_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_VERITY_TEAM
	setvar VAR_TEMP_1, 1
LakeVerity_OnTransitionEnd:
	end

LakeVerity_Text_Caged:
	.string "The Turtwig is looking at\n"
	.string "the lake through the bars.$"

LakeVerity_Text_Grunt1Intro:
	.string "Two kids have been holding\n"
	.string "out up there since dawn.\l"
	.string "Aren't you all tired of this?$"

LakeVerity_Text_Grunt1Defeat:
	.string "I am.$"

LakeVerity_Text_Grunt1Post:
	.string "Go up. The boy apologized before\n"
	.string "he beat me. It's the first\l"
	.string "time that has happened to me.$"

LakeVerity_Text_Grunt2Intro:
	.string "I grew up near this lake.\n"
	.string "Don't say anything.$"

LakeVerity_Text_Grunt2Defeat:
	.string "I asked you not to say anything.$"

LakeVerity_Text_Grunt2Post:
	.string "My sister had a Turtwig.\n"
	.string "It used to sleep under the window.\l"
	.string "I'd forgotten about the window.$"

LakeVerity_Text_Grunt3Intro:
	.string "Orders are orders.\n"
	.string "It's very restful, you should try it.$"

LakeVerity_Text_Grunt3Defeat:
	.string "And now what do I do?\n"
	.string "Nobody gave me an order for this.$"

LakeVerity_Text_Grunt3Post:
	.string "I've been standing here for a while\n"
	.string "deciding something for myself.\l"
	.string "It's slower than I remembered.$"

LakeVerity_Text_Grunt4Intro:
	.string "Sara is in a good mood. You don't\n"
	.string "want to be there when it wears off.$"

LakeVerity_Text_Grunt4Defeat:
	.string "It's about to wear off.$"

LakeVerity_Text_Grunt4Post:
	.string "She laughs at everything.\n"
	.string "I've never been able to find\l"
	.string "out what she finds funny.$"

LakeVerity_Text_MayaTwoLeft:
	.string "Dawn: We have two Pokémon left\n"
	.string "standing. One of mine and one of his.$"

LakeVerity_Text_LeonHalfHour:
	.string "Lucas: I worked out how long we could\n"
	.string "hold on. We're half an hour past it.$"

LakeVerity_Text_SaraIntro:
	.string "Sara: If you catch one of these\n"
	.string "tomorrow, you'll call it friendship.\l"
	.string "I catch it today,\l"
	.string "and they call it theft. That's funny.$"

LakeVerity_Text_LeonDifference:
	.string "Lucas: You don't care whether\n"
	.string "they want to go back.\l"
	.string "That's the difference.$"

LakeVerity_Text_SaraDefeat:
	.string "I'm going to miss you when\n"
	.string "we're the ones in charge.$"

LakeVerity_Text_SaraSarcasm:
	.string "Sara: That was sarcasm. I wouldn't\n"
	.string "want you getting your hopes up.$"

LakeVerity_Text_MayaGoOn:
	.string "Dawn: Barry isn't answering,\n"
	.string "and we can't take another step.\l"
	.string "You go. I'm asking you, please.$"

LakeVerity_Text_MayaBarryCalled:
	.string "Dawn: Barry has called. He says he's\n"
	.string "fine. He took a long time to say it.\p"
	.string "Thank you for going to him first.$"
