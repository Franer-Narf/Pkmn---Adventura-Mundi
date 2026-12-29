FloaromaTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FloaromaTown_OnTransition
	.byte 0

@ VAR_SINNOH_STORY here: 20, the girl looks for help; 21, the player looks for the WORKS KEY in the meadow;
@ 22, her father is back.
FloaromaTown_OnTransition:
	setflag FLAG_SINNOH_HIDE_FLOAROMA_GIRL
	setflag FLAG_SINNOH_HIDE_FLOAROMA_GRUNTS
	call_if_lt VAR_SINNOH_STORY, 21, FloaromaTown_EventScript_PlaceGrunts
	call_if_lt VAR_SINNOH_STORY, 22, FloaromaTown_EventScript_PlaceGirl
	end

FloaromaTown_EventScript_PlaceGrunts:
	clearflag FLAG_SINNOH_HIDE_FLOAROMA_GRUNTS
	return

FloaromaTown_EventScript_PlaceGirl:
	clearflag FLAG_SINNOH_HIDE_FLOAROMA_GIRL
	return

FloaromaTown_EventScript_Grunts::
	msgbox FloaromaTown_Text_Grunts, MSGBOX_NPC
	end

FloaromaTown_EventScript_Girl::
	lockall
	goto_if_ne VAR_SINNOH_STORY, 20, FloaromaTown_EventScript_GirlAgain
	applymovement LOCALID_FLOAROMA_GIRL, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_FLOAROMA_GIRL, SN_SPEED_FAST
	waitmovement 0
	sn_playerface LOCALID_FLOAROMA_GIRL
	waitmovement 0
	msgbox FloaromaTown_Text_GirlPlate, MSGBOX_DEFAULT
	msgbox FloaromaTown_Text_GirlWindworks, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SINNOH_STORY, 21
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_FLOAROMA_GRUNT_1
	removeobject LOCALID_FLOAROMA_GRUNT_2
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

FloaromaTown_EventScript_GirlAgain:
	applymovement LOCALID_FLOAROMA_GIRL, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FloaromaTown_Text_GirlWindworks, MSGBOX_DEFAULT
	releaseall
	end

FloaromaTown_EventScript_PtNpc3::
	lock
	faceplayer
	goto_if_ge VAR_SINNOH_STORY, 22, FloaromaTown_EventScript_PtNpc3After
	msgbox FloaromaTown_Text_PtNpc3, MSGBOX_DEFAULT
	release
	end

FloaromaTown_EventScript_PtNpc3After:
	msgbox FloaromaTown_Text_PtNpc3After, MSGBOX_DEFAULT
	release
	end

FloaromaTown_EventScript_PtNpc1::
	msgbox FloaromaTown_Text_PtNpc1, MSGBOX_NPC
	end

FloaromaTown_Text_PtNpc1:
	.string "Welcome to FLOAROMA, the town of\n"
	.string "flowers, flowers, and more flowers!\p"
	.string "You should plant some flowers of your\n"
	.string "own, too. Yay for flowers!$"

FloaromaTown_EventScript_PtNpc2::
	msgbox FloaromaTown_Text_PtNpc2, MSGBOX_NPC
	end

FloaromaTown_Text_PtNpc2:
	.string "I simply love it here… The atmosphere\n"
	.string "is so uplifting.\p"
	.string "You came to get emotionally healed\n"
	.string "too, didn't you?$"

FloaromaTown_Text_PtNpc3:
	.string "I wanted to pick some flowers\n"
	.string "in Floaroma Meadow, but some\l"
	.string "people in black went in first.\p"
	.string "They didn't even look at the flowers.\n"
	.string "That's what bothered me.$"

FloaromaTown_EventScript_PtNpc4::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RECEIVED_GRACIDEA, FloaromaTown_EventScript_SNGracideaDone
	setvar VAR_0x8004, SPECIES_SHAYMIN
	special SinnohPartyHasSpecies
	goto_if_eq VAR_RESULT, FALSE, FloaromaTown_EventScript_SNGracideaAsk
	msgbox FloaromaTown_Text_SNHaveGracidea, MSGBOX_DEFAULT
	giveitem ITEM_GRACIDEA
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_RECEIVED_GRACIDEA
FloaromaTown_EventScript_SNGracideaDone:
	msgbox FloaromaTown_Text_SNGracideaLong, MSGBOX_DEFAULT
	release
	end
FloaromaTown_EventScript_SNGracideaAsk:
	msgbox FloaromaTown_Text_SNGracideaAskT, MSGBOX_DEFAULT
	release
	end

FloaromaTown_EventScript_PtNpc5::
	msgbox FloaromaTown_Text_PtNpc5, MSGBOX_NPC
	end

FloaromaTown_Text_PtNpc5:
	.string "The Berries you pick can be used as\n"
	.string "food for POKéMON.\p"
	.string "You can also trade them in at the\n"
	.string "florist's.\p"
	.string "They'll exchange Berries for\n"
	.string "Accessories to dress up your POKéMON.$"

FloaromaTown_EventScript_PtNpc6::
	msgbox FloaromaTown_Text_PtNpc6, MSGBOX_NPC
	end

FloaromaTown_Text_PtNpc6:
	.string "I got drawn here by the sweet scent\n"
	.string "of Honey…\p"
	.string "Seriously, what's that? What am I? A\n"
	.string "POKéMON or something? Mmm… Honey.$"

FloaromaTown_EventScript_Sign1::
	msgbox FloaromaTown_Text_Sign1, MSGBOX_SIGN
	end

FloaromaTown_Text_Sign1:
	.string "PICK A PECK OF COLORS FLOWER SHOP$"

FloaromaTown_EventScript_Sign2::
	msgbox FloaromaTown_Text_Sign2, MSGBOX_SIGN
	end

FloaromaTown_Text_Sign2:
	.string "FLOAROMA TOWN\p"
	.string "The town of flower scents.$"

FloaromaTown_EventScript_Sign3::
	msgbox FloaromaTown_Text_Sign3, MSGBOX_SIGN
	end

FloaromaTown_Text_Sign3:
	.string "FLOAROMA TOWN\p"
	.string "The town of flower scents.$"

FloaromaTown_EventScript_Sign4::
	msgbox FloaromaTown_Text_Sign4, MSGBOX_SIGN
	end

FloaromaTown_Text_Sign4:
	.string "POKéMON CENTER\p"
	.string "Heal your POKéMON!$"

FloaromaTown_Text_SNHaveGracidea:
	.string "Oh, a SHAYMIN?\p"
	.string "If you have that POKéMON, then you\n"
	.string "also should have some Gracidea\l"
	.string "flowers.\p"
	.string "I’ve got a whole bunch, so you can have\n"
	.string "some.$"

FloaromaTown_Text_SNGracideaLong:
	.string "Gracidea flowers have been around a\n"
	.string "long time in this region.\p"
	.string "They’re given as bouquets to express\n"
	.string "feelings of gratitude.\p"
	.string "Isn’t that charming?\p"
	.string "With these Gracidea flowers you don’t\n"
	.string "need to say thanks with words.\p"
	.string "You can, instead, demonstrate your\n"
	.string "gratitude with a bouquet. How nice!$"

FloaromaTown_Text_SNGracideaAskT:
	.string "Do you know about Gracidea flowers?\p"
	.string "They’re given as bouquets to express\n"
	.string "feelings of gratitude.\p"
	.string "It’s an enduring tradition around\n"
	.string "these parts.$"

FloaromaTown_Text_GirlPlate:
	.string "Girl: Papa always gets home in time\n"
	.string "for dinner. I set his plate last night,\l"
	.string "and tonight, too.$"

FloaromaTown_Text_GirlWindworks:
	.string "He works at the Valley Windworks.\n"
	.string "Some people in black came and\l"
	.string "locked the door from inside.\p"
	.string "There's another key.\n"
	.string "The two who had it went off to\l"
	.string "the meadow, behind the flowers.$"

FloaromaTown_Text_Grunts:
	.string "Grunt: The meadow is closed. We're\n"
	.string "doing an inventory of the flowers.\p"
	.string "…It's a long one.$"

FloaromaTown_Text_PtNpc3After:
	.string "The meadow is quiet again.\n"
	.string "I picked three flowers and\l"
	.string "left the rest for tomorrow.$"
