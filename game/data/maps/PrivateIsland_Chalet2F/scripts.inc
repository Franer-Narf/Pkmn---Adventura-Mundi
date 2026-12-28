PrivateIsland_Chalet2F_MapScripts::
	.byte 0

PrivateIsland_Chalet2F_EventScript_StatConsole::
	lockall
	callnative PrivateIsland_ScrHasChalet
	goto_if_eq VAR_RESULT, FALSE, PrivateIsland_Chalet2F_EventScript_EndConsole
	message PrivateIsland_Chalet2F_Text_Console
	waitmessage
PrivateIsland_Chalet2F_EventScript_ConsoleMenu:
	multichoice 0, 0, MULTI_CHALET_STAT_CONSOLE, FALSE
	switch VAR_RESULT
	case 0, PrivateIsland_Chalet2F_EventScript_ConsoleAdjust
	case 1, PrivateIsland_Chalet2F_EventScript_ConsoleIvs
	case 2, PrivateIsland_Chalet2F_EventScript_ConsoleEvs
	case 3, PrivateIsland_Chalet2F_EventScript_ConsoleHelp
	goto PrivateIsland_Chalet2F_EventScript_EndConsole

PrivateIsland_Chalet2F_EventScript_ConsoleIvs:
	message PrivateIsland_Chalet2F_Text_ConsoleIvs
	waitmessage
	goto PrivateIsland_Chalet2F_EventScript_ConsoleMenu

PrivateIsland_Chalet2F_EventScript_ConsoleEvs:
	message PrivateIsland_Chalet2F_Text_ConsoleEvs
	waitmessage
	goto PrivateIsland_Chalet2F_EventScript_ConsoleMenu

PrivateIsland_Chalet2F_EventScript_ConsoleHelp:
	message PrivateIsland_Chalet2F_Text_ConsoleHelp
	waitmessage
	goto PrivateIsland_Chalet2F_EventScript_ConsoleMenu

PrivateIsland_Chalet2F_EventScript_ConsoleAdjust:
	closemessage
	callnative OpenChaletEvIvChanger
	waitstate
PrivateIsland_Chalet2F_EventScript_EndConsole:
	closemessage
	releaseall
	end

PrivateIsland_Chalet2F_EventScript_Wardrobe::
	lockall
	callnative PrivateIsland_ScrHasChalet
	goto_if_eq VAR_RESULT, FALSE, PrivateIsland_Chalet2F_EventScript_EndWardrobe
	msgbox PrivateIsland_Chalet2F_Text_Wardrobe, MSGBOX_DEFAULT
	closemessage
	special ShowPlayerWardrobe
	waitstate
PrivateIsland_Chalet2F_EventScript_EndWardrobe:
	releaseall
	end

PrivateIsland_Chalet2F_EventScript_Rest::
	lockall
	msgbox PrivateIsland_Chalet2F_Text_Rest, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, PrivateIsland_Chalet2F_EventScript_EndRest
	closemessage
	fadescreen FADE_TO_BLACK
	callnative HealActiveParty
	callnative UpdateFollowingPokemon
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen FADE_FROM_BLACK
	msgbox PrivateIsland_Chalet2F_Text_Rested, MSGBOX_DEFAULT
PrivateIsland_Chalet2F_EventScript_EndRest:
	closemessage
	releaseall
	end

PrivateIsland_Chalet2F_Text_Console:
	.string "This computer adjusts the IVs and EVs\n"
	.string "of your POKéMON. What will you do?$"

PrivateIsland_Chalet2F_Text_ConsoleIvs:
	.string "IVs are the talent a POKéMON is born\n"
	.string "with. Each stat has its own.\p"
	.string "They go from 0 to 31. At Lv. 100,\n"
	.string "each IV is one more point in its stat.\p"
	.string "Battles never change them, but this\n"
	.string "computer does. 31 is the best!$"

PrivateIsland_Chalet2F_Text_ConsoleEvs:
	.string "EVs are training. A POKéMON earns\n"
	.string "them by battling.\p"
	.string "At Lv. 100, every 4 EVs are one more\n"
	.string "point in their stat.\p"
	.string "A stat holds up to 252, and all six\n"
	.string "share 510. You have to choose!\p"
	.string "For a fast attacker, put 252 in SPEED\n"
	.string "and 252 in the attack it uses.\p"
	.string "ATTACK is for physical moves and\n"
	.string "SP. ATK for special moves.\p"
	.string "For a tough POKéMON, put 252 in HP and\n"
	.string "252 in DEFENSE or SP. DEF.$"

PrivateIsland_Chalet2F_Text_ConsoleHelp:
	.string "Choose a POKéMON. NOW is what it has\n"
	.string "and SET is what it will have.\p"
	.string "Up and down pick a stat. Left and right\n"
	.string "change it. Hold them to go faster.\p"
	.string "The R Button switches between EVs and\n"
	.string "IVs. SELECT shares the EVs evenly.\p"
	.string "The A Button saves the changes. The\n"
	.string "B Button leaves everything as it was.\p"
	.string "It's free, and you can come back as\n"
	.string "often as you like. EGGS can't use it.$"

PrivateIsland_Chalet2F_Text_Rest:
	.string "Would you like to rest and heal\n"
	.string "your POKéMON?$"

PrivateIsland_Chalet2F_Text_Rested:
	.string "Your POKéMON are fully rested!$"

PrivateIsland_Chalet2F_Text_Wardrobe:
	.string "It's your wardrobe.\n"
	.string "Would you like to change your look?$"

PrivateIsland_Chalet2F_EventScript_Desk::
	msgbox PrivateIsland_Chalet2F_Text_Desk, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_EventScript_Dresser::
	msgbox PrivateIsland_Chalet2F_Text_Dresser, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_EventScript_Vanity::
	msgbox PrivateIsland_Chalet2F_Text_Vanity, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_Text_Vanity:
	.string "Combs, perfume and a round mirror\n"
	.string "without a single smudge.$"

PrivateIsland_Chalet2F_Text_Desk:
	.string "Your travel notes cover the whole\n"
	.string "desk.$"

PrivateIsland_Chalet2F_Text_Dresser:
	.string "Clean clothes, all neatly folded.$"

PrivateIsland_Chalet2F_EventScript_Washbasin::
	msgbox PrivateIsland_Chalet2F_Text_Washbasin, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_EventScript_Toilet::
	msgbox PrivateIsland_Chalet2F_Text_Toilet, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_EventScript_Bathtub::
	msgbox PrivateIsland_Chalet2F_Text_Bathtub, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_Text_Washbasin:
	.string "Two toothbrushes and a big mirror.\n"
	.string "You look great today!$"

PrivateIsland_Chalet2F_Text_Toilet:
	.string "It's spotless, and the lid is down.$"

PrivateIsland_Chalet2F_Text_Bathtub:
	.string "The water is warm. It smells of\n"
	.string "BERRY soap.$"
