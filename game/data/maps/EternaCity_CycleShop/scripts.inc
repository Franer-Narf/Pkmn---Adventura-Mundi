EternaCity_CycleShop_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaCity_CycleShop_OnTransition
	.byte 0

EternaCity_CycleShop_OnTransition:
	setflag FLAG_SINNOH_HIDE_CYCLE_SHOP_OWNER
	call_if_ge VAR_SINNOH_STORY, 28, EternaCity_CycleShop_EventScript_PlaceOwner
	end

EternaCity_CycleShop_EventScript_PlaceOwner:
	clearflag FLAG_SINNOH_HIDE_CYCLE_SHOP_OWNER
	return

EternaCity_CycleShop_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_ge VAR_SINNOH_STORY, 28, EternaCity_CycleShop_EventScript_PtNpc1After
	msgbox EternaCity_CycleShop_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_EventScript_PtNpc1After:
	msgbox EternaCity_CycleShop_Text_PtNpc1After, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_EventScript_Clerk::
	goto_if_ge VAR_SINNOH_STORY, 28, EternaCity_CycleShop_EventScript_ClerkAfter
	msgbox EternaCity_CycleShop_Text_Clerk, MSGBOX_NPC
	end

EternaCity_CycleShop_EventScript_ClerkAfter::
	msgbox EternaCity_CycleShop_Text_ClerkAfter, MSGBOX_NPC
	end

EternaCity_CycleShop_Text_ClerkAfter:
	.string "The boss came back with his Clefairy\n"
	.string "and didn't say a word all morning.\l"
	.string "Then he raised my wages.$"

EternaCity_CycleShop_Text_Clerk:
	.string "We're closed. The boss went to talk\n"
	.string "to the people in that building about\l"
	.string "the rent, and he hasn't come back.\p"
	.string "I keep dusting the bikes.\n"
	.string "It's all I can think of to do.$"

EternaCity_CycleShop_Text_PtNpc1:
	.string "The owner went to the Team Rocket\n"
	.string "building with a folder under his arm.\l"
	.string "He was sure they'd\l"
	.string "come to an agreement.$"

EternaCity_CycleShop_EventScript_Owner::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RECEIVED_BICYCLE, EternaCity_CycleShop_EventScript_OwnerManual
	msgbox EternaCity_CycleShop_Text_OwnerThanks, MSGBOX_DEFAULT
	givekeyitem ITEM_BICYCLE
	setflag FLAG_SINNOH_RECEIVED_BICYCLE
	msgbox EternaCity_CycleShop_Text_OwnerManual, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_EventScript_OwnerManual::
	msgbox EternaCity_CycleShop_Text_OwnerManual, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_EventScript_Clefairy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox EternaCity_CycleShop_Text_Clefairy, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EternaCity_CycleShop_Text_OwnerThanks:
	.string "Owner: They asked me for the shop,\n"
	.string "and I bargained. They asked me for my\l"
	.string "Clefairy, and I stopped bargaining.\p"
	.string "Take a Bicycle. Today I wouldn't\n"
	.string "know how to put a price on anything.$"

EternaCity_CycleShop_Text_OwnerManual:
	.string "Let me give you a tip\n"
	.string "about your new Bicycle.\p"
	.string "Practise turning and stopping\n"
	.string "before you set off down Cycling\l"
	.string "Road. Take it easy on the bends.\p"
	.string "Start slowly and work up to full\n"
	.string "speed. You'll be flying in no time!$"

EternaCity_CycleShop_Text_Clefairy:
	.string "CLEFAIRY: Pip piih!$"

EternaCity_CycleShop_Text_PtNpc1After:
	.string "The owner is back.\n"
	.string "He didn't bring the folder.$"
