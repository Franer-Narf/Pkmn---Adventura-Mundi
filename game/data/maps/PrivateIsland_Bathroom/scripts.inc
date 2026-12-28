PrivateIsland_Bathroom_MapScripts::
	.byte 0

PrivateIsland_Bathroom_EventScript_Shower::
	msgbox PrivateIsland_Bathroom_Text_Shower, MSGBOX_SIGN
	end

PrivateIsland_Bathroom_EventScript_Laundry::
	msgbox PrivateIsland_Bathroom_Text_Laundry, MSGBOX_SIGN
	end

PrivateIsland_Bathroom_Text_Shower:
	.string "The glass is spotless, and the water\n"
	.string "comes out hot right away.$"

PrivateIsland_Bathroom_Text_Laundry:
	.string "A basket of towels that smell of\n"
	.string "clean soap.$"
