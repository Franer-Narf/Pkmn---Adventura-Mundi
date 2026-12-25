@ Hurdle Dash attendant. The race returns the final place in VAR_RESULT, or 3 if it was cancelled,
@ and the chosen party slot in VAR_0x8005.
Pokeathlon_EventScript_HurdleDash::
	lock
	faceplayer
	setvar VAR_0x8005, 0
	msgbox Pokeathlon_Text_Welcome, MSGBOX_DEFAULT
Pokeathlon_EventScript_Ask:
	message Pokeathlon_Text_Ask
	waitmessage
	dynmultichoice 18, 2, FALSE, 4, 1, DYN_MULTICHOICE_CB_NONE, Pokeathlon_Text_Easy, Pokeathlon_Text_Normal, Pokeathlon_Text_Hard, Pokeathlon_Text_Exit
	goto_if_gt VAR_RESULT, 2, Pokeathlon_EventScript_Bye
	copyvar VAR_0x8004, VAR_RESULT
	closemessage
	fadescreen FADE_TO_BLACK
	copyvar VAR_RESULT, VAR_0x8004
	callnative Pokeathlon_ScrHurdleDash
	waitstate
	copyvar VAR_0x8004, VAR_RESULT
	goto_if_eq VAR_0x8004, 3, Pokeathlon_EventScript_Bye
	call_if_eq VAR_0x8004, 0, Pokeathlon_EventScript_First
	call_if_eq VAR_0x8004, 1, Pokeathlon_EventScript_Second
	call_if_eq VAR_0x8004, 2, Pokeathlon_EventScript_Last
	msgbox Pokeathlon_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Pokeathlon_EventScript_Ask
Pokeathlon_EventScript_Bye:
	msgbox Pokeathlon_Text_Bye, MSGBOX_DEFAULT
	release
	end

Pokeathlon_EventScript_First:
	msgbox Pokeathlon_Text_First, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_Second:
	msgbox Pokeathlon_Text_Second, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_Last:
	msgbox Pokeathlon_Text_Last, MSGBOX_DEFAULT
	return

Pokeathlon_Text_Welcome:
	.string "Welcome to the POKéATHLON!\n"
	.string "This is the Hurdle Dash.\p"
	.string "Choose a POKéMON and run against\n"
	.string "two rivals.\p"
	.string "It runs on its own. Press A to make\n"
	.string "it jump the hurdles.\p"
	.string "Jump right before the hurdle to gain\n"
	.string "speed. Hit it, and you lose it all.\p"
	.string "Clear double hurdles in one jump.$"

Pokeathlon_Text_Ask:
	.string "Which rivals do you want?$"

Pokeathlon_Text_First:
	.string "First place! What a race!$"

Pokeathlon_Text_Second:
	.string "Second! You were very close.$"

Pokeathlon_Text_Last:
	.string "Third this time… Try jumping a\n"
	.string "little closer to the hurdles.$"

Pokeathlon_Text_Again:
	.string "Do you want to run again?$"

Pokeathlon_Text_Bye:
	.string "Come back whenever you like!$"

Pokeathlon_Text_Easy:
	.string "Easy$"

Pokeathlon_Text_Normal:
	.string "Normal$"

Pokeathlon_Text_Hard:
	.string "Hard$"

Pokeathlon_Text_Exit:
	.string "Exit$"
