TwinleafTown_MainHouse_1F_MapScripts::
	.byte 0

@ In SINNOH the player has no home, so this is a guest house.
TwinleafTown_MainHouse_1F_EventScript_Mom::
	lock
	faceplayer
	goto_if_unset FLAG_SINNOH_CHAMPION, TwinleafTown_MainHouse_1F_EventScript_SNMomNormal
	goto_if_set FLAG_SINNOH_MOM_POSTGAME, TwinleafTown_MainHouse_1F_EventScript_SNMomNormal
	setflag FLAG_SINNOH_MOM_POSTGAME
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomPost, MSGBOX_DEFAULT
	release
	end
TwinleafTown_MainHouse_1F_EventScript_SNMomNormal:
	call TwinleafTown_MainHouse_1F_EventScript_SNMomRestText
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	goto_if_lt VAR_SINNOH_STORY, 31, TwinleafTown_MainHouse_1F_EventScript_SNMomRandom
	goto_if_set FLAG_SINNOH_CHAMPION, TwinleafTown_MainHouse_1F_EventScript_SNMomRandom
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomWorried, MSGBOX_DEFAULT
	release
	end
TwinleafTown_MainHouse_1F_EventScript_SNMomRandom:
	random 4
	switch VAR_RESULT
	case 0, TwinleafTown_MainHouse_1F_EventScript_SNMom0
	case 1, TwinleafTown_MainHouse_1F_EventScript_SNMom1
	case 2, TwinleafTown_MainHouse_1F_EventScript_SNMom2
	msgbox TwinleafTown_MainHouse_1F_Text_MomTalk, MSGBOX_DEFAULT
	release
	end
TwinleafTown_MainHouse_1F_EventScript_SNMomRestText:
	gettime
	goto_if_lt VAR_0x8000, 4, TwinleafTown_MainHouse_1F_EventScript_SNMomRestLate
	goto_if_lt VAR_0x8000, 10, TwinleafTown_MainHouse_1F_EventScript_SNMomRestMorning
	goto_if_ge VAR_0x8000, 20, TwinleafTown_MainHouse_1F_EventScript_SNMomRestNight
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomRest, MSGBOX_DEFAULT
	return
TwinleafTown_MainHouse_1F_EventScript_SNMomRestLate:
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomRestLate, MSGBOX_DEFAULT
	return
TwinleafTown_MainHouse_1F_EventScript_SNMomRestMorning:
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomRestMorning, MSGBOX_DEFAULT
	return
TwinleafTown_MainHouse_1F_EventScript_SNMomRestNight:
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomRestNight, MSGBOX_DEFAULT
	return
TwinleafTown_MainHouse_1F_EventScript_SNMom0:
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomA, MSGBOX_DEFAULT
	release
	end
TwinleafTown_MainHouse_1F_EventScript_SNMom1:
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomB, MSGBOX_DEFAULT
	release
	end
TwinleafTown_MainHouse_1F_EventScript_SNMom2:
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomC, MSGBOX_DEFAULT
	release
	end

TwinleafTown_MainHouse_1F_Text_MomTalk:
	.string "Your POKéMON don't ask where you're\n"
	.string "taking them. That's a lot of trust.\l"
	.string "Rest now and then and earn it.$"

TwinleafTown_MainHouse_1F_Text_SNMomPost:
	.string "So it's true, you won the League.\n"
	.string "Everybody in town\l"
	.string "says they knew you.\l"
	.string "I at least can say you slept here.$"

TwinleafTown_MainHouse_1F_Text_SNMomRest:
	.string "Come in. There's a bed upstairs and\n"
	.string "room for your POKéMON. Rest a while.$"

TwinleafTown_MainHouse_1F_Text_SNMomA:
	.string "Most guests tell me what they've won.\n"
	.string "The interesting ones tell me\l"
	.string "what they'd do differently.$"

TwinleafTown_MainHouse_1F_Text_SNMomB:
	.string "Barry slept here once, for a bet,\n"
	.string "to see if he could sit still a whole\l"
	.string "night. He lost at two in the morning.$"

TwinleafTown_MainHouse_1F_Text_SNMomC:
	.string "Don't leave money on the table.\n"
	.string "Leave me a story.\l"
	.string "Money I get from other people.$"

TwinleafTown_MainHouse_1F_Text_SNMomRestMorning:
	.string "Early start? There's hot coffee.\n"
	.string "Rest a while before you go on.$"

TwinleafTown_MainHouse_1F_Text_SNMomRestNight:
	.string "I've just set the table, and I always\n"
	.string "cook too much. Sit down and rest.$"

TwinleafTown_MainHouse_1F_Text_SNMomRestLate:
	.string "At this hour nobody is\n"
	.string "running to anything.\l"
	.string "They're running from something. Rest,\l"
	.string "and tomorrow you'll see it smaller.$"

TwinleafTown_MainHouse_1F_Text_SNMomWorried:
	.string "I saw the news about the lakes.\n"
	.string "I left the light on in case somebody\l"
	.string "couldn't get home. I'm glad it was you.$"
