VeilstoneCity_PrizeExchange_MapScripts::
	.byte 0

VeilstoneCity_PrizeExchange_Text_PtNpc1:
	.string "Welcome!\p"
	.string "You may exchange your Coins for\n"
	.string "fabulous prizes here!$"

@ The TMs that Platinum kept for its Game Corner. The Coin Case holds 9,999 coins, so the
@ dearest ones cost less than they did there.
VeilstoneCity_PrizeExchange_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox VeilstoneCity_PrizeExchange_Text_PtNpc1, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, VeilstoneCity_PrizeExchange_EventScript_NoCoinCase
	showcoinsbox 0, 0
VeilstoneCity_PrizeExchange_EventScript_ChooseTM:
	message VeilstoneCity_GameCorner_Text_WhichPrize
	waitmessage
	multichoice 12, 0, MULTI_SINNOH_PRIZE_TMS, FALSE
	switch VAR_RESULT
	case 0, VeilstoneCity_PrizeExchange_EventScript_Endure
	case 1, VeilstoneCity_PrizeExchange_EventScript_SwordsDance
	case 2, VeilstoneCity_PrizeExchange_EventScript_Explosion
	case 3, VeilstoneCity_PrizeExchange_EventScript_GyroBall
	case 4, VeilstoneCity_PrizeExchange_EventScript_GigaImpact
	goto VeilstoneCity_PrizeExchange_EventScript_Leave
	end

VeilstoneCity_PrizeExchange_EventScript_Endure:
	setvar VAR_0x8004, ITEM_TM58
	setvar VAR_TEMP_1, 2000
	goto VeilstoneCity_PrizeExchange_EventScript_ConfirmTM

VeilstoneCity_PrizeExchange_EventScript_SwordsDance:
	setvar VAR_0x8004, ITEM_TM75
	setvar VAR_TEMP_1, 4000
	goto VeilstoneCity_PrizeExchange_EventScript_ConfirmTM

VeilstoneCity_PrizeExchange_EventScript_Explosion:
	setvar VAR_0x8004, ITEM_TM64
	setvar VAR_TEMP_1, 5000
	goto VeilstoneCity_PrizeExchange_EventScript_ConfirmTM

VeilstoneCity_PrizeExchange_EventScript_GyroBall:
	setvar VAR_0x8004, ITEM_TM74
	setvar VAR_TEMP_1, 6000
	goto VeilstoneCity_PrizeExchange_EventScript_ConfirmTM

VeilstoneCity_PrizeExchange_EventScript_GigaImpact:
	setvar VAR_0x8004, ITEM_TM68
	setvar VAR_TEMP_1, 9000
	goto VeilstoneCity_PrizeExchange_EventScript_ConfirmTM

VeilstoneCity_PrizeExchange_EventScript_ConfirmTM:
	bufferitemname STR_VAR_1, VAR_0x8004
	checkitem VAR_0x8004
	goto_if_eq VAR_RESULT, TRUE, VeilstoneCity_PrizeExchange_EventScript_AlreadyOwned
	special BufferTMHMMoveName
	msgbox VeilstoneCity_GameCorner_Text_SoYourChoiceIsTheTMX, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VeilstoneCity_PrizeExchange_EventScript_ChooseTM
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, VAR_TEMP_1, VeilstoneCity_PrizeExchange_EventScript_NotEnoughCoins
	additem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, VeilstoneCity_PrizeExchange_EventScript_AlreadyOwned
	removecoins VAR_TEMP_1
	updatecoinsbox 0, 5
	playse SE_SHOP
	msgbox VeilstoneCity_GameCorner_Text_HereYouGo, MSGBOX_DEFAULT
	goto VeilstoneCity_PrizeExchange_EventScript_ChooseTM

VeilstoneCity_PrizeExchange_EventScript_AlreadyOwned:
	msgbox VeilstoneCity_PrizeExchange_Text_AlreadyOwned, MSGBOX_DEFAULT
	goto VeilstoneCity_PrizeExchange_EventScript_ChooseTM

VeilstoneCity_PrizeExchange_EventScript_NotEnoughCoins:
	msgbox VeilstoneCity_GameCorner_Text_NotEnoughCoins, MSGBOX_DEFAULT
	goto VeilstoneCity_PrizeExchange_EventScript_ChooseTM

VeilstoneCity_PrizeExchange_EventScript_Leave:
	msgbox VeilstoneCity_GameCorner_Text_OhIsThatSo, MSGBOX_DEFAULT
	hidecoinsbox 0, 5
	release
	end

VeilstoneCity_PrizeExchange_EventScript_NoCoinCase:
	msgbox VeilstoneCity_GameCorner_Text_CantPlayWithNoCoinCase, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_PrizeExchange_Text_AlreadyOwned:
	.string "You already have the {STR_VAR_1}.\n"
	.string "You can use it as often as you like!$"

VeilstoneCity_PrizeExchange_Text_PtNpc2:
	.string "I’ll tell you what type your POKéMON’s\n"
	.string "Hidden Power will be.\p"
	.string "My own hidden power lets me do that.$"

VeilstoneCity_PrizeExchange_EventScript_PtNpc2::
	msgbox VeilstoneCity_PrizeExchange_Text_PtNpc2, MSGBOX_NPC
	end

VeilstoneCity_PrizeExchange_Text_PtNpc3_0:
	.string "They have prizes I really want. But\n"
	.string "Coins, I have none!$"

VeilstoneCity_PrizeExchange_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox VeilstoneCity_PrizeExchange_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end
