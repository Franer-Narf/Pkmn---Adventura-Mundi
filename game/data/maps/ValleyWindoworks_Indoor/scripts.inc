ValleyWindoworks_Indoor_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ValleyWindoworks_Indoor_OnTransitionSN
	.byte 0

ValleyWindoworks_Indoor_EventScript_Grunt1::
	trainerbattle_single TRAINER_SINNOH_GEORGE, ValleyWindoworks_Indoor_Text_G1Intro, ValleyWindoworks_Indoor_Text_G1Defeat
	msgbox ValleyWindoworks_Indoor_Text_G1Post, MSGBOX_AUTOCLOSE
	end

ValleyWindoworks_Indoor_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_BERKE, ValleyWindoworks_Indoor_Text_G2Intro, ValleyWindoworks_Indoor_Text_G2Defeat
	msgbox ValleyWindoworks_Indoor_Text_G2Post, MSGBOX_AUTOCLOSE
	end

ValleyWindoworks_Indoor_EventScript_Worker::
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
	.string "Oi! This is no fun and games! This is\n"
	.string "proper work, I tell you!$"

ValleyWindoworks_Indoor_Text_G1Defeat:
	.string "What…?! Some brat messed up my job…$"

ValleyWindoworks_Indoor_Text_G1Post:
	.string "TEAM GALACTIC needs electricity for\n"
	.string "doing something big!$"

ValleyWindoworks_Indoor_Text_G2Intro:
	.string "Collecting electricity from the\n"
	.string "VALLEY WINDWORKS… That's our\l"
	.string "mission.$"

ValleyWindoworks_Indoor_Text_G2Defeat:
	.string "I really don't like kids who also\n"
	.string "happen to be tough Trainers…$"

ValleyWindoworks_Indoor_Text_G2Post:
	.string "You don't have an inkling of what TEAM\n"
	.string "GALACTIC is trying to achieve!\p"
	.string "Of course, they don't tell a grunt like\n"
	.string "me anything, either… But still!$"

ValleyWindoworks_Indoor_Text_WorkerHelp:
	.string "Please… stop them!$"

ValleyWindoworks_Indoor_Text_WorkerAfter:
	.string "Papa: Oh, yes, a balloon POKéMON\n"
	.string "appears in front of the windworks.\p"
	.string "It’s always a certain day of the week,\n"
	.string "but I’m not sure which day.\p"
	.string "Could its appearance have something\n"
	.string "to do with this windworks using\p"
	.string "wind-generated energy?$"

ValleyWindoworks_Indoor_OnTransitionSN:
	call ValleyWindoworks_Indoor_EventScript_SNVis_WW_GIRL
	setvar VAR_TEMP_3, 0
	goto_if_set FLAG_SINNOH_HIDE_WINDWORKS_TEAM, ValleyWindoworks_Indoor_OnTransitionSN_End
	goto_if_set FLAG_SINNOH_WW_DOOR_GRUNT_DONE, ValleyWindoworks_Indoor_OnTransitionSN_End
	setvar VAR_TEMP_3, 1
ValleyWindoworks_Indoor_OnTransitionSN_End:
	end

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
	.string "Little girl: Thank you, Trainer! You\n"
	.string "made those bad people go away!\p"
	.string "I think the balloon POKéMON will come\n"
	.string "visiting again!$"
