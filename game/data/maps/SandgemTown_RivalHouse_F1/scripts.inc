SandgemTown_RivalHouse_F1_MapScripts::
	.byte 0

SandgemTown_RivalHouse_F1_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_SYS_NATIONAL_DEX, SandgemTown_RivalHouse_F1_EventScript_SNNational
	msgbox SandgemTown_RivalHouse_F1_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end
SandgemTown_RivalHouse_F1_EventScript_SNNational:
	msgbox SandgemTown_RivalHouse_F1_Text_SNNational, MSGBOX_DEFAULT
	release
	end

SandgemTown_RivalHouse_F1_Text_PtNpc1:
	.string "Professor Rowan has worked\n"
	.string "across the street all my life.\l"
	.string "I've heard him raise his voice once,\l"
	.string "and it was to a storm.\p"
	.string "My granddaughter Dawn works with\n"
	.string "him now. She has learned the silence,\l"
	.string "but not the patience.$"

SandgemTown_RivalHouse_F1_EventScript_PtNpc2::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, SandgemTown_RivalHouse_F1_EventScript_SNKid
	special SinnohDailyOutbreak
	msgbox SandgemTown_RivalHouse_F1_Text_SNSwarm1, MSGBOX_DEFAULT
	msgbox SandgemTown_RivalHouse_F1_Text_SNSwarm2, MSGBOX_DEFAULT
	release
	end
SandgemTown_RivalHouse_F1_EventScript_SNKid:
	msgbox SandgemTown_RivalHouse_F1_Text_PtNpc2, MSGBOX_DEFAULT
	release
	end

SandgemTown_RivalHouse_F1_Text_PtNpc2:
	.string "I'm going to be a POKéMON\n"
	.string "researcher when I grow up, just\l"
	.string "like my big sibling!$"

SandgemTown_RivalHouse_F1_Text_SNNational:
	.string "A National Pokédex? When I was\n"
	.string "young we thought there were three\l"
	.string "hundred species. Then four hundred.\p"
	.string "I've stopped counting.\n"
	.string "I like it better knowing\l"
	.string "there's always one missing.$"

SandgemTown_RivalHouse_F1_Text_SNSwarm1:
	.string "Oh, hi, {PLAYER}!\p"
	.string "There was news on TV saying there is a\n"
	.string "massive outbreak of POKéMON!\p"
	.string "That’d be great for filling up your\n"
	.string "POKéDEX!$"

SandgemTown_RivalHouse_F1_Text_SNSwarm2:
	.string "Let me see, what did the news say?\p"
	.string "{STR_VAR_2}! It's\nfull of {STR_VAR_1}!\p"
	.string "Go before my sister Dawn does.\n"
	.string "She never tells me when she gets\l"
	.string "there first, she just smiles.$"
