FightArea_Pokeathlon_Stands_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FightArea_Pokeathlon_Stands_OnTransition
	.byte 0

@ Other Pokémon every time, on the track and among the public.
FightArea_Pokeathlon_Stands_OnTransition:
	setvar VAR_0x8006, POKEATHLON_SNOW_DESCENT
	callnative Pokeathlon_ScrPickStandsMons
	end

@ As in the stands in Johto, with the races of Sinnoh.
FightArea_Pokeathlon_Stands_EventScript_Bookmaker::
	lock
	faceplayer
	msgbox PokeathlonDome_Stands_Text_Welcome, MSGBOX_DEFAULT
FightArea_Pokeathlon_Stands_EventScript_AskRace:
	message PokeathlonDome_Stands_Text_AskRace
	waitmessage
	dynmultichoice 12, 2, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, FightArea_Pokeathlon_Stands_Text_BlockSmash, FightArea_Pokeathlon_Stands_Text_SnowDescent, Pokeathlon_Text_Rules, Pokeathlon_Text_Exit
	goto_if_eq VAR_RESULT, 2, FightArea_Pokeathlon_Stands_EventScript_Explain
	goto_if_gt VAR_RESULT, 2, PokeathlonDome_Stands_EventScript_Bye
	copyvar VAR_0x8006, VAR_RESULT
	addvar VAR_0x8006, POKEATHLON_BLOCK_SMASH @ or POKEATHLON_SNOW_DESCENT, the next one
	setvar VAR_0x8009, POKEATHLON_BET
	closemessage
	fadescreen FADE_TO_BLACK
	callnative Pokeathlon_ScrStart
	waitstate
	goto_if_eq VAR_RESULT, POKEATHLON_CANCELLED, FightArea_Pokeathlon_Stands_EventScript_AskRace
	goto_if_eq VAR_RESULT, 0, FightArea_Pokeathlon_Stands_EventScript_Won
	msgbox PokeathlonDome_Stands_Text_Lost, MSGBOX_DEFAULT
	goto FightArea_Pokeathlon_Stands_EventScript_AskRace

FightArea_Pokeathlon_Stands_EventScript_Won:
	msgbox PokeathlonDome_Stands_Text_Won, MSGBOX_DEFAULT
	goto FightArea_Pokeathlon_Stands_EventScript_AskRace

FightArea_Pokeathlon_Stands_EventScript_Explain:
	msgbox PokeathlonDome_Stands_Text_Rules, MSGBOX_DEFAULT
	msgbox FightArea_Pokeathlon_Stands_Text_Odds, MSGBOX_DEFAULT
	goto FightArea_Pokeathlon_Stands_EventScript_AskRace

FightArea_Pokeathlon_Stands_EventScript_Odds::
	msgbox FightArea_Pokeathlon_Stands_Text_Odds, MSGBOX_SIGN
	end

FightArea_Pokeathlon_Stands_EventScript_Fisher::
	msgbox FightArea_Pokeathlon_Stands_Text_Fisher, MSGBOX_NPC
	end

FightArea_Pokeathlon_Stands_EventScript_BattleGirl::
	msgbox FightArea_Pokeathlon_Stands_Text_BattleGirl, MSGBOX_NPC
	end

FightArea_Pokeathlon_Stands_EventScript_Gentleman::
	msgbox FightArea_Pokeathlon_Stands_Text_Gentleman, MSGBOX_NPC
	end

FightArea_Pokeathlon_Stands_EventScript_OldWoman::
	msgbox FightArea_Pokeathlon_Stands_Text_OldWoman, MSGBOX_NPC
	end

FightArea_Pokeathlon_Stands_Text_BlockSmash:
	.string "Block Smash$"

FightArea_Pokeathlon_Stands_Text_SnowDescent:
	.string "Snow Descent$"

FightArea_Pokeathlon_Stands_Text_Odds:
	.string "The odds depend on everyone's stars.\p"
	.string "The favorite wins more often but pays\n"
	.string "less, and the outsider pays a lot.\p"
	.string "In Block Smash, Power, Skill and\n"
	.string "Stamina count about the same.\p"
	.string "In the Snow Descent, look at Speed\n"
	.string "first, and then at Skill and Jump!$"

FightArea_Pokeathlon_Stands_Text_Fisher:
	.string "I came to fish and it rained, so here\n"
	.string "I am, watching other people sweat.\p"
	.string "I recommend it.$"

FightArea_Pokeathlon_Stands_Text_BattleGirl:
	.string "Look at the ones who come in last.\p"
	.string "Some are already thinking about\n"
	.string "tomorrow. Those are the ones to fear.$"

FightArea_Pokeathlon_Stands_Text_Gentleman:
	.string "I have a system for betting.\p"
	.string "It has cost me a boat so far, but it\n"
	.string "is a very elegant system.$"

FightArea_Pokeathlon_Stands_Text_OldWoman:
	.string "My husband and I met in these stands.\n"
	.string "We had bet on different POKéMON.\p"
	.string "We both lost. Best bet of my life.$"
