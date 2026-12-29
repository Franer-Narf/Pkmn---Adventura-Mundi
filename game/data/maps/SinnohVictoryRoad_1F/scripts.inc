SinnohVictoryRoad_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SinnohVictoryRoad_1F_OnTransition
	.byte 0

@ MARLEY goes ahead: she waits at the entrance, at the end of the long corridor and by the way out.
@ VAR_TEMP_1 is the place where she is: 1, 2 or 3.
SinnohVictoryRoad_1F_OnTransition:
	setflag FLAG_SINNOH_HIDE_VR_MARLEY
	goto_if_unset FLAG_SINNOH_LEAGUE_BARRY_DONE, SinnohVictoryRoad_1F_OnTransitionEnd
	call SinnohVictoryRoad_1F_EventScript_PlaceMarley
SinnohVictoryRoad_1F_OnTransitionEnd:
	end

SinnohVictoryRoad_1F_EventScript_PlaceMarley:
	goto_if_set FLAG_SINNOH_MARLEY_ESCORTED, Common_EventScript_NopReturn
	clearflag FLAG_SINNOH_HIDE_VR_MARLEY
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_SINNOH_MARLEY_MET, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 2
	setobjectxyperm LOCALID_VICTORY_ROAD_MARLEY, 42, 47
	goto_if_unset FLAG_SINNOH_MARLEY_HEALED, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 3
	setobjectxyperm LOCALID_VICTORY_ROAD_MARLEY, 32, 5
	return

SinnohVictoryRoad_1F_EventScript_Marley::
	lockall
	setvar VAR_TEMP_1, 0
	sn_walktoplayer LOCALID_VICTORY_ROAD_MARLEY, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_VICTORY_ROAD_MARLEY
	waitmovement 0
	msgbox SinnohVictoryRoad_1F_Text_MarleyMeets, MSGBOX_DEFAULT
	msgbox SinnohVictoryRoad_1F_Text_MarleyOffers, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_MARLEY_MET
	sn_walkto LOCALID_VICTORY_ROAD_MARLEY, 14, 70, SN_SPEED_NORMAL
	waitmovement 0
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTORY_ROAD_MARLEY
	call SinnohVictoryRoad_1F_EventScript_PlaceMarley
	fadescreen FADE_FROM_BLACK
	releaseall
	end

SinnohVictoryRoad_1F_EventScript_MarleyHeal::
	lockall
	setvar VAR_TEMP_1, 0
	sn_walktoplayer LOCALID_VICTORY_ROAD_MARLEY, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_VICTORY_ROAD_MARLEY
	waitmovement 0
	msgbox SinnohVictoryRoad_1F_Text_MarleyTired, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox SinnohVictoryRoad_1F_Text_MarleySlow, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_MARLEY_HEALED
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTORY_ROAD_MARLEY
	call SinnohVictoryRoad_1F_EventScript_PlaceMarley
	fadescreen FADE_FROM_BLACK
	releaseall
	end

SinnohVictoryRoad_1F_EventScript_MarleyBye::
	lockall
	setvar VAR_TEMP_1, 0
	sn_walktoplayer LOCALID_VICTORY_ROAD_MARLEY, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_VICTORY_ROAD_MARLEY
	waitmovement 0
	msgbox SinnohVictoryRoad_1F_Text_MarleyLeague, MSGBOX_DEFAULT
	msgbox SinnohVictoryRoad_1F_Text_MarleyThanks, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_MARLEY_ESCORTED
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTORY_ROAD_MARLEY
	setflag FLAG_SINNOH_HIDE_VR_MARLEY
	fadescreen FADE_FROM_BLACK
	releaseall
	end

SinnohVictoryRoad_1F_EventScript_MarleyAgain::
	lock
	faceplayer
	msgbox SinnohVictoryRoad_1F_Text_MarleyThanks, MSGBOX_DEFAULT
	release
	end

SinnohVictoryRoad_1F_EventScript_Bryce::
	trainerbattle_single TRAINER_SINNOH_CINDY_5, SinnohVictoryRoad_1F_Text_BryceIntro, SinnohVictoryRoad_1F_Text_BryceDefeat
	msgbox SinnohVictoryRoad_1F_Text_BrycePost, MSGBOX_AUTOCLOSE
	end

SinnohVictoryRoad_1F_Text_BryceIntro:
	.string "I am a Psychic! I can see your future!$"

SinnohVictoryRoad_1F_Text_BryceDefeat:
	.string "So be it! I will now divulge what I know\n"
	.string "of your future… Hmm!$"

SinnohVictoryRoad_1F_Text_BrycePost:
	.string "I see it now!\p"
	.string "You will battle the Elite Four of the\n"
	.string "POKéMON League!$"

SinnohVictoryRoad_1F_EventScript_Miles::
	trainerbattle_single TRAINER_SINNOH_CINDY_6, SinnohVictoryRoad_1F_Text_MilesIntro, SinnohVictoryRoad_1F_Text_MilesDefeat
	msgbox SinnohVictoryRoad_1F_Text_MilesPost, MSGBOX_AUTOCLOSE
	end

SinnohVictoryRoad_1F_Text_MilesIntro:
	.string "My POKéMON knows karate! I’m warning\n"
	.string "you, it’s a tough one!$"

SinnohVictoryRoad_1F_Text_MilesDefeat:
	.string "I’ve met my match in strength!$"

SinnohVictoryRoad_1F_Text_MilesPost:
	.string "I’ve made it this far in life using the\n"
	.string "karate I learned on the Internet!$"

SinnohVictoryRoad_1F_EventScript_Hana::
	trainerbattle_single TRAINER_SINNOH_JESSICA_1, SinnohVictoryRoad_1F_Text_HanaIntro, SinnohVictoryRoad_1F_Text_HanaDefeat
	msgbox SinnohVictoryRoad_1F_Text_HanaPost, MSGBOX_AUTOCLOSE
	end

SinnohVictoryRoad_1F_Text_HanaIntro:
	.string "I keep battling so I can soar ever\n"
	.string "higher into the skies!$"

SinnohVictoryRoad_1F_Text_HanaDefeat:
	.string "It seems I’ve been grounded…$"

SinnohVictoryRoad_1F_Text_HanaPost:
	.string "The wings of freedom…\p"
	.string "I know I’ll find them if I can win my way\n"
	.string "through the POKéMON League…$"

SinnohVictoryRoad_1F_EventScript_Mariah::
	trainerbattle_single TRAINER_SINNOH_JESSICA_2, SinnohVictoryRoad_1F_Text_MariahIntro, SinnohVictoryRoad_1F_Text_MariahDefeat
	msgbox SinnohVictoryRoad_1F_Text_MariahPost, MSGBOX_AUTOCLOSE
	end

SinnohVictoryRoad_1F_Text_MariahIntro:
	.string "Show me how you’ve battled to get\n"
	.string "here! Let’s do this!$"

SinnohVictoryRoad_1F_Text_MariahDefeat:
	.string "So, that’s how you battled…?$"

SinnohVictoryRoad_1F_Text_MariahPost:
	.string "Once you emerge from Victory Road, the\n"
	.string "POKéMON League lies directly\p"
	.string "ahead…\p"
	.string "But many Trainers fail to ever find\n"
	.string "their way on Victory Road…$"

SinnohVictoryRoad_1F_EventScript_Edgar::
	trainerbattle_single TRAINER_SINNOH_JESSICA_3, SinnohVictoryRoad_1F_Text_EdgarIntro, SinnohVictoryRoad_1F_Text_EdgarDefeat
	msgbox SinnohVictoryRoad_1F_Text_EdgarPost, MSGBOX_AUTOCLOSE
	end

SinnohVictoryRoad_1F_Text_EdgarIntro:
	.string "I can sense that your POKéMON have a\n"
	.string "lot of trust in you.\p"
	.string "You and your POKéMON… You seem to be\n"
	.string "aglow.$"

SinnohVictoryRoad_1F_Text_EdgarDefeat:
	.string "Ah, I understand it now!$"

SinnohVictoryRoad_1F_Text_EdgarPost:
	.string "Neither POKéMON nor people live\n"
	.string "forever.\p"
	.string "But it is the very frailty of life that\n"
	.string "allows us to shine!$"

SinnohVictoryRoad_1F_EventScript_Clinton::
	trainerbattle_single TRAINER_SINNOH_JESSICA_4, SinnohVictoryRoad_1F_Text_ClintonIntro, SinnohVictoryRoad_1F_Text_ClintonDefeat
	msgbox SinnohVictoryRoad_1F_Text_ClintonPost, MSGBOX_AUTOCLOSE
	end

SinnohVictoryRoad_1F_Text_ClintonIntro:
	.string "This is a place where tough Trainers\n"
	.string "naturally congregate.\p"
	.string "It’s ideal for training!$"

SinnohVictoryRoad_1F_Text_ClintonDefeat:
	.string "That’s why I like it here; I get to\n"
	.string "battle tough characters like you.$"

SinnohVictoryRoad_1F_Text_ClintonPost:
	.string "When two roads diverge, you must\n"
	.string "choose the path less traveled…$"

SinnohVictoryRoad_1F_Text_PtNpc1:
	.string "Let me size you up…\p"
	.string "You’ll meet many, many POKéMON. That’s\n"
	.string "what you should be thinking.\p"
	.string "Eventually, the world will appear\n"
	.string "bigger to you!$"

SinnohVictoryRoad_1F_EventScript_PtNpc1::
	msgbox SinnohVictoryRoad_1F_Text_PtNpc1, MSGBOX_NPC
	end

SinnohVictoryRoad_1F_Text_MarleyMeets:
	.string "…Hello. I'm Marley.\p"
	.string "I heard the battle outside. Your\n"
	.string "friend lost, and he was smiling. I've\l"
	.string "been thinking about it ever since.$"

SinnohVictoryRoad_1F_Text_MarleyOffers:
	.string "I'm good with caves.\n"
	.string "Not so much with conversations.\p"
	.string "I'll go ahead. If you need a rest, look\n"
	.string "for me where the long corridor ends.$"

SinnohVictoryRoad_1F_Text_MarleyTired:
	.string "Marley: Your Pokémon are tired,\n"
	.string "and they haven't complained.\p"
	.string "They won't tell you. You have to look.$"

SinnohVictoryRoad_1F_Text_MarleySlow:
	.string "I don't say much.\n"
	.string "It isn't that I have nothing to say.\p"
	.string "It takes me a while to be sure.$"

SinnohVictoryRoad_1F_Text_MarleyLeague:
	.string "Marley: The League is right outside.\p"
	.string "People ask me if I'm going to enter.\n"
	.string "I don't need to beat anyone up there.\l"
	.string "I only wanted to know\l"
	.string "if I could get this far.$"

SinnohVictoryRoad_1F_Text_MarleyThanks:
	.string "Thank you for not filling the silence.\p"
	.string "…I enjoyed it. A little.$"
