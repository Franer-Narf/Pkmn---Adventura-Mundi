MtCoronet_6F_MapScripts::
	.byte 0

MtCoronet_6F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_GRUNT_SPACE_CENTER_2, MtCoronet_6F_Text_GruntIntro, MtCoronet_6F_Text_GruntDefeat
	msgbox MtCoronet_6F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_6F_Text_GruntIntro:
	.string "You've come all the way up here,\n"
	.string "and I respect that.\p"
	.string "I still have to stop you.$"

MtCoronet_6F_Text_GruntDefeat:
	.string "I've done my duty.\n"
	.string "Nobody can say that I haven't.$"

MtCoronet_6F_Text_GruntPost:
	.string "There's nothing behind me.\n"
	.string "Go on, look.\p"
	.string "I've spent months\n"
	.string "guarding an empty room.$"
