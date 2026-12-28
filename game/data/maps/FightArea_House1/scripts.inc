FightArea_House1_MapScripts::
	.byte 0

FightArea_House1_Text_PtNpc1_0:
	.string "Even from here, we can see\n"
	.string "the peak of Mt. Coronet.\p"
	.string "On a clear day you can see\n"
	.string "snow all the way up there.\p"
	.string "Sometimes I wonder what\n"
	.string "the view is like from the top.$"

FightArea_House1_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox FightArea_House1_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

FightArea_House1_Text_PtNpc2_0:
	.string "Everyone’s fanatical about battling\n"
	.string "here.$"

FightArea_House1_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox FightArea_House1_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

FightArea_House1_Text_PtNpc3_0:
	.string "People are people, and I’m me. I don’t\n"
	.string "like to be compared.\p"
	.string "But comparing with other people\n"
	.string "reveals things about yourself\l"
	.string "sometimes, too.\p"
	.string "That’s why battling lots of different\n"
	.string "Trainers is so much fun.$"

FightArea_House1_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox FightArea_House1_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end
