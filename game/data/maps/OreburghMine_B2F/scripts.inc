OreburghMine_B2F_MapScripts::
	.byte 0

OreburghMine_B2F_EventScript_Roark::
	lock
	faceplayer
	msgbox OreburghMine_B2F_Text_Roark, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ROCK_THROW
	waitse
	msgbox OreburghMine_B2F_Text_SNRoark2, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_MINE_ROARK, 27, 24, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement LOCALID_MINE_ROARK
	removeobject LOCALID_MINE_ROARK
	setflag FLAG_SINNOH_HIDE_MINE_ROARK
	clearflag FLAG_SINNOH_HIDE_GYM_ROARK
	setvar VAR_SINNOH_STORY, 18
	release
	end

OreburghMine_B2F_Text_Roark:
	.string "Roark: Stand back a little, please.\n"
	.string "This rock has been leaning for a week,\l"
	.string "and today it's my turn to\l"
	.string "decide which way it falls.$"
OreburghMine_B2F_Text_SNRoark2:
	.string "Roark: There. My father taught me to\n"
	.string "listen to a rock before hitting it.\p"
	.string "You came all the way down\n"
	.string "here to look for me, so I won't\l"
	.string "keep you waiting at the Gym.\p"
	.string "If you win the Badge,\n"
	.string "your POKéMON will be able to use Rock\l"
	.string "Smash outside of battle in Sinnoh.\l"
	.string "Think about where you hit.$"

OreburghMine_B2F_EventScript_Mason::
	trainerbattle_single TRAINER_SINNOH_MARY, OreburghMine_B2F_Text_MasonIntro, OreburghMine_B2F_Text_MasonDefeat
	msgbox OreburghMine_B2F_Text_MasonPost, MSGBOX_AUTOCLOSE
	end

OreburghMine_B2F_Text_MasonIntro:
	.string "I'm gonna let you in on a secret… I\n"
	.string "snuck my POKéMON to work!$"

OreburghMine_B2F_Text_MasonDefeat:
	.string "Well, now aren't you something!$"

OreburghMine_B2F_Text_MasonPost:
	.string "OK, OK, time for work! I'll work up a\n"
	.string "thirst with my POKéMON!$"

OreburghMine_B2F_EventScript_Colin::
	trainerbattle_single TRAINER_SINNOH_ALIX, OreburghMine_B2F_Text_ColinIntro, OreburghMine_B2F_Text_ColinDefeat
	msgbox OreburghMine_B2F_Text_ColinPost, MSGBOX_AUTOCLOSE
	end

OreburghMine_B2F_Text_ColinIntro:
	.string "Fine, all righty then. Just a quick\n"
	.string "battle on my break!$"

OreburghMine_B2F_Text_ColinDefeat:
	.string "Wahaha! Mercy, I cry mercy!$"

OreburghMine_B2F_Text_ColinPost:
	.string "I'd better get on back to work…\p"
	.string "You know, I'd rather be traveling\n"
	.string "around with POKéMON the way you do.$"

OreburghMine_B2F_EventScript_Worker::
	msgbox OreburghMine_B2F_Text_Worker, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Worker:
	.string "ROARK is always the first to start\n"
	.string "digging and the last to leave.\l"
	.string "He's a great boss!$"

OreburghMine_B2F_EventScript_Machop1::
	msgbox OreburghMine_B2F_Text_Machop1, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Machop1:
	.string "MACHOP: Machop! Machoo!$"

OreburghMine_B2F_EventScript_Machop2::
	msgbox OreburghMine_B2F_Text_Machop2, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Machop2:
	.string "MACHOP: Maaachop!$"

OreburghMine_B2F_EventScript_Machop3::
	msgbox OreburghMine_B2F_Text_Machop3, MSGBOX_NPC
	end

OreburghMine_B2F_Text_Machop3:
	.string "MACHOP: Mach! Machop!$"

OreburghMine_B2F_EventScript_PtNpc1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox OreburghMine_B2F_Text_PtNpc1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

OreburghMine_B2F_Text_PtNpc1:
	.string "MACHOP: Maaacho!$"
