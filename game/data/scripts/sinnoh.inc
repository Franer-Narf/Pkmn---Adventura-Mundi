@ Lo que comparten los guiones de los mapas de Sinnoh.

@ Aviso de sn_givekey. STR_VAR_1 = nombre del objeto, con su artículo.
Sinnoh_EventScript_ObtainedKey::
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Text_ObtainedKey
	waitmessage
	waitfanfare
	waitbuttonpress
	return

Sinnoh_Text_ObtainedKey:
	.string "{PLAYER} obtained {STR_VAR_1}!$"

Sinnoh_Text_KeyCoupon::
	.string "a Coupon$"

Sinnoh_Text_KeyLunarWing::
	.string "the Lunar Wing$"

Sinnoh_Text_KeyOldCharm::
	.string "the Old Charm$"

Sinnoh_Text_KeySuiteKey::
	.string "the Suite Key$"

Sinnoh_Text_KeyGalacticKey::
	.string "the Galactic Key$"

@ Tienda de las ciudades que no tienen una propia. Cambia con las medallas de Sinnoh.
Sinnoh_EventScript_GenericMart::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	goto_if_set FLAG_SINNOH_BADGE_5, Sinnoh_EventScript_GenericMart5
	goto_if_set FLAG_SINNOH_BADGE_3, Sinnoh_EventScript_GenericMart3
	goto_if_set FLAG_SINNOH_BADGE_1, Sinnoh_EventScript_GenericMart1
	pokemart Sinnoh_Pokemart_Tier0
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Sinnoh_EventScript_GenericMart1:
	pokemart Sinnoh_Pokemart_Tier1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Sinnoh_EventScript_GenericMart3:
	pokemart Sinnoh_Pokemart_Tier3
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end
Sinnoh_EventScript_GenericMart5:
	pokemart Sinnoh_Pokemart_Tier5
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Sinnoh_Pokemart_Tier0:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Sinnoh_Pokemart_Tier1:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Sinnoh_Pokemart_Tier3:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

	.align 2
Sinnoh_Pokemart_Tier5:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	pokemartlistend

@ Before a battle beside a friend: the player picks three POKéMON and cannot back out.
Sinnoh_EventScript_ChooseTeam::
	msgbox Sinnoh_Text_ChooseMons, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_ne VAR_RESULT, 0, Sinnoh_EventScript_TeamChosen
	special LoadPlayerParty
	goto Sinnoh_EventScript_ChooseTeam

Sinnoh_EventScript_TeamChosen:
	return

Sinnoh_EventScript_WhiteOut::
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

Sinnoh_Text_ChooseMons:
	.string "Choose the POKéMON for this battle.$"

Sinnoh_Text_KeyWorksKey:
	.string "the Works Key$"
