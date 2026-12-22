PrivateIsland_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PrivateIsland_Exterior_OnLoad
	map_script MAP_SCRIPT_ON_DIVE_WARP, PrivateIsland_Exterior_OnDive
	.byte 0

PrivateIsland_Exterior_OnLoad:
	callnative PrivateIsland_ScrDrawChalet
	callnative PrivateIsland_ScrInitObjects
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

PrivateIsland_Exterior_EventScript_Sailor::
	lock
	faceplayer
	msgbox PrivateIsland_Exterior_Text_Return, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PrivateIsland_Exterior_EventScript_Stay
	closemessage
	removeobject LOCALID_PRIVATE_ISLAND_SAILOR
	hideplayer
	setvar VAR_0x8004, LOCALID_PRIVATE_ISLAND_FERRY
	call Common_EventScript_FerryDepart
	@ This service has one home port. It never uses the event islands' departure record.
	warp MAP_LILYCOVE_CITY_HARBOR, 8, 11
	waitstate
	release
	end

PrivateIsland_Exterior_EventScript_Stay:
	release
	end

PrivateIsland_Exterior_Text_Return:
	.string "Return to LILYCOVE CITY?$"
