ValleyWindoworks_Indoor_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ValleyWindoworks_Indoor_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ValleyWindoworks_Indoor_OnFrame
	.byte 0

ValleyWindoworks_Indoor_OnTransition:
	call ValleyWindoworks_Indoor_EventScript_SNVis_WW_GIRL
	setflag FLAG_SINNOH_HIDE_WINDWORKS_ARCHIE
	setflag FLAG_SINNOH_HIDE_WW_DOOR_GRUNT
	setflag FLAG_SINNOH_HIDE_WINDWORKS_TEAM
	call_if_eq VAR_SINNOH_STORY, 21, ValleyWindoworks_Indoor_EventScript_PlaceTeam
	end

ValleyWindoworks_Indoor_EventScript_PlaceTeam:
	clearflag FLAG_SINNOH_HIDE_WINDWORKS_ARCHIE
	clearflag FLAG_SINNOH_HIDE_WINDWORKS_TEAM
	goto_if_set FLAG_SINNOH_WW_DOOR_GRUNT_DONE, ValleyWindoworks_Indoor_EventScript_PlaceTeamEnd
	clearflag FLAG_SINNOH_HIDE_WW_DOOR_GRUNT
	setvar VAR_TEMP_1, 1
ValleyWindoworks_Indoor_EventScript_PlaceTeamEnd:
	return

ValleyWindoworks_Indoor_OnFrame:
	map_script_2 VAR_TEMP_E, 1, SinnohSites_EventScript_Arrive
	map_script_2 VAR_TEMP_1, 1, ValleyWindoworks_Indoor_EventScript_DoorBattle
	.2byte 0

@ ARCHIE battles beside the player against the two at the door.
ValleyWindoworks_Indoor_EventScript_DoorBattle:
	lockall
	setvar VAR_TEMP_1, 2
	playse SE_PIN
	applymovement LOCALID_WINDWORKS_GRUNT_1, Common_Movement_ExclamationMark
	applymovement LOCALID_WINDWORKS_GRUNT_2, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WINDWORKS_GRUNT_1, Common_Movement_FaceRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox ValleyWindoworks_Indoor_Text_G1Intro, MSGBOX_DEFAULT
	msgbox ValleyWindoworks_Indoor_Text_G2Intro, MSGBOX_DEFAULT
	call Sinnoh_EventScript_ChooseTeam
	multi_2_vs_2 TRAINER_SINNOH_GEORGE, ValleyWindoworks_Indoor_Text_G1Defeat, TRAINER_SINNOH_BERKE, ValleyWindoworks_Indoor_Text_G2Defeat, PARTNER_ARCHIE
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	setflag FLAG_SINNOH_WW_DOOR_GRUNT_DONE
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_WINDWORKS_GRUNT_1
	removeobject LOCALID_WINDWORKS_GRUNT_2
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox ValleyWindoworks_Indoor_Text_ArchieStays, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	releaseall
	end

ValleyWindoworks_Indoor_EventScript_ArchieHeals::
	lock
	faceplayer
	msgbox ValleyWindoworks_Indoor_Text_ArchieStays, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	release
	end

ValleyWindoworks_Indoor_EventScript_Sara::
	lockall
	applymovement LOCALID_WINDWORKS_SARA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox ValleyWindoworks_Indoor_Text_SaraIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_SARA, ValleyWindoworks_Indoor_Text_SaraDefeat
	setvar VAR_SINNOH_STORY, 22
	sn_walkto LOCALID_WINDWORKS_SARA, 1, 9, SN_SPEED_FAST
	waitmovement 0
	removeobject LOCALID_WINDWORKS_SARA
	removeobject LOCALID_WINDWORKS_ARCHIE_IN
	setobjectxyperm LOCALID_WINDWORKS_ARCHIE_IN, 1, 9
	clearflag FLAG_SINNOH_HIDE_WINDWORKS_ARCHIE
	addobject LOCALID_WINDWORKS_ARCHIE_IN
	sn_walktoplayer LOCALID_WINDWORKS_ARCHIE_IN, SN_SPEED_FAST
	waitmovement 0
	sn_playerface LOCALID_WINDWORKS_ARCHIE_IN
	waitmovement 0
	msgbox ValleyWindoworks_Indoor_Text_ArchieAlone, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SINNOH_HIDE_WW_GIRL
	setobjectxyperm LOCALID_SN_WW_GIRL, 1, 9
	addobject LOCALID_SN_WW_GIRL
	sn_walkto LOCALID_SN_WW_GIRL, 13, 3, SN_SPEED_FASTER, DIR_WEST
	waitmovement 0
	applymovement LOCALID_WINDWORKS_WORKER, Common_Movement_FaceRight
	waitmovement 0
	msgbox ValleyWindoworks_Indoor_Text_FatherAfraid, MSGBOX_DEFAULT
	msgbox ValleyWindoworks_Indoor_Text_GirlPlate, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_SN_WW_GIRL, 13, 3
	sn_walkto LOCALID_WINDWORKS_ARCHIE_IN, 1, 9, SN_SPEED_NORMAL
	waitmovement 0
	removeobject LOCALID_WINDWORKS_ARCHIE_IN
	releaseall
	end

ValleyWindoworks_Indoor_EventScript_Worker::
	setvar VAR_0x8004, SINNOH_SITE_WINDWORKS
	callnative SinnohSites_ScrIsRocketOwner
	goto_if_eq VAR_RESULT, TRUE, SinnohSites_EventScript_Neighbor
	lock
	faceplayer
	goto_if_ge VAR_SINNOH_STORY, 22, ValleyWindoworks_Indoor_EventScript_WorkerAfter
	msgbox ValleyWindoworks_Indoor_Text_WorkerHelp, MSGBOX_DEFAULT
	release
	end
ValleyWindoworks_Indoor_EventScript_WorkerAfter::
	msgbox ValleyWindoworks_Indoor_Text_WorkerAfter, MSGBOX_DEFAULT
	release
	end

ValleyWindoworks_Indoor_Text_G1Intro:
	.string "Grunt: We locked that door.\n"
	.string "I locked it myself.$"

ValleyWindoworks_Indoor_Text_G1Defeat:
	.string "I'll have to report the door, too.$"

ValleyWindoworks_Indoor_Text_G2Intro:
	.string "Grunt: And that's the man\n"
	.string "who wanted to drown Hoenn.\l"
	.string "What's he doing on their side?\p"
	.string "Archie: Getting there late,\n"
	.string "but getting there.$"

ValleyWindoworks_Indoor_Text_G2Defeat:
	.string "They don't explain things\n"
	.string "like this at training.$"

ValleyWindoworks_Indoor_Text_WorkerHelp:
	.string "Worker: I can't leave the panel.\n"
	.string "If I let go, the whole town goes dark.\l"
	.string "They know that.$"

ValleyWindoworks_Indoor_Text_WorkerAfter:
	.string "Father: I get home for\n"
	.string "dinner every day now.\p"
	.string "There's a balloon POKéMON that\n"
	.string "comes to the Windworks some days.\l"
	.string "It doesn't do anything. It watches\l"
	.string "the blades turn, like I used to.$"

ValleyWindoworks_Indoor_EventScript_SNVis_WW_GIRL:
	setflag FLAG_SINNOH_HIDE_WW_GIRL
	goto_if_lt VAR_SINNOH_STORY, 22, ValleyWindoworks_Indoor_EventScript_SNVis_WW_GIRL_End
	clearflag FLAG_SINNOH_HIDE_WW_GIRL
ValleyWindoworks_Indoor_EventScript_SNVis_WW_GIRL_End:
	return

ValleyWindoworks_Indoor_EventScript_SNGirl::
	lock
	faceplayer
	msgbox ValleyWindoworks_Indoor_Text_SNGirl2, MSGBOX_DEFAULT
	release
	end

ValleyWindoworks_Indoor_Text_SNGirl2:
	.string "Girl: I bring Papa his lunch now.\n"
	.string "That way I know where he is.$"

ValleyWindoworks_Indoor_Text_ArchieStays:
	.string "Archie: I'll stay by the door\n"
	.string "so nobody comes in behind you.\l"
	.string "Give me your POKéMON for a moment.\l"
	.string "That's something I do know how to do.$"

ValleyWindoworks_Indoor_Text_SaraIntro:
	.string "Sara: A whole region watching\n"
	.string "the windmills turn, and nobody\l"
	.string "wonders where the light goes.\l"
	.string "You've made it very easy for us.$"

ValleyWindoworks_Indoor_Text_SaraDefeat:
	.string "It was a test. The POKéMON in\n"
	.string "the meadow came on their own,\l"
	.string "like ducklings.\p"
	.string "Keep the Windworks.\n"
	.string "I don't need it anymore.$"

ValleyWindoworks_Indoor_Text_ArchieAlone:
	.string "Archie: On their own, she says.\n"
	.string "A POKéMON comes because it wants to,\l"
	.string "or because it's had the choice\l"
	.string "of not wanting to taken away.\p"
	.string "From the outside,\n"
	.string "the two look very much alike.$"

ValleyWindoworks_Indoor_Text_FatherAfraid:
	.string "Father: They asked me for one\n"
	.string "more shift, and then another.\l"
	.string "On the third day I stopped arguing.\l"
	.string "That's what frightens me the most.$"

ValleyWindoworks_Indoor_Text_GirlPlate:
	.string "Girl: Your plate is still on the table.$"
