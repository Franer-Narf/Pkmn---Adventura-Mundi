JubilifeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, JubilifeCity_OnTransition
	.byte 0

@ VAR_SINNOH_STORY here: 12, TEAM ROCKET wants PROF. ROWAN's notebooks; 16, BARRY waits on the way out to
@ ROUTE 203; 17, he has left for OREBURGH CITY.
JubilifeCity_OnTransition:
	setflag FLAG_SINNOH_HIDE_JUBILIFE_GRUNTS
	setflag FLAG_SINNOH_HIDE_JUBILIFE_DAWN
	setflag FLAG_SINNOH_HIDE_JUBILIFE_LOOKER
	setflag FLAG_SINNOH_HIDE_JUBILIFE_BARRY
	setflag FLAG_SINNOH_HIDE_JUBILIFE_ALLIES
	call_if_eq VAR_SINNOH_STORY, 12, JubilifeCity_EventScript_PlaceNotebooks
	call_if_eq VAR_SINNOH_STORY, 16, JubilifeCity_EventScript_PlaceBarry
	end

JubilifeCity_EventScript_PlaceNotebooks:
	clearflag FLAG_SINNOH_HIDE_JUBILIFE_GRUNTS
	clearflag FLAG_SINNOH_HIDE_JUBILIFE_DAWN
	clearflag FLAG_SINNOH_HIDE_JUBILIFE_LOOKER
	setvar VAR_TEMP_1, 1
	return

JubilifeCity_EventScript_PlaceBarry:
	setobjectxyperm LOCALID_JUBILIFE_BARRY, 67, 20
	clearflag FLAG_SINNOH_HIDE_JUBILIFE_BARRY
	setvar VAR_TEMP_2, 1
	return

@ Everyone enters from ROUTE 202, so the player comes across this first. Whoever loses starts again from
@ the choice of partner.
JubilifeCity_EventScript_Notebooks::
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 50, 53, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	goto_if_set FLAG_SINNOH_JUBILIFE_SCENE_SEEN, JubilifeCity_EventScript_NotebooksChoose
	msgbox JubilifeCity_Text_GruntDemands, MSGBOX_DEFAULT
	msgbox JubilifeCity_Text_RowanRefuses, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JUBILIFE_MAYA, JubilifeCity_Movement_StepLeft
	waitmovement 0
	msgbox JubilifeCity_Text_MayaFour, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JUBILIFE_MARIA, JubilifeCity_Movement_MariaLooksDown
	waitmovement 0
	applymovement LOCALID_JUBILIFE_LEON, JubilifeCity_Movement_StepLeft
	waitmovement 0
	msgbox JubilifeCity_Text_LeonToo, MSGBOX_DEFAULT
	setflag FLAG_SINNOH_JUBILIFE_SCENE_SEEN
JubilifeCity_EventScript_NotebooksChoose:
	message JubilifeCity_Text_ChoosePartner
	waitmessage
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, JubilifeCity_Text_PartnerLeon, JubilifeCity_Text_PartnerMaya
	closemessage
	copyvar VAR_TEMP_3, VAR_RESULT
	clearflag FLAG_SINNOH_HIDE_JUBILIFE_BARRY
	setobjectxyperm LOCALID_JUBILIFE_BARRY, 49, 59
	addobject LOCALID_JUBILIFE_BARRY
	call_if_eq VAR_TEMP_3, 0, JubilifeCity_EventScript_MayaWithBarry
	call_if_eq VAR_TEMP_3, 1, JubilifeCity_EventScript_LeonWithBarry
	sn_walkto LOCALID_JUBILIFE_BARRY, 48, 51, SN_SPEED_FASTER, DIR_EAST
	waitmovement 0
	applymovement LOCALID_JUBILIFE_MARIA, Common_Movement_FaceLeft
	applymovement LOCALID_JUBILIFE_MANU, Common_Movement_FaceLeft
	applymovement LOCALID_JUBILIFE_GRUNT_1, Common_Movement_FaceDown
	applymovement LOCALID_JUBILIFE_GRUNT_2, Common_Movement_FaceDown
	waitmovement 0
JubilifeCity_EventScript_NotebooksTeam:
	msgbox JubilifeCity_Text_ChooseMons, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_ne VAR_RESULT, 0, JubilifeCity_EventScript_NotebooksBattle
	special LoadPlayerParty
	goto JubilifeCity_EventScript_NotebooksTeam

JubilifeCity_EventScript_NotebooksBattle:
	goto_if_eq VAR_TEMP_3, 1, JubilifeCity_EventScript_NotebooksWithMaya
	multi_2_vs_2 TRAINER_SINNOH_GALACTIC_JUBILIFE_1, JubilifeCity_Text_Grunt1Loses, TRAINER_SINNOH_GALACTIC_JUBILIFE_2, JubilifeCity_Text_Grunt2Loses, PARTNER_LEON
	goto JubilifeCity_EventScript_NotebooksResult

JubilifeCity_EventScript_NotebooksWithMaya:
	multi_2_vs_2 TRAINER_SINNOH_GALACTIC_JUBILIFE_1, JubilifeCity_Text_Grunt1Loses, TRAINER_SINNOH_GALACTIC_JUBILIFE_2, JubilifeCity_Text_Grunt2Loses, PARTNER_MAYA
JubilifeCity_EventScript_NotebooksResult:
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JubilifeCity_EventScript_NotebooksWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

JubilifeCity_EventScript_NotebooksWon:
	setvar VAR_SINNOH_STORY, 16
	applymovement LOCALID_JUBILIFE_MARIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox JubilifeCity_Text_MariaAfter, MSGBOX_DEFAULT
	msgbox JubilifeCity_Text_ManuAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JUBILIFE_BARRY, JubilifeCity_Movement_BarryCheers
	waitmovement 0
	msgbox JubilifeCity_Text_BarryFinished, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_JUBILIFE_GRUNT_1
	removeobject LOCALID_JUBILIFE_GRUNT_2
	removeobject LOCALID_JUBILIFE_MARIA
	removeobject LOCALID_JUBILIFE_MANU
	fadescreenswapbuffers FADE_FROM_BLACK
	playse SE_PIN
	sn_walkto LOCALID_JUBILIFE_LOOKER, 50, 51, SN_SPEED_FASTER, DIR_SOUTH, SN_MOVE_EMOTE
	waitmovement 0
	msgbox JubilifeCity_Text_LookerLate, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_JUBILIFE_LOOKER, 49, 51, SN_SPEED_NORMAL, DIR_EAST
	waitmovement 0
	sn_walkto LOCALID_JUBILIFE_ROWAN, 50, 52, SN_SPEED_NORMAL, DIR_SOUTH
	waitmovement 0
	msgbox JubilifeCity_Text_RowanNotebooks, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_JUBILIFE_ROWAN
	removeobject LOCALID_JUBILIFE_LOOKER
	removeobject LOCALID_JUBILIFE_LEON
	removeobject LOCALID_JUBILIFE_MAYA
	removeobject LOCALID_JUBILIFE_BARRY
	delay 30
	fadescreenswapbuffers FADE_FROM_BLACK
	clearflag FLAG_SINNOH_HIDE_JUBILIFE_ALLIES
	addobject LOCALID_JUBILIFE_ARCHIE
	addobject LOCALID_JUBILIFE_MAXIE
	sn_walkto LOCALID_JUBILIFE_ARCHIE, 50, 52, SN_SPEED_FAST, DIR_SOUTH, 0, 0
	delay 24
	sn_walkto LOCALID_JUBILIFE_MAXIE, 51, 53, SN_SPEED_NORMAL, DIR_WEST, 0, 1
	waitmovement LOCALID_JUBILIFE_ARCHIE
	msgbox JubilifeCity_Text_ArchieGreets, MSGBOX_DEFAULT
	waitmovement LOCALID_JUBILIFE_MAXIE
	sn_playerface LOCALID_JUBILIFE_MAXIE
	waitmovement 0
	msgbox JubilifeCity_Text_MaxiePlan, MSGBOX_DEFAULT
	msgbox JubilifeCity_Text_MaxieBoss, MSGBOX_DEFAULT
	sn_playerface LOCALID_JUBILIFE_ARCHIE
	waitmovement 0
	msgbox JubilifeCity_Text_ArchiePromises, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_JUBILIFE_ARCHIE, 50, 45, SN_SPEED_NORMAL, DIR_NORTH, 0, 0
	delay 24
	sn_walkto LOCALID_JUBILIFE_MAXIE, 51, 45, SN_SPEED_NORMAL, DIR_NORTH, 0, 1
	waitmovement LOCALID_JUBILIFE_MAXIE
	removeobject LOCALID_JUBILIFE_ARCHIE
	removeobject LOCALID_JUBILIFE_MAXIE
	call JubilifeCity_EventScript_PlaceBarry
	releaseall
	end

JubilifeCity_EventScript_MayaWithBarry:
	sn_walkto LOCALID_JUBILIFE_MAYA, 48, 50, SN_SPEED_FAST, DIR_EAST, 0, 1
	waitmovement 0
	sn_walkto LOCALID_JUBILIFE_LEON, 51, 53, SN_SPEED_FAST, DIR_NORTH, 0, 2
	waitmovement 0
	return

JubilifeCity_EventScript_LeonWithBarry:
	sn_walkto LOCALID_JUBILIFE_LEON, 48, 50, SN_SPEED_FAST, DIR_EAST, 0, 1
	waitmovement 0
	sn_walkto LOCALID_JUBILIFE_MAYA, 51, 53, SN_SPEED_FAST, DIR_NORTH, 0, 2
	waitmovement 0
	return

JubilifeCity_Movement_StepLeft:
	walk_left
	step_end

JubilifeCity_Movement_MariaLooksDown:
	delay_16
	face_down
	delay_16
	delay_16
	step_end

JubilifeCity_Movement_BarryCheers:
	face_right
	jump_in_place_right
	step_end

JubilifeCity_EventScript_BarryLeaves::
	lockall
	setvar VAR_TEMP_2, 2
	playse SE_PIN
	applymovement LOCALID_JUBILIFE_BARRY, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_JUBILIFE_BARRY, SN_SPEED_FAST
	waitmovement 0
	sn_playerface LOCALID_JUBILIFE_BARRY
	waitmovement 0
	msgbox JubilifeCity_Text_BarryGyms, MSGBOX_DEFAULT
	msgbox JubilifeCity_Text_BarrySon, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SINNOH_STORY, 17
	sn_walkto LOCALID_JUBILIFE_BARRY, 73, 20, SN_SPEED_FASTER, DIR_EAST
	waitmovement 0
	removeobject LOCALID_JUBILIFE_BARRY
	releaseall
	end

JubilifeCity_EventScript_Sign10::
	msgbox JubilifeCity_Text_Sign10, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign10:
	.string "JUBILIFE CITY\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign8::
	msgbox JubilifeCity_Text_Sign8, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign8:
	.string "TRAINERS' SCHOOL\p"
	.string "Learn the basics of POKéMON\n"
	.string "battling!$"

JubilifeCity_EventScript_Sign2::
	msgbox JubilifeCity_Text_Sign2, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign2:
	.string "POKéNAV COMPANY\p"
	.string "Making life easier for Trainers\n"
	.string "everywhere.$"

JubilifeCity_EventScript_Sign3::
	msgbox JubilifeCity_Text_Sign3, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign3:
	.string "JUBILIFE TV\p"
	.string "Broadcasting across all of Sinnoh.$"

JubilifeCity_EventScript_PtNpc1::
	msgbox JubilifeCity_Text_PtNpc1, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc1:
	.string "When you walk with your POKéMON, they\n"
	.string "gradually grow friendlier.$"

JubilifeCity_EventScript_PtNpc2::
	msgbox JubilifeCity_Text_PtNpc2, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc2:
	.string "Did you come from Hoenn?\n"
	.string "You can tell.\l"
	.string "You still look up at the buildings.\p"
	.string "Give it a week and you'll\n"
	.string "be looking at the clock.$"

JubilifeCity_EventScript_PtNpc3::
	msgbox JubilifeCity_Text_PtNpc3, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc3:
	.string "The TRAINERS' SCHOOL is where I\n"
	.string "learned everything I know!$"

JubilifeCity_EventScript_PtNpc4::
	msgbox JubilifeCity_Text_PtNpc4, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc4:
	.string "Did you see me on TV? I was in an\n"
	.string "interview!$"

JubilifeCity_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox JubilifeCity_Text_PtNpc5, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_PtNpc5_No
	msgbox JubilifeCity_Text_PtNpc5_Yes, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_PtNpc5_No:
	msgbox JubilifeCity_Text_PtNpc5_No, MSGBOX_DEFAULT
	release
	end

JubilifeCity_Text_PtNpc5:
	.string "Hello, Trainer! Do you know much about\n"
	.string "POKéMON?$"

JubilifeCity_EventScript_PtNpc6::
	msgbox JubilifeCity_Text_PtNpc6, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc6:
	.string "OK, set six POKé BALLS in my belt…\p"
	.string "Yeah, that'll do it. At most, you can\n"
	.string "have six POKéMON with you.$"

JubilifeCity_EventScript_PtNpc7::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_BADGE_1, JubilifeCity_EventScript_PtNpc7_SNVar0
	msgbox JubilifeCity_Text_PtNpc7, MSGBOX_DEFAULT
	release
	end
JubilifeCity_EventScript_PtNpc7_SNVar0:
	msgbox JubilifeCity_Text_PtNpc7_SNVar0, MSGBOX_DEFAULT
	release
	end

JubilifeCity_Text_PtNpc7:
	.string "JUBILIFE CITY's built on land they\n"
	.string "carved out of a mountain.\p"
	.string "The people and POKéMON of OREBURGH\n"
	.string "CITY helped out with that\l"
	.string "undertaking.$"

JubilifeCity_EventScript_PtNpc8::
	msgbox JubilifeCity_Text_PtNpc8, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc8:
	.string "Want to battle? Just kidding! I'm\n"
	.string "waiting for a friend.$"

JubilifeCity_EventScript_PtNpc9::
	msgbox JubilifeCity_Text_PtNpc9, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc9:
	.string "Trading POKéMON means connecting\n"
	.string "with friends, both old and new.\p"
	.string "That's awesome!$"

JubilifeCity_EventScript_PtNpc10::
	msgbox JubilifeCity_Text_PtNpc10, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc10:
	.string "I'm trading POKéMON with my buddy!$"

JubilifeCity_EventScript_PtNpc11::
	msgbox JubilifeCity_Text_PtNpc11, MSGBOX_NPC
	end

JubilifeCity_Text_PtNpc11:
	.string "I made my POKéMON hold an item before\n"
	.string "trading it.\p"
	.string "That will make the other Trainer\n"
	.string "double happy!$"

JubilifeCity_EventScript_President::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_PresidentAfter
	sn_checkkey FLAG_SINNOH_KEY_COUPON_1
	goto_if_eq VAR_RESULT, FALSE, JubilifeCity_EventScript_PresidentNoCoupons
	sn_checkkey FLAG_SINNOH_KEY_COUPON_2
	goto_if_eq VAR_RESULT, FALSE, JubilifeCity_EventScript_PresidentNoCoupons
	sn_checkkey FLAG_SINNOH_KEY_COUPON_3
	goto_if_eq VAR_RESULT, FALSE, JubilifeCity_EventScript_PresidentNoCoupons
	msgbox JubilifeCity_Text_PresidentCoupons, MSGBOX_DEFAULT
	sn_takekey FLAG_SINNOH_KEY_COUPON_1
	sn_takekey FLAG_SINNOH_KEY_COUPON_2
	sn_takekey FLAG_SINNOH_KEY_COUPON_3
	playfanfare MUS_OBTAIN_ITEM
	message JubilifeCity_Text_ReceivedPokenav
	waitfanfare
	waitmessage
	@ Not FLAG_RECEIVED_POKENAV: that is Hoenn's Devon scene. Same as in New Bark Town.
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	call_if_eq VAR_SINNOH_STORY, 15, JubilifeCity_EventScript_SetStory16
	msgbox JubilifeCity_Text_PresidentPokenav, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_SetStory16::
	setvar VAR_SINNOH_STORY, 16
	return

JubilifeCity_EventScript_PresidentNoCoupons::
	msgbox JubilifeCity_Text_PresidentNoCoupons, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_PresidentAfter::
	msgbox JubilifeCity_Text_PresidentAfter, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_Clown1::
	lock
	faceplayer
	sn_checkkey FLAG_SINNOH_KEY_COUPON_1
	goto_if_eq VAR_RESULT, TRUE, JubilifeCity_EventScript_ClownDone
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_ClownDone
	msgbox JubilifeCity_Text_ClownQuiz1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_ClownWrong
	msgbox JubilifeCity_Text_ClownRight, MSGBOX_DEFAULT
	sn_givekey FLAG_SINNOH_KEY_COUPON_1, Sinnoh_Text_KeyCoupon
	goto JubilifeCity_EventScript_ClownRight

JubilifeCity_EventScript_Clown2::
	lock
	faceplayer
	sn_checkkey FLAG_SINNOH_KEY_COUPON_2
	goto_if_eq VAR_RESULT, TRUE, JubilifeCity_EventScript_ClownDone
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_ClownDone
	msgbox JubilifeCity_Text_ClownQuiz2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_ClownWrong
	msgbox JubilifeCity_Text_ClownRight, MSGBOX_DEFAULT
	sn_givekey FLAG_SINNOH_KEY_COUPON_2, Sinnoh_Text_KeyCoupon
	goto JubilifeCity_EventScript_ClownRight

JubilifeCity_EventScript_Clown3::
	lock
	faceplayer
	sn_checkkey FLAG_SINNOH_KEY_COUPON_3
	goto_if_eq VAR_RESULT, TRUE, JubilifeCity_EventScript_ClownDone
	goto_if_set FLAG_SYS_POKENAV_GET, JubilifeCity_EventScript_ClownDone
	msgbox JubilifeCity_Text_ClownQuiz3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JubilifeCity_EventScript_ClownWrong
	msgbox JubilifeCity_Text_ClownRight, MSGBOX_DEFAULT
	sn_givekey FLAG_SINNOH_KEY_COUPON_3, Sinnoh_Text_KeyCoupon
	goto JubilifeCity_EventScript_ClownRight

JubilifeCity_EventScript_ClownRight::
	msgbox JubilifeCity_Text_ClownRight2, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_ClownWrong::
	msgbox JubilifeCity_Text_ClownWrong, MSGBOX_DEFAULT
	release
	end

JubilifeCity_EventScript_ClownDone::
	msgbox JubilifeCity_Text_ClownDone, MSGBOX_DEFAULT
	release
	end

JubilifeCity_Text_ClownQuiz1:
	.string "POKéNAV campaign quiz! Answer\n"
	.string "correctly to win a COUPON!\p"
	.string "Does a POKéMON grow by defeating\n"
	.string "others and gaining EXP. Points?$"

JubilifeCity_Text_ClownQuiz2:
	.string "POKéNAV campaign quiz time!\p"
	.string "Just like POKéMON have types, do\n"
	.string "moves have types too?$"

JubilifeCity_Text_ClownQuiz3:
	.string "Last POKéNAV campaign quiz! Ready?\p"
	.string "Can a POKéMON hold an item?$"

JubilifeCity_Text_ClownRight:
	.string "Correct! Here's your COUPON!$"

JubilifeCity_Text_ClownRight2:
	.string "Collect all three COUPONS and\n"
	.string "bring them to the POKéNAV\l"
	.string "COMPANY's president!$"

JubilifeCity_Text_ClownWrong:
	.string "Ooh, so close! Think it over and\n"
	.string "try again!$"

JubilifeCity_Text_ClownDone:
	.string "You already have my COUPON! Go\n"
	.string "find the others!$"

JubilifeCity_Text_PresidentNoCoupons:
	.string "There are three clowns around\n"
	.string "the city, and each has a question\l"
	.string "and a coupon. Bring me all three.\p"
	.string "People value what costs them a walk.$"

JubilifeCity_Text_PresidentCoupons:
	.string "All three coupons, and in good shape.\n"
	.string "Here is what I promised.$"

JubilifeCity_Text_ReceivedPokenav:
	.string "{PLAYER} received the POKéNAV!$"

JubilifeCity_Text_PresidentPokenav:
	.string "It has a map and a phone. The map\n"
	.string "tells you where you are. For the rest,\l"
	.string "you'll have to call somebody.$"

JubilifeCity_Text_PresidentAfter:
	.string "If you ever get lost,\n"
	.string "remember that it was a clown\l"
	.string "who gave you directions.$"

JubilifeCity_EventScript_Sign1::
	msgbox JubilifeCity_Text_Sign1, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign1:
	.string "JUBILIFE CITY\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign5::
	msgbox JubilifeCity_Text_Sign5, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign5:
	.string "JUBILIFE CITY\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign6::
	msgbox JubilifeCity_Text_Sign6, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign6:
	.string "JUBILIFE CITY\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign7::
	msgbox JubilifeCity_Text_Sign7, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign7:
	.string "JUBILIFE CITY\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_EventScript_Sign4::
	msgbox JubilifeCity_Text_Sign4, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign4:
	.string "CONDOMINIUMS$"

JubilifeCity_EventScript_Sign9::
	msgbox JubilifeCity_Text_Sign9, MSGBOX_SIGN
	end

JubilifeCity_Text_Sign9:
	.string "JUBILIFE CITY\p"
	.string "The most modern city in Sinnoh.$"

JubilifeCity_Text_PtNpc5_Yes:
	.string "Ah, I see! You are knowledgeable!\p"
	.string "I imagine you wouldn't see the need to\n"
	.string "visit the Trainers' School, then.\p"
	.string "But do visit if you have the time. You\n"
	.string "may discover something new!$"

JubilifeCity_Text_PtNpc5_No:
	.string "Oh, you're not knowledgeable… But not\n"
	.string "to worry!\p"
	.string "There's the Trainers' School.\p"
	.string "The school will teach you the basics\n"
	.string "of POKéMON.$"

JubilifeCity_Text_PtNpc7_SNVar0:
	.string "Hello! Let me ask you, have you paid a\n"
	.string "visit to the TV station?\p"
	.string "If you’ve never been, you owe it to\n"
	.string "yourself to make the trip.\p"
	.string "And, if you’ve been there before, it\n"
	.string "never hurts to visit again.\p"
	.string "After all, you can be a star! Or at\n"
	.string "least dream of being one!$"

JubilifeCity_Text_GruntDemands:
	.string "Grunt: We only want the notebooks,\n"
	.string "old man. What's it to you?\l"
	.string "It's for a greater purpose\l"
	.string "you don't understand.$"

JubilifeCity_Text_RowanRefuses:
	.string "Rowan: Wisdom and patience\n"
	.string "are what you people lack,\l"
	.string "and you can't get them by stealing.\p"
	.string "You should know by now that\n"
	.string "this is no way to ask for things.$"

JubilifeCity_Text_MayaFour:
	.string "Dawn: Four of you to take some\n"
	.string "notebooks from one man. At least\l"
	.string "one of you must be feeling ashamed.$"

JubilifeCity_Text_LeonToo:
	.string "Lucas: I'm… I'm coming, too.$"

JubilifeCity_Text_ChoosePartner:
	.string "Who will you battle with?$"

JubilifeCity_Text_PartnerLeon:
	.string "Lucas$"

JubilifeCity_Text_PartnerMaya:
	.string "Dawn$"

JubilifeCity_Text_ChooseMons:
	.string "Choose the POKéMON for this battle.$"

JubilifeCity_Text_Grunt1Loses:
	.string "This wasn't in the plan.$"

JubilifeCity_Text_Grunt2Loses:
	.string "And we still don't\n"
	.string "have the notebooks.$"

JubilifeCity_Text_MariaAfter:
	.string "María: They told us we\n"
	.string "were picking up an order.$"

JubilifeCity_Text_ManuAfter:
	.string "Manu: And we were.\n"
	.string "They didn't tell us whose.$"

JubilifeCity_Text_BarryFinished:
	.string "Barry: We finished before you did!\n"
	.string "…We didn't? Whatever!$"

JubilifeCity_Text_LookerLate:
	.string "Looker: Stop right there!\n"
	.string "…Well. They're gone already.\p"
	.string "My name is Looker. I'm with the police.\n"
	.string "We are after these criminals.$"

JubilifeCity_Text_RowanNotebooks:
	.string "Rowan: These notebooks hold the\n"
	.string "sound that brings each POKéMON\l"
	.string "back home. I wrote it down to\l"
	.string "help the ones that get lost.\p"
	.string "It never occurred to me that it\n"
	.string "would also work the other way around.$"

JubilifeCity_Text_ArchieGreets:
	.string "Archie: Look who we have here! Last\n"
	.string "time you stopped us in our tracks,\l"
	.string "and we're grateful to you once again.\p"
	.string "Now we want to make up for it\n"
	.string "and fight for what is truly just.\l"
	.string "Thank you for your effort.$"

JubilifeCity_Text_MaxiePlan:
	.string "Maxie: Whoever was as wrong\n"
	.string "as we were soon recognizes\l"
	.string "a bad plan. This is one.\p"
	.string "We were helped in our stubbornness,\n"
	.string "and so we will help this\l"
	.string "Team Rocket to wake up.$"

JubilifeCity_Text_MaxieBoss:
	.string "Maxie: There's a new boss in Sinnoh.\n"
	.string "He doesn't shout, he doesn't\l"
	.string "threaten, and he pays on time.\p"
	.string "A man like that convinces far\n"
	.string "more people than we ever did.$"

JubilifeCity_Text_ArchiePromises:
	.string "Archie: People followed us for what\n"
	.string "we promised. They follow him because\l"
	.string "he delivers. That's harder to stop.$"

JubilifeCity_Text_BarryGyms:
	.string "Barry: Eight Gyms. We're both\n"
	.string "starting from zero, so for once\l"
	.string "nobody can say I have a head start.$"

JubilifeCity_Text_BarrySon:
	.string "Barry: I'm Palmer's son. When I win,\n"
	.string "they say it's only natural.\l"
	.string "When I lose, they say what a shame.\p"
	.string "See you in Oreburgh City.$"
