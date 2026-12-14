PrivateIsland_Garden_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PrivateIsland_Garden_OnLoad
	.byte 0

PrivateIsland_Garden_OnLoad:
	callnative PrivateIsland_ScrDrawGardenRoof
	end
