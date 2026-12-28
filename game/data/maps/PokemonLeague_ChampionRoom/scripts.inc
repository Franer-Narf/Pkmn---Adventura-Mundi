PokemonLeague_ChampionRoom_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_ChampionRoom_OnWarp
	.byte 0

PokemonLeague_ChampionRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_ChampionRoom_EventScript_PlayerTurnNorth
	.2byte 0

PokemonLeague_ChampionRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end
