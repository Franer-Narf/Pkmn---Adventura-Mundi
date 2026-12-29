VeilstoneCity_GalacticWarehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VeilstoneCity_GalacticWarehouse_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VeilstoneCity_GalacticWarehouse_OnFrame
	.byte 0

VeilstoneCity_GalacticWarehouse_OnTransition:
	setflag FLAG_SINNOH_HIDE_WAREHOUSE_TEAM
	setflag FLAG_SINNOH_HIDE_WH_IN_LOOKER
	goto_if_set FLAG_SINNOH_VEIL_WAREHOUSE_DONE, VeilstoneCity_GalacticWarehouse_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_WAREHOUSE_TEAM
	setvar VAR_TEMP_1, 1
VeilstoneCity_GalacticWarehouse_OnTransitionEnd:
	end

VeilstoneCity_GalacticWarehouse_OnFrame:
	map_script_2 VAR_TEMP_E, 1, SinnohSites_EventScript_Arrive
	map_script_2 VAR_TEMP_1, 1, VeilstoneCity_GalacticWarehouse_EventScript_Juan
	.2byte 0

VeilstoneCity_GalacticWarehouse_EventScript_Juan::
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto LOCALID_WAREHOUSE_LEON, 8, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	sn_walkto LOCALID_WAREHOUSE_MAYA, 10, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 9, 7, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox VeilstoneCity_GalacticWarehouse_Text_JuanIntro, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_Text_LeonAnswer, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_JUAN, VeilstoneCity_GalacticWarehouse_Text_JuanDefeat
	setflag FLAG_SINNOH_VEIL_WAREHOUSE_DONE
	sn_walkto LOCALID_WAREHOUSE_JUAN, 14, 3, SN_SPEED_FAST, DIR_NORTH
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_WAREHOUSE_JUAN
	msgbox VeilstoneCity_GalacticWarehouse_Text_MayaAntenna, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SINNOH_HIDE_WH_IN_LOOKER
	playse SE_M_STRENGTH
	delay 30
	addobject LOCALID_WAREHOUSE_DIEGO
	applymovement LOCALID_WAREHOUSE_DIEGO, VeilstoneCity_GalacticWarehouse_Movement_JumpOut
	waitmovement 0
	sn_walktoplayer LOCALID_WAREHOUSE_DIEGO, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_WAREHOUSE_DIEGO
	waitmovement 0
	msgbox VeilstoneCity_GalacticWarehouse_Text_DiegoBox, MSGBOX_DEFAULT
	giveitem ITEM_TM68
	msgbox VeilstoneCity_GalacticWarehouse_Text_DiegoTM, MSGBOX_DEFAULT
	msgbox VeilstoneCity_GalacticWarehouse_Text_MayaThanks, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_WAREHOUSE_LEON
	removeobject LOCALID_WAREHOUSE_MAYA
	removeobject LOCALID_WAREHOUSE_DIEGO
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

VeilstoneCity_GalacticWarehouse_EventScript_Diego::
	msgbox VeilstoneCity_GalacticWarehouse_Text_DiegoTM, MSGBOX_NPC
	end

VeilstoneCity_GalacticWarehouse_Movement_JumpOut:
	jump_down
	step_end

VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor::
	goto_if_set FLAG_SINNOH_KEY_GALACTIC_KEY, VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End
	lockall
	msgbox VeilstoneCity_GalacticWarehouse_Text_BackDoorLocked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End:
	end

VeilstoneCity_GalacticWarehouse_Text_BackDoorLocked:
	.string "The door is locked. It needs a key.$"

VeilstoneCity_GalacticWarehouse_Text_JuanIntro:
	.string "Juan: Let's talk calmly.\n"
	.string "You locate Pokémon to study them.\l"
	.string "We do it to make them useful.\l"
	.string "The method is the same.\p"
	.string "Are we so different?$"

VeilstoneCity_GalacticWarehouse_Text_LeonAnswer:
	.string "Lucas: We let ours leave.$"

VeilstoneCity_GalacticWarehouse_Text_JuanDefeat:
	.string "We were nine pieces short.\n"
	.string "Now it's eleven. Do you know\l"
	.string "how much paperwork that is?$"

VeilstoneCity_GalacticWarehouse_Text_MayaAntenna:
	.string "Dawn: Here's my suitcase.\n"
	.string "And look at these crates.\l"
	.string "They're the pieces of an antenna.\p"
	.string "Nobody builds something this\n"
	.string "tall to call one Pokémon.\l"
	.string "This is meant to call them all.$"

VeilstoneCity_GalacticWarehouse_Text_DiegoBox:
	.string "Looker: I've spent two days in that\n"
	.string "crate gathering evidence. It took\l"
	.string "you twelve minutes to do my job.\p"
	.string "I'd rather it didn't\n"
	.string "appear in the report.$"

VeilstoneCity_GalacticWarehouse_Text_DiegoTM:
	.string "Looker: It was in the crate with me.\n"
	.string "It isn't in any inventory,\l"
	.string "so I have nobody to give it back to.$"

VeilstoneCity_GalacticWarehouse_Text_MayaThanks:
	.string "Dawn: Thank you, {PLAYER}. We'll take\n"
	.string "the equipment to the professor\l"
	.string "and tell him about the antenna.\p"
	.string "Lucas: We'll use the\n"
	.string "first exit I counted.$"
