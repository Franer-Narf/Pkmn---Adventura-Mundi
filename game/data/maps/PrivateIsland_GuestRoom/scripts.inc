PrivateIsland_GuestRoom_MapScripts::
	.byte 0

PrivateIsland_GuestRoom_EventScript_Wardrobe::
	msgbox PrivateIsland_GuestRoom_Text_Wardrobe, MSGBOX_SIGN
	end

PrivateIsland_GuestRoom_EventScript_Desk::
	msgbox PrivateIsland_GuestRoom_Text_Desk, MSGBOX_SIGN
	end

PrivateIsland_GuestRoom_EventScript_Suitcase::
	msgbox PrivateIsland_GuestRoom_Text_Suitcase, MSGBOX_SIGN
	end

PrivateIsland_GuestRoom_EventScript_Armchair::
	msgbox PrivateIsland_GuestRoom_Text_Armchair, MSGBOX_SIGN
	end

PrivateIsland_GuestRoom_EventScript_CoffeeTable::
	msgbox PrivateIsland_GuestRoom_Text_CoffeeTable, MSGBOX_SIGN
	end

PrivateIsland_GuestRoom_Text_Wardrobe:
	.string "Spare blankets and empty hangers,\n"
	.string "ready for guests.$"

PrivateIsland_GuestRoom_Text_Desk:
	.string "There is paper for letters and a vase\n"
	.string "of fresh flowers.$"

PrivateIsland_GuestRoom_Text_Suitcase:
	.string "An old travel suitcase with stickers\n"
	.string "from many regions.$"

PrivateIsland_GuestRoom_Text_Armchair:
	.string "A soft armchair, perfect for reading.$"

PrivateIsland_GuestRoom_Text_CoffeeTable:
	.string "A cup of tea, still warm.$"
