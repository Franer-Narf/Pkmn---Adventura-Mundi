HearthomeCity_PoffinHouse_MapScripts::
	.byte 0

HearthomeCity_PoffinHouse_Text_PtNpc1_0:
	.string "Hi! Let’s get cooking!\p"
	.string "Here’s my advice on cooking tasty\n"
	.string "POKéBLOCKS for your POKéMON crew!\p"
	.string "In the beginning, while it’s still a\n"
	.string "batter, swirl it gently and avoid\p"
	.string "spillage.\p"
	.string "When it starts to harden, churn it fast\n"
	.string "in big circles!\p"
	.string "At the end, make a wish for it to turn\n"
	.string "scrumptious and whirl it!$"

HearthomeCity_PoffinHouse_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_unset FLAG_SINNOH_RECEIVED_POKEBLOCK_CASE, HearthomeCity_PoffinHouse_EventScript_SNCase
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PoffinHouse_Text_PtNpc2_0:
	.string "Eating good food makes people and\n"
	.string "POKéMON more energetic and happy.\p"
	.string "In that sense, we’re exactly alike.$"

HearthomeCity_PoffinHouse_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PoffinHouse_Text_PtNpc3_0:
	.string "Have you got some Berries?\p"
	.string "To make delicious POKéBLOCKS, the key\n"
	.string "ingredient is a rare Berry.\p"
	.string "And, the more cooks you have, the more\n"
	.string "delicious the POKéBLOCK!$"

HearthomeCity_PoffinHouse_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PoffinHouse_Text_PtNpc4_0:
	.string "My friends and I love making\n"
	.string "Pokéblocks with Berries!$"

HearthomeCity_PoffinHouse_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox HearthomeCity_PoffinHouse_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

HearthomeCity_PoffinHouse_EventScript_SNCase:
	msgbox HearthomeCity_PoffinHouse_Text_SNCase, MSGBOX_DEFAULT
	givekeyitem ITEM_POKEBLOCK_CASE
	setflag FLAG_SINNOH_RECEIVED_POKEBLOCK_CASE
	msgbox HearthomeCity_PoffinHouse_Text_SNCase2, MSGBOX_DEFAULT
	release
	end
HearthomeCity_PoffinHouse_Text_SNCase:
	.string "Welcome to the POKéBLOCK HOUSE!\p"
	.string "If you want to make POKéBLOCKS, you’ll\n"
	.string "need something to keep them in.\p"
	.string "Here, take this!$"

HearthomeCity_PoffinHouse_Text_SNCase2:
	.string "Put BERRIES in a BERRY BLENDER to\n"
	.string "make POKéBLOCKS for your POKéMON.\p"
	.string "You’ll find BERRY BLENDERS at the\n"
	.string "CONTEST HALL here in HEARTHOME!$"
