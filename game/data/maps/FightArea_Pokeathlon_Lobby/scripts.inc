FightArea_Pokeathlon_Lobby_MapScripts::
	.byte 0

@ Sinnoh's Pokéathlon, with its own two races. The stars, the friendship and the Berry Blender are
@ the same as in Johto, and so are their signs.
FightArea_Pokeathlon_Lobby_EventScript_BlockScreen::
	msgbox Pokeathlon_Text_RulesBlocks, MSGBOX_SIGN
	end

FightArea_Pokeathlon_Lobby_EventScript_SnowScreen::
	msgbox Pokeathlon_Text_RulesSnow, MSGBOX_SIGN
	end

FightArea_Pokeathlon_Lobby_EventScript_BlackBelt::
	msgbox FightArea_Pokeathlon_Lobby_Text_BlackBelt, MSGBOX_NPC
	end

FightArea_Pokeathlon_Lobby_EventScript_AceTrainer::
	msgbox FightArea_Pokeathlon_Lobby_Text_AceTrainer, MSGBOX_NPC
	end

FightArea_Pokeathlon_Lobby_EventScript_RuinManiac::
	msgbox FightArea_Pokeathlon_Lobby_Text_RuinManiac, MSGBOX_NPC
	end

FightArea_Pokeathlon_Lobby_EventScript_Croagunk::
	lock
	faceplayer
	playmoncry SPECIES_CROAGUNK, CRY_MODE_NORMAL
	msgbox FightArea_Pokeathlon_Lobby_Text_Croagunk, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FightArea_Pokeathlon_Lobby_Text_BlackBelt:
	.string "I spent years hitting harder. I broke\n"
	.string "more hands than slabs.\p"
	.string "Then my master told me to hit later.\n"
	.string "That was the whole lesson.$"

FightArea_Pokeathlon_Lobby_Text_AceTrainer:
	.string "Everyone on the slope wants to be the\n"
	.string "fastest.\p"
	.string "The ones who win are usually those who\n"
	.string "knew when to give way.$"

FightArea_Pokeathlon_Lobby_Text_RuinManiac:
	.string "I dig up old walls for a living, and\n"
	.string "here they pay to knock them down.\p"
	.string "Don't tell my colleagues, but I have\n"
	.string "never had so much fun.$"

FightArea_Pokeathlon_Lobby_Text_Croagunk:
	.string "CROAGUNK: Croa…\p"
	.string "It is staring at the slabs as if they\n"
	.string "owed it money.$"
