IronIsland_B2F_Left_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IronIsland_B2F_Left_OnTransitionSN
	.byte 0

IronIsland_B2F_Left_OnTransitionSN:
	setflag FLAG_SINNOH_HIDE_IRON_GRUNT1
	call_if_not_defeated TRAINER_SINNOH_ROCKET_IRON_1, IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNTS
	call IronIsland_B2F_Left_EventScript_SNVis_IRON_RILEY_B2F
	end

IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNTS:
	goto_if_unset FLAG_SINNOH_RECEIVED_HM_STRENGTH, IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNTS_End
	clearflag FLAG_SINNOH_HIDE_IRON_GRUNT1
IronIsland_B2F_Left_EventScript_SNVis_IRON_GRUNTS_End:
	return

IronIsland_B2F_Left_EventScript_SNVis_IRON_RILEY_B2F:
	setflag FLAG_SINNOH_HIDE_IRON_RILEY_B2F
	goto_if_unset FLAG_SINNOH_RECEIVED_HM_STRENGTH, IronIsland_B2F_Left_EventScript_SNVis_IRON_RILEY_B2F_End
	goto_if_set FLAG_SINNOH_RECEIVED_RIOLU_EGG, IronIsland_B2F_Left_EventScript_SNVis_IRON_RILEY_B2F_End
	clearflag FLAG_SINNOH_HIDE_IRON_RILEY_B2F
IronIsland_B2F_Left_EventScript_SNVis_IRON_RILEY_B2F_End:
	return

@ Riley waits by the stairs and comes running when the player finds the grunts.
IronIsland_B2F_Left_EventScript_SNIronGrunts::
	goto_if_set FLAG_SINNOH_HIDE_IRON_GRUNT1, IronIsland_B2F_Left_EventScript_SNIronGrunts_End
	lockall
	setvar VAR_TEMP_E, 1
	setflag FLAG_SINNOH_IRON_RILEY_TEAM
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_SN_IRON_GRUNT1, Common_Movement_ExclamationMark
	applymovement LOCALID_SN_IRON_GRUNT2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox IronIsland_B2F_Left_Text_SNG1, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_Text_SNG2, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_SN_IRON_RILEY_B2F
	clearflag FLAG_SINNOH_HIDE_IRON_RILEY_B2F
	setobjectxyperm LOCALID_SN_IRON_RILEY_B2F, 25, 35
	addobject LOCALID_SN_IRON_RILEY_B2F
	sn_walktoplayer LOCALID_SN_IRON_RILEY_B2F, SN_SPEED_FAST
	waitmovement LOCALID_SN_IRON_RILEY_B2F
	sn_playerface LOCALID_SN_IRON_RILEY_B2F
	waitmovement 0
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_Ethics, MSGBOX_DEFAULT
	call Sinnoh_EventScript_ChooseTeam
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_IRON_1, IronIsland_B2F_Left_EventScript_SNIronGrunts_DA, TRAINER_SINNOH_ROCKET_IRON_2, IronIsland_B2F_Left_EventScript_SNIronGrunts_DB, PARTNER_RILEY
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	settrainerflag TRAINER_SINNOH_ROCKET_IRON_1
	settrainerflag TRAINER_SINNOH_ROCKET_IRON_2
	msgbox IronIsland_B2F_Left_EventScript_SNIronGrunts_Post1, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_EventScript_SNIronGrunts_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_SINNOH_HIDE_IRON_GRUNT1
	removeobject LOCALID_SN_IRON_GRUNT1
	removeobject LOCALID_SN_IRON_GRUNT2
	fadescreen FADE_FROM_BLACK
	sn_playerface LOCALID_SN_IRON_RILEY_B2F
	waitmovement 0
	call IronIsland_B2F_Left_EventScript_SNRiley_GiveEgg
	releaseall
IronIsland_B2F_Left_EventScript_SNIronGrunts_End:
	end

IronIsland_B2F_Left_EventScript_Damon::
	trainerbattle_single TRAINER_SINNOH_ROSE_5, IronIsland_B2F_Left_Text_DamonIntro, IronIsland_B2F_Left_Text_DamonDefeat
	msgbox IronIsland_B2F_Left_Text_DamonPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_DamonIntro:
	.string "Every good Hiker gets a boost of\n"
	.string "energy when surrounded by boulders!\p"
	.string "Wrooooar! Coming at you! Let me blow\n"
	.string "off some steam!$"

IronIsland_B2F_Left_Text_DamonDefeat:
	.string "Whew… Crazy, delicious sugar! I think\n"
	.string "I’ve calmed down now…$"

IronIsland_B2F_Left_Text_DamonPost:
	.string "If it’s called a mountain, you can be\n"
	.string "sure I’ll be climbing it.\p"
	.string "Even if it’s a mountain of food, I’ll\n"
	.string "still be stickin’ my flag on top!$"

IronIsland_B2F_Left_EventScript_Maurice::
	trainerbattle_single TRAINER_SINNOH_DUSTY_1, IronIsland_B2F_Left_Text_MauriceIntro, IronIsland_B2F_Left_Text_MauriceDefeat
	msgbox IronIsland_B2F_Left_Text_MauricePost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_MauriceIntro:
	.string "When you’re up in the mountains, a\n"
	.string "battle’d do for a proper greeting!$"

IronIsland_B2F_Left_Text_MauriceDefeat:
	.string "Yahoo!$"

IronIsland_B2F_Left_Text_MauricePost:
	.string "Actually, when you’re up in the\n"
	.string "mountains, a simple hi’d do if\p"
	.string "you walk past someone.\p"
	.string "Oh, and this isn’t the mountains.$"

IronIsland_B2F_Left_EventScript_Kendal::
	trainerbattle_single TRAINER_SINNOH_DUSTY_2, IronIsland_B2F_Left_Text_KendalIntro, IronIsland_B2F_Left_Text_KendalDefeat
	msgbox IronIsland_B2F_Left_Text_KendalPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_KendalIntro:
	.string "I’ll pound the fear of my fists into you\n"
	.string "all karate style, punk!$"

IronIsland_B2F_Left_Text_KendalDefeat:
	.string "I’m so sorry… I got a bit mouthy there,\n"
	.string "didn’t I?$"

IronIsland_B2F_Left_Text_KendalPost:
	.string "So, I’m gonna try and shatter steel!\p"
	.string "I wonder how many more years it would\n"
	.string "take for me to do that?$"

IronIsland_B2F_Left_EventScript_Tyler::
	trainerbattle_single TRAINER_SINNOH_DUSTY_3, IronIsland_B2F_Left_Text_TylerIntro, IronIsland_B2F_Left_Text_TylerDefeat
	msgbox IronIsland_B2F_Left_Text_TylerPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_TylerIntro:
	.string "Beating you would be my 100th straight\n"
	.string "win! Here’s to a fun battle!$"

IronIsland_B2F_Left_Text_TylerDefeat:
	.string "How could I lose now?! This is beyond\n"
	.string "aggravating!$"

IronIsland_B2F_Left_Text_TylerPost:
	.string "I wish I could beat Maylene in\n"
	.string "Veilstone City one day…$"

IronIsland_B2F_Left_EventScript_Brendon::
	trainerbattle_single TRAINER_SINNOH_DUSTY_4, IronIsland_B2F_Left_Text_BrendonIntro, IronIsland_B2F_Left_Text_BrendonDefeat
	msgbox IronIsland_B2F_Left_Text_BrendonPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_BrendonIntro:
	.string "Hey! This is no playground! If you’re\n"
	.string "gonna play, battle me!$"

IronIsland_B2F_Left_Text_BrendonDefeat:
	.string "You played me like an amateur!$"

IronIsland_B2F_Left_Text_BrendonPost:
	.string "They were going to close this place up\n"
	.string "so no one could get in.\p"
	.string "But, they left it open so people and\n"
	.string "POKéMON can get together here.$"

IronIsland_B2F_Left_EventScript_Quentin::
	trainerbattle_single TRAINER_SINNOH_DUSTY_5, IronIsland_B2F_Left_Text_QuentinIntro, IronIsland_B2F_Left_Text_QuentinDefeat
	msgbox IronIsland_B2F_Left_Text_QuentinPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_QuentinIntro:
	.string "The Canalave Gym folks use this place\n"
	.string "as their training grounds.$"

IronIsland_B2F_Left_Text_QuentinDefeat:
	.string "Maybe I should head to the Gym and\n"
	.string "work out there…$"

IronIsland_B2F_Left_Text_QuentinPost:
	.string "Roark spent his childhood playing here,\n"
	.string "I think…$"

IronIsland_B2F_Left_EventScript_Jonah::
	trainerbattle_single TRAINER_SINNOH_LOLA_1, IronIsland_B2F_Left_Text_JonahIntro, IronIsland_B2F_Left_Text_JonahDefeat
	msgbox IronIsland_B2F_Left_Text_JonahPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_JonahIntro:
	.string "If we were to battle, your POKéMON\n"
	.string "would become tougher.\p"
	.string "Likewise, my POKéMON would also become\n"
	.string "tougher.\p"
	.string "It’s all good. This calls for a battle!$"

IronIsland_B2F_Left_Text_JonahDefeat:
	.string "You know, I would have really enjoyed a\n"
	.string "win there. Would’ve been real nice.$"

IronIsland_B2F_Left_Text_JonahPost:
	.string "This mine’s been abandoned, but now\n"
	.string "it’s home to many POKéMON.\p"
	.string "I guess everything finds a place to\n"
	.string "call home someday…$"

IronIsland_B2F_Left_EventScript_Brenda::
	trainerbattle_single TRAINER_SINNOH_LOLA_2, IronIsland_B2F_Left_Text_BrendaIntro, IronIsland_B2F_Left_Text_BrendaDefeat
	msgbox IronIsland_B2F_Left_Text_BrendaPost, MSGBOX_AUTOCLOSE
	end

IronIsland_B2F_Left_Text_BrendaIntro:
	.string "Tough POKéMON… Tough Trainers…\p"
	.string "You tell me, where else can I find a\n"
	.string "place as good as this to train?$"

IronIsland_B2F_Left_Text_BrendaDefeat:
	.string "That was good. You’ve bonded well with\n"
	.string "your POKéMON.$"

IronIsland_B2F_Left_Text_BrendaPost:
	.string "Tough POKéMON… Tough Trainers…\p"
	.string "Their strength comes from their bond.\n"
	.string "And that’s something that can be\p"
	.string "made stronger anywhere.$"

IronIsland_B2F_Left_EventScript_SNRiley::
	lock
	faceplayer
IronIsland_B2F_Left_EventScript_SNRiley_Main:
	goto_if_set FLAG_SINNOH_HIDE_IRON_GRUNT1, IronIsland_B2F_Left_EventScript_SNRiley_EggTalk
	goto_if_set FLAG_SINNOH_IRON_RILEY_TEAM, IronIsland_B2F_Left_EventScript_SNRiley_Heal
	setflag FLAG_SINNOH_IRON_RILEY_TEAM
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_Team, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNRileyHealNow
IronIsland_B2F_Left_EventScript_SNRiley_EggTalk:
	call IronIsland_B2F_Left_EventScript_SNRiley_GiveEgg
	release
	end

@ Riley waits by the stairs.
IronIsland_B2F_Left_EventScript_SNRiley_Heal:
	random 5
	switch VAR_RESULT
	case 0, IronIsland_B2F_Left_EventScript_SNRileyChat0
	case 1, IronIsland_B2F_Left_EventScript_SNRileyChat1
	case 2, IronIsland_B2F_Left_EventScript_SNRileyChat2
	case 3, IronIsland_B2F_Left_EventScript_SNRileyChat3
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_Restless, MSGBOX_DEFAULT
IronIsland_B2F_Left_EventScript_SNRileyHealNow:
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_HealInfo, MSGBOX_DEFAULT
	release
	end

IronIsland_B2F_Left_EventScript_SNRiley_GiveEgg:
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_Egg, MSGBOX_DEFAULT
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, IronIsland_B2F_Left_EventScript_SNRiley_NoRoom
	giveegg SPECIES_RIOLU
	playfanfare MUS_OBTAIN_ITEM
	message IronIsland_B2F_Left_EventScript_SNRiley_GotEgg
	waitfanfare
	waitmessage
	setflag FLAG_SINNOH_RECEIVED_RIOLU_EGG
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_Places, MSGBOX_DEFAULT
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_Bye, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_IRON_RILEY_B2F
	setflag FLAG_SINNOH_HIDE_IRON_RILEY_B2F
	fadescreen FADE_FROM_BLACK
	return
IronIsland_B2F_Left_EventScript_SNRiley_NoRoom:
	msgbox IronIsland_B2F_Left_EventScript_SNRiley_NoRoomT, MSGBOX_DEFAULT
	return

IronIsland_B2F_Left_EventScript_SNRiley_Team:
	.string "Riley: {PLAYER}, I'm glad to see you.\n"
	.string "The Pokémon are restless today.\p"
	.string "Let's share the work. You look\n"
	.string "further in and I'll watch the stairs.\l"
	.string "If I hear anything odd,\l"
	.string "I'll come running.$"

IronIsland_B2F_Left_EventScript_SNRiley_HealInfo:
	.string "Riley: Your Pokémon are fine.\n"
	.string "Come back whenever they need it.$"

IronIsland_B2F_Left_EventScript_SNRiley_Restless:
	.string "Riley: The Pokémon on this\n"
	.string "island aren't usually like this.\p"
	.string "They only hide when somebody\n"
	.string "has frightened them.\l"
	.string "Let's not take too long.$"

IronIsland_B2F_Left_EventScript_SNRiley_Egg:
	.string "Riley: Thank you. I couldn't have done\n"
	.string "it alone, and I don't mind saying so.\p"
	.string "I've been looking after an Egg.\n"
	.string "I'd like you to have it.$"

IronIsland_B2F_Left_EventScript_SNRiley_GotEgg:
	.string "{PLAYER} received an Egg from Riley!$"

IronIsland_B2F_Left_EventScript_SNRiley_Places:
	.string "Riley: I've only been able to\n"
	.string "show it a mine and an island.\p"
	.string "You travel a lot. Let it see the world.$"

IronIsland_B2F_Left_EventScript_SNRiley_NoRoomT:
	.string "Riley: Your team is full,\n"
	.string "and I'm not going to make you\l"
	.string "leave anyone behind in a hurry.\p"
	.string "Take your time.\n"
	.string "You'll find me by the stairs.$"

IronIsland_B2F_Left_EventScript_SNRiley_Bye:
	.string "Riley: I've trained alone for years.\n"
	.string "Today I've learned more\l"
	.string "than in all that time.\p"
	.string "Take care on the way out.\n"
	.string "I hope that we meet again.$"

IronIsland_B2F_Left_EventScript_SNRileyMeetLow::
	call IronIsland_B2F_Left_EventScript_SNRileyMeet_Check
	lockall
	applymovement LOCALID_SN_IRON_RILEY_B2F, IronIsland_B2F_Left_EventScript_SNRileyMeet_ML
	waitmovement 0
	goto IronIsland_B2F_Left_EventScript_SNRileyMeet_Go
IronIsland_B2F_Left_EventScript_SNRileyMeetHigh::
	call IronIsland_B2F_Left_EventScript_SNRileyMeet_Check
	lockall
	applymovement LOCALID_SN_IRON_RILEY_B2F, IronIsland_B2F_Left_EventScript_SNRileyMeet_MH
	waitmovement 0
IronIsland_B2F_Left_EventScript_SNRileyMeet_Go:
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	setvar VAR_TEMP_F, 1
	goto IronIsland_B2F_Left_EventScript_SNRiley_Main
IronIsland_B2F_Left_EventScript_SNRileyMeet_Check:
	goto_if_set FLAG_SINNOH_HIDE_IRON_RILEY_B2F, IronIsland_B2F_Left_EventScript_SNRileyMeet_Stop
	goto_if_set FLAG_SINNOH_HIDE_IRON_GRUNT1, IronIsland_B2F_Left_EventScript_SNRileyMeet_Stop
	goto_if_set FLAG_SINNOH_IRON_RILEY_TEAM, IronIsland_B2F_Left_EventScript_SNRileyMeet_Stop
	return
IronIsland_B2F_Left_EventScript_SNRileyMeet_Stop:
	setvar VAR_TEMP_F, 1
	end
IronIsland_B2F_Left_EventScript_SNRileyMeet_ML:
	emote_exclamation_mark
	walk_right
	step_end
IronIsland_B2F_Left_EventScript_SNRileyMeet_MH:
	emote_exclamation_mark
	walk_up
	walk_right
	step_end

IronIsland_B2F_Left_EventScript_SNRileyChat0:
	msgbox IronIsland_B2F_Left_Text_SNRileyChat0, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNRileyHealNow

IronIsland_B2F_Left_EventScript_SNRileyChat1:
	msgbox IronIsland_B2F_Left_Text_SNRileyChat1, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNRileyHealNow

IronIsland_B2F_Left_EventScript_SNRileyChat2:
	msgbox IronIsland_B2F_Left_Text_SNRileyChat2, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNRileyHealNow

IronIsland_B2F_Left_EventScript_SNRileyChat3:
	msgbox IronIsland_B2F_Left_Text_SNRileyChat3, MSGBOX_DEFAULT
	goto IronIsland_B2F_Left_EventScript_SNRileyHealNow

IronIsland_B2F_Left_Text_SNRileyChat0:
	.string "Riley: Ha, you're right. To train\n"
	.string "here you need a lot of free time,\l"
	.string "or a lot to think about.$"

IronIsland_B2F_Left_Text_SNRileyChat1:
	.string "Riley: This mine fed half of Canalave.\n"
	.string "When the iron ran out, people left\l"
	.string "their tools hanging on the wall.\p"
	.string "I like to think they\n"
	.string "meant to come back.$"

IronIsland_B2F_Left_Text_SNRileyChat2:
	.string "Riley: Byron, the Canalave Gym Leader,\n"
	.string "offered me his post.\p"
	.string "I told him to talk to his son Roark\n"
	.string "first. There are doors that shouldn't\l"
	.string "be crossed ahead of others.$"

IronIsland_B2F_Left_Text_SNRileyChat3:
	.string "Riley: Steel against Steel.\n"
	.string "Neither one gives way,\l"
	.string "and the battle drags on.\p"
	.string "I've argued with myself like that.\n"
	.string "The one who finally listens wins.$"

IronIsland_B2F_Left_Text_SNG1:
	.string "Grunt: It says here “loading area”.\n"
	.string "Nobody said the load would bite.$"

IronIsland_B2F_Left_Text_SNG2:
	.string "Grunt: The mine is closed,\n"
	.string "the island is empty and nobody\l"
	.string "asks questions. It was perfect.\p"
	.string "Until you came down.$"

IronIsland_B2F_Left_EventScript_SNRiley_Ethics:
	.string "Riley: I heard the\n"
	.string "cages from upstairs.\p"
	.string "I came here for years to be alone.\n"
	.string "I never thought about who\l"
	.string "else was hiding down here.\p"
	.string "Let's do this together, {PLAYER}.$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_DA:
	.string "And I'd asked for a quiet post.$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_DB:
	.string "Closed for inventory.$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_Post1:
	.string "Grunt: We'll open the cages ourselves.\n"
	.string "They already look at us badly enough.$"

IronIsland_B2F_Left_EventScript_SNIronGrunts_After:
	.string "Grunt: How do I put\n"
	.string "this in the report?\p"
	.string "Grunt: Write “the load has left”.\n"
	.string "It's true.$"
