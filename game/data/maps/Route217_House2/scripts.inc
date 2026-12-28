Route217_House2_MapScripts::
	.byte 0

Route217_House2_Text_PtNpc1_1:
	.string "I found that Never-Melt\n"
	.string "Ice under the snow, too.\p"
	.string "I'm no expert, but it looks like\n"
	.string "it's been there a long time.\p"
	.string "It stays frozen even\n"
	.string "inside my warm cabin.$"

Route217_House2_Text_PtNpc1_2:
	.string "While I was fighting my way through the\n"
	.string "blizzard, I found this under the snow.\p"
	.string "I have no use for it, though.\n"
	.string "You can have it, my friend.$"

Route217_House2_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RECEIVED_SN_ROUTE_217_WEST_HOUSE_ICICLE_PLATE, Route217_House2_EventScript_PtNpc1_IFoundIciclePlate
	goto Route217_House2_EventScript_PtNpc1_TryGiveIciclePlate

Route217_House2_EventScript_PtNpc1_IFoundIciclePlate:
	msgbox Route217_House2_Text_PtNpc1_1, MSGBOX_DEFAULT
	release
	end

Route217_House2_EventScript_PtNpc1_TryGiveIciclePlate:
	msgbox Route217_House2_Text_PtNpc1_2, MSGBOX_DEFAULT
	giveitem ITEM_NEVER_MELT_ICE, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_RECEIVED_SN_ROUTE_217_WEST_HOUSE_ICICLE_PLATE
	goto Route217_House2_EventScript_PtNpc1_IFoundIciclePlate
