PrivateIsland_BoysRoom_MapScripts::
	.byte 0

PrivateIsland_BoysRoom_EventScript_Painting::
	msgbox PrivateIsland_BoysRoom_Text_Painting, MSGBOX_SIGN
	end

PrivateIsland_BoysRoom_EventScript_Train::
	msgbox PrivateIsland_BoysRoom_Text_Train, MSGBOX_SIGN
	end

PrivateIsland_BoysRoom_EventScript_Telescope::
	msgbox PrivateIsland_BoysRoom_Text_Telescope, MSGBOX_SIGN
	end

PrivateIsland_BoysRoom_Text_Painting:
	.string "It is a painting of a red boat at sea.$"

PrivateIsland_BoysRoom_Text_Train:
	.string "A little wooden train. It has just\n"
	.string "reached its station.$"

PrivateIsland_BoysRoom_Text_Telescope:
	.string "It points at the summit, where the\n"
	.string "stars look closest.$"
