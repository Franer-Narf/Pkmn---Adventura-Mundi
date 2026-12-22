PrivateIsland_Underwater_MapScripts::
	map_script MAP_SCRIPT_ON_DIVE_WARP, PrivateIsland_Underwater_OnDive
	.byte 0

@ The west clearing rises to the waterfall lake and the east one to the inner shore.
PrivateIsland_Underwater_OnDive:
	getplayerxy VAR_0x8004, VAR_0x8005
	setdivewarp MAP_PRIVATE_ISLAND_EXTERIOR, 19, 32
	goto_if_lt VAR_0x8004, 12, PrivateIsland_Underwater_OnDive_End
	setdivewarp MAP_PRIVATE_ISLAND_EXTERIOR, 25, 22
PrivateIsland_Underwater_OnDive_End:
	end
