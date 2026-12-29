PrivateIsland_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PrivateIsland_Exterior_OnLoad
	map_script MAP_SCRIPT_ON_DIVE_WARP, PrivateIsland_Exterior_OnDive
	.byte 0

PrivateIsland_Exterior_OnLoad:
	callnative PrivateIsland_ScrDrawChalet
	callnative PrivateIsland_ScrInitObjects
	setflag FLAG_ADVENTURA_PRIVATE_ISLAND_VISITED
	end

@ The waterfall lake is south of the inner shore.
PrivateIsland_Exterior_OnDive:
	getplayerxy VAR_0x8004, VAR_0x8005
	setdivewarp MAP_PRIVATE_ISLAND_UNDERWATER, 6, 12
	goto_if_gt VAR_0x8005, 27, PrivateIsland_Exterior_OnDive_End
	setdivewarp MAP_PRIVATE_ISLAND_UNDERWATER, 17, 3
PrivateIsland_Exterior_OnDive_End:
	end

PrivateIsland_Exterior_EventScript_Jirachi::
	lockall
	specialvar VAR_RESULT, CountPartyNonEggMons
	goto_if_eq VAR_RESULT, 0, EventScript_NoMonsForWildBattle
	callnative PrivateIsland_ScrStartJirachiAttempt
	goto_if_eq VAR_RESULT, FALSE, PrivateIsland_Exterior_EventScript_HideJirachi
	faceplayer
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_JIRACHI, 50
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, PrivateIsland_Exterior_EventScript_HideJirachi
	setflag FLAG_ADVENTURA_CAUGHT_JIRACHI

PrivateIsland_Exterior_EventScript_HideJirachi:
	setflag FLAG_HIDE_PRIVATE_ISLAND_JIRACHI
	removeobject LOCALID_PRIVATE_ISLAND_JIRACHI
	releaseall
	end

@ The ledge in the caverns has no way back up. Without a Pokémon that can use Cut, the cave side
@ of the tree still opens, so that nobody is trapped.
PrivateIsland_Exterior_EventScript_CutTree::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8005, 25, EventScript_CutTree
	checkfieldmove FIELD_MOVE_CUT, TRUE
	goto_if_ne VAR_RESULT, PARTY_SIZE, EventScript_CutTree
	msgbox PrivateIsland_Exterior_Text_PushTree, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, FALSE @ no follower takes part
	goto EventScript_CutTreeDown

PrivateIsland_Exterior_Text_PushTree:
	.string "The trunk is hollow on this side.\n"
	.string "It gives way with a push!$"

@ The boat is the player's own, so there is no scene and nobody to talk to: only the list of ports.
@ LOCALID_PRIVATE_ISLAND_SAILOR and LOCALID_PRIVATE_ISLAND_FERRY stay hidden in the map. They keep
@ the numbers of the objects after them, which saves and the obstacle table use.
PrivateIsland_Exterior_EventScript_Boat::
	lockall
	goto PrivateIsland_Exterior_EventScript_ChoosePort

@ Between the buoys. VAR_TEMP_3 = 1 after an answer, so that it asks only once until the player leaves.
PrivateIsland_Exterior_EventScript_SeaExit::
	lockall
	setvar VAR_TEMP_3, 1
	msgbox PrivateIsland_Exterior_Text_LeaveBySea, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PrivateIsland_Exterior_EventScript_ChoosePort
	goto PrivateIsland_Exterior_EventScript_Stay

PrivateIsland_Exterior_EventScript_LeaveSeaExit::
	setvar VAR_TEMP_3, 0
	end

PrivateIsland_Exterior_EventScript_ChoosePort:
	message PrivateIsland_Exterior_Text_WhereTo
	waitmessage
	dynmultipush PrivateIsland_Exterior_Text_Lilycove, PRIVATE_ISLAND_PORT_LILYCOVE
	setvar VAR_0x8004, PRIVATE_ISLAND_PORT_SLATEPORT
	callnative PrivateIsland_ScrIsPortOpen
	call_if_eq VAR_RESULT, TRUE, PrivateIsland_Exterior_EventScript_AddSlateport
	setvar VAR_0x8004, PRIVATE_ISLAND_PORT_VERMILION
	callnative PrivateIsland_ScrIsPortOpen
	call_if_eq VAR_RESULT, TRUE, PrivateIsland_Exterior_EventScript_AddVermilion
	setvar VAR_0x8004, PRIVATE_ISLAND_PORT_OLIVINE
	callnative PrivateIsland_ScrIsPortOpen
	call_if_eq VAR_RESULT, TRUE, PrivateIsland_Exterior_EventScript_AddOlivine
	dynmultipush gText_Exit, PRIVATE_ISLAND_PORTS_COUNT
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8009, VAR_RESULT
	goto_if_ge VAR_0x8009, PRIVATE_ISLAND_PORTS_COUNT, PrivateIsland_Exterior_EventScript_Stay @ Exit or the B Button
	callnative RegionalTravel_ScrCaptureDeparture
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RegionalDepartureRefused
	closemessage
	switch VAR_0x8009
	case PRIVATE_ISLAND_PORT_SLATEPORT, PrivateIsland_Exterior_EventScript_GoToSlateport
	case PRIVATE_ISLAND_PORT_VERMILION, PrivateIsland_Exterior_EventScript_GoToVermilion
	case PRIVATE_ISLAND_PORT_OLIVINE, PrivateIsland_Exterior_EventScript_GoToOlivine
	warp MAP_LILYCOVE_CITY_HARBOR, 8, 11 @ Claims HOENN by itself.
	waitstate
	releaseall
	end

PrivateIsland_Exterior_EventScript_AddSlateport:
	dynmultipush PrivateIsland_Exterior_Text_Slateport, PRIVATE_ISLAND_PORT_SLATEPORT
	return

PrivateIsland_Exterior_EventScript_AddVermilion:
	dynmultipush PrivateIsland_Exterior_Text_Vermilion, PRIVATE_ISLAND_PORT_VERMILION
	return

PrivateIsland_Exterior_EventScript_AddOlivine:
	dynmultipush PrivateIsland_Exterior_Text_Olivine, PRIVATE_ISLAND_PORT_OLIVINE
	return

@ Like every cross-region arrival, each port claims its region first and its own respawn after it.
PrivateIsland_Exterior_EventScript_GoToSlateport:
	setvar VAR_RESULT, 2 @ 2 = REGION_HOENN
	callnative RegionHub_ScrSetCurrentRegion
	setrespawn HEAL_LOCATION_SLATEPORT_CITY
	warp MAP_SLATEPORT_CITY_HARBOR, 8, 11
	waitstate
	releaseall
	end

PrivateIsland_Exterior_EventScript_GoToVermilion:
	setvar VAR_RESULT, 0 @ 0 = REGION_KANTO
	callnative RegionHub_ScrSetCurrentRegion
	setrespawn HEAL_LOCATION_VERMILION_CITY
	warp MAP_VERMILION_CITY_PORT_INSIDE, 8, 16
	waitstate
	releaseall
	end

PrivateIsland_Exterior_EventScript_GoToOlivine:
	setvar VAR_RESULT, 1 @ 1 = REGION_JOHTO
	callnative RegionHub_ScrSetCurrentRegion
	setrespawn HEAL_LOCATION_OLIVINE_CITY
	warp MAP_OLIVINE_CITY_PORT_INSIDE, 8, 16
	waitstate
	releaseall
	end

PrivateIsland_Exterior_EventScript_Stay:
	closemessage
	releaseall
	end

PrivateIsland_Exterior_Text_WhereTo:
	.string "Where would you like to sail?$"

PrivateIsland_Exterior_Text_LeaveBySea:
	.string "The open sea starts here.\n"
	.string "Would you like to leave Regio?$"

PrivateIsland_Exterior_Text_Lilycove::
	.string "LILYCOVE CITY$"

PrivateIsland_Exterior_Text_Slateport::
	.string "SLATEPORT CITY$"

PrivateIsland_Exterior_Text_Vermilion:
	.string "VERMILION CITY$"

PrivateIsland_Exterior_Text_Olivine:
	.string "OLIVINE CITY$"
