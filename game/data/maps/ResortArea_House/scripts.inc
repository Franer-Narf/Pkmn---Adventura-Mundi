ResortArea_House_MapScripts::
	.byte 0

ResortArea_House_Text_PtNpc1:
	.string "All I need to be happy is my TV. That’s\n"
	.string "all I need.\p"
	.string "I learn so much just sitting here. I\n"
	.string "absorb knowledge!\p"
	.string "I saw a show on traveling\n"
	.string "POKéMON the other day.\p"
	.string "Some of them cover huge\n"
	.string "distances every day.\p"
	.string "I've never met one, but I\n"
	.string "know just what to look for.$"

ResortArea_House_EventScript_PtNpc1::
	msgbox ResortArea_House_Text_PtNpc1, MSGBOX_NPC
	end

ResortArea_House_Text_PtNpc2_0:
	.string "The best Trainers from all over\n"
	.string "meet at Hoenn's Battle Frontier.\p"
	.string "You can get there by boat.\p"
	.string "Imagine how great it would feel\n"
	.string "to win there with your favorite\p"
	.string "POKéMON you caught yourself.$"

ResortArea_House_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox ResortArea_House_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

ResortArea_House_Text_PtNpc3:
	.string "You’ve seen every POKéMON in Sinnoh!\n"
	.string "That is so cool!\p"
	.string "I’m going to travel with POKéMON when I\n"
	.string "get bigger!$"

ResortArea_House_EventScript_PtNpc3::
	msgbox ResortArea_House_Text_PtNpc3, MSGBOX_NPC
	end
