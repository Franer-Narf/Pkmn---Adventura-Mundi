EternaCity_House1_MapScripts::
	.byte 0

EternaCity_House1_EventScript_PtNpc1::
	msgbox EternaCity_House1_Text_PtNpc1, MSGBOX_NPC
	end

EternaCity_House1_Text_PtNpc1:
	.string "Eterna grew around\n"
	.string "an old forest path.\p"
	.string "Though many things have\n"
	.string "changed, what matters has not.\p"
	.string "I hope it stays\n"
	.string "that way…$"

EternaCity_House1_EventScript_PtNpc2::
	msgbox EternaCity_House1_Text_PtNpc2, MSGBOX_NPC
	end

EternaCity_House1_Text_PtNpc2:
	.string "Have you seen the statue? When I was\n"
	.string "a girl, every festival ended there.\p"
	.string "Nobody knew whose statue it was,\n"
	.string "and nobody minded.\l"
	.string "We went for the company.$"

EternaCity_House1_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox EternaCity_House1_Text_PtNpc3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EternaCity_House1_EventScript_PtNpc3_No
	msgbox EternaCity_House1_Text_PtNpc3_Yes, MSGBOX_DEFAULT
	release
	end

EternaCity_House1_EventScript_PtNpc3_No:
	msgbox EternaCity_House1_Text_PtNpc3_No, MSGBOX_DEFAULT
	release
	end

EternaCity_House1_Text_PtNpc3:
	.string "Somebody has torn the\n"
	.string "plate off the statue.\l"
	.string "Now nobody can read what it said.\p"
	.string "I read it so many times that I know\n"
	.string "it by heart. Do you want to hear it?$"

EternaCity_House1_Text_PtNpc3_Yes:
	.string "“To those who looked after\n"
	.string "this forest before us.”\p"
	.string "That was all it said.\n"
	.string "Whoever took it must have needed\l"
	.string "the metal more than the words.$"

EternaCity_House1_Text_PtNpc3_No:
	.string "Well, if you're not interested, don't\n"
	.string "feel obligated or anything.$"
