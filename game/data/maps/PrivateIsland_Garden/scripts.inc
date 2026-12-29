PrivateIsland_Garden_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PrivateIsland_Garden_OnLoad
	.byte 0

PrivateIsland_Garden_OnLoad:
	callnative PrivateIsland_ScrDrawGardenRoof
	end

@ Half of the days a rare Berry has fallen in, one at most.
PrivateIsland_Garden_EventScript_Well::
	lockall
	callnative PrivateGarden_ScrRollWellBerry
	goto_if_eq VAR_RESULT, ITEM_NONE, PrivateIsland_Garden_EventScript_WellEmpty
	copyvar VAR_0x8009, VAR_RESULT
	msgbox PrivateIsland_Garden_Text_WellBerry, MSGBOX_DEFAULT
	giveitem VAR_0x8009
	goto_if_eq VAR_RESULT, FALSE, PrivateIsland_Garden_EventScript_WellBagFull
	callnative PrivateGarden_ScrEmptyWell
	releaseall
	end

PrivateIsland_Garden_EventScript_WellEmpty::
	msgbox PrivateIsland_Garden_Text_WellEmpty, MSGBOX_DEFAULT
	releaseall
	end

PrivateIsland_Garden_EventScript_WellBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	releaseall
	end

PrivateIsland_Garden_EventScript_Oratory::
	msgbox PrivateIsland_Garden_Text_Oratory, MSGBOX_SIGN
	end

PrivateIsland_Garden_Text_WellBerry:
	.string "Something is floating in the well…\n"
	.string "It's a rare BERRY!$"

PrivateIsland_Garden_Text_WellEmpty:
	.string "There is only clear water in the well.\n"
	.string "A BERRY may fall in another day.$"

PrivateIsland_Garden_Text_Oratory:
	.string "Our Lady of Mount Carmel, with the\n"
	.string "Child in her arms.\p"
	.string "The candles are lit. You stay here\n"
	.string "quietly for a moment.$"
