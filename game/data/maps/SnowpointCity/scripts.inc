SnowpointCity_MapScripts::
	.byte 0

SnowpointCity_Text_PtNpc1:
	.string "There is nothing exceptional here.\n"
	.string "That makes SNOWPOINT unique.\p"
	.string "There's nothing exceptional about me.\n"
	.string "That's what makes me stand out!$"

SnowpointCity_EventScript_PtSign1::
	msgbox SnowpointCity_Text_PtSign1, MSGBOX_SIGN
	end

SnowpointCity_Text_PtSign1:
	.string "SNOWPOINT CITY City of Snow$"

SnowpointCity_EventScript_PtSign2::
	msgbox SnowpointCity_Text_PtSign2, MSGBOX_SIGN
	end

SnowpointCity_Text_PtSign2:
	.string "SNOWPOINT CITY POKéMON Gym Leader:\n"
	.string "CANDICE The Diamond Dust Girl!$"

SnowpointCity_Text_PtNpc2_0:
	.string "Brrr… This snowbound town is always\n"
	.string "freezing cold.\p"
	.string "But the spirits of the Trainers and\n"
	.string "their POKéMON burn hot and bright.\p"
	.string "Especially the Gym Leader.$"

SnowpointCity_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc3_0:
	.string "Your scarf looks nice and warm. I wish I\n"
	.string "had one like it.$"

SnowpointCity_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc4:
	.string "Only the chosen may enter the\n"
	.string "Snowpoint Temple.\p"
	.string "I’m sorry, but you will have to leave.$"

SnowpointCity_EventScript_PtNpc4::
	msgbox SnowpointCity_Text_PtNpc4, MSGBOX_NPC
	end

SnowpointCity_Text_PtNpc5_0:
	.string "Candice is teaching me about POKéMON.\p"
	.string "She says I have to start by making\n"
	.string "friends with POKéMON.$"

SnowpointCity_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_EventScript_FerrySailor::
	lock
	faceplayer
	setflag FLAG_SINNOH_PORT_SNOWPOINT
	msgbox SnowpointCity_Text_PtNpc1, MSGBOX_DEFAULT
	setvar VAR_0x800B, SINNOH_PORT_SNOWPOINT
	goto SinnohPorts_EventScript_Choose

SnowpointCity_EventScript_SNTemple::
	goto_if_set FLAG_SINNOH_TEMPLE_OPEN, SnowpointCity_EventScript_SNTemple_End
	lockall
	msgbox SnowpointCity_Text_PtNpc4, MSGBOX_DEFAULT
	goto_if_set FLAG_SINNOH_CHAMPION, SnowpointCity_EventScript_SNTemple_Candice
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end
SnowpointCity_EventScript_SNTemple_Candice:
	msgbox SnowpointCity_Text_SNCandice, MSGBOX_DEFAULT
	setflag FLAG_SINNOH_TEMPLE_OPEN
	releaseall
SnowpointCity_EventScript_SNTemple_End:
	end

SnowpointCity_Text_SNCandice:
	.string "Candice: It’s OK! You can let that\n"
	.string "person in.\p"
	.string "Candice: I heard from Cynthia.\p"
	.string "You’re working on a POKéDEX, aren’t\n"
	.string "you?\p"
	.string "There should be many rare POKéMON in\n"
	.string "the temple.\p"
	.string "Enjoy your exploring!$"

SnowpointCity_EventScript_SNPtSNOWPOINTNPCM::
	msgbox SnowpointCity_EventScript_SNPtSNOWPOINTNPCM_Text, MSGBOX_NPC
	end

SnowpointCity_EventScript_SNPtSNOWPOINTNPCM_Text:
	.string "You can see the temple from\n"
	.string "all over Snowpoint City.\p"
	.string "Its stone walls stand\n"
	.string "out against the snow.\p"
	.string "I'd love to take a look inside\n"
	.string "the Snowpoint Temple.\p"
	.string "But only very strong\n"
	.string "Trainers are allowed in.$"
