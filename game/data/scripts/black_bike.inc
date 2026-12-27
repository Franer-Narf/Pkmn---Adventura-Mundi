@ The Black Bike: a gift from the staff of the three bike shops (Mauville, Goldenrod and Cerulean) to
@ anyone who already has a bike of theirs. It rides like the others and only one is given.

@ Call with the player locked. VAR_RESULT is TRUE if the clerk has just handed it over.
BlackBike_EventScript_TryGive::
	goto_if_set FLAG_RECEIVED_BIKE, BlackBike_EventScript_CheckOwned
	goto_if_set FLAG_GOT_BICYCLE, BlackBike_EventScript_CheckOwned
	goto BlackBike_EventScript_NotGiven

BlackBike_EventScript_CheckOwned::
	checkitem ITEM_BLACK_BIKE
	goto_if_eq VAR_RESULT, TRUE, BlackBike_EventScript_NotGiven
	checkpcitem ITEM_BLACK_BIKE
	goto_if_eq VAR_RESULT, TRUE, BlackBike_EventScript_NotGiven
	msgbox BlackBike_Text_TakeBlackOne, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_BIKE
	goto_if_eq VAR_RESULT, FALSE, BlackBike_EventScript_BagFull
	msgbox BlackBike_Text_RidesTheSame, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

BlackBike_EventScript_BagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

BlackBike_EventScript_NotGiven::
	setvar VAR_RESULT, FALSE
	return

BlackBike_Text_TakeBlackOne:
	.string "You ride one of our BIKES!\p"
	.string "We've just had one in, all in black.\n"
	.string "Take it, it's a present!$"

BlackBike_Text_RidesTheSame:
	.string "It rides just like your other BIKE.\n"
	.string "Use whichever you like best!$"
