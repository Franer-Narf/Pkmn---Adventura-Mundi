SolaceonTown_House1_MapScripts::
	.byte 0

SolaceonTown_House1_Text_PtNpc1:
	.string "I wanted to give you some Seals, but\n"
	.string "you don’t have a Seal Case!\p"
	.string "You should talk to my mom!$"

SolaceonTown_House1_EventScript_PtNpc1::
	msgbox SolaceonTown_House1_Text_PtNpc1, MSGBOX_NPC
	end

SolaceonTown_House1_Text_PtNpc2:
	.string "Let me tell you how I used to\n"
	.string "decorate Poké Balls with Seals.\p"
	.string "First I chose colours\n"
	.string "to match each of the\p"
	.string "Pokémon on my team.\p"
	.string "Then I stuck the\n"
	.string "Seals on a Capsule.\p"
	.string "Finally, I put it\n"
	.string "on a Poké Ball.\p"
	.string "You should have seen\n"
	.string "the results in battle!$"

SolaceonTown_House1_EventScript_PtNpc2::
	msgbox SolaceonTown_House1_Text_PtNpc2, MSGBOX_NPC
	end
