PrivateIsland_Chalet1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PrivateIsland_Chalet1F_OnLoad
	.byte 0

PrivateIsland_Chalet1F_OnLoad:
	callnative PrivateIsland_ScrHasChalet
	goto_if_eq VAR_RESULT, FALSE, PrivateIsland_Chalet1F_End
	setmetatile 6, 1, METATILE_PrivateChalet_Door, FALSE
PrivateIsland_Chalet1F_End:
	end
