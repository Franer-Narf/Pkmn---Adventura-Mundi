PrivateIsland_Corridor_MapScripts::
	.byte 0

@ The furniture that several rooms share is here, under PrivateIsland_House.
PrivateIsland_House_EventScript_Sideboard::
	msgbox PrivateIsland_House_Text_Sideboard, MSGBOX_SIGN
	end

PrivateIsland_House_EventScript_BunkBed::
	msgbox PrivateIsland_House_Text_BunkBed, MSGBOX_SIGN
	end

PrivateIsland_House_EventScript_HomeworkDesk::
	msgbox PrivateIsland_House_Text_HomeworkDesk, MSGBOX_SIGN
	end

PrivateIsland_House_EventScript_TeddyBear::
	msgbox PrivateIsland_House_Text_TeddyBear, MSGBOX_SIGN
	end

PrivateIsland_House_EventScript_ToyChest::
	msgbox PrivateIsland_House_Text_ToyChest, MSGBOX_SIGN
	end

PrivateIsland_House_EventScript_Drawers::
	msgbox PrivateIsland_House_Text_Drawers, MSGBOX_SIGN
	end

PrivateIsland_House_Text_Sideboard:
	.string "Family photos stand on top. There is\n"
	.string "room for many more.$"

PrivateIsland_House_Text_BunkBed:
	.string "A bunk bed with a sturdy ladder.\n"
	.string "Who gets the top one?$"

PrivateIsland_House_Text_HomeworkDesk:
	.string "Crayons, notebooks and a drawing of\n"
	.string "the whole family.$"

PrivateIsland_House_Text_TeddyBear:
	.string "It is a TEDDIURSA plush. One ear has\n"
	.string "been sewn back on.$"

PrivateIsland_House_Text_ToyChest:
	.string "It is full to the brim with toys.$"

PrivateIsland_House_Text_Drawers:
	.string "Small clothes, folded by size.$"
