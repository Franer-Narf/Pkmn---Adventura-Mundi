CelesticTown_Ruins_MapScripts::
	.byte 0

CelesticTown_Ruins_Text_PtNpc1_0:
	.string "When there's too much noise in the\n"
	.string "square, I come down here to think.\l"
	.string "Everyone in town has\l"
	.string "done it at some time.\p"
	.string "We pretend not to know. It's a way\n"
	.string "of keeping each other company.$"

CelesticTown_Ruins_EventScript_SNElder::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RECEIVED_HM_SURF, CelesticTown_Ruins_EventScript_SNElderDone
	goto_if_not_defeated TRAINER_SINNOH_ELLIOT_1, CelesticTown_Ruins_EventScript_SNElderDone
	msgbox CelesticTown_Ruins_Text_SNElder1, MSGBOX_DEFAULT
	givekeyitem ITEM_HM_SURF
	setflag FLAG_SINNOH_RECEIVED_HM_SURF
	msgbox CelesticTown_Ruins_Text_SNElder2, MSGBOX_DEFAULT
	release
	end

CelesticTown_Ruins_EventScript_SNElderDone:
	msgbox CelesticTown_Ruins_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

CelesticTown_Ruins_Text_SNElder1:
	.string "Elder: When it snowed,\n"
	.string "the first families lived in this cave,\l"
	.string "all together. Nobody could choose\l"
	.string "who to share the fire with.\p"
	.string "They argued a great deal.\n"
	.string "And when spring came, they built\l"
	.string "their houses close to one another.\p"
	.string "I have something for you. It was my\n"
	.string "granddaughter's. She travels so much\l"
	.string "that she has stopped needing it.$"

CelesticTown_Ruins_Text_SNElder2:
	.string "Elder: With Surf, a Pokémon can\n"
	.string "carry you across the water.\p"
	.string "Choose one that trusts you.\n"
	.string "You'll both be out of your depth.$"
