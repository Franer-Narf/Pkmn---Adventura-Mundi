Route218_West_MapScripts::
	.byte 0

Route218_West_EventScript_PtNpc1::
	msgbox Route218_West_Text_PtNpc1, MSGBOX_NPC
	end

Route218_West_Text_PtNpc1:
	.string "There’s a great fishing spot here\n"
	.string "on Route 218. Hardly anyone knows\l"
	.string "about it!$"

Route218_West_EventScript_SNScientist::
	lockall
	goto_if_set FLAG_SINNOH_R218_SCIENTIST_DONE, Route218_West_EventScript_SNScientist_End
	setflag FLAG_SINNOH_R218_SCIENTIST_DONE
	applymovement LOCALID_SN_GATE_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_SN_GATE_SCIENTIST, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_SN_GATE_SCIENTIST
	sn_playerface LOCALID_SN_GATE_SCIENTIST, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox Route218_West_Text_SNUpgrade, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SN_GATE_SCIENTIST, 9, 20, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_SN_GATE_SCIENTIST
	playse SE_EXIT
	removeobject LOCALID_SN_GATE_SCIENTIST
Route218_West_EventScript_SNScientist_End:
	releaseall
	end

Route218_West_Text_SNUpgrade:
	.string "You're {PLAYER}, aren't you?\n"
	.string "I'm Lucas's father,\l"
	.string "and I work with Professor Rowan.\p"
	.string "He told me that you'd come this\n"
	.string "way sooner or later. I've been\l"
	.string "here for three days. “Sooner\l"
	.string "or later” wasn't very precise.\p"
	.string "May I have your\n"
	.string "POKéDEX for a moment?\p"
	.string "There. Now it shows how males and\n"
	.string "females of the same species differ.\l"
	.string "It took me two years to draw them all.\p"
	.string "My son writes to me about you.\n"
	.string "He says that you listen before you\l"
	.string "speak. That can't be learned from me.$"
