SandgemTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SandgemTown_OnTransition
	.byte 0

@ ROUTE 202 waits for the visit to PROF. ROWAN's laboratory.
SandgemTown_OnTransition:
	goto_if_ge VAR_SINNOH_STORY, 12, SandgemTown_OnTransition_End
	setvar VAR_TEMP_1, 1
SandgemTown_OnTransition_End:
	end

SandgemTown_EventScript_LabFirst::
	lockall
	msgbox SandgemTown_Text_LabFirst, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

SandgemTown_EventScript_Sign6::
	msgbox SandgemTown_Text_Sign6, MSGBOX_SIGN
	end

SandgemTown_Text_Sign6:
	.string "SANDGEM TOWN\p"
	.string "The town of sand and sea.$"

SandgemTown_EventScript_Sign1::
	msgbox SandgemTown_Text_Sign1, MSGBOX_SIGN
	end

SandgemTown_Text_Sign1:
	.string "POKéMON RESEARCH LAB\p"
	.string "Professor Rowan$"

SandgemTown_EventScript_Sign3::
	msgbox SandgemTown_Text_Sign3, MSGBOX_SIGN
	end

SandgemTown_Text_Sign3:
	.string "Welcome! POKéMON CENTER and POKé\n"
	.string "MART are right here in SANDGEM!$"

SandgemTown_EventScript_Sign4::
	msgbox SandgemTown_Text_Sign4, MSGBOX_SIGN
	end

SandgemTown_Text_Sign4:
	.string "TRAINER TIPS\p"
	.string "Heal your POKéMON for free at any\n"
	.string "POKéMON CENTER.$"

SandgemTown_EventScript_Sign2::
	msgbox SandgemTown_Text_Sign2, MSGBOX_SIGN
	end

SandgemTown_Text_Sign2:
	.string "TRAINER TIPS\p"
	.string "Talk to people you meet. They may\n"
	.string "give you useful hints or items!$"

SandgemTown_EventScript_PtNpc1::
	msgbox SandgemTown_Text_PtNpc1, MSGBOX_NPC
	end

SandgemTown_Text_PtNpc1:
	.string "Oh, wow! POKéMON are so cool!\p"
	.string "You can make yours battle and make\n"
	.string "them stronger!\p"
	.string "I wish I had some! It's so cool!$"

SandgemTown_EventScript_PtNpc2::
	msgbox SandgemTown_Text_PtNpc2, MSGBOX_NPC
	end

SandgemTown_Text_PtNpc2:
	.string "That thing you have!\p"
	.string "It's a Pokédex, isn't it?!\p"
	.string "You're off to see all kinds of POKéMON\n"
	.string "now! Lucky you!$"

SandgemTown_EventScript_PtNpc3::
	msgbox SandgemTown_Text_PtNpc3, MSGBOX_NPC
	end

SandgemTown_Text_PtNpc3:
	.string "So I don't forget what's happened, till\n"
	.string "now, I'd better save this…\p"
	.string "There! Now I can take a break.$"

SandgemTown_EventScript_Sign5::
	msgbox SandgemTown_Text_Sign5, MSGBOX_SIGN
	end

SandgemTown_Text_Sign5:
	.string "SANDGEM TOWN\p"
	.string "Shining, shimmering sands.$"

SandgemTown_Text_LabFirst:
	.string "Professor Rowan is waiting in his\n"
	.string "laboratory, at the west end of town.$"
