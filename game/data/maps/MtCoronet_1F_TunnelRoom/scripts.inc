MtCoronet_1F_TunnelRoom_MapScripts::
	.byte 0

MtCoronet_1F_TunnelRoom_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_BROOKE_3, MtCoronet_1F_TunnelRoom_Text_GruntIntro, MtCoronet_1F_TunnelRoom_Text_GruntDefeat
	msgbox MtCoronet_1F_TunnelRoom_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

MtCoronet_1F_TunnelRoom_Text_GruntIntro:
	.string "I was told to guard this passage.\n"
	.string "I didn't ask what from.$"

MtCoronet_1F_TunnelRoom_Text_GruntDefeat:
	.string "From you, I suppose.$"

MtCoronet_1F_TunnelRoom_Text_GruntPost:
	.string "Nobody has relieved\n"
	.string "me in three weeks.\p"
	.string "Either they trust me a lot,\n"
	.string "or they've forgotten me.$"

MtCoronet_1F_TunnelRoom_EventScript_Grunt2::
	trainerbattle_single TRAINER_SINNOH_BROOKE_4, MtCoronet_1F_TunnelRoom_Text_Grunt2Intro, MtCoronet_1F_TunnelRoom_Text_Grunt2Defeat
	msgbox MtCoronet_1F_TunnelRoom_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_1F_TunnelRoom_Text_Grunt2Intro:
	.string "An order is an order,\n"
	.string "even when it makes no sense.$"

MtCoronet_1F_TunnelRoom_Text_Grunt2Defeat:
	.string "And now I can't even\n"
	.string "use that as an excuse.$"

MtCoronet_1F_TunnelRoom_Text_Grunt2Post:
	.string "Obeying is comfortable.\n"
	.string "You sleep well.\p"
	.string "Until somebody asks you\n"
	.string "what you did all day.$"

MtCoronet_1F_TunnelRoom_EventScript_Grunt3::
	trainerbattle_single TRAINER_SINNOH_BROOKE_5, MtCoronet_1F_TunnelRoom_Text_Grunt3Intro, MtCoronet_1F_TunnelRoom_Text_Grunt3Defeat
	msgbox MtCoronet_1F_TunnelRoom_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	end

MtCoronet_1F_TunnelRoom_Text_Grunt3Intro:
	.string "My mother thinks that\n"
	.string "I work in a flower shop.\p"
	.string "Don't you dare tell her.$"

MtCoronet_1F_TunnelRoom_Text_Grunt3Defeat:
	.string "A flower shop doesn't\n"
	.string "sound so bad right now.$"

MtCoronet_1F_TunnelRoom_Text_Grunt3Post:
	.string "I've lied to her for so long that I've\n"
	.string "learned the names of the flowers.\p"
	.string "It's the only useful thing that\n"
	.string "this uniform has taught me.$"

MtCoronet_1F_TunnelRoom_Text_PtNpc1:
	.string "I'm not lost. I'm thinking about\n"
	.string "which way not to go back.$"

MtCoronet_1F_TunnelRoom_EventScript_PtNpc1::
	msgbox MtCoronet_1F_TunnelRoom_Text_PtNpc1, MSGBOX_NPC
	end
