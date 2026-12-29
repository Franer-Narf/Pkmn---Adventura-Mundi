@ Pokéathlon attendants, one for each race: two in Johto and two in Sinnoh. A race returns the final place in VAR_RESULT, or
@ POKEATHLON_CANCELLED, and the chosen party slot in VAR_0x8005. VAR_0x8006 holds the race,
@ VAR_0x8007 the rivals, and VAR_0x8009 whether it's the day's competition or just training.
@ There is one competition a day for all of them, with fee and prize. Training is free.
Pokeathlon_EventScript_HurdleAttendant::
	lock
	faceplayer
	setvar VAR_0x8006, POKEATHLON_HURDLE_DASH
	msgbox Pokeathlon_Text_WelcomeHurdles, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_BlockAttendant::
	lock
	faceplayer
	setvar VAR_0x8006, POKEATHLON_BLOCK_SMASH
	msgbox Pokeathlon_Text_WelcomeBlocks, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_SnowAttendant::
	lock
	faceplayer
	setvar VAR_0x8006, POKEATHLON_SNOW_DESCENT
	msgbox Pokeathlon_Text_WelcomeSnow, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_RelayAttendant::
	lock
	faceplayer
	setvar VAR_0x8006, POKEATHLON_RELAY_RUN
	msgbox Pokeathlon_Text_WelcomeRelay, MSGBOX_DEFAULT
Pokeathlon_EventScript_AskMode:
	setvar VAR_0x8005, 0
	message Pokeathlon_Text_AskMode
	waitmessage
	dynmultichoice 15, 2, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Pokeathlon_Text_Compete, Pokeathlon_Text_Train, Pokeathlon_Text_Rules, Pokeathlon_Text_Exit
	goto_if_eq VAR_RESULT, 2, Pokeathlon_EventScript_Rules
	goto_if_gt VAR_RESULT, 2, Pokeathlon_EventScript_Bye
	copyvar VAR_0x8009, VAR_RESULT
	goto_if_ne VAR_0x8006, POKEATHLON_RELAY_RUN, Pokeathlon_EventScript_CheckDay
	callnative Pokeathlon_ScrCountRunners
	goto_if_lt VAR_RESULT, 3, Pokeathlon_EventScript_NeedThree
Pokeathlon_EventScript_CheckDay:
	goto_if_eq VAR_0x8009, POKEATHLON_TRAIN, Pokeathlon_EventScript_AskRivals
	dotimebasedevents
	goto_if_set FLAG_DAILY_POKEATHLON_COMPETED, Pokeathlon_EventScript_AlreadyCompeted
Pokeathlon_EventScript_AskRivals:
	message Pokeathlon_Text_AskRivals
	waitmessage
	dynmultichoice 18, 2, FALSE, 4, 1, DYN_MULTICHOICE_CB_NONE, Pokeathlon_Text_Easy, Pokeathlon_Text_Normal, Pokeathlon_Text_Hard, Pokeathlon_Text_Back
	goto_if_gt VAR_RESULT, 2, Pokeathlon_EventScript_AskMode
	copyvar VAR_0x8007, VAR_RESULT
	goto_if_eq VAR_0x8009, POKEATHLON_TRAIN, Pokeathlon_EventScript_Train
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
	call Pokeathlon_EventScript_Run
	goto_if_eq VAR_0x8004, POKEATHLON_CANCELLED, Pokeathlon_EventScript_Cancelled
	setflag FLAG_DAILY_POKEATHLON_COMPETED
	call_if_eq VAR_0x8004, 0, Pokeathlon_EventScript_First
	call_if_eq VAR_0x8004, 1, Pokeathlon_EventScript_Second
	call_if_eq VAR_0x8004, 2, Pokeathlon_EventScript_Last
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_Train:
	call Pokeathlon_EventScript_Run
	goto_if_eq VAR_0x8004, POKEATHLON_CANCELLED, Pokeathlon_EventScript_AskMode
	call_if_eq VAR_0x8004, 0, Pokeathlon_EventScript_TrainedFirst
	call_if_eq VAR_0x8004, 1, Pokeathlon_EventScript_TrainedSecond
	call_if_eq VAR_0x8004, 2, Pokeathlon_EventScript_Last
	msgbox Pokeathlon_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Pokeathlon_EventScript_AskRivals
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_Run:
	closemessage
	fadescreen FADE_TO_BLACK
	copyvar VAR_RESULT, VAR_0x8007
	callnative Pokeathlon_ScrStart
	waitstate
	copyvar VAR_0x8004, VAR_RESULT
	return

Pokeathlon_EventScript_AlreadyCompeted:
	msgbox Pokeathlon_Text_AlreadyCompeted, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_Bye:
	msgbox Pokeathlon_Text_Bye, MSGBOX_DEFAULT
	release
	end

Pokeathlon_EventScript_Rules:
	call_if_eq VAR_0x8006, POKEATHLON_HURDLE_DASH, Pokeathlon_EventScript_RulesHurdles
	call_if_eq VAR_0x8006, POKEATHLON_RELAY_RUN, Pokeathlon_EventScript_RulesRelay
	call_if_eq VAR_0x8006, POKEATHLON_BLOCK_SMASH, Pokeathlon_EventScript_RulesBlocks
	call_if_eq VAR_0x8006, POKEATHLON_SNOW_DESCENT, Pokeathlon_EventScript_RulesSnow
	msgbox Pokeathlon_Text_RulesFee, MSGBOX_DEFAULT
	msgbox Pokeathlon_Text_RulesStars, MSGBOX_DEFAULT
	msgbox Pokeathlon_Text_RulesFriendship, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_RulesHurdles:
	msgbox Pokeathlon_Text_RulesHurdles, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_RulesRelay:
	msgbox Pokeathlon_Text_RulesRelay, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_RulesBlocks:
	msgbox Pokeathlon_Text_RulesBlocks, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_RulesSnow:
	msgbox Pokeathlon_Text_RulesSnow, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_NeedThree:
	msgbox Pokeathlon_Text_NeedThree, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_NoFee:
	hidemoneybox
	goto Pokeathlon_EventScript_AskMode

Pokeathlon_EventScript_NoMoney:
	msgbox Pokeathlon_Text_NoMoney, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_NoFee

Pokeathlon_EventScript_Cancelled:
	addmoney POKEATHLON_FEE
	msgbox Pokeathlon_Text_Cancelled, MSGBOX_DEFAULT
	goto Pokeathlon_EventScript_AskMode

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

Pokeathlon_EventScript_TrainedFirst:
	msgbox Pokeathlon_Text_First, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_TrainedSecond:
	msgbox Pokeathlon_Text_Second, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_Last:
	goto_if_eq VAR_0x8006, POKEATHLON_RELAY_RUN, Pokeathlon_EventScript_LastRelay
	goto_if_eq VAR_0x8006, POKEATHLON_BLOCK_SMASH, Pokeathlon_EventScript_LastBlocks
	goto_if_eq VAR_0x8006, POKEATHLON_SNOW_DESCENT, Pokeathlon_EventScript_LastSnow
	msgbox Pokeathlon_Text_LastHurdles, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_LastRelay:
	msgbox Pokeathlon_Text_LastRelay, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_LastBlocks:
	msgbox Pokeathlon_Text_LastBlocks, MSGBOX_DEFAULT
	return

Pokeathlon_EventScript_LastSnow:
	msgbox Pokeathlon_Text_LastSnow, MSGBOX_DEFAULT
	return

Pokeathlon_Text_WelcomeBlocks:
	.string "Welcome to the POKéATHLON!\n"
	.string "This is the Block Smash counter.$"

Pokeathlon_Text_WelcomeSnow:
	.string "Welcome to the POKéATHLON!\n"
	.string "This is the Snow Descent counter.$"

Pokeathlon_Text_RulesBlocks:
	.string "Block Smash: one POKéMON against two\n"
	.string "rivals, for thirty seconds.\p"
	.string "A needle goes back and forth. Press A\n"
	.string "when it is in the green to strike.\p"
	.string "The closer to the middle, the more\n"
	.string "slabs it breaks.\p"
	.string "Several perfect strikes in a row\n"
	.string "break even more.\p"
	.string "A strike in the red hurts and tires\n"
	.string "it out. Better to wait than to rush.$"

Pokeathlon_Text_RulesSnow:
	.string "Snow Descent: one POKéMON against two\n"
	.string "rivals, down a snowy slope.\p"
	.string "Go between the flags with up and\n"
	.string "down. Every gate makes it faster.\p"
	.string "Miss one, and it loses all the speed\n"
	.string "it had gained.\p"
	.string "Press A to jump over the mounds. Jump\n"
	.string "right before one to land with a boost.$"

Pokeathlon_Text_LastBlocks:
	.string "Third this time… Watch its energy.\n"
	.string "A tired blow breaks very little.$"

Pokeathlon_Text_LastSnow:
	.string "Third this time… Look at the next\n"
	.string "gate, not at the one you just passed.$"

Pokeathlon_Text_WelcomeHurdles:
	.string "Welcome to the POKéATHLON!\n"
	.string "This is the Hurdle Dash counter.$"

Pokeathlon_Text_WelcomeRelay:
	.string "Welcome to the POKéATHLON!\n"
	.string "This is the Relay Run counter.$"

Pokeathlon_Text_AskMode:
	.string "Will you compete, or train?$"

Pokeathlon_Text_Compete:
	.string "Compete$"

Pokeathlon_Text_Train:
	.string "Train$"

Pokeathlon_Text_AlreadyCompeted:
	.string "You have already competed today!\p"
	.string "Come back tomorrow to compete again.\n"
	.string "Until then, train all you like.$"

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
	.string "Resting recovers them. Press B\n"
	.string "to change runner.\p"
	.string "Change on a blue strip, and the next\n"
	.string "one starts off faster!$"

Pokeathlon_Text_RulesStars:
	.string "Every species has its own stars, and\n"
	.string "a POKéMON's condition adds up to four.\p"
	.string "Cuteness raises Speed, Coolness\n"
	.string "raises Power, and Smartness, Skill.\p"
	.string "Toughness raises Stamina,\n"
	.string "and Beauty raises Jump.$"

Pokeathlon_Text_RulesFriendship:
	.string "Every race brings your POKéMON closer\n"
	.string "to you.\p"
	.string "The harder the rivals and the better\n"
	.string "your place, the more so.\p"
	.string "And without a single mistake,\n"
	.string "much more!$"

Pokeathlon_Text_RulesFee:
	.string "You can compete once a day, in Johto\n"
	.string "or in Sinnoh. You pay a fee to enter.\p"
	.string "The first gets the prize and the fee\n"
	.string "back. The second, just the fee.\p"
	.string "The third loses it.\p"
	.string "Training is free and has no limit,\n"
	.string "but there is no prize.$"

Pokeathlon_Text_AskFee:
	.string "The fee is ¥{STR_VAR_1}, and the prize,\n"
	.string "¥{STR_VAR_2}. Will you enter?$"

Pokeathlon_Text_NoMoney:
	.string "You don't have enough money…$"

Pokeathlon_Text_Cancelled:
	.string "Not entering? Here is your fee back.$"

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
	.string "First place! Well done!$"

Pokeathlon_Text_Second:
	.string "Second! You were very close.$"

Pokeathlon_Text_LastHurdles:
	.string "Third this time… Try jumping a\n"
	.string "little closer to the hurdles.$"

Pokeathlon_Text_LastRelay:
	.string "Third this time… Try changing on the\n"
	.string "blue strips, before they get tired.$"

Pokeathlon_Text_Again:
	.string "Do you want to train again?$"

Pokeathlon_Text_Bye:
	.string "Come back whenever you like!$"

Pokeathlon_Text_Easy:
	.string "Easy$"

Pokeathlon_Text_Normal:
	.string "Normal$"

Pokeathlon_Text_Hard:
	.string "Hard$"
