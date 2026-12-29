FightArea_FrontierGate_MapScripts::
	.byte 0

FightArea_FrontierGate_Text_PtNpc1_0:
	.string "I love the Pokéathlon!\p"
	.string "I always try to beat\n"
	.string "my own record.$"

FightArea_FrontierGate_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc2_0:
	.string "Five things I need to remember\n"
	.string "before competing…\p"
	.string "Rest.\p"
	.string "Eat.\p"
	.string "Drink.\p"
	.string "Stretch.\p"
	.string "And smile.\p"
	.string "That spells REDSS. What\n"
	.string "kind of word is that?\p"
	.string "Maybe if I mix\n"
	.string "them up… DRESS!\p"
	.string "Right! I still need\n"
	.string "to get changed!$"

FightArea_FrontierGate_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc3_0:
	.string "The Pokéathlon is up ahead!\p"
	.string "Who will I compete with?\n"
	.string "How will my POKéMON do?\p"
	.string "It’s a whole new adventure for me!$"

FightArea_FrontierGate_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

FightArea_FrontierGate_Text_PtNpc4_0:
	.string "Welcome to the Pokéathlon!\p"
	.string "Would you like to know\n"
	.string "more about this place?$"

FightArea_FrontierGate_Text_PtNpc4_1:
	.string "This is the entrance to the\n"
	.string "Pokéathlon in the Fight Area.\p"
	.string "You'll meet Trainers and\n"
	.string "POKéMON who love sports.\p"
	.string "Here in the Battle Zone we have\n"
	.string "different events from Johto.\p"
	.string "If you want to visit the Battle\n"
	.string "Frontier in Hoenn, take the boat.$"

FightArea_FrontierGate_Text_PtNpc4_2:
	.string "We hope you enjoy your visit!$"

FightArea_FrontierGate_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc4_0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FightArea_FrontierGate_EventScript_PtNpc4_ExplainBattleCastle
	goto_if_eq VAR_RESULT, NO, FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_ExplainBattleCastle:
	msgbox FightArea_FrontierGate_Text_PtNpc4_1, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_EnjoyVisitBattleCastle:
	msgbox FightArea_FrontierGate_Text_PtNpc4_2, MSGBOX_DEFAULT
	goto FightArea_FrontierGate_EventScript_PtNpc4_AttendantBattleCastleEnd
	release
	end

FightArea_FrontierGate_EventScript_PtNpc4_AttendantBattleCastleEnd:
	release
	end

FightArea_FrontierGate_Text_PtNpc5:
	.string "There are two events here.\p"
	.string "Block Smash asks for Power, Skill and\n"
	.string "Stamina.\p"
	.string "The Snow Descent, for Speed, Skill\n"
	.string "and Jump.\p"
	.string "Choose the one that suits your\n"
	.string "POKéMON, not the one that suits you.$"

FightArea_FrontierGate_EventScript_PtNpc5::
	msgbox FightArea_FrontierGate_Text_PtNpc5, MSGBOX_NPC
	end

FightArea_FrontierGate_Text_PtNpc6_0:
	.string "I dream of battling Palmer at\n"
	.string "the Battle Tower in Hoenn.\p"
	.string "I'd love to tell my grandkids\n"
	.string "about that match someday!\p"
	.string "First I have to get good enough\n"
	.string "to face him… That's the hard part!$"

FightArea_FrontierGate_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox FightArea_FrontierGate_Text_PtNpc6_0, MSGBOX_DEFAULT
	release
	end
