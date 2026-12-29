PastoriaCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PastoriaCity_OnTransition
	.byte 0

@ TEAM ROCKET tries its signal once the player has the FEN BADGE. WAKE stays with the POKéMON until the grunt
@ has been stopped at the lakefront.
PastoriaCity_OnTransition:
	setflag FLAG_SINNOH_HIDE_PAST_BOMB
	setflag FLAG_SINNOH_HIDE_PAST_BARRY
	goto_if_unset FLAG_SINNOH_BADGE_5, PastoriaCity_OnTransitionEnd
	goto_if_defeated TRAINER_SINNOH_ROBERT_2, PastoriaCity_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_PAST_BOMB
	goto_if_set FLAG_SINNOH_PAST_BOMB_DONE, PastoriaCity_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_PAST_BARRY
	setvar VAR_TEMP_1, 1
PastoriaCity_OnTransitionEnd:
	end

PastoriaCity_EventScript_Wake::
	lockall
	goto_if_set FLAG_SINNOH_PAST_BOMB_DONE, PastoriaCity_EventScript_WakeAgain
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 34, 12, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	msgbox PastoriaCity_Text_WakeDoNotChase, MSGBOX_DEFAULT
	waitmoncry
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox PastoriaCity_Text_BarryCroagunk, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PASTORIA_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PastoriaCity_Text_GruntLowPower, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_PASTORIA_GRUNT, 46, 11, SN_SPEED_FASTER, 0, 0, 0
	applymovement LOCALID_PASTORIA_BARRY, Common_Movement_FaceRight
	waitmovement LOCALID_PASTORIA_GRUNT
	removeobject LOCALID_PASTORIA_GRUNT
	msgbox PastoriaCity_Text_BarryGo, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_PAST_BOMB_DONE
	sn_walkto LOCALID_PASTORIA_BARRY, 46, 11, SN_SPEED_FASTER, 0, 0, 0
	waitmovement LOCALID_PASTORIA_BARRY
	removeobject LOCALID_PASTORIA_BARRY
	releaseall
	end

PastoriaCity_EventScript_WakeAgain:
	msgbox PastoriaCity_Text_WakeLater, MSGBOX_DEFAULT
	releaseall
	end

PastoriaCity_EventScript_PtNpc1::
	msgbox PastoriaCity_Text_PtNpc1, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc1:
	.string "Some Trainers deliberately prevent\n"
	.string "their POKéMON from evolving.\p"
	.string "They wait until the POKéMON levels up\n"
	.string "and learns certain moves.$"

PastoriaCity_EventScript_PtNpc2::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_BADGE_5, PastoriaCity_EventScript_PtNpc2_SNVar0
	msgbox PastoriaCity_Text_PtNpc2, MSGBOX_DEFAULT
	release
	end
PastoriaCity_EventScript_PtNpc2_SNVar0:
	msgbox PastoriaCity_Text_PtNpc2_SNVar0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_Text_PtNpc2:
	.string "PASTORIA's Gym Leader is awesome with\n"
	.string "his water attacks.\p"
	.string "You'll know what I mean when you\n"
	.string "challenge him.$"

PastoriaCity_EventScript_PtNpc3::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox PastoriaCity_Text_PtNpc3, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PastoriaCity_Text_PtNpc3:
	.string "CLEFAIRY: Fiiih?!$"

PastoriaCity_EventScript_PtNpc4::
	msgbox PastoriaCity_Text_PtNpc4, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc4:
	.string "Here where I am standing, I'm\n"
	.string "smack-dab in the middle of town.$"

PastoriaCity_EventScript_PtNpc5::
	msgbox PastoriaCity_Text_PtNpc5, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc5:
	.string "I'm visiting here to see the Great\n"
	.string "Marsh.\p"
	.string "I'm staying at the lakeside hotel.$"

PastoriaCity_EventScript_PtNpc6::
	msgbox PastoriaCity_Text_PtNpc6, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc6:
	.string "I can't use the hidden move Surf until\n"
	.string "I beat the local Gym Leader.$"

PastoriaCity_EventScript_PtNpc7::
	msgbox PastoriaCity_Text_PtNpc7, MSGBOX_NPC
	end

PastoriaCity_Text_PtNpc7:
	.string "Have you been to the POKéMON\n"
	.string "Mansion? It's on Route 212.\p"
	.string "The owner, Mr. Backlot, likes to brag\n"
	.string "about his herd of rare POKéMON.$"

PastoriaCity_EventScript_PtSign1::
	msgbox PastoriaCity_Text_PtSign1, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign1:
	.string "PASTORIA CITY The Marsh City$"

PastoriaCity_EventScript_PtSign2::
	msgbox PastoriaCity_Text_PtSign2, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign2:
	.string "PASTORIA CITY POKéMON Gym Leader:\n"
	.string "CRASHER WAKE The Torrential Masked\l"
	.string "Master!$"

PastoriaCity_EventScript_PtSign3::
	msgbox PastoriaCity_Text_PtSign3, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign3:
	.string "PASTORIA Great Marsh Observatory\n"
	.string "Gate$"

PastoriaCity_EventScript_PtSign4::
	msgbox PastoriaCity_Text_PtSign4, MSGBOX_SIGN
	end

PastoriaCity_Text_PtSign4:
	.string "Try the Safari Game in PASTORIA's\n"
	.string "Great Marsh!$"

PastoriaCity_EventScript_SNPtSCIENTISTM::
	msgbox PastoriaCity_EventScript_SNPtSCIENTISTM_Text, MSGBOX_NPC
	end

PastoriaCity_EventScript_SNPtSCIENTISTM_Text:
	.string "I study rare POKéMON that appear only\n"
	.string "in the Great Marsh.$"

PastoriaCity_EventScript_SNPtPARASOLLADY::
	msgbox PastoriaCity_EventScript_SNPtPARASOLLADY_Text, MSGBOX_NPC
	end

PastoriaCity_EventScript_SNPtPARASOLLADY_Text:
	.string "Someone gave me a Berry, so I planted\n"
	.string "it and grew some more.\p"
	.string "Then, I took the Berries and cooked\n"
	.string "them into Poffins.\p"
	.string "All the work is worth it when I see how\n"
	.string "happy they make my POKéMON!$"

PastoriaCity_Text_PtNpc2_SNVar0:
	.string "Wasn’t the Pastoria Gym Leader kind of\n"
	.string "awesome in all sorts of ways?\p"
	.string "But don’t judge him by the way he looks\n"
	.string "and acts.\p"
	.string "I hear he enters professional\n"
	.string "wrestling matches for prize money.\p"
	.string "That money goes to help people and\n"
	.string "POKéMON in trouble.$"

PastoriaCity_Text_WakeDoNotChase:
	.string "Wake: Don't chase them, or they'll\n"
	.string "run even more! Stand still and let\l"
	.string "them remember where they live.$"

PastoriaCity_Text_BarryCroagunk:
	.string "Barry: That Croagunk ran right\n"
	.string "over me and didn't even see me. I'd\l"
	.string "never seen a Pokémon so frightened.$"

PastoriaCity_Text_GruntLowPower:
	.string "It was a test at low power. Nobody\n"
	.string "told us they would run like that.$"

PastoriaCity_Text_BarryGo:
	.string "Barry: He's running for Route 213.\n"
	.string "Wake has enough with\l"
	.string "the Pokémon. He's ours!$"

PastoriaCity_Text_WakeLater:
	.string "Wake: They're breathing more slowly\n"
	.string "now. The one with the machine\l"
	.string "went east, along Route 213.\p"
	.string "When you catch up with him,\n"
	.string "don't shout. Fear has done\l"
	.string "enough work for one day.$"
