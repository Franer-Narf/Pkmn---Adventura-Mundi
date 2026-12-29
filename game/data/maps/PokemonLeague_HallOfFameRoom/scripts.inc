PokemonLeague_HallOfFameRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonLeague_HallOfFameRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_HallOfFameRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_HallOfFameRoom_OnFrame
	.byte 0

PokemonLeague_HallOfFameRoom_OnTransition:
	setflag FLAG_SINNOH_HIDE_HOF_ROWAN
	end

PokemonLeague_HallOfFameRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_HallOfFameRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_HallOfFameRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_HallOfFameRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_HallOfFameRoom_EventScript_EnterHallOfFame
	.2byte 0

PokemonLeague_HallOfFameRoom_EventScript_EnterHallOfFame::
	lockall
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_HALL_CYNTHIA, PokemonLeague_HallOfFameRoom_Movement_WalkUp6
	applymovement LOCALID_PLAYER, PokemonLeague_HallOfFameRoom_Movement_WalkUp6
	waitmovement 0
	waitmovement LOCALID_HALL_CYNTHIA
	goto_if_set FLAG_SINNOH_CHAMPION, PokemonLeague_HallOfFameRoom_EventScript_Record
	clearflag FLAG_SINNOH_HIDE_HOF_ROWAN
	addobject LOCALID_HALL_ROWAN
	sn_walkto LOCALID_HALL_ROWAN, 8, 10, SN_SPEED_NORMAL, DIR_WEST, 0, 0
	waitmovement LOCALID_HALL_ROWAN
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	callnative RivalVariant_ScrGet
	call_if_eq VAR_RESULT, RIVAL_VARIANT_FRANER, PokemonLeague_HallOfFameRoom_EventScript_RowanMayor
	call_if_ne VAR_RESULT, RIVAL_VARIANT_FRANER, PokemonLeague_HallOfFameRoom_EventScript_RowanBirch
	msgbox PokemonLeague_HallOfFameRoom_Text_RowanQuestion, MSGBOX_DEFAULT
	msgbox PokemonLeague_HallOfFameRoom_Text_RowanInvitation, MSGBOX_DEFAULT
	closemessage
PokemonLeague_HallOfFameRoom_EventScript_Record:
	applymovement LOCALID_HALL_CYNTHIA, PokemonLeague_HallOfFameRoom_Movement_WalkUp5
	applymovement LOCALID_PLAYER, PokemonLeague_HallOfFameRoom_Movement_WalkUp5
	waitmovement 0
	waitmovement LOCALID_HALL_CYNTHIA
	msgbox PokemonLeague_HallOfFameRoom_Text_CynthiaRecord, MSGBOX_DEFAULT
	closemessage
	delay 20
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD
	delay 40
	call PokemonLeague_HallOfFameRoom_EventScript_SetChampion
	setrespawn HEAL_LOCATION_SANDGEM_TOWN
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	waitstate
	releaseall
	end

@ To a girl named Ari, PROF. BIRCH is the mayor of the forest.
PokemonLeague_HallOfFameRoom_EventScript_RowanMayor:
	msgbox PokemonLeague_HallOfFameRoom_Text_RowanMayor, MSGBOX_DEFAULT
	return

PokemonLeague_HallOfFameRoom_EventScript_RowanBirch:
	msgbox PokemonLeague_HallOfFameRoom_Text_RowanBirch, MSGBOX_DEFAULT
	return

@ The party in the Fight Area waits for the first win.
PokemonLeague_HallOfFameRoom_EventScript_SetChampion:
	call_if_lt VAR_SINNOH_STORY, 34, PokemonLeague_HallOfFameRoom_EventScript_PartyAwaits
	setflag FLAG_SINNOH_CHAMPION
	call Sinnoh_EventScript_ResetEliteFour
	return

PokemonLeague_HallOfFameRoom_EventScript_PartyAwaits:
	setvar VAR_SINNOH_STORY, 34
	return

PokemonLeague_HallOfFameRoom_Movement_WalkUp6:
	walk_up
PokemonLeague_HallOfFameRoom_Movement_WalkUp5:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_HallOfFameRoom_Text_RowanBirch:
	.string "Rowan: Birch fell short in his letter.$"

PokemonLeague_HallOfFameRoom_Text_RowanMayor:
	.string "Rowan: The mayor of the forest\n"
	.string "fell short in his letter.$"

PokemonLeague_HallOfFameRoom_Text_RowanQuestion:
	.string "I asked you why some Pokémon\n"
	.string "would rather not evolve.\p"
	.string "Looking at yours,\n"
	.string "I think that they're already\l"
	.string "where they want to be.$"

PokemonLeague_HallOfFameRoom_Text_RowanInvitation:
	.string "One more thing. Palmer is opening\n"
	.string "his town at last, in the Fight Area,\l"
	.string "and he won't start without you.\p"
	.string "We'll all be there.$"

PokemonLeague_HallOfFameRoom_Text_CynthiaRecord:
	.string "Cynthia: This is where we write down\n"
	.string "your name and theirs, side by side.\p"
	.string "One without the other\n"
	.string "wouldn't mean a thing.$"
