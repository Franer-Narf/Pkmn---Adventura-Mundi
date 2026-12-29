ValleyWindworks_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ValleyWindworks_OnTransitionSN
	.byte 0

ValleyWindworks_EventScript_DoorGrunt::
	trainerbattle_single TRAINER_SINNOH_CHARLIE, ValleyWindworks_Text_DoorIntro, ValleyWindworks_Text_DoorDefeat, ValleyWindworks_EventScript_DoorGruntFlees
	msgbox ValleyWindworks_Text_DoorDefeat, MSGBOX_AUTOCLOSE
	end

ValleyWindworks_EventScript_DoorGruntFlees::
	msgbox ValleyWindworks_Text_DoorFlee, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WINDWORKS_DOOR_GRUNT, Common_Movement_WalkUp
	waitmovement 0
	playse SE_DOOR
	removeobject LOCALID_WINDWORKS_DOOR_GRUNT
	setflag FLAG_SINNOH_HIDE_WINDWORKS_DOOR_GRUNT
	call_if_set FLAG_SINNOH_KEY_WORKS_KEY, ValleyWindworks_EventScript_ArchieArrives
	release
	end

ValleyWindworks_EventScript_ArchieArrives:
	setobjectxyperm LOCALID_WINDWORKS_ARCHIE, 13, 81
	clearflag FLAG_SINNOH_HIDE_WINDWORKS_ARCHIE
	addobject LOCALID_WINDWORKS_ARCHIE
	sn_walkto LOCALID_WINDWORKS_ARCHIE, 22, 81, SN_SPEED_FAST, DIR_WEST
	waitmovement 0
	return

ValleyWindworks_EventScript_PlaceArchie:
	goto_if_unset FLAG_SINNOH_KEY_WORKS_KEY, ValleyWindworks_EventScript_PlaceArchieEnd
	goto_if_set FLAG_SINNOH_WW_DOOR_GRUNT_DONE, ValleyWindworks_EventScript_PlaceArchieEnd
	goto_if_unset FLAG_SINNOH_HIDE_WINDWORKS_DOOR_GRUNT, ValleyWindworks_EventScript_PlaceArchieEnd
	clearflag FLAG_SINNOH_HIDE_WINDWORKS_ARCHIE
ValleyWindworks_EventScript_PlaceArchieEnd:
	return

ValleyWindworks_EventScript_Archie::
	msgbox ValleyWindworks_Text_ArchieWaits, MSGBOX_NPC
	end

@ The other WORKS KEY is in FLOAROMA MEADOW.
ValleyWindworks_EventScript_Door::
	lockall
	goto_if_unset FLAG_SINNOH_HIDE_WINDWORKS_DOOR_GRUNT, ValleyWindworks_EventScript_DoorEnd
	goto_if_set FLAG_SINNOH_KEY_WORKS_KEY, ValleyWindworks_EventScript_OpenDoor
	msgbox ValleyWindworks_Text_Locked, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
ValleyWindworks_EventScript_DoorEnd:
	releaseall
	end

ValleyWindworks_EventScript_OpenDoor:
	goto_if_set FLAG_SINNOH_WW_DOOR_GRUNT_DONE, ValleyWindworks_EventScript_DoorEnd
	applymovement LOCALID_WINDWORKS_ARCHIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox ValleyWindworks_Text_ArchieSeaLevel, MSGBOX_DEFAULT
	msgbox ValleyWindworks_Text_Unlock, MSGBOX_DEFAULT
	closemessage
	opendoor 21, 79
	waitdooranim
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	warp MAP_VALLEY_WINDOWORKS_INDOOR, 10, 14
	waitstate
	releaseall
	end

ValleyWindworks_Text_DoorIntro:
	.string "Grunt: The Windworks is under\n"
	.string "new management. Visits are over.$"

ValleyWindworks_Text_DoorDefeat:
	.string "They told me nobody would come.$"

ValleyWindworks_Text_DoorFlee:
	.string "Grunt: Fine, you win. But I have the\n"
	.string "key, and the door locks from inside.\p"
	.string "The other one is with my two\n"
	.string "companions in the meadow. I probably\l"
	.string "shouldn't have told you that.$"

ValleyWindworks_Text_Locked:
	.string "It's locked from inside.$"

ValleyWindworks_EventScript_Sign1::
	msgbox ValleyWindworks_Text_Sign1, MSGBOX_SIGN
	end

ValleyWindworks_Text_Sign1:
	.string "VALLEY WINDWORKS$"

ValleyWindworks_OnTransitionSN:
	call ValleyWindworks_EventScript_SNVis_DRIFLOON
	setflag FLAG_SINNOH_HIDE_WINDWORKS_ARCHIE
	call_if_eq VAR_SINNOH_STORY, 21, ValleyWindworks_EventScript_PlaceArchie
	end

ValleyWindworks_EventScript_SNVis_DRIFLOON:
	setflag FLAG_SINNOH_HIDE_DRIFLOON
	goto_if_lt VAR_SINNOH_STORY, 22, ValleyWindworks_EventScript_SNVis_DRIFLOON_End
	goto_if_set FLAG_SINNOH_DONE_DRIFLOON, ValleyWindworks_EventScript_SNVis_DRIFLOON_End
	clearflag FLAG_SINNOH_HIDE_DRIFLOON
ValleyWindworks_EventScript_SNVis_DRIFLOON_End:
	return

ValleyWindworks_EventScript_SNDRIFLOON::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DRIFLOON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_DRIFLOON, 22
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, ValleyWindworks_EventScript_SNDRIFLOON_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, ValleyWindworks_EventScript_SNDRIFLOON_Ran
	setflag FLAG_SINNOH_DONE_DRIFLOON
	setflag FLAG_SINNOH_HIDE_DRIFLOON
	goto Common_EventScript_RemoveStaticPokemon
	end

ValleyWindworks_EventScript_SNDRIFLOON_Ran:
	setvar VAR_0x8004, SPECIES_DRIFLOON
	goto Common_EventScript_LegendaryFlewAway
	end

ValleyWindworks_EventScript_SNHoneyTree::
	lock
	goto_if_ne VAR_SINNOH_HONEY_TREE, 17, ValleyWindworks_EventScript_SNHoneyTree_Fresh
	special SinnohHoneyReady
	goto_if_eq VAR_RESULT, TRUE, ValleyWindworks_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end
ValleyWindworks_EventScript_SNHoneyTree_Battle:
	setvar VAR_SINNOH_HONEY_TREE, 0
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end
ValleyWindworks_EventScript_SNHoneyTree_Fresh:
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, ValleyWindworks_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ValleyWindworks_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_SINNOH_HONEY_TREE, 17
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
ValleyWindworks_EventScript_SNHoneyTree_End:
	release
	end

ValleyWindworks_Text_ArchieWaits:
	.string "Archie: Whenever you say.\n"
	.string "I'll go in with you.$"

ValleyWindworks_Text_ArchieSeaLevel:
	.string "Archie: I once wanted to raise the\n"
	.string "level of the sea, and I believed\l"
	.string "I was doing the world a favor.\p"
	.string "I'm telling you so you won't\n"
	.string "expect to find people in\l"
	.string "there who think they're bad.$"

ValleyWindworks_Text_Unlock:
	.string "{PLAYER} opened the\n"
	.string "door with the Works Key.$"
