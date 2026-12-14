PrivateIsland_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PrivateIsland_Exterior_OnLoad
	.byte 0

PrivateIsland_Exterior_OnLoad:
	callnative PrivateIsland_ScrDrawChalet
	end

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
