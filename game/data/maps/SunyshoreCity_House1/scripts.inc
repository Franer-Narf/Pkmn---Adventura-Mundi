SunyshoreCity_House1_MapScripts::
	.byte 0

SunyshoreCity_House1_Text_PtNpc1_0:
	.string "Team Rocket never set\n"
	.string "foot in Sunyshore City.\l"
	.string "It didn't need to: it took our\l"
	.string "electricity from Veilstone City.$"

SunyshoreCity_House1_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SunyshoreCity_House1_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House1_Text_PtNpc2_0:
	.string "A boy named Óscar lived two\n"
	.string "doors away. He kept the\l"
	.string "accounts of the whole street,\l"
	.string "and they always balanced.\p"
	.string "One winter he lost his Persian.\n"
	.string "We all looked for it for a week.\l"
	.string "He went on looking.$"

SunyshoreCity_House1_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SunyshoreCity_House1_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end
