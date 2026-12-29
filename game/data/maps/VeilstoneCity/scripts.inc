VeilstoneCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VeilstoneCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VeilstoneCity_OnFrame
	.byte 0

@ Once the three lakes are free, the key falls right in front of the player.
VeilstoneCity_EventScript_PlaceHQ:
	setflag FLAG_SINNOH_HIDE_HQ_KEY_PAIR
	setflag FLAG_SINNOH_HIDE_HQ_ALLIES
	goto_if_ne VAR_SINNOH_STORY, 31, VeilstoneCity_EventScript_PlaceHQEnd
	goto_if_set FLAG_SINNOH_KEY_GALACTIC_KEY, VeilstoneCity_EventScript_PlaceHQAllies
	goto_if_unset FLAG_SINNOH_LAKE_VALOR_DONE, VeilstoneCity_EventScript_PlaceHQEnd
	goto_if_unset FLAG_SINNOH_LAKE_VERITY_DONE, VeilstoneCity_EventScript_PlaceHQEnd
	goto_if_unset FLAG_SINNOH_LAKE_ACUITY_DONE, VeilstoneCity_EventScript_PlaceHQEnd
	clearflag FLAG_SINNOH_HIDE_HQ_KEY_PAIR
	setvar VAR_TEMP_5, 1
VeilstoneCity_EventScript_PlaceHQEnd:
	return

VeilstoneCity_EventScript_PlaceHQAllies:
	clearflag FLAG_SINNOH_HIDE_HQ_ALLIES
	return

VeilstoneCity_EventScript_Key::
	lockall
	setvar VAR_TEMP_5, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 43, 19, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	playse SE_PIN
	delay 40
	msgbox VeilstoneCity_Text_MariaKeyFell, MSGBOX_DEFAULT
	msgbox VeilstoneCity_Text_ManuIKnow, MSGBOX_DEFAULT
	msgbox VeilstoneCity_Text_MariaIfCaught, MSGBOX_DEFAULT
	msgbox VeilstoneCity_Text_ManuLookAway, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_HQ_MARIA, 49, 11, SN_SPEED_FAST, 0, 0, 0
	sn_walkto LOCALID_HQ_MANU, 48, 11, SN_SPEED_FAST, 0, 0, 1
	waitmovement LOCALID_HQ_MARIA
	waitmovement LOCALID_HQ_MANU
	removeobject LOCALID_HQ_MARIA
	removeobject LOCALID_HQ_MANU
	setflag FLAG_SINNOH_HIDE_HQ_KEY_PAIR
	sn_givekey FLAG_SINNOH_KEY_GALACTIC_KEY, Sinnoh_Text_KeyGalacticKey
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_SINNOH_HIDE_HQ_ALLIES
	addobject LOCALID_HQ_MAXIE
	addobject LOCALID_HQ_ARCHIE
	addobject LOCALID_HQ_GUARD_1
	addobject LOCALID_HQ_GUARD_2
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_HQ_MAXIE, Common_Movement_FaceDown
	applymovement LOCALID_HQ_ARCHIE, Common_Movement_FaceDown
	waitmovement 0
	call_if_set FLAG_SINNOH_LAKE_ACUITY_DONE, VeilstoneCity_EventScript_MaxieNews
	msgbox VeilstoneCity_Text_ArchieSameSide, MSGBOX_DEFAULT
	msgbox VeilstoneCity_Text_MaxieDoorFell, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_HQ_MAXIE, Common_Movement_FaceLeft
	applymovement LOCALID_HQ_ARCHIE, Common_Movement_FaceLeft
	waitmovement 0
	releaseall
	end

VeilstoneCity_EventScript_MaxieNews:
	msgbox VeilstoneCity_Text_MaxieBarryWalks, MSGBOX_DEFAULT
	return

VeilstoneCity_EventScript_MaxieDoor::
	msgbox VeilstoneCity_Text_MaxieDoorFell, MSGBOX_SIGN
	end

VeilstoneCity_EventScript_ArchieDoor::
	msgbox VeilstoneCity_Text_ArchieDoor, MSGBOX_SIGN
	end

VeilstoneCity_EventScript_DoorBusy::
	msgbox VeilstoneCity_Text_DoorBusy, MSGBOX_SIGN
	end

@ This door leads straight to the top floor, so it only opens from the inside until the end.
VeilstoneCity_EventScript_HQExitOnly::
	goto_if_ge VAR_SINNOH_STORY, 33, VeilstoneCity_EventScript_SNHQOpen
	lockall
	msgbox VeilstoneCity_Text_HQExitOnly, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, VeilstoneCity_Movement_SNPushBack
	waitmovement 0
	releaseall
	end

@ The suitcase is stolen once the player has the COBBLE BADGE.
VeilstoneCity_OnTransition:
	call VeilstoneCity_EventScript_PlaceHQ
	setflag FLAG_SINNOH_HIDE_WH_GRUNTS
	setflag FLAG_SINNOH_HIDE_WH_CP
	setflag FLAG_SINNOH_HIDE_GYM_CP
	goto_if_set FLAG_SINNOH_VEIL_WAREHOUSE_DONE, VeilstoneCity_OnTransitionEnd
	goto_if_set FLAG_SINNOH_VEIL_GUARDS_DONE, VeilstoneCity_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_WH_GRUNTS
	goto_if_unset FLAG_SINNOH_BADGE_4, VeilstoneCity_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_WH_CP
	goto_if_set FLAG_SINNOH_VEIL_GYM_SCENE_DONE, VeilstoneCity_OnTransitionEnd
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_TEMP_2, 8, VeilstoneCity_OnTransitionEnd
	goto_if_ne VAR_TEMP_3, 36, VeilstoneCity_OnTransitionEnd
	setvar VAR_TEMP_1, 1
VeilstoneCity_OnTransitionEnd:
	end

VeilstoneCity_OnFrame:
	map_script_2 VAR_TEMP_1, 1, VeilstoneCity_EventScript_LeonRunsUp
	.2byte 0

@ LUCAS is waiting outside the GYM.
VeilstoneCity_EventScript_LeonRunsUp:
	lockall
	setvar VAR_TEMP_1, 2
	setflag FLAG_SINNOH_VEIL_GYM_SCENE_DONE
	clearflag FLAG_SINNOH_HIDE_GYM_CP
	addobject LOCALID_VEILSTONE_LEON_GYM
	sn_walktoplayer LOCALID_VEILSTONE_LEON_GYM, SN_SPEED_FASTER
	waitmovement 0
	sn_playerface LOCALID_VEILSTONE_LEON_GYM
	waitmovement 0
	msgbox VeilstoneCity_Text_LeonNeedsHelp, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_VEILSTONE_LEON_GYM, 15, 40, SN_SPEED_FASTER
	waitmovement 0
	removeobject LOCALID_VEILSTONE_LEON_GYM
	releaseall
	end

VeilstoneCity_EventScript_Guards::
	msgbox VeilstoneCity_Text_GuardsNoEntry, MSGBOX_NPC
	end

VeilstoneCity_EventScript_Suitcase::
	lockall
	setvar VAR_TEMP_4, 1
	sn_walkto OBJ_EVENT_ID_PLAYER, 25, 21, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	applymovement LOCALID_VEILSTONE_MAYA, Common_Movement_FaceRight
	applymovement LOCALID_VEILSTONE_LEON, Common_Movement_FaceLeft
	waitmovement 0
	msgbox VeilstoneCity_Text_MayaRobbed, MSGBOX_DEFAULT
	msgbox VeilstoneCity_Text_LeonExits, MSGBOX_DEFAULT
	msgbox VeilstoneCity_Text_LeonFear, MSGBOX_DEFAULT
	message JubilifeCity_Text_ChoosePartner
	waitmessage
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, JubilifeCity_Text_PartnerLeon, JubilifeCity_Text_PartnerMaya
	closemessage
	copyvar VAR_TEMP_4, VAR_RESULT
	sn_walkto OBJ_EVENT_ID_PLAYER, 25, 19, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	call_if_eq VAR_TEMP_4, 0, VeilstoneCity_EventScript_LeonClimbs
	call_if_eq VAR_TEMP_4, 1, VeilstoneCity_EventScript_MayaClimbs
	waitmovement OBJ_EVENT_ID_PLAYER
	applymovement LOCALID_VEILSTONE_GUARD_1, Common_Movement_ExclamationMark
	applymovement LOCALID_VEILSTONE_GUARD_2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox VeilstoneCity_Text_GuardsBattle, MSGBOX_DEFAULT
	call Sinnoh_EventScript_ChooseTeam
	goto_if_eq VAR_TEMP_4, 1, VeilstoneCity_EventScript_GuardsWithMaya
	multi_2_vs_2 TRAINER_SINNOH_LAWRENCE, VeilstoneCity_Text_Guard1Defeat, TRAINER_SINNOH_WYATT, VeilstoneCity_Text_Guard2Defeat, PARTNER_LEON
	goto VeilstoneCity_EventScript_GuardsResult

VeilstoneCity_EventScript_GuardsWithMaya:
	multi_2_vs_2 TRAINER_SINNOH_LAWRENCE, VeilstoneCity_Text_Guard1Defeat, TRAINER_SINNOH_WYATT, VeilstoneCity_Text_Guard2Defeat, PARTNER_MAYA
VeilstoneCity_EventScript_GuardsResult:
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	setflag FLAG_SINNOH_VEIL_GUARDS_DONE
	msgbox VeilstoneCity_Text_GuardsMoveAside, MSGBOX_DEFAULT
	closemessage
	warp MAP_VEILSTONE_CITY_GALACTIC_WAREHOUSE, 9, 10
	waitstate
	releaseall
	end

VeilstoneCity_EventScript_LeonClimbs:
	sn_walkto LOCALID_VEILSTONE_LEON, 26, 19, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	waitmovement LOCALID_VEILSTONE_LEON
	return

VeilstoneCity_EventScript_MayaClimbs:
	sn_walkto LOCALID_VEILSTONE_MAYA, 24, 19, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	waitmovement LOCALID_VEILSTONE_MAYA
	return

VeilstoneCity_EventScript_PtNpc1::
	goto_if_ge VAR_SINNOH_STORY, 33, VeilstoneCity_EventScript_PtNpc1After
	msgbox VeilstoneCity_Text_PtNpc1, MSGBOX_NPC
	end

VeilstoneCity_EventScript_PtNpc1After:
	msgbox VeilstoneCity_Text_PtNpc1After, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc1After:
	.string "The warehouse is dark at last.\n"
	.string "I sleep worse without its lights.\p"
	.string "For months I knew something was\n"
	.string "wrong, and all I did was watch.$"

VeilstoneCity_Text_PtNpc1:
	.string "There are lights on in that\n"
	.string "warehouse all night, and nobody\l"
	.string "ever sees a delivery go out.\p"
	.string "When somebody only\n"
	.string "buys and never sells,\l"
	.string "I start asking what they're building.$"

VeilstoneCity_EventScript_PtNpc2::
	msgbox VeilstoneCity_Text_PtNpc2, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc2:
	.string "The Game Corner is dangerous!\p"
	.string "Why is it dangerous? It's so fun, I\n"
	.string "lose track of time!$"

VeilstoneCity_EventScript_PtNpc3::
	msgbox VeilstoneCity_Text_PtNpc3, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc3:
	.string "I got a TM as a prize from the Game\n"
	.string "Corner.\p"
	.string "I used it on my POKéMON right away!$"

VeilstoneCity_EventScript_PtNpc4::
	setvar VAR_0x8004, SINNOH_SITE_HQ
	callnative SinnohSites_ScrIsRocketOwner
	goto_if_eq VAR_RESULT, TRUE, SinnohSites_EventScript_Neighbor
	msgbox VeilstoneCity_Text_PtNpc4, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc4:
	.string "I came to this city just so I could go\n"
	.string "shopping at the department store.\p"
	.string "But with all these rock walls around,\n"
	.string "this place feels kind of cold.$"

VeilstoneCity_EventScript_PtNpc5::
	setvar VAR_0x8004, SINNOH_SITE_WAREHOUSE
	callnative SinnohSites_ScrIsRocketOwner
	goto_if_eq VAR_RESULT, TRUE, SinnohSites_EventScript_Neighbor
	msgbox VeilstoneCity_Text_PtNpc5, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc5:
	.string "I bought a new parasol.\p"
	.string "But I don't want it to get rained on,\n"
	.string "so I watch the TV weather reports.$"

VeilstoneCity_EventScript_PtNpc6::
	msgbox VeilstoneCity_Text_PtNpc6, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc6:
	.string "MAYLENE is VEILSTONE's Gym Leader.\n"
	.string "Then, there's Wake in PASTORIA…\p"
	.string "They're way too tough for me. I can't\n"
	.string "even come close to them.$"

VeilstoneCity_EventScript_PtNpc7::
	msgbox VeilstoneCity_Text_PtNpc7, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc7:
	.string "Do you know where one might find a\n"
	.string "Coin Case?\p"
	.string "I heard that there's a clown giving 'em\n"
	.string "away, but…$"

VeilstoneCity_EventScript_PtNpc8::
	msgbox VeilstoneCity_Text_PtNpc8, MSGBOX_NPC
	end

VeilstoneCity_Text_PtNpc8:
	.string "A man spoke to me in a foreign\n"
	.string "language. He really surprised me!\p"
	.string "I think he was asking if I liked\n"
	.string "POKéMON or something.$"

VeilstoneCity_EventScript_PtNpc9::
	lock
	faceplayer
	msgbox VeilstoneCity_Text_PtNpc9, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VeilstoneCity_EventScript_PtNpc9_No
	msgbox VeilstoneCity_Text_PtNpc9_Yes, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_EventScript_PtNpc9_No:
	msgbox VeilstoneCity_Text_PtNpc9_No, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_Text_PtNpc9:
	.string "Salut, Trainer! Tu aimes les POKéMON?$"

VeilstoneCity_Text_PtNpc9_Yes:
	.string "Moi aussi! C'est génial!$"

VeilstoneCity_Text_PtNpc9_No:
	.string "J'ai du mal à te croire… Il n'y a qu'à\n"
	.string "vous regarder!$"

VeilstoneCity_EventScript_PtSign1::
	msgbox VeilstoneCity_Text_PtSign1, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign1:
	.string "VEILSTONE CITY Hewn from Rock$"

VeilstoneCity_EventScript_PtSign2::
	msgbox VeilstoneCity_Text_PtSign2, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign2:
	.string "WAREHOUSE Authorized personnel only.$"

VeilstoneCity_EventScript_PtSign3::
	msgbox VeilstoneCity_Text_PtSign3, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign3:
	.string "The company's name has been\n"
	.string "taken down. You can still\l"
	.string "see the outline of a large R.$"

VeilstoneCity_EventScript_PtSign4::
	msgbox VeilstoneCity_Text_PtSign4, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign4:
	.string "VEILSTONE Department Store A Shop\n"
	.string "Full of Dreams!$"

VeilstoneCity_EventScript_PtSign5::
	msgbox VeilstoneCity_Text_PtSign5, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign5:
	.string "VEILSTONE CITY POKéMON Gym Leader:\n"
	.string "MAYLENE The Barefoot, Fighting\l"
	.string "Genius!$"

VeilstoneCity_EventScript_PtSign6::
	msgbox VeilstoneCity_Text_PtSign6, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign6:
	.string "…$"

VeilstoneCity_EventScript_PtSign7::
	msgbox VeilstoneCity_Text_PtSign7, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign7:
	.string "Prize Exchange Coins Exchanged for\n"
	.string "Prizes!$"

VeilstoneCity_EventScript_PtSign8::
	msgbox VeilstoneCity_Text_PtSign8, MSGBOX_SIGN
	end

VeilstoneCity_Text_PtSign8:
	.string "Visit Beautiful LAKE VALOR! Right off\n"
	.string "Rt. 214!$"

VeilstoneCity_Text_PtNpc10_0:
	.string "Veilstone is the city of stone. We even\n"
	.string "have meteorites!\p"
	.string "This has nothing to do with anything,\n"
	.string "but take this Technical Machine!$"

VeilstoneCity_Text_PtNpc10_1:
	.string "If someone uses Embargo on your\n"
	.string "POKéMON, it becomes impossible to\p"
	.string "use any items on it.\p"
	.string "Anyway, enjoy your visit to Veilstone,\n"
	.string "the city of…well, stone.$"

VeilstoneCity_EventScript_PtNpc10::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RECEIVED_SN_VEILSTONE_CITY_TM63, VeilstoneCity_EventScript_PtNpc10_EmbargoMakesItemsUnusable
	msgbox VeilstoneCity_Text_PtNpc10_0, MSGBOX_DEFAULT
	giveitem ITEM_TM63, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_RECEIVED_SN_VEILSTONE_CITY_TM63
	goto VeilstoneCity_EventScript_PtNpc10_EmbargoMakesItemsUnusable

VeilstoneCity_EventScript_PtNpc10_EmbargoMakesItemsUnusable:
	msgbox VeilstoneCity_Text_PtNpc10_1, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_EventScript_SNHQLocked::
	sn_checkkey FLAG_SINNOH_KEY_GALACTIC_KEY
	goto_if_eq VAR_RESULT, TRUE, VeilstoneCity_EventScript_SNHQOpen
	lockall
	msgbox VeilstoneCity_Text_SNHQLocked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, VeilstoneCity_Movement_SNPushBack
	waitmovement 0
	releaseall
VeilstoneCity_EventScript_SNHQOpen:
	end

VeilstoneCity_Movement_SNPushBack:
	walk_down
	step_end
VeilstoneCity_Text_SNHQLocked:
	.string "The door is locked. It needs a key.$"

VeilstoneCity_Text_GuardsNoEntry:
	.string "Private property. Nobody comes\n"
	.string "in here without a uniform.$"

VeilstoneCity_Text_LeonNeedsHelp:
	.string "Lucas: {PLAYER}!\n"
	.string "They've taken Dawn's suitcase,\l"
	.string "the one with the Pokédex equipment.\l"
	.string "I was right beside her.\p"
	.string "They carried it to the warehouse,\n"
	.string "up north. Dawn is watching the door.\l"
	.string "Will you come with us?$"

VeilstoneCity_Text_MayaRobbed:
	.string "Dawn: They took it right out of my\n"
	.string "hand. I've spent ten minutes thinking\l"
	.string "about what I should have done,\l"
	.string "and I still haven't done anything.$"

VeilstoneCity_Text_LeonExits:
	.string "Lucas: I've spent ten minutes\n"
	.string "counting the exits. There are three.\l"
	.string "Today I'm going in front.$"

VeilstoneCity_Text_LeonFear:
	.string "Dawn: Aren't you afraid?\p"
	.string "Lucas: Very.\n"
	.string "That's why I counted them.$"

VeilstoneCity_Text_GuardsBattle:
	.string "Is this about the suitcase?\n"
	.string "They told us nobody\l"
	.string "would come looking for it.$"

VeilstoneCity_Text_Guard1Defeat:
	.string "They told us it would\n"
	.string "be a quiet shift.$"

VeilstoneCity_Text_Guard2Defeat:
	.string "They tell us a lot of things.$"

VeilstoneCity_Text_GuardsMoveAside:
	.string "Go on in. Juan is inside.\n"
	.string "He gets paid to argue. We don't.$"

VeilstoneCity_Text_MariaKeyFell:
	.string "María: You've dropped the key.$"

VeilstoneCity_Text_ManuIKnow:
	.string "Manu: I know.$"

VeilstoneCity_Text_MariaIfCaught:
	.string "María: If they find us out, Manu…$"

VeilstoneCity_Text_ManuLookAway:
	.string "Manu: I've spent months\n"
	.string "pretending not to see. Today\l"
	.string "I'm doing it in somebody's favor.$"

VeilstoneCity_Text_MaxieBarryWalks:
	.string "Maxie: Barry is walking again.\n"
	.string "He asked about the Piplup first,\l"
	.string "and about you second. A good sign.$"

VeilstoneCity_Text_ArchieSameSide:
	.string "Archie: You and I on the same\n"
	.string "side of a door. If they'd told me\l"
	.string "a few years ago, I'd have laughed.$"

VeilstoneCity_Text_MaxieDoorFell:
	.string "Maxie: A few years ago,\n"
	.string "each of us would have knocked\l"
	.string "it down from his own side,\l"
	.string "and it would have fallen on top of us.$"

VeilstoneCity_Text_ArchieDoor:
	.string "Archie: Go in. These two aren't\n"
	.string "going anywhere, and neither are we.$"

VeilstoneCity_Text_DoorBusy:
	.string "Can't you see that I'm busy?$"

VeilstoneCity_Text_HQExitOnly:
	.string "This door only opens from the inside.$"
