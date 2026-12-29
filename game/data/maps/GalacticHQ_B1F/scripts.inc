GalacticHQ_B1F_MapScripts::
	.byte 0

GalacticHQ_B1F_Text_PtNpc1_0:
	.string "I don't have a Pokémon.\n"
	.string "I asked for one, and they told\l"
	.string "me to choose from the cages.\p"
	.string "I went down to look,\n"
	.string "and I came back up without one.$"

GalacticHQ_B1F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GalacticHQ_B1F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end
