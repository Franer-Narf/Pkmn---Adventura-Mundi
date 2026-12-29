PokeathlonDome_Stands_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PokeathlonDome_Stands_OnTransition
	.byte 0

@ Other Pokémon every time, on the track and among the public.
PokeathlonDome_Stands_OnTransition:
	setvar VAR_0x8006, POKEATHLON_HURDLE_DASH
	callnative Pokeathlon_ScrPickStandsMons
	end

@ Bets have no daily limit. The race itself takes the money, pays, and returns the place of the
@ runner or team that the bet was on in VAR_RESULT, or POKEATHLON_CANCELLED.
PokeathlonDome_Stands_EventScript_Bookmaker::
	lock
	faceplayer
	msgbox PokeathlonDome_Stands_Text_Welcome, MSGBOX_DEFAULT
PokeathlonDome_Stands_EventScript_AskRace:
	message PokeathlonDome_Stands_Text_AskRace
	waitmessage
	dynmultichoice 12, 2, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PokeathlonDome_Stands_Text_HurdleDash, PokeathlonDome_Stands_Text_RelayRun, Pokeathlon_Text_Rules, Pokeathlon_Text_Exit
	goto_if_eq VAR_RESULT, 2, PokeathlonDome_Stands_EventScript_Explain
	goto_if_gt VAR_RESULT, 2, PokeathlonDome_Stands_EventScript_Bye
	copyvar VAR_0x8006, VAR_RESULT @ POKEATHLON_HURDLE_DASH or POKEATHLON_RELAY_RUN
	setvar VAR_0x8009, POKEATHLON_BET
	closemessage
	fadescreen FADE_TO_BLACK
	callnative Pokeathlon_ScrStart
	waitstate
	goto_if_eq VAR_RESULT, POKEATHLON_CANCELLED, PokeathlonDome_Stands_EventScript_AskRace
	goto_if_eq VAR_RESULT, 0, PokeathlonDome_Stands_EventScript_Won
	msgbox PokeathlonDome_Stands_Text_Lost, MSGBOX_DEFAULT
	goto PokeathlonDome_Stands_EventScript_AskRace

PokeathlonDome_Stands_EventScript_Won:
	msgbox PokeathlonDome_Stands_Text_Won, MSGBOX_DEFAULT
	goto PokeathlonDome_Stands_EventScript_AskRace

PokeathlonDome_Stands_EventScript_Explain:
	msgbox PokeathlonDome_Stands_Text_Rules, MSGBOX_DEFAULT
	msgbox PokeathlonDome_Stands_Text_Odds, MSGBOX_DEFAULT
	goto PokeathlonDome_Stands_EventScript_AskRace

PokeathlonDome_Stands_EventScript_Bye:
	msgbox PokeathlonDome_Stands_Text_Bye, MSGBOX_DEFAULT
	release
	end

PokeathlonDome_Stands_EventScript_Rules::
	msgbox PokeathlonDome_Stands_Text_Rules, MSGBOX_SIGN
	end

PokeathlonDome_Stands_EventScript_Odds::
	msgbox PokeathlonDome_Stands_Text_Odds, MSGBOX_SIGN
	end

PokeathlonDome_Stands_EventScript_Youngster::
	msgbox PokeathlonDome_Stands_Text_Youngster, MSGBOX_NPC
	end

PokeathlonDome_Stands_EventScript_Lass::
	msgbox PokeathlonDome_Stands_Text_Lass, MSGBOX_NPC
	end

PokeathlonDome_Stands_EventScript_Gentleman::
	msgbox PokeathlonDome_Stands_Text_Gentleman, MSGBOX_NPC
	end

PokeathlonDome_Stands_EventScript_OldWoman::
	msgbox PokeathlonDome_Stands_Text_OldWoman, MSGBOX_NPC
	end

PokeathlonDome_Stands_EventScript_CheeringMon::
	lock
	faceplayer
	callnative Pokeathlon_ScrBufferCheeringMon
	playmoncry VAR_RESULT, CRY_MODE_NORMAL
	msgbox PokeathlonDome_Stands_Text_CheeringMon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PokeathlonDome_Stands_Text_Welcome:
	.string "Welcome to the stands!\n"
	.string "Would you like to bet on a race?$"

PokeathlonDome_Stands_Text_AskRace:
	.string "Which race will you watch?$"

PokeathlonDome_Stands_Text_HurdleDash:
	.string "Hurdle Dash$"

PokeathlonDome_Stands_Text_RelayRun:
	.string "Relay Run$"

PokeathlonDome_Stands_Text_Won:
	.string "Your pick came in first!\n"
	.string "You have an eye for athletes!$"

PokeathlonDome_Stands_Text_Lost:
	.string "Your pick didn't win this time…\p"
	.string "Take a good look at their stars\n"
	.string "before you choose!$"

PokeathlonDome_Stands_Text_Bye:
	.string "Enjoy the races!$"

PokeathlonDome_Stands_Text_Rules:
	.string "Three POKéMON run, or three teams,\n"
	.string "and you bet on one.\p"
	.string "First, choose who. Then, how much,\n"
	.string "or just watch.\p"
	.string "If it comes in first, you win your\n"
	.string "bet times its odds. If not, you lose it.\p"
	.string "Press B to skip to the end\n"
	.string "of the race.$"

PokeathlonDome_Stands_Text_Odds:
	.string "The odds depend on everyone's stars.\p"
	.string "The favorite wins more often but pays\n"
	.string "less, and the outsider pays a lot.\p"
	.string "Speed counts most in both races,\n"
	.string "and Stamina in the Relay Run too!$"

PokeathlonDome_Stands_Text_Youngster:
	.string "Go, go, go!\p"
	.string "From up here you can see the whole\n"
	.string "track!$"

PokeathlonDome_Stands_Text_Lass:
	.string "I never bet. I just watch the races\n"
	.string "to learn when to jump.$"

PokeathlonDome_Stands_Text_Gentleman:
	.string "I bet everything on an outsider once…\p"
	.string "Now I only bet what I can lose.$"

PokeathlonDome_Stands_Text_OldWoman:
	.string "Those seats are taken, dear, but the\n"
	.string "best view is by the railing.$"

PokeathlonDome_Stands_Text_CheeringMon:
	.string "{STR_VAR_1} cheers with all\n"
	.string "its might!$"
