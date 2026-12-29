@ Meetings with the young assistants of the three professors (src/companions.c).

	.macro companion_line line:req, type=MSGBOX_DEFAULT
	setvar VAR_0x8004, \line
	callnative Companion_ScrGetText
	callstd \type
	.endm

	.macro companion_text text:req, type=MSGBOX_DEFAULT
	companion_line (COMPANION_LINES_COUNT + \text), \type
	.endm

Companion_EventScript_Talk::
	lock
	faceplayer
	callnative Companion_ScrStart
	goto_if_eq VAR_RESULT, COMPANION_TALK_SUNSET, Companion_EventScript_Sunset
	goto_if_eq VAR_RESULT, COMPANION_TALK_PROPOSAL, Companion_EventScript_Proposal
	goto_if_eq VAR_RESULT, COMPANION_TALK_GIFT, Companion_EventScript_Gift
	goto_if_eq VAR_RESULT, COMPANION_TALK_AGAIN, Companion_EventScript_Again
	companion_line COMPANION_LINE_GREETING
	companion_line COMPANION_LINE_CHAT
	callnative Companion_ScrCanGiveBracelet
	goto_if_eq VAR_RESULT, FALSE, Companion_EventScript_Activity
	msgbox Companion_Text_GiveBracelet, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Companion_EventScript_Activity
	msgbox Companion_Text_GiveBraceletSure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Companion_EventScript_Activity
	callnative Companion_ScrGiveBracelet
	playse SE_SUCCESS
	companion_text COMPANION_TEXT_BRACELET
	closemessage
	applymovement VAR_LAST_TALKED, Companion_Movement_Heart
	waitmovement 0
	goto Companion_EventScript_Goodbye

Companion_EventScript_Again:
	companion_text COMPANION_TEXT_AGAIN
	release
	end

Companion_EventScript_Activity:
	callnative Companion_ScrGetActivity
	goto_if_eq VAR_RESULT, COMPANION_ACTIVITY_GIFT, Companion_EventScript_Gift
	goto_if_eq VAR_RESULT, COMPANION_ACTIVITY_BATTLE, Companion_EventScript_AskBattle

Companion_EventScript_Goodbye:
	companion_line COMPANION_LINE_GOODBYE
	callnative Companion_ScrLeaveForSummit
	goto_if_eq VAR_RESULT, TRUE, Companion_EventScript_LeaveForSummit
	release
	end

Companion_EventScript_LeaveForSummit:
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_COMPANION
	removeobject VAR_LAST_TALKED
	callnative Companion_ScrWaitOnSummit
	delay 20
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

Companion_EventScript_Gift:
	callnative Companion_ScrGetGift
	checkitemspace VAR_0x8005, VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Companion_EventScript_BagFull
	companion_text COMPANION_TEXT_GIFT
	giveitem VAR_0x8005, VAR_0x8006
	clearflag FLAG_COMPANION_GIFT_WAITING
	goto Companion_EventScript_Goodbye

Companion_EventScript_BagFull:
	setflag FLAG_COMPANION_GIFT_WAITING
	companion_text COMPANION_TEXT_BAG_FULL
	release
	end

Companion_EventScript_AskBattle:
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_eq VAR_RESULT, 0, Companion_EventScript_Goodbye
	companion_text COMPANION_TEXT_ASK_BATTLE, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Companion_EventScript_DeclineBattle
	companion_text COMPANION_TEXT_ACCEPT_BATTLE
	closemessage
	call Companion_EventScript_Battle
	goto_if_eq VAR_RESULT, TRUE, Companion_EventScript_Goodbye @ Lost: their line was in the battle.
	companion_text COMPANION_TEXT_AFTER_BATTLE
	goto Companion_EventScript_Goodbye

Companion_EventScript_DeclineBattle:
	companion_text COMPANION_TEXT_DECLINE_BATTLE
	goto Companion_EventScript_Goodbye

@ A friendly battle: nobody whites out, and a beaten party is healed.
Companion_EventScript_Battle:
	callnative Companion_ScrGetBattle
	switch VAR_RESULT
	case COMPANION_BATTLE_MAY, Companion_EventScript_BattleMayTreecko
	case COMPANION_BATTLE_MAY + 1, Companion_EventScript_BattleMayTorchic
	case COMPANION_BATTLE_MAY + 2, Companion_EventScript_BattleMayMudkip
	case COMPANION_BATTLE_BRENDAN, Companion_EventScript_BattleBrendanTreecko
	case COMPANION_BATTLE_BRENDAN + 1, Companion_EventScript_BattleBrendanTorchic
	case COMPANION_BATTLE_BRENDAN + 2, Companion_EventScript_BattleBrendanMudkip
	case COMPANION_BATTLE_LEAF, Companion_EventScript_BattleLeaf
	case COMPANION_BATTLE_LYRA, Companion_EventScript_BattleLyra
	case COMPANION_BATTLE_RED, Companion_EventScript_BattleRed
	case COMPANION_BATTLE_ETHAN, Companion_EventScript_BattleEthan
	case COMPANION_BATTLE_DAWN, Companion_EventScript_BattleDawn
	case COMPANION_BATTLE_LUCAS, Companion_EventScript_BattleLucas
	return

Companion_EventScript_BattleMayTreecko:
	trainerbattle_earlyrival TRAINER_COMPANION_MAY_TREECKO, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_May_Defeat, Companion_Text_May_AfterBattle
	return

Companion_EventScript_BattleMayTorchic:
	trainerbattle_earlyrival TRAINER_COMPANION_MAY_TORCHIC, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_May_Defeat, Companion_Text_May_AfterBattle
	return

Companion_EventScript_BattleMayMudkip:
	trainerbattle_earlyrival TRAINER_COMPANION_MAY_MUDKIP, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_May_Defeat, Companion_Text_May_AfterBattle
	return

Companion_EventScript_BattleBrendanTreecko:
	trainerbattle_earlyrival TRAINER_COMPANION_BRENDAN_TREECKO, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Brendan_Defeat, Companion_Text_Brendan_AfterBattle
	return

Companion_EventScript_BattleBrendanTorchic:
	trainerbattle_earlyrival TRAINER_COMPANION_BRENDAN_TORCHIC, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Brendan_Defeat, Companion_Text_Brendan_AfterBattle
	return

Companion_EventScript_BattleBrendanMudkip:
	trainerbattle_earlyrival TRAINER_COMPANION_BRENDAN_MUDKIP, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Brendan_Defeat, Companion_Text_Brendan_AfterBattle
	return

Companion_EventScript_BattleLeaf:
	trainerbattle_earlyrival TRAINER_COMPANION_LEAF, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Leaf_Defeat, Companion_Text_Leaf_AfterBattle
	return

Companion_EventScript_BattleLyra:
	trainerbattle_earlyrival TRAINER_COMPANION_LYRA, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Lyra_Defeat, Companion_Text_Lyra_AfterBattle
	return

Companion_EventScript_BattleRed:
	trainerbattle_earlyrival TRAINER_COMPANION_RED, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Red_Defeat, Companion_Text_Red_AfterBattle
	return

Companion_EventScript_BattleEthan:
	trainerbattle_earlyrival TRAINER_COMPANION_ETHAN, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Ethan_Defeat, Companion_Text_Ethan_AfterBattle
	return

Companion_EventScript_BattleDawn:
	trainerbattle_earlyrival TRAINER_SINNOH_COMPANION_DAWN, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Dawn_Defeat, Companion_Text_Dawn_AfterBattle
	return

Companion_EventScript_BattleLucas:
	trainerbattle_earlyrival TRAINER_SINNOH_COMPANION_LUCAS, RIVAL_BATTLE_HEAL_AFTER, Companion_Text_Lucas_Defeat, Companion_Text_Lucas_AfterBattle
	return

@ After the last League, with whoever has the bracelet.
Companion_EventScript_Sunset:
	setvar VAR_0x8004, COMPANION_LINE_SUNSET
	callnative Companion_ScrGetText
	call_if_eq VAR_RESULT, TRUE, Companion_EventScript_ReadyLine
	companion_text COMPANION_TEXT_SUNSET_ASK, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Companion_EventScript_SunsetNo
	closemessage
	call Companion_EventScript_StartSunset
	companion_text COMPANION_TEXT_SUNSET_YES
	closemessage
	applymovement VAR_LAST_TALKED, Companion_Movement_Heart
	waitmovement 0
	applymovement VAR_LAST_TALKED, Common_Movement_FaceDown
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	delay 60
	companion_text COMPANION_TEXT_SUNSET_END
	closemessage
	delay 60
	callnative Companion_ScrBecomeCouple
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_COMPANION
	removeobject VAR_LAST_TALKED
	callnative Companion_ScrEndSunset
	resetweather
	doweather
	fadedefaultbgm
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

Companion_EventScript_ReadyLine:
	callstd MSGBOX_DEFAULT
	return

Companion_EventScript_SunsetNo:
	companion_text COMPANION_TEXT_SUNSET_NO
	release
	end

@ When they have run out of talks as a couple. The partner proposes, except Ari, who gets the question
@ from the player, and a no can always be thought over: they wait here until the answer is yes.
Companion_EventScript_Proposal:
	companion_text COMPANION_TEXT_SUMMIT
	closemessage
	call Companion_EventScript_StartSunset
	companion_text COMPANION_TEXT_PROPOSAL, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Companion_EventScript_ProposalNo
	setvar VAR_0x8004, (COMPANION_LINES_COUNT + COMPANION_TEXT_PROPOSE)
	callnative Companion_ScrGetText
	call_if_eq VAR_RESULT, TRUE, Companion_EventScript_ReadyLine
	closemessage
	delay 30
	applymovement VAR_LAST_TALKED, Companion_Movement_Heart
	waitmovement 0
	companion_text COMPANION_TEXT_ACCEPT
	closemessage
	applymovement VAR_LAST_TALKED, Companion_Movement_Heart
	applymovement LOCALID_PLAYER, Companion_Movement_Heart
	waitmovement 0
	delay 30
	callnative Companion_ScrGetMarried
	fadescreenspeed FADE_TO_BLACK, 4
	warpsilent MAP_PRIVATE_ISLAND_WEDDING, 7, 5
	waitstate
	release
	end

Companion_EventScript_ProposalNo:
	companion_text COMPANION_TEXT_NO
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	callnative Companion_ScrEndSunset
	resetweather
	doweather
	fadedefaultbgm
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ Evening light and their song, behind a black screen.
Companion_EventScript_StartSunset:
	fadescreenswapbuffers FADE_TO_BLACK
	setweather WEATHER_NONE
	doweather
	callnative Companion_ScrStartSunset
	playbgm MUS_HG_NATIONAL_PARK, FALSE
	delay 40
	fadescreenswapbuffers FADE_FROM_BLACK
	delay 60
	return

@ Home from the church: the game is saved before the first words of the newlyweds.
Companion_EventScript_ArriveMarried::
	setvar VAR_TEMP_1, 0
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_PRIVATE_CHALET1F_COMPANION, Common_Movement_FaceLeft
	waitmovement 0
	delay 30
	forcesave
	delay 20
	companion_text COMPANION_TEXT_HOME
	closemessage
	applymovement LOCALID_PRIVATE_CHALET1F_COMPANION, Companion_Movement_Heart
	waitmovement 0
	releaseall
	end

Companion_Movement_Heart:
	emote_heart
	delay_16
	delay_16
	step_end

@ The arrival scenes play once per map load, only on the arrival tile. Elsewhere, talking starts them.
Companion_EventScript_WaitForPlayer::
	setvar VAR_TEMP_A, 1
	return

@ Kanto: the Hoenn companion introduces Oak's assistant.
PalletTown_EventScript_ArriveWithCompanions::
	setvar VAR_TEMP_A, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 12, Companion_EventScript_End
	goto_if_ne VAR_0x8005, 8, Companion_EventScript_End
	lockall
	playse SE_PIN
	applymovement LOCALID_PALLET_COMPANION_FRIEND, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PALLET_COMPANION_FRIEND, Companion_Movement_WalkUp
	applymovement LOCALID_PALLET_COMPANION, Companion_Movement_WalkUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	goto PalletTown_EventScript_MeetCompanions

PalletTown_EventScript_Companion::
	lockall
	faceplayer
PalletTown_EventScript_MeetCompanions:
	call_if_unset FLAG_COMPANION_MET_KANTO, PalletTown_EventScript_CompanionsTalk
	giveitem ITEM_LUXURY_BALL
	goto_if_eq VAR_RESULT, FALSE, Companion_EventScript_WelcomeBagFull
	closemessage
	setflag FLAG_COMPANION_KANTO_DONE
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_COMPANION
	setflag FLAG_HIDE_COMPANION_FRIEND
	removeobject LOCALID_PALLET_COMPANION
	removeobject LOCALID_PALLET_COMPANION_FRIEND
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

PalletTown_EventScript_CompanionsTalk:
	setflag FLAG_COMPANION_MET_KANTO
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, PalletTown_EventScript_BrendanAndRed
	msgbox Companion_Text_Kanto_May
	return

PalletTown_EventScript_BrendanAndRed:
	msgbox Companion_Text_Kanto_Brendan
	return

Companion_EventScript_WelcomeBagFull:
	msgbox Companion_Text_WelcomeBagFull
	closemessage
	releaseall
	end

@ Johto, once the Kanto League is won: Elm's assistant and the parcel with the Twin Bracelet.
NewBarkTown_EventScript_ArriveWithCompanion::
	setvar VAR_TEMP_A, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 10, Companion_EventScript_End
	goto_if_ne VAR_0x8005, 11, Companion_EventScript_End
	lockall
	playse SE_PIN
	applymovement LOCALID_NEW_BARK_COMPANION, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_NEW_BARK_COMPANION, Companion_Movement_WalkUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	goto NewBarkTown_EventScript_MeetCompanion

NewBarkTown_EventScript_Companion::
	lockall
	faceplayer
NewBarkTown_EventScript_MeetCompanion:
	call_if_unset FLAG_COMPANION_MET_JOHTO, NewBarkTown_EventScript_CompanionTalks
	goto_if_set FLAG_COMPANION_JOHTO_GIFT, NewBarkTown_EventScript_Parcel
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Companion_EventScript_WelcomeBagFull
	setflag FLAG_COMPANION_JOHTO_GIFT
NewBarkTown_EventScript_Parcel:
	call NewBarkTown_EventScript_ParcelTalk
	msgbox Companion_Text_MomsLetter
	giveitem ITEM_TWIN_BRACELET
	goto_if_eq VAR_RESULT, FALSE, Companion_EventScript_WelcomeBagFull
	closemessage
	setflag FLAG_COMPANION_JOHTO_DONE
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_COMPANION
	removeobject LOCALID_NEW_BARK_COMPANION
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

NewBarkTown_EventScript_CompanionTalks:
	setflag FLAG_COMPANION_MET_JOHTO
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, NewBarkTown_EventScript_Ethan
	msgbox Companion_Text_Johto_Lyra
	return

NewBarkTown_EventScript_Ethan:
	msgbox Companion_Text_Johto_Ethan
	return

NewBarkTown_EventScript_ParcelTalk:
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, NewBarkTown_EventScript_EthanParcel
	msgbox Companion_Text_Parcel_Lyra
	return

NewBarkTown_EventScript_EthanParcel:
	msgbox Companion_Text_Parcel_Ethan
	return

Companion_EventScript_End:
	end

Companion_Movement_WalkUp:
	walk_up
	step_end
