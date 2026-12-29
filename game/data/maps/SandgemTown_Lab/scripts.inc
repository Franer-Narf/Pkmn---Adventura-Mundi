SandgemTown_Lab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SandgemTown_Lab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SandgemTown_Lab_OnFrame
	.byte 0

@ VAR_SINNOH_STORY here: below 11, nobody has met LUCAS and DAWN; 11, the player is choosing; 12, PROF.
@ ROWAN has gone to JUBILIFE CITY with his notebooks; above that, he is back.
SandgemTown_Lab_OnTransition:
	setflag FLAG_SINNOH_HIDE_LAB_TEAM
	setflag FLAG_SINNOH_HIDE_LAB_BALLS
	setflag FLAG_SINNOH_HIDE_LAB_ROWAN
	goto_if_eq VAR_SINNOH_STORY, 12, SandgemTown_Lab_OnTransition_End
	clearflag FLAG_SINNOH_HIDE_LAB_ROWAN
	goto_if_gt VAR_SINNOH_STORY, 12, SandgemTown_Lab_OnTransition_End
	clearflag FLAG_SINNOH_HIDE_LAB_TEAM
	clearflag FLAG_SINNOH_HIDE_LAB_BALLS
	goto_if_eq VAR_SINNOH_STORY, 11, SandgemTown_Lab_OnTransition_End
	setvar VAR_TEMP_1, 1
SandgemTown_Lab_OnTransition_End:
	end

SandgemTown_Lab_OnFrame:
	map_script_2 VAR_TEMP_1, 1, SandgemTown_Lab_EventScript_Meeting
	.2byte 0

SandgemTown_Lab_EventScript_Meeting::
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 7, 6, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	sn_walkto LOCALID_SANDGEM_LAB_LEON, 7, 5, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, SandgemTown_Lab_EventScript_LeonHelloMale
	call_if_eq VAR_RESULT, FEMALE, SandgemTown_Lab_EventScript_LeonHelloFemale
	closemessage
	sn_walkto LOCALID_SANDGEM_LAB_LEON, 7, 4, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	msgbox SandgemTown_Lab_Text_MayaBalls, MSGBOX_DEFAULT
	msgbox SandgemTown_Lab_Text_RowanStarters, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_MET_ASSISTANTS
	setvar VAR_SINNOH_STORY, 11
	releaseall
	end

SandgemTown_Lab_EventScript_LeonHelloMale:
	msgbox SandgemTown_Lab_Text_LeonHelloMale, MSGBOX_DEFAULT
	return

SandgemTown_Lab_EventScript_LeonHelloFemale:
	msgbox SandgemTown_Lab_Text_LeonHelloFemale, MSGBOX_DEFAULT
	return

SandgemTown_Lab_EventScript_Rowan::
	lock
	faceplayer
	goto_if_lt VAR_SINNOH_STORY, 12, SandgemTown_Lab_EventScript_RowanStarters
	msgbox SandgemTown_Lab_Text_RowanAgain, MSGBOX_DEFAULT
	release
	end

SandgemTown_Lab_EventScript_RowanStarters:
	msgbox SandgemTown_Lab_Text_RowanStarters, MSGBOX_DEFAULT
	release
	end

SandgemTown_Lab_EventScript_Leon::
	msgbox SandgemTown_Lab_Text_LeonWaits, MSGBOX_NPC
	end

SandgemTown_Lab_EventScript_Maya::
	msgbox SandgemTown_Lab_Text_MayaBalls, MSGBOX_NPC
	end

SandgemTown_Lab_EventScript_Aide1::
	msgbox SandgemTown_Lab_Text_Aide1, MSGBOX_NPC
	end

SandgemTown_Lab_EventScript_Aide2::
	msgbox SandgemTown_Lab_Text_Aide2, MSGBOX_NPC
	end

SandgemTown_Lab_EventScript_Bookshelf::
	msgbox SandgemTown_Lab_Text_Bookshelf, MSGBOX_SIGN
	end

@ To a girl named Ari, PROF. BIRCH is the mayor of the forest.
SandgemTown_Lab_EventScript_PC::
	lockall
	callnative RivalVariant_ScrGet
	goto_if_eq VAR_RESULT, RIVAL_VARIANT_FRANER, SandgemTown_Lab_EventScript_PCMayor
	msgbox SandgemTown_Lab_Text_PC, MSGBOX_DEFAULT
	releaseall
	end

SandgemTown_Lab_EventScript_PCMayor:
	msgbox SandgemTown_Lab_Text_PCMayor, MSGBOX_DEFAULT
	releaseall
	end

@ VAR_SINNOH_STARTER_MON: 0 TURTWIG, 1 CHIMCHAR, 2 PIPLUP. VAR_TEMP_2 keeps it until the POKéMON is given.
SandgemTown_Lab_EventScript_Turtwig::
	lockall
	setvar VAR_TEMP_2, 0
	showmonpic SPECIES_TURTWIG, 10, 3
	msgbox SandgemTown_Lab_Text_TakeTurtwig, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SandgemTown_Lab_EventScript_NotYet
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TURTWIG
	givemon SPECIES_TURTWIG, 5
	goto SandgemTown_Lab_EventScript_StarterGiven

SandgemTown_Lab_EventScript_Chimchar::
	lockall
	setvar VAR_TEMP_2, 1
	showmonpic SPECIES_CHIMCHAR, 10, 3
	msgbox SandgemTown_Lab_Text_TakeChimchar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SandgemTown_Lab_EventScript_NotYet
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIMCHAR
	givemon SPECIES_CHIMCHAR, 5
	goto SandgemTown_Lab_EventScript_StarterGiven

SandgemTown_Lab_EventScript_Piplup::
	lockall
	setvar VAR_TEMP_2, 2
	showmonpic SPECIES_PIPLUP, 10, 3
	msgbox SandgemTown_Lab_Text_TakePiplup, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SandgemTown_Lab_EventScript_NotYet
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PIPLUP
	givemon SPECIES_PIPLUP, 5
SandgemTown_Lab_EventScript_StarterGiven:
	hidemonpic
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	copyvar VAR_TEMP_3, VAR_RESULT
	copyvar VAR_SINNOH_STARTER_MON, VAR_TEMP_2
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	playfanfare MUS_OBTAIN_ITEM
	message SandgemTown_Lab_Text_ReceivedStarter
	waitmessage
	waitfanfare
	removeobject VAR_LAST_TALKED
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, SandgemTown_Lab_EventScript_NicknameStarter
	call_if_eq VAR_TEMP_3, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	closemessage
	setvar VAR_SINNOH_STORY, 12
	sn_playerface LOCALID_SANDGEM_LAB_ROWAN
	waitmovement 0
	msgbox SandgemTown_Lab_Text_RowanAfter, MSGBOX_DEFAULT
	sn_playerface LOCALID_SANDGEM_LAB_MAYA
	waitmovement 0
	msgbox SandgemTown_Lab_Text_MayaLeaves, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_SANDGEM_LAB_LEON, 6, 11, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	delay 16
	sn_walkto LOCALID_SANDGEM_LAB_MAYA, 7, 11, SN_SPEED_FAST, DIR_SOUTH, 0, 1
	waitmovement LOCALID_SANDGEM_LAB_LEON
	waitmovement LOCALID_SANDGEM_LAB_MAYA
	playse SE_EXIT
	removeobject LOCALID_SANDGEM_LAB_LEON
	removeobject LOCALID_SANDGEM_LAB_MAYA
	releaseall
	end

SandgemTown_Lab_EventScript_NotYet:
	hidemonpic
	msgbox SandgemTown_Lab_Text_LeonWaits, MSGBOX_DEFAULT
	releaseall
	end

SandgemTown_Lab_EventScript_NicknameStarter:
	goto_if_eq VAR_TEMP_3, MON_GIVEN_TO_PC, Common_EventScript_NameReceivedBoxMon
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

SandgemTown_Lab_Text_LeonHelloMale:
	.string "Lucas: Hello! It's an honor\n"
	.string "to have a Champion here.\l"
	.string "Maybe you could teach me some day.$"

SandgemTown_Lab_Text_LeonHelloFemale:
	.string "Lucas: Hello! It's an honor\n"
	.string "to have a Champion here.\l"
	.string "Maybe you could teach me some day.$"

SandgemTown_Lab_Text_MayaBalls:
	.string "Dawn: All three have eaten\n"
	.string "well and are in a good mood.\l"
	.string "Take your time choosing.$"

SandgemTown_Lab_Text_RowanStarters:
	.string "Rowan: Turtwig will carry\n"
	.string "whatever you ask of it.\p"
	.string "Chimchar will put you to the test.\p"
	.string "Piplup won't take help\n"
	.string "even when it needs it.\p"
	.string "None of them is better.\n"
	.string "It depends on what you have to learn.$"

SandgemTown_Lab_Text_LeonWaits:
	.string "Lucas: I took a week to choose mine.\n"
	.string "Nobody here is going to rush you.$"

SandgemTown_Lab_Text_TakeTurtwig:
	.string "Do you want to travel with Turtwig?$"

SandgemTown_Lab_Text_TakeChimchar:
	.string "Do you want to travel with Chimchar?$"

SandgemTown_Lab_Text_TakePiplup:
	.string "Do you want to travel with Piplup?$"

SandgemTown_Lab_Text_ReceivedStarter:
	.string "{PLAYER} received {STR_VAR_1}\n"
	.string "from Professor Rowan!$"

SandgemTown_Lab_Text_RowanAfter:
	.string "Rowan: Your Pokédex already knows\n"
	.string "many regions, and you don't need\l"
	.string "another one. Keep filling it here.\p"
	.string "But tell me how POKéMON live,\n"
	.string "not just where.$"

SandgemTown_Lab_Text_MayaLeaves:
	.string "Dawn: We'll take another route.\n"
	.string "If our notes don't match yours,\l"
	.string "all the better.\p"
	.string "It will mean somebody looked twice.$"

SandgemTown_Lab_Text_RowanAgain:
	.string "Rowan: A good question is worth\n"
	.string "more to me than a full Pokédex.\l"
	.string "Bring me both when you can.$"

SandgemTown_Lab_Text_Aide1:
	.string "The Professor says little.\n"
	.string "Learn to measure his silences.\l"
	.string "The short ones mean he agrees.$"

SandgemTown_Lab_Text_Aide2:
	.string "We record where every POKéMON\n"
	.string "sleeps, what it eats and what scares\l"
	.string "it. That last one takes the longest.$"

SandgemTown_Lab_Text_Bookshelf:
	.string "Dozens of notebooks, all in the same\n"
	.string "small handwriting. One of them says\l"
	.string "“Calls. How they find their way home”.$"

SandgemTown_Lab_Text_PC:
	.string "There's an e-mail from\n"
	.string "Professor Birch. The subject\l"
	.string "is a single question mark.$"

SandgemTown_Lab_Text_PCMayor:
	.string "There's an e-mail from the mayor\n"
	.string "of the forest. The subject\l"
	.string "is a single question mark.$"
