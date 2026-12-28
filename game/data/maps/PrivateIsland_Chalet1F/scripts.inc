PrivateIsland_Chalet1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PrivateIsland_Chalet1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PrivateIsland_Chalet1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PrivateIsland_Chalet1F_OnFrame
	.byte 0

@ Only right after the wedding.
PrivateIsland_Chalet1F_OnTransition:
	callnative Companion_ScrTryArriveMarried
	copyvar VAR_TEMP_1, VAR_RESULT
	end

PrivateIsland_Chalet1F_OnFrame:
	map_script_2 VAR_TEMP_1, 1, Companion_EventScript_ArriveMarried
	.2byte 0

PrivateIsland_Chalet1F_OnLoad:
	callnative PrivateIsland_ScrHasChalet
	goto_if_eq VAR_RESULT, FALSE, PrivateIsland_Chalet1F_End
	setmetatile 10, 1, METATILE_PrivateChalet_Door, FALSE
PrivateIsland_Chalet1F_End:
	end

PrivateIsland_Chalet1F_EventScript_Fridge::
	msgbox PrivateIsland_Chalet1F_Text_Fridge, MSGBOX_SIGN
	goto PrivateIsland_Chalet1F_EventScript_TryRotom

PrivateIsland_Chalet1F_EventScript_Sink::
	msgbox PrivateIsland_Chalet1F_Text_Sink, MSGBOX_SIGN
	goto PrivateIsland_Chalet1F_EventScript_TryRotom

PrivateIsland_Chalet1F_EventScript_Stove::
	msgbox PrivateIsland_Chalet1F_Text_Stove, MSGBOX_SIGN
	goto PrivateIsland_Chalet1F_EventScript_TryRotom

PrivateIsland_Chalet1F_EventScript_Cupboard::
	msgbox PrivateIsland_Chalet1F_Text_Cupboard, MSGBOX_SIGN
	goto PrivateIsland_Chalet1F_EventScript_TryRotom

PrivateIsland_Chalet1F_EventScript_Island::
	msgbox PrivateIsland_Chalet1F_Text_Island, MSGBOX_SIGN
	goto PrivateIsland_Chalet1F_EventScript_TryRotom

@ One touch in ten of anything in the kitchen wakes a wild Rotom. It never stops coming back.
PrivateIsland_Chalet1F_EventScript_TryRotom:
	specialvar VAR_RESULT, CountPartyNonEggMons
	goto_if_eq VAR_RESULT, 0, PrivateIsland_Chalet1F_End
	random 10
	goto_if_ne VAR_RESULT, 0, PrivateIsland_Chalet1F_End
	lockall
	playse SE_M_CHARGE
	msgbox PrivateIsland_Chalet1F_Text_Rotom, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ROTOM, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_ROTOM, 50
	callnative PrivateIsland_ScrScaleRotom
	dowildbattle
	releaseall
	end

PrivateIsland_Chalet1F_EventScript_Fireplace::
	msgbox PrivateIsland_Chalet1F_Text_Fireplace, MSGBOX_SIGN
	end

PrivateIsland_Chalet1F_EventScript_Painting::
	msgbox PrivateIsland_Chalet1F_Text_Painting, MSGBOX_SIGN
	end

PrivateIsland_Chalet1F_EventScript_Table::
	msgbox PrivateIsland_Chalet1F_Text_Table, MSGBOX_SIGN
	end

PrivateIsland_Chalet1F_EventScript_Sofa::
	msgbox PrivateIsland_Chalet1F_Text_Sofa, MSGBOX_SIGN
	end

PrivateIsland_Chalet1F_Text_Fridge:
	.string "It's packed with BERRIES, drinks and\n"
	.string "tomorrow's breakfast.$"

PrivateIsland_Chalet1F_Text_Sink:
	.string "The sink is spotless. Not a single\n"
	.string "dirty dish.$"

PrivateIsland_Chalet1F_Text_Stove:
	.string "Last night's stew still smells\n"
	.string "delicious.$"

PrivateIsland_Chalet1F_Text_Cupboard:
	.string "Plates, cups and a big bag of\n"
	.string "POKéMON food.$"

PrivateIsland_Chalet1F_Text_Island:
	.string "There's a bowl of ripe fruit and a\n"
	.string "BERRY cut in half.$"

PrivateIsland_Chalet1F_Text_Rotom:
	.string "Sparks crackle all over the kitchen…\n"
	.string "Something jumps out at you!$"

PrivateIsland_Chalet1F_Text_Fireplace:
	.string "The fire crackles softly. It keeps\n"
	.string "the whole house warm.$"

PrivateIsland_Chalet1F_Text_Painting:
	.string "It's a painting of a green mountain\n"
	.string "under a quiet sky.$"

PrivateIsland_Chalet1F_Text_Table:
	.string "The flowers on the table are fresh.\n"
	.string "There's room for company.$"

PrivateIsland_Chalet1F_Text_Sofa:
	.string "The sofa is so soft that it's hard\n"
	.string "to get up again.$"
