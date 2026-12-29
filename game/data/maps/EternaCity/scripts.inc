EternaCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaCity_OnTransition
	.byte 0

EternaCity_EventScript_PtNpc7::
	setvar VAR_0x8004, SINNOH_SITE_ETERNA
	callnative SinnohSites_ScrIsRocketOwner
	goto_if_eq VAR_RESULT, TRUE, SinnohSites_EventScript_Neighbor
	lock
	faceplayer
	goto_if_ge VAR_SINNOH_STORY, 28, EternaCity_EventScript_PtNpc7After
	msgbox EternaCity_Text_PtNpc7, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc7After:
	msgbox EternaCity_Text_PtNpc7After, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc6::
	lock
	faceplayer
	goto_if_ge VAR_SINNOH_STORY, 28, EternaCity_EventScript_PtNpc6After
	msgbox EternaCity_Text_PtNpc6, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc6After:
	msgbox EternaCity_Text_PtNpc6After, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc4::
	lock
	faceplayer
	goto_if_ge VAR_SINNOH_STORY, 28, EternaCity_EventScript_PtNpc4After
	msgbox EternaCity_Text_PtNpc4, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc4After:
	msgbox EternaCity_Text_PtNpc4After, MSGBOX_DEFAULT
	release
	end

@ VAR_SINNOH_STORY here: 27, MAXIE waits by the service door of the TEAM ROCKET building; 28, it is empty.
EternaCity_OnTransition:
	setflag FLAG_SINNOH_HIDE_ETERNA_MAXIE
	call_if_eq VAR_SINNOH_STORY, 27, EternaCity_EventScript_PlaceMaxie
	end

EternaCity_EventScript_PlaceMaxie:
	clearflag FLAG_SINNOH_HIDE_ETERNA_MAXIE
	return

EternaCity_EventScript_Maxie::
	lockall
	applymovement LOCALID_ETERNA_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EternaCity_Text_MaxieServiceDoor, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

EternaCity_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_lt VAR_SINNOH_STORY, 28, EternaCity_EventScript_PtNpc1Bike
	goto_if_set FLAG_SINNOH_RECEIVED_TOGEPI_EGG, EternaCity_EventScript_PtNpc1Bike
	msgbox EternaCity_Text_BreederEgg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EternaCity_EventScript_PtNpc1No
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, EternaCity_EventScript_PtNpc1Full
	setflag FLAG_SINNOH_RECEIVED_TOGEPI_EGG
	giveegg SPECIES_TOGEPI
	playfanfare MUS_OBTAIN_ITEM
	message EternaCity_Text_ReceivedEgg
	waitmessage
	waitfanfare
	msgbox EternaCity_Text_BreederEggCare, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc1No:
	msgbox EternaCity_Text_BreederNo, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc1Full:
	msgbox EternaCity_Text_BreederFull, MSGBOX_DEFAULT
	release
	end

EternaCity_EventScript_PtNpc1Bike:
	msgbox EternaCity_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

EternaCity_Text_PtNpc1:
	.string "If you're visiting ETERNA, you need to\n"
	.string "get yourself a Bicycle and take a ride\l"
	.string "down the Cycling Road.$"

EternaCity_EventScript_PtNpc2::
	msgbox EternaCity_Text_PtNpc2, MSGBOX_NPC
	end

EternaCity_Text_PtNpc2:
	.string "ETERNA CITY's not anything like it was\n"
	.string "before, way back in the day.$"

EternaCity_EventScript_PtNpc3::
	msgbox EternaCity_Text_PtNpc3, MSGBOX_NPC
	end

EternaCity_Text_PtNpc3:
	.string "They say this statue is of a\n"
	.string "POKéMON somebody saw long ago.\l"
	.string "Nobody remembers which one,\l"
	.string "but everybody has an opinion.$"

EternaCity_Text_PtNpc4:
	.string "Ever since Team Rocket\n"
	.string "moved into that building,\l"
	.string "people walk faster past it.\p"
	.string "Nobody has said anything to us.\n"
	.string "That's how it starts.$"

EternaCity_EventScript_PtNpc5::
	msgbox EternaCity_Text_PtNpc5, MSGBOX_NPC
	end

EternaCity_Text_PtNpc5:
	.string "They say this is an old city.\p"
	.string "It doesn't look it, though. Not with all\n"
	.string "these tall buildings.$"

EternaCity_Text_PtNpc6:
	.string "My friend says Team Rocket\n"
	.string "took his POKéMON. I told him\l"
	.string "he must have misunderstood.\p"
	.string "He hasn't spoken to me since.\n"
	.string "Maybe I'm the one who misunderstood.$"

EternaCity_Text_PtNpc7:
	.string "The bike shop is closed. The owner\n"
	.string "hasn't been seen for days, and he\l"
	.string "used to open even when it snowed.$"

EternaCity_EventScript_PtNpc8::
	msgbox EternaCity_Text_PtNpc8, MSGBOX_NPC
	end

EternaCity_Text_PtNpc8:
	.string "Oh, wow! You got a Bicycle!\p"
	.string "You can ride down Cycling Road and end\n"
	.string "up in HEARTHOME CITY.\p"
	.string "It's a fast and fun ride. You should\n"
	.string "check it out!$"

EternaCity_EventScript_Sign1::
	msgbox EternaCity_Text_Sign1, MSGBOX_SIGN
	end

EternaCity_Text_Sign1:
	.string "ETERNA CITY\p"
	.string "A city that remembers the past.$"

EternaCity_EventScript_Sign2::
	msgbox EternaCity_Text_Sign2, MSGBOX_SIGN
	end

EternaCity_Text_Sign2:
	.string "ETERNA CITY\p"
	.string "A city that remembers the past.$"

EternaCity_EventScript_Sign3::
	msgbox EternaCity_Text_Sign3, MSGBOX_SIGN
	end

EternaCity_Text_Sign3:
	.string "POKéMON CENTER\p"
	.string "Heal your POKéMON!$"

EternaCity_EventScript_Sign4::
	msgbox EternaCity_Text_Sign4, MSGBOX_SIGN
	end

EternaCity_Text_Sign4:
	.string "UNDERGROUND MAN'S HOUSE$"

EternaCity_EventScript_PtNpc9::
	msgbox EternaCity_Text_PtNpc9, MSGBOX_NPC
	end

EternaCity_Text_PtNpc9:
	.string "Oh, don't tell me you don't have an\n"
	.string "Explorer Kit?\p"
	.string "You should have a word with the man\n"
	.string "next door to the POKéMON CENTER.$"

EternaCity_Text_PtNpc4After:
	.string "The building is empty.\n"
	.string "Now people stop in front of\l"
	.string "it and say they always knew.$"

EternaCity_Text_PtNpc6After:
	.string "My friend has his POKéMON back.\n"
	.string "I told him I was sorry\l"
	.string "for not believing him.\p"
	.string "He said it was all right.\n"
	.string "It took him a while to say it.$"

EternaCity_Text_PtNpc7After:
	.string "The bike shop is open again.\n"
	.string "I went in just to say good morning.$"

EternaCity_Text_MaxieServiceDoor:
	.string "Maxie: The front door has two locks.\n"
	.string "The service door has none. People who\l"
	.string "think they're important never think\l"
	.string "about the person who mops the floor.\p"
	.string "I know that from experience.$"

EternaCity_Text_BreederEgg:
	.string "Among the POKéMON they had\n"
	.string "locked up, there was an Egg.\l"
	.string "Nobody has claimed it.\p"
	.string "I have too many to look after\n"
	.string "already. Would you take care of it?$"

EternaCity_Text_ReceivedEgg:
	.string "{PLAYER} received the Egg!$"

EternaCity_Text_BreederEggCare:
	.string "Walk with it and talk to it.\n"
	.string "They say it doesn't matter\l"
	.string "what you tell it, only how.$"

EternaCity_Text_BreederNo:
	.string "I understand. It's better to say no\n"
	.string "than to say yes and forget about it.$"

EternaCity_Text_BreederFull:
	.string "You have no room for it. Come back\n"
	.string "when you do. I'll keep it warm.$"
