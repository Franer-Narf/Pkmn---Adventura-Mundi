SolaceonTown_Mart_MapScripts::
	.byte 0

SolaceonTown_Mart_Text_PtNpc1_0:
	.string "Someone gave me a Seal Case.\n"
	.string "I'm off to a Pokémon Center.\p"
	.string "I want to show\n"
	.string "it to my friends.$"

SolaceonTown_Mart_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SolaceonTown_Mart_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_Mart_Text_PtNpc2_0:
	.string "If you’re not totally happy with Repel,\n"
	.string "consider moving up to a Super Repel.$"

SolaceonTown_Mart_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SolaceonTown_Mart_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end
