PokemonLeague_ChampionRoom_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_ChampionRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_ChampionRoom_OnFrame
	.byte 0

PokemonLeague_ChampionRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_ChampionRoom_EventScript_PlayerTurnNorth
	.2byte 0

PokemonLeague_ChampionRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_ChampionRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_ChampionRoom_EventScript_Cynthia
	.2byte 0

PokemonLeague_ChampionRoom_EventScript_Cynthia::
	lockall
	setvar VAR_TEMP_1, 1
	sn_walkto LOCALID_PLAYER, 6, 6, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	goto_if_set FLAG_SINNOH_CHAMPION, PokemonLeague_ChampionRoom_EventScript_CynthiaRematch
	msgbox PokemonLeague_ChampionRoom_Text_CynthiaGlad, MSGBOX_DEFAULT
	msgbox PokemonLeague_ChampionRoom_Text_CynthiaTruth, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_CYNTHIA, PokemonLeague_ChampionRoom_Text_CynthiaDefeat
	msgbox PokemonLeague_ChampionRoom_Text_CynthiaTitle, MSGBOX_DEFAULT
	goto PokemonLeague_ChampionRoom_EventScript_ToHallOfFame

PokemonLeague_ChampionRoom_EventScript_CynthiaRematch:
	msgbox PokemonLeague_ChampionRoom_Text_CynthiaRematch, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_CYNTHIA_REMATCH, PokemonLeague_ChampionRoom_Text_CynthiaRematchDefeat
PokemonLeague_ChampionRoom_EventScript_ToHallOfFame:
	msgbox PokemonLeague_ChampionRoom_Text_CynthiaCome, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	delay 30
	applymovement LOCALID_CHAMPION_CYNTHIA, PokemonLeague_ChampionRoom_Movement_CynthiaLeads
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionRoom_Movement_PlayerFollows
	waitmovement 0
	waitmovement LOCALID_CHAMPION_CYNTHIA
	warp MAP_POKEMON_LEAGUE_HALL_OF_FAME_ROOM, 7, 16
	waitstate
	releaseall
	end

PokemonLeague_ChampionRoom_Movement_CynthiaLeads:
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

PokemonLeague_ChampionRoom_Movement_PlayerFollows:
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

PokemonLeague_ChampionRoom_Text_CynthiaGlad:
	.string "Cynthia: When I first saw you and\n"
	.string "watched your team, I was very glad,\l"
	.string "and I hoped that you'd go far.\p"
	.string "It's a sure kind of joy\n"
	.string "to have you here now.$"

PokemonLeague_ChampionRoom_Text_CynthiaTruth:
	.string "The higher you climb,\n"
	.string "the fewer people tell you the truth.\l"
	.string "That's why I like battles.\p"
	.string "A battle doesn't know how to flatter.$"

PokemonLeague_ChampionRoom_Text_CynthiaDefeat:
	.string "It's been a long time since I had\n"
	.string "to think through every turn.$"

PokemonLeague_ChampionRoom_Text_CynthiaTitle:
	.string "Cynthia: A title weighs less\n"
	.string "when you know that you\l"
	.string "can leave it in good hands.$"

PokemonLeague_ChampionRoom_Text_CynthiaRematch:
	.string "Cynthia: You came back. Good.\n"
	.string "Last time you made me think, and I've\l"
	.string "had plenty of time to go on thinking.\p"
	.string "Don't be polite.$"

PokemonLeague_ChampionRoom_Text_CynthiaRematchDefeat:
	.string "I had an answer for everything you\n"
	.string "did last time. You did something else.$"

PokemonLeague_ChampionRoom_Text_CynthiaCome:
	.string "Come with me. There's a room\n"
	.string "that very few people know.$"
