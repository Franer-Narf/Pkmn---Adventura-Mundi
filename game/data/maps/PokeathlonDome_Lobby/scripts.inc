PokeathlonDome_Lobby_MapScripts::
	.byte 0

PokeathlonDome_Lobby_EventScript_HurdleScreen::
	msgbox Pokeathlon_Text_RulesHurdles, MSGBOX_SIGN
	end

PokeathlonDome_Lobby_EventScript_RelayScreen::
	msgbox Pokeathlon_Text_RulesRelay, MSGBOX_SIGN
	end

PokeathlonDome_Lobby_EventScript_FriendshipScreen::
	msgbox Pokeathlon_Text_RulesFriendship, MSGBOX_SIGN
	end

PokeathlonDome_Lobby_EventScript_StarsBoard::
	msgbox Pokeathlon_Text_RulesStars, MSGBOX_SIGN
	end

PokeathlonDome_Lobby_EventScript_Podium::
	msgbox PokeathlonDome_Lobby_Text_Podium, MSGBOX_SIGN
	end

PokeathlonDome_Lobby_EventScript_Triathlete::
	msgbox PokeathlonDome_Lobby_Text_Triathlete, MSGBOX_NPC
	end

PokeathlonDome_Lobby_EventScript_Lass::
	msgbox PokeathlonDome_Lobby_Text_Lass, MSGBOX_NPC
	end

PokeathlonDome_Lobby_EventScript_Man::
	msgbox PokeathlonDome_Lobby_Text_Man, MSGBOX_NPC
	end

PokeathlonDome_Lobby_EventScript_Pikachu::
	lock
	faceplayer
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox PokeathlonDome_Lobby_Text_Pikachu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ The old-timer gives a Pokéblock Case to whoever doesn't have one, and blends with the player.
@ The Berry Blender's own scripts check for the Berries and for a free slot. The contest hall in
@ Lilycove checks for the case itself, so its flag stays Hoenn's.
PokeathlonDome_Lobby_EventScript_BlendMaster::
	lockall
	checkitem ITEM_POKEBLOCK_CASE
	call_if_eq VAR_RESULT, FALSE, PokeathlonDome_Lobby_EventScript_GiveCase
	checkitem ITEM_POKEBLOCK_CASE
	goto_if_eq VAR_RESULT, FALSE, PokeathlonDome_Lobby_EventScript_BlendMasterEnd
	setvar VAR_0x8009, 1 @ One opponent at the Berry Blender
	msgbox BerryBlender_Text_WantToMakePokeblocks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, BerryBlender_EventScript_TryUseBerryBlender1
	goto BerryBlender_EventScript_DeclineBlender1

PokeathlonDome_Lobby_EventScript_GiveCase:
	msgbox PokeathlonDome_Lobby_Text_TakeCase, MSGBOX_DEFAULT
	giveitem ITEM_POKEBLOCK_CASE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox PokeathlonDome_Lobby_Text_HowToUseCase, MSGBOX_DEFAULT
	return

PokeathlonDome_Lobby_EventScript_BlendMasterEnd:
	releaseall
	end

PokeathlonDome_Lobby_Text_Triathlete:
	.string "Only one competition a day, so I save\n"
	.string "it for when my team is ready.\p"
	.string "Until then, we train!$"

PokeathlonDome_Lobby_Text_Lass:
	.string "Training is free, and my POKéMON and\n"
	.string "I get along better every time.\p"
	.string "They even listen to me more\n"
	.string "in battle!$"

PokeathlonDome_Lobby_Text_Man:
	.string "Every POKéMON can earn up to four\n"
	.string "stars in each stat, never past five.\p"
	.string "The board by the Relay Run counter\n"
	.string "tells you how.$"

PokeathlonDome_Lobby_Text_Pikachu:
	.string "PIKACHU: Pika, pika!$"

PokeathlonDome_Lobby_Text_TakeCase:
	.string "What? A POKéATHLON athlete without\n"
	.string "a {POKEBLOCK} CASE? Take this one!$"

PokeathlonDome_Lobby_Text_HowToUseCase:
	.string "{POKEBLOCK}S raise a POKéMON's condition,\n"
	.string "and its condition gives it stars.\p"
	.string "Bring me BERRIES, and we will make\n"
	.string "some together.$"

PokeathlonDome_Lobby_Text_Podium:
	.string "A podium for the champions.\n"
	.string "The top step shines!$"
