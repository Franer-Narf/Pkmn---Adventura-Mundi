PrivateIsland_Chalet2F_MapScripts::
	.byte 0

PrivateIsland_Chalet2F_EventScript_StatConsole::
	lockall
	callnative PrivateIsland_ScrHasChalet
	goto_if_eq VAR_RESULT, FALSE, PrivateIsland_Chalet2F_EventScript_EndConsole
	callnative OpenChaletEvIvChanger
	waitstate
PrivateIsland_Chalet2F_EventScript_EndConsole:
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

PrivateIsland_Chalet2F_Text_Rest:
	.string "Would you like to rest and heal\n"
	.string "your POKéMON?$"

PrivateIsland_Chalet2F_Text_Rested:
	.string "Your POKéMON are fully rested!$"

PrivateIsland_Chalet2F_Text_Wardrobe:
	.string "It's your wardrobe.\n"
	.string "Change your look for free?$"

PrivateIsland_Chalet2F_EventScript_Desk::
	msgbox PrivateIsland_Chalet2F_Text_Desk, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_EventScript_Dresser::
	msgbox PrivateIsland_Chalet2F_Text_Dresser, MSGBOX_SIGN
	end

PrivateIsland_Chalet2F_Text_Desk:
	.string "Your travel notes cover the whole\n"
	.string "desk.$"

PrivateIsland_Chalet2F_Text_Dresser:
	.string "Clean clothes, all neatly folded.$"
