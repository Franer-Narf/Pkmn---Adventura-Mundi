@ Pokéathlon attendant. A race returns the final place in VAR_RESULT, or POKEATHLON_CANCELLED, and
@ the chosen party slot in VAR_0x8005. VAR_0x8006 holds the race, and VAR_0x8007 the rivals.
Pokeathlon_EventScript_Attendant::
	lock
	faceplayer
	setvar VAR_0x8005, 0
	msgbox Pokeathlon_Text_Welcome, MSGBOX_DEFAULT
Pokeathlon_EventScript_AskRace:
	message Pokeathlon_Text_AskRace
	waitmessage
	dynmultichoice 15, 2, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Pokeathlon_Text_HurdleDash, Pokeathlon_Text_RelayRun, Pokeathlon_Text_Rules, Pokeathlon_Text_Exit
	goto_if_eq VAR_RESULT, 2, Pokeathlon_EventScript_Rules
	goto_if_gt VAR_RESULT, 2, Pokeathlon_EventScript_Bye
	copyvar VAR_0x8006, VAR_RESULT
	goto_if_eq VAR_0x8006, POKEATHLON_HURDLE_DASH, Pokeathlon_EventScript_AskRivals
	callnative Pokeathlon_ScrCountRunners
	goto_if_lt VAR_RESULT, 3, Pokeathlon_EventScript_NeedThree
Pokeathlon_EventScript_AskRivals:
	message Pokeathlon_Text_AskRivals
	waitmessage
	dynmultichoice 18, 2, FALSE, 4, 1, DYN_MULTICHOICE_CB_NONE, Pokeathlon_Text_Easy, Pokeathlon_Text_Normal, Pokeathlon_Text_Hard, Pokeathlon_Text_Back
	goto_if_gt VAR_RESULT, 2, Pokeathlon_EventScript_AskRace
	copyvar VAR_0x8007, VAR_RESULT
	call_if_eq VAR_0x8007, 0, Pokeathlon_EventScript_BufferPrizeEasy
	call_if_eq VAR_0x8007, 1, Pokeathlon_EventScript_BufferPrizeNormal
	call_if_eq VAR_0x8007, 2, Pokeathlon_EventScript_BufferPrizeHard
	showmoneybox 0, 0
	buffernumberstring STR_VAR_1, POKEATHLON_FEE
	msgbox Pokeathlon_Text_AskFee, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Pokeathlon_EventScript_NoFee
	checkmoney POKEATHLON_FEE
	goto_if_eq VAR_RESULT, FALSE, Pokeathlon_EventScript_NoMoney
	removemoney POKEATHLON_FEE
	updatemoneybox
	playse SE_SHOP
	waitse
	hidemoneybox
	closemessage
	fadescreen FADE_TO_BLACK
	copyvar VAR_RESULT, VAR_0x8007
	callnative Pokeathlon_ScrStart
	waitstate
	copyvar VAR_0x8004, VAR_RESULT
	goto_if_eq VAR_0x8004, POKEATHLON_CANCELLED, Pokeathlon_EventScript_Cancelled
	call_if_eq VAR_0x8004, 0, Pokeathlon_EventScript_First
	call_if_eq VAR_0x8004, 1, Pokeathlon_EventScript_Second
	call_if_eq VAR_0x8004, 2, Pokeathlon_EventScript_Last
	msgbox Pokeathlon_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Pokeathlon_EventScript_AskRivals
	goto Pokeathlon_EventScript_AskRace

Pokeathlon_EventScript_Bye:
	msgbox Pokeathlon_Text_Bye, MSGBOX_DEFAULT
	release
	end

Pokeathlon_EventScript_Rules:
	msgbox Pokeathlon_Text_RulesHurdles, MSGBOX_DEFAULT
	msgbox Pokeathlon_Text_RulesRelay, MSGBOX_DEFAULT
	msgbox Pokeathlon_Text_RulesFee, MSGBOX_DEFAULT
	msgbox Pokeathlon_Text_RulesStars, MSGBOX_DEFAULT
	msgbox Pokeathlon_Text_RulesFriendship, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskRace

Pokeathlon_EventScript_NeedThree:
	msgbox Pokeathlon_Text_NeedThree, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskRace

Pokeathlon_EventScript_NoFee:
	hidemoneybox
	goto Pokeathlon_EventScript_AskRace

Pokeathlon_EventScript_NoMoney:
	msgbox Pokeathlon_Text_NoMoney, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_NoFee

Pokeathlon_EventScript_Cancelled:
	addmoney POKEATHLON_FEE
	msgbox Pokeathlon_Text_Cancelled, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskRace

Pokeathlon_EventScript_BufferPrizeEasy:
	setvar VAR_0x8008, POKEATHLON_PRIZE_EASY
	buffernumberstring STR_VAR_2, VAR_0x8008
	return

Pokeathlon_EventScript_BufferPrizeNormal:
	setvar VAR_0x8008, POKEATHLON_PRIZE_NORMAL
	buffernumberstring STR_VAR_2, VAR_0x8008
	return

Pokeathlon_EventScript_BufferPrizeHard:
	setvar VAR_0x8008, POKEATHLON_PRIZE_HARD
	buffernumberstring STR_VAR_2, VAR_0x8008
	return

@ The race and the money box use the same string buffers, so the amounts go in again after them.
Pokeathlon_EventScript_First:
	showmoneybox 0, 0
	msgbox Pokeathlon_Text_First, MSGBOX_DEFAULT
	call_if_eq VAR_0x8007, 0, Pokeathlon_EventScript_PayEasy
	call_if_eq VAR_0x8007, 1, Pokeathlon_EventScript_PayNormal
	call_if_eq VAR_0x8007, 2, Pokeathlon_EventScript_PayHard
	addmoney POKEATHLON_FEE
	updatemoneybox
	buffernumberstring STR_VAR_1, POKEATHLON_FEE
	playse SE_SHOP
	msgbox Pokeathlon_Text_Prize, MSGBOX_DEFAULT
	hidemoneybox
	return

Pokeathlon_EventScript_PayEasy:
	addmoney POKEATHLON_PRIZE_EASY
	goto Pokeathlon_EventScript_BufferPrizeEasy

Pokeathlon_EventScript_PayNormal:
	addmoney POKEATHLON_PRIZE_NORMAL
	goto Pokeathlon_EventScript_BufferPrizeNormal

Pokeathlon_EventScript_PayHard:
	addmoney POKEATHLON_PRIZE_HARD
	goto Pokeathlon_EventScript_BufferPrizeHard

Pokeathlon_EventScript_Second:
	showmoneybox 0, 0
	msgbox Pokeathlon_Text_Second, MSGBOX_DEFAULT
	addmoney POKEATHLON_FEE
	updatemoneybox
	buffernumberstring STR_VAR_1, POKEATHLON_FEE
	playse SE_SHOP
	msgbox Pokeathlon_Text_FeeBack, MSGBOX_DEFAULT
	hidemoneybox
	return

Pokeathlon_EventScript_Last:
	goto_if_eq VAR_0x8006, POKEATHLON_RELAY_RUN, Pokeathlon_EventScript_LastRelay
	msgbox Pokeathlon_Text_LastHurdles, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_LastRelay:
	msgbox Pokeathlon_Text_LastRelay, MSGBOX_DEFAULT
	return

Pokeathlon_Text_Welcome:
	.string "Welcome to the POKéATHLON!$"

Pokeathlon_Text_AskRace:
	.string "What would you like to run?$"

Pokeathlon_Text_HurdleDash:
	.string "Hurdle Dash$"

Pokeathlon_Text_RelayRun:
	.string "Relay Run$"

Pokeathlon_Text_Rules:
	.string "How to play$"

Pokeathlon_Text_Exit:
	.string "Exit$"

Pokeathlon_Text_Back:
	.string "Back$"

Pokeathlon_Text_RulesHurdles:
	.string "Hurdle Dash: one POKéMON against two\n"
	.string "rivals.\p"
	.string "It runs on its own. Press A to make\n"
	.string "it jump the hurdles.\p"
	.string "Jump right before the hurdle to gain\n"
	.string "speed. Hit it, and you lose it all.\p"
	.string "Clear double hurdles in one jump.$"

Pokeathlon_Text_RulesRelay:
	.string "Relay Run: three POKéMON per team,\n"
	.string "one on the track at a time.\p"
	.string "Dodge rocks and mud with up\n"
	.string "and down.\p"
	.string "Press A to jump over mud, though it\n"
	.string "tires them more than dodging.\p"
	.string "Resting recovers them. Press L, R or\n"
	.string "right to change.\p"
	.string "Change on a blue strip, and the next\n"
	.string "one starts off faster!$"

Pokeathlon_Text_RulesStars:
	.string "Every species has its own stars, and\n"
	.string "a POKéMON's condition adds more.\p"
	.string "Cuteness raises Speed, Coolness\n"
	.string "raises Power, and Smartness, Skill.\p"
	.string "Toughness raises Stamina,\n"
	.string "and Beauty raises Jump.$"

Pokeathlon_Text_RulesFriendship:
	.string "Every race brings your POKéMON closer\n"
	.string "to you.\p"
	.string "The harder the rivals and the better\n"
	.string "your place, the more so.\p"
	.string "And without hitting any hurdle or\n"
	.string "rock, much more!$"

Pokeathlon_Text_RulesFee:
	.string "The first gets the prize and the fee\n"
	.string "back. The second, just the fee.\p"
	.string "The third loses it.$"

Pokeathlon_Text_AskFee:
	.string "The fee is ¥{STR_VAR_1}, and the prize,\n"
	.string "¥{STR_VAR_2}. Will you run?$"

Pokeathlon_Text_NoMoney:
	.string "You don't have enough money…$"

Pokeathlon_Text_Cancelled:
	.string "Not running? Here is your fee back.$"

Pokeathlon_Text_Prize:
	.string "Here is your prize of ¥{STR_VAR_2},\n"
	.string "and your fee of ¥{STR_VAR_1} back!$"

Pokeathlon_Text_FeeBack:
	.string "Here is your fee of ¥{STR_VAR_1} back.$"

Pokeathlon_Text_NeedThree:
	.string "You need three POKéMON that can run\n"
	.string "for the Relay Run.$"

Pokeathlon_Text_AskRivals:
	.string "Which rivals do you want?$"

Pokeathlon_Text_First:
	.string "First place! What a race!$"

Pokeathlon_Text_Second:
	.string "Second! You were very close.$"

Pokeathlon_Text_LastHurdles:
	.string "Third this time… Try jumping a\n"
	.string "little closer to the hurdles.$"

Pokeathlon_Text_LastRelay:
	.string "Third this time… Try changing on the\n"
	.string "blue strips, before they get tired.$"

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
