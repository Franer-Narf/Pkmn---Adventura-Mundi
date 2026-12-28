@ The gifts of Ari and Franer (src/rival_variant.c). Each one is marked when the player has it, so what
@ does not fit in the party, the Boxes or the Bag waits for another visit.

RivalVariant_EventScript_MomGifts::
	callnative RivalVariant_ScrGet
	goto_if_ne VAR_RESULT, RIVAL_VARIANT_FRANER, Common_EventScript_NopReturn
	setflag FLAG_ARI_MOM_GIFTS
	msgbox RivalVariant_Text_MomBoughtPokemon, MSGBOX_DEFAULT
	call RivalVariant_EventScript_GiveLapras
	msgbox RivalVariant_Text_MomLeftTMs, MSGBOX_DEFAULT
	call RivalVariant_EventScript_GiveTMs
	call RivalVariant_EventScript_MomHasGifts
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox RivalVariant_Text_MomKeepsTheRest, MSGBOX_DEFAULT
	return

RivalVariant_EventScript_MomWaitingGifts::
	call RivalVariant_EventScript_MomHasGifts
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox RivalVariant_Text_MomKeptGifts, MSGBOX_DEFAULT
	call RivalVariant_EventScript_GiveLapras
	call RivalVariant_EventScript_GiveTMs
	call RivalVariant_EventScript_MomHasGifts
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox RivalVariant_Text_MomKeepsTheRest, MSGBOX_DEFAULT
	return

RivalVariant_EventScript_MomHasGifts:
	setvar VAR_RESULT, TRUE
	goto_if_unset FLAG_ARI_GOT_LAPRAS, Common_EventScript_NopReturn
	goto_if_unset FLAG_ARI_GOT_TM_EARTHQUAKE, Common_EventScript_NopReturn
	goto_if_unset FLAG_ARI_GOT_TM_ICE_BEAM, Common_EventScript_NopReturn
	goto_if_unset FLAG_ARI_GOT_TM_DARK_PULSE, Common_EventScript_NopReturn
	setvar VAR_RESULT, FALSE
	return

RivalVariant_EventScript_GiveLapras:
	goto_if_set FLAG_ARI_GOT_LAPRAS, Common_EventScript_NopReturn
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LAPRAS
	bufferspeciesname STR_VAR_1, SPECIES_LAPRAS
	givemon SPECIES_LAPRAS, 5, hpEv=85, atkEv=85, defEv=85, speedEv=85, spAtkEv=85, spDefEv=85, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NopReturn
	setflag FLAG_ARI_GOT_LAPRAS
	call Common_EventScript_ReceivedGiftMon
	return

RivalVariant_EventScript_GiveTMs:
	call_if_unset FLAG_ARI_GOT_TM_EARTHQUAKE, RivalVariant_EventScript_GiveEarthquake
	call_if_unset FLAG_ARI_GOT_TM_ICE_BEAM, RivalVariant_EventScript_GiveIceBeam
	call_if_unset FLAG_ARI_GOT_TM_DARK_PULSE, RivalVariant_EventScript_GiveDarkPulse
	return

RivalVariant_EventScript_GiveEarthquake:
	giveitem ITEM_TM_EARTHQUAKE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_ARI_GOT_TM_EARTHQUAKE
	return

RivalVariant_EventScript_GiveIceBeam:
	giveitem ITEM_TM_ICE_BEAM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_ARI_GOT_TM_ICE_BEAM
	return

RivalVariant_EventScript_GiveDarkPulse:
	giveitem ITEM_TM_DARK_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_ARI_GOT_TM_DARK_PULSE
	return

RivalVariant_EventScript_BirchGift::
	callnative RivalVariant_ScrGet
	goto_if_ne VAR_RESULT, RIVAL_VARIANT_FRANER, Common_EventScript_NopReturn
RivalVariant_EventScript_GiveMoonStone::
	msgbox RivalVariant_Text_BirchMoonStone, MSGBOX_DEFAULT
	giveitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, RivalVariant_EventScript_MoonStoneWaits
	clearflag FLAG_ARI_MOON_STONE_WAITING
	return

RivalVariant_EventScript_MoonStoneWaits:
	setflag FLAG_ARI_MOON_STONE_WAITING
	msgbox RivalVariant_Text_BirchKeepsMoonStone, MSGBOX_DEFAULT
	return

RivalVariant_EventScript_MuseumCall::
	lockall
	callnative RivalVariant_ScrGet
	call_if_eq VAR_RESULT, RIVAL_VARIANT_FRANER, RivalVariant_EventScript_FranerCalls
	call_if_eq VAR_RESULT, RIVAL_VARIANT_ARI, RivalVariant_EventScript_AriCalls
	closemessage
	setflag FLAG_RIVAL_MUSEUM_CALL
	releaseall
	end

RivalVariant_EventScript_FranerCalls:
	pokenavcall RivalVariant_Text_FranerCall
	waitmessage
	return

RivalVariant_EventScript_AriCalls:
	pokenavcall RivalVariant_Text_AriCall
	waitmessage
	return

RivalVariant_EventScript_Museum::
	lock
	faceplayer
	callnative RivalVariant_ScrGet
	goto_if_eq VAR_RESULT, RIVAL_VARIANT_FRANER, RivalVariant_EventScript_MuseumFraner
	goto_if_eq VAR_RESULT, RIVAL_VARIANT_ARI, RivalVariant_EventScript_MuseumAri
	release
	end

@ With the party and the Boxes full, the rival keeps the gift and does not repeat the whole talk.
RivalVariant_EventScript_MuseumFraner:
	call_if_ne VAR_TEMP_2, 1, RivalVariant_EventScript_FranerTalks
	msgbox RivalVariant_Text_FranerGift, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_RIOLU
	bufferspeciesname STR_VAR_1, SPECIES_RIOLU
	givemon SPECIES_RIOLU, 5, hpEv=85, atkEv=85, defEv=85, speedEv=85, spAtkEv=85, spDefEv=85, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, RivalVariant_EventScript_FranerWaits
	setflag FLAG_RIVAL_MUSEUM_DONE
	call Common_EventScript_ReceivedGiftMon
	msgbox RivalVariant_Text_FranerGoodbye, MSGBOX_DEFAULT
	goto RivalVariant_EventScript_LeaveMuseum

RivalVariant_EventScript_FranerTalks:
	msgbox RivalVariant_Text_FranerMuseum, MSGBOX_DEFAULT
	return

RivalVariant_EventScript_FranerWaits:
	setvar VAR_TEMP_2, 1
	msgbox RivalVariant_Text_FranerNoRoom, MSGBOX_DEFAULT
	release
	end

RivalVariant_EventScript_MuseumAri:
	call_if_ne VAR_TEMP_2, 1, RivalVariant_EventScript_AriTalks
	msgbox RivalVariant_Text_AriGift, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LATIAS
	bufferspeciesname STR_VAR_1, SPECIES_LATIAS
	givemon SPECIES_LATIAS, 5, hpEv=85, atkEv=85, defEv=85, speedEv=85, spAtkEv=85, spDefEv=85, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, RivalVariant_EventScript_AriWaits
	setflag FLAG_RIVAL_MUSEUM_DONE
	call Common_EventScript_ReceivedGiftMon
	msgbox RivalVariant_Text_AriGoodbye, MSGBOX_DEFAULT
	goto RivalVariant_EventScript_LeaveMuseum

RivalVariant_EventScript_AriTalks:
	msgbox RivalVariant_Text_AriMuseum, MSGBOX_DEFAULT
	return

RivalVariant_EventScript_AriWaits:
	setvar VAR_TEMP_2, 1
	msgbox RivalVariant_Text_AriNoRoom, MSGBOX_DEFAULT
	release
	end

RivalVariant_EventScript_LeaveMuseum:
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_COMPANION
	removeobject VAR_LAST_TALKED
	delay 20
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end
