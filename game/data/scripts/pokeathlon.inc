@ Hurdle Dash attendant. The race returns the final place in VAR_RESULT.
Pokeathlon_EventScript_HurdleDash::
	lock
	faceplayer
	msgbox Pokeathlon_Text_Welcome, MSGBOX_DEFAULT
Pokeathlon_EventScript_Ask:
	callnative Pokeathlon_ScrCanEnter
	goto_if_eq VAR_RESULT, FALSE, Pokeathlon_EventScript_NeedThree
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
	call_if_eq VAR_0x8004, 0, Pokeathlon_EventScript_First
	call_if_eq VAR_0x8004, 1, Pokeathlon_EventScript_Podium
	call_if_eq VAR_0x8004, 2, Pokeathlon_EventScript_Podium
	call_if_eq VAR_0x8004, 3, Pokeathlon_EventScript_Last
	msgbox Pokeathlon_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Pokeathlon_EventScript_Ask
Pokeathlon_EventScript_Bye:
	msgbox Pokeathlon_Text_Bye, MSGBOX_DEFAULT
	release
	end

Pokeathlon_EventScript_First:
	msgbox Pokeathlon_Text_First, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_Podium:
	msgbox Pokeathlon_Text_Podium, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_Last:
	msgbox Pokeathlon_Text_Last, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_NeedThree:
	msgbox Pokeathlon_Text_NeedThree, MSGBOX_DEFAULT
	release
	end

Pokeathlon_Text_Welcome:
	.string "Welcome to the POKéATHLON!\n"
	.string "This is the Hurdle Dash.\p"
	.string "Your first three POKéMON run on their\n"
	.string "own, one in each lane.\p"
	.string "Press Up, Right or Down to make\n"
	.string "the one in that lane jump.\p"
	.string "Jump right before the hurdle to gain\n"
	.string "speed. Hit it, and you lose it all.\p"
	.string "The team with the lowest total time\n"
	.string "wins.$"

Pokeathlon_Text_Ask:
	.string "Which rivals do you want?$"

Pokeathlon_Text_NeedThree:
	.string "You need three POKéMON that\n"
	.string "can run. Eggs don't count!$"

Pokeathlon_Text_First:
	.string "First place! What a race!$"

Pokeathlon_Text_Podium:
	.string "Well run! You were very close.$"

Pokeathlon_Text_Last:
	.string "Last this time… Try jumping a little\n"
	.string "closer to the hurdles.$"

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
