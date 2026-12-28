PrivateIsland_GirlsRoom_MapScripts::
	.byte 0

PrivateIsland_GirlsRoom_EventScript_Painting::
	msgbox PrivateIsland_GirlsRoom_Text_Painting, MSGBOX_SIGN
	end

PrivateIsland_GirlsRoom_EventScript_Rabbit::
	msgbox PrivateIsland_GirlsRoom_Text_Rabbit, MSGBOX_SIGN
	end

PrivateIsland_GirlsRoom_EventScript_Dollhouse::
	msgbox PrivateIsland_GirlsRoom_Text_Dollhouse, MSGBOX_SIGN
	end

PrivateIsland_GirlsRoom_Text_Painting:
	.string "It is a painting of a garden in bloom.$"

PrivateIsland_GirlsRoom_Text_Rabbit:
	.string "It is a BUNEARY plush with a neat\n"
	.string "ribbon around its neck.$"

PrivateIsland_GirlsRoom_Text_Dollhouse:
	.string "A dollhouse with two floors. There is\n"
	.string "even a tiny fireplace.$"
