FloaromaMeadow_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FloaromaMeadow_OnTransition
	.byte 0

FloaromaMeadow_OnTransition:
	setflag FLAG_SINNOH_HIDE_MEADOW_GRUNTS
	goto_if_ne VAR_SINNOH_STORY, 21, FloaromaMeadow_OnTransitionEnd
	goto_if_set FLAG_SINNOH_KEY_WORKS_KEY, FloaromaMeadow_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_MEADOW_GRUNTS
FloaromaMeadow_OnTransitionEnd:
	end

FloaromaMeadow_EventScript_ManuAndMaria::
	lockall
	msgbox FloaromaMeadow_Text_MariaDoubts, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MEADOW_MARIA, Common_Movement_FacePlayer
	applymovement LOCALID_MEADOW_MANU, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FloaromaMeadow_Text_ManuIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_MANU, FloaromaMeadow_Text_ManuDefeat
	msgbox FloaromaMeadow_Text_MariaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_MARIA, FloaromaMeadow_Text_MariaDefeat
	msgbox FloaromaMeadow_Text_ManuLeaves, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MEADOW_MANU
	removeobject LOCALID_MEADOW_MARIA
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox FloaromaMeadow_Text_KeyOnGround, MSGBOX_DEFAULT
	sn_givekey FLAG_SINNOH_KEY_WORKS_KEY, Sinnoh_Text_KeyWorksKey
	closemessage
	applymovement LOCALID_MEADOW_HONEY_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FloaromaMeadow_Text_HoneyThanks, MSGBOX_DEFAULT
	giveitem ITEM_HONEY, 10
	msgbox FloaromaMeadow_Text_HoneyInfo, MSGBOX_DEFAULT
	releaseall
	end

FloaromaMeadow_EventScript_HoneyMan::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_HIDE_MEADOW_GRUNTS, FloaromaMeadow_EventScript_HoneyManNormal
	msgbox FloaromaMeadow_Text_HoneyHelp, MSGBOX_DEFAULT
	closemessage
	release
	goto FloaromaMeadow_EventScript_ManuAndMaria
FloaromaMeadow_EventScript_HoneyManNormal::
	msgbox FloaromaMeadow_Text_HoneyInfo, MSGBOX_DEFAULT
	release
	end

FloaromaMeadow_Text_HoneyInfo:
	.string "If you spread Honey on a\n"
	.string "tree that smells sweet,\l"
	.string "POKéMON will come. Not right away.\l"
	.string "Honey teaches you to wait.$"

FloaromaMeadow_Text_HoneyHelp:
	.string "Beekeeper: They want all of it,\n"
	.string "and they won't even tell me what for.$"

SN_HoneyTree_Text_Scent:
	.string "There is a sweet scent in the air…$"

SN_HoneyTree_Text_Ask:
	.string "Slather the bark with Honey?$"

SN_HoneyTree_Text_Done:
	.string "The bark was slathered with Honey.$"

SN_HoneyTree_Text_Wait:
	.string "The bark is slathered with Honey…$"

SN_HoneyTree_Text_Mon:
	.string "A wild {STR_VAR_1} appeared from the\n"
	.string "tree you slathered with Honey!$"

FloaromaMeadow_EventScript_SNHoneyTree::
	lock
	goto_if_ne VAR_SINNOH_HONEY_TREE, 16, FloaromaMeadow_EventScript_SNHoneyTree_Fresh
	special SinnohHoneyReady
	goto_if_eq VAR_RESULT, TRUE, FloaromaMeadow_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end
FloaromaMeadow_EventScript_SNHoneyTree_Battle:
	setvar VAR_SINNOH_HONEY_TREE, 0
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end
FloaromaMeadow_EventScript_SNHoneyTree_Fresh:
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, FloaromaMeadow_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FloaromaMeadow_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_SINNOH_HONEY_TREE, 16
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
FloaromaMeadow_EventScript_SNHoneyTree_End:
	release
	end

FloaromaMeadow_Text_MariaDoubts:
	.string "María: He says that honey\n"
	.string "is his whole year's work.\p"
	.string "Manu: And ours is to take it away from\n"
	.string "him. Don't think about it too much.\p"
	.string "María: That's the problem,\n"
	.string "Manu. We don't think about it.$"

FloaromaMeadow_Text_ManuIntro:
	.string "Manu: You again.\n"
	.string "In Jubilife there were four of\l"
	.string "us and it didn't go any better.\l"
	.string "Come on, let's get it over with.$"

FloaromaMeadow_Text_ManuDefeat:
	.string "And with half the people.\n"
	.string "We're getting worse.$"

FloaromaMeadow_Text_MariaIntro:
	.string "María: I have to try, too. If anyone\n"
	.string "asks, I want to be able to say I did.$"

FloaromaMeadow_Text_MariaDefeat:
	.string "Good. That's what I'll tell them, then.$"

FloaromaMeadow_Text_ManuLeaves:
	.string "Manu: Leave the jar,\n"
	.string "María. We're going.\p"
	.string "María: I'd already left it.$"

FloaromaMeadow_Text_KeyOnGround:
	.string "There's a key on the grass,\n"
	.string "right where they were standing.$"

FloaromaMeadow_Text_HoneyThanks:
	.string "Beekeeper: They had it in\n"
	.string "their hands and they left it.\l"
	.string "I don't know if that makes them\l"
	.string "any better. It saved my year.\p"
	.string "Take some with you.$"
