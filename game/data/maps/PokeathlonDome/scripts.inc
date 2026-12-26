PokeathlonDome_MapScripts::
	.byte 0

PokeathlonDome_EventScript_Sign::
	msgbox PokeathlonDome_Text_Sign, MSGBOX_SIGN
	end

PokeathlonDome_EventScript_Podium::
	msgbox PokeathlonDome_Text_Podium, MSGBOX_SIGN
	end

PokeathlonDome_EventScript_Triathlete::
	msgbox PokeathlonDome_Text_Triathlete, MSGBOX_NPC
	end

PokeathlonDome_EventScript_BlackBelt::
	msgbox PokeathlonDome_Text_BlackBelt, MSGBOX_NPC
	end

PokeathlonDome_EventScript_Ponyta::
	lock
	faceplayer
	playmoncry SPECIES_PONYTA, CRY_MODE_NORMAL
	msgbox PokeathlonDome_Text_Ponyta, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PokeathlonDome_EventScript_Doduo::
	lock
	faceplayer
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
	msgbox PokeathlonDome_Text_Doduo, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PokeathlonDome_EventScript_Jolteon::
	lock
	faceplayer
	playmoncry SPECIES_JOLTEON, CRY_MODE_NORMAL
	msgbox PokeathlonDome_Text_Jolteon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PokeathlonDome_Text_Sign:
	.string "POKéATHLON DOME\n"
	.string "Run together, grow together!$"

PokeathlonDome_Text_Triathlete:
	.string "My POKéMON are warming up on the\n"
	.string "track. The real races are inside!$"

PokeathlonDome_Text_BlackBelt:
	.string "I used to think only battles made\n"
	.string "POKéMON stronger.\p"
	.string "But a POKéMON fed with {POKEBLOCK}S runs\n"
	.string "and jumps like a champion!$"

PokeathlonDome_Text_Ponyta:
	.string "PONYTA: Pooonyta!$"

PokeathlonDome_Text_Doduo:
	.string "DODUO: Gwagaga!$"

PokeathlonDome_Text_Jolteon:
	.string "JOLTEON: Joool!$"

PokeathlonDome_Text_Podium:
	.string "A podium for the champions.\n"
	.string "The top step shines!$"
