ValorLakefront_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ValorLakefront_OnTransitionSN
	.byte 0

ValorLakefront_EventScript_SNGrunt_Won:
	lockall
	setflag FLAG_SINNOH_HIDE_VL_GRUNT
	msgbox ValorLakefront_Text_GruntButton, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	clearflag FLAG_SINNOH_HIDE_VALOR_BARRY
	addobject LOCALID_VALOR_BARRY
	sn_walktoplayer LOCALID_VALOR_BARRY, SN_SPEED_FASTER
	waitmovement 0
	sn_playerface LOCALID_VALOR_BARRY
	waitmovement 0
	msgbox ValorLakefront_Text_BarryWooper, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_VALOR_BARRY, 34, 56, SN_SPEED_NORMAL
	waitmovement 0
	removeobject LOCALID_VALOR_BARRY
	call ValorLakefront_EventScript_PlaceCynthia
	releaseall
	end

@ CYNTHIA walks by the hotel after the grunt has been stopped.
ValorLakefront_EventScript_PlaceCynthia:
	setflag FLAG_SINNOH_HIDE_VALOR_BARRY
	setflag FLAG_SINNOH_HIDE_VALOR_CYNTHIA
	goto_if_not_defeated TRAINER_SINNOH_ROBERT_2, ValorLakefront_EventScript_PlaceCynthiaEnd
	goto_if_set FLAG_SINNOH_RECEIVED_SECRET_POTION, ValorLakefront_EventScript_PlaceCynthiaEnd
	clearflag FLAG_SINNOH_HIDE_VALOR_CYNTHIA
	setvar VAR_TEMP_1, 1
ValorLakefront_EventScript_PlaceCynthiaEnd:
	return

ValorLakefront_EventScript_Cynthia::
	lockall
	setvar VAR_TEMP_1, 2
	sn_walktoplayer LOCALID_VALOR_CYNTHIA, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_VALOR_CYNTHIA
	waitmovement 0
	msgbox ValorLakefront_Text_CynthiaFear, MSGBOX_DEFAULT
	msgbox ValorLakefront_Text_CynthiaLeague, MSGBOX_DEFAULT
	message ValorLakefront_Text_CynthiaNextDay
	waitmessage
	dynmultichoice 0, 0, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, ValorLakefront_Text_AnswerTraveled, ValorLakefront_Text_AnswerDontKnow
	msgbox ValorLakefront_Text_CynthiaAYear, MSGBOX_DEFAULT
	msgbox ValorLakefront_Text_CynthiaPsyduck, MSGBOX_DEFAULT
	giveitem ITEM_SECRET_POTION
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_RECEIVED_SECRET_POTION
	closemessage
	sn_walkto LOCALID_VALOR_CYNTHIA, 41, 47, SN_SPEED_NORMAL
	waitmovement 0
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_VALOR_CYNTHIA
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

ValorLakefront_EventScript_PtSign1::
	msgbox ValorLakefront_Text_PtSign1, MSGBOX_SIGN
	end

ValorLakefront_Text_PtSign1:
	.string "Seven Stars Restaurant More Flavor\n"
	.string "Than You Can Wish For$"

ValorLakefront_OnTransitionSN:
	call ValorLakefront_EventScript_SNLakeWarp
	call ValorLakefront_EventScript_SNVis_VL_GRUNT
	call ValorLakefront_EventScript_PlaceCynthia
	setflag FLAG_SINNOH_HIDE_VALOR_COLLECTOR
	goto_if_ge VAR_SINNOH_STORY, 33, ValorLakefront_OnTransitionSN_End
	clearflag FLAG_SINNOH_HIDE_VALOR_COLLECTOR
ValorLakefront_OnTransitionSN_End:
	end

ValorLakefront_EventScript_SNLakeWarp:
	goto_if_eq VAR_SINNOH_STORY, 31, ValorLakefront_EventScript_SNLakeDrained
	setdynamicwarp MAP_LAKE_VALOR, 0
	return
ValorLakefront_EventScript_SNLakeDrained:
	@ PENDIENTE CL-7: setdynamicwarp MAP_LAKE_VALOR_DRAINED, 2
	return

ValorLakefront_EventScript_SNVis_VL_GRUNT:
	setflag FLAG_SINNOH_HIDE_VL_GRUNT
	goto_if_unset FLAG_SINNOH_PAST_BOMB_DONE, ValorLakefront_EventScript_SNVis_VL_GRUNT_End
	goto_if_defeated TRAINER_SINNOH_ROBERT_2, ValorLakefront_EventScript_SNVis_VL_GRUNT_End
	clearflag FLAG_SINNOH_HIDE_VL_GRUNT
ValorLakefront_EventScript_SNVis_VL_GRUNT_End:
	return

ValorLakefront_EventScript_SNGrunt::
	trainerbattle_single TRAINER_SINNOH_ROBERT_2, ValorLakefront_EventScript_SNGrunt_Intro, ValorLakefront_EventScript_SNGrunt_Defeat, ValorLakefront_EventScript_SNGrunt_Won
	end
ValorLakefront_EventScript_SNGrunt_Intro:
	.string "Still behind me? I've been\n"
	.string "running since Pastoria City,\l"
	.string "and I don't even know where to.$"

ValorLakefront_EventScript_SNGrunt_Defeat:
	.string "I only press the button.$"

ValorLakefront_EventScript_SNSuiteLady::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RETURNED_SUITE_KEY, ValorLakefront_EventScript_SNSuiteLady_After
	sn_checkkey FLAG_SINNOH_KEY_SUITE_KEY
	goto_if_eq VAR_RESULT, TRUE, ValorLakefront_EventScript_SNSuiteLady_Key
	msgbox ValorLakefront_EventScript_SNSuiteLady_T1, MSGBOX_DEFAULT
	release
	end
ValorLakefront_EventScript_SNSuiteLady_Key:
	msgbox ValorLakefront_EventScript_SNSuiteLady_T2, MSGBOX_DEFAULT
	sn_takekey FLAG_SINNOH_KEY_SUITE_KEY
	giveitem ITEM_WHITE_FLUTE
	setflag FLAG_SINNOH_RETURNED_SUITE_KEY
	release
	end
ValorLakefront_EventScript_SNSuiteLady_After:
	msgbox ValorLakefront_EventScript_SNSuiteLady_T3, MSGBOX_DEFAULT
	release
	end

ValorLakefront_EventScript_SNSuiteLady_T1:
	.string "What am I to do…? I've gone\n"
	.string "and dropped my Suite Key\l"
	.string "somewhere again… It must be\l"
	.string "somewhere around the lakefront.$"

ValorLakefront_EventScript_SNSuiteLady_T2:
	.string "Oh! That’s my Suite Key! You found it\n"
	.string "for me! Thank you so much! Please,\l"
	.string "accept this as thanks.$"

ValorLakefront_EventScript_SNSuiteLady_T3:
	.string "Thank you again for finding my key. I’ll\n"
	.string "be more careful from now on.$"

ValorLakefront_EventScript_SNSuiteKey::
	goto_if_set FLAG_SINNOH_SUITE_KEY_FOUND, ValorLakefront_EventScript_SNSuiteKey_End
	lockall
	sn_givekey FLAG_SINNOH_KEY_SUITE_KEY, Sinnoh_Text_KeySuiteKey
	setflag FLAG_SINNOH_SUITE_KEY_FOUND
	releaseall
ValorLakefront_EventScript_SNSuiteKey_End:
	end

ValorLakefront_EventScript_SNHoneyTree::
	lock
	goto_if_ne VAR_SINNOH_HONEY_TREE, 20, ValorLakefront_EventScript_SNHoneyTree_Fresh
	special SinnohHoneyReady
	goto_if_eq VAR_RESULT, TRUE, ValorLakefront_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end
ValorLakefront_EventScript_SNHoneyTree_Battle:
	setvar VAR_SINNOH_HONEY_TREE, 0
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end
ValorLakefront_EventScript_SNHoneyTree_Fresh:
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, ValorLakefront_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ValorLakefront_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_SINNOH_HONEY_TREE, 20
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
ValorLakefront_EventScript_SNHoneyTree_End:
	release
	end

ValorLakefront_EventScript_SNCollectorBlock::
	goto_if_set FLAG_SINNOH_HIDE_VALOR_COLLECTOR, ValorLakefront_EventScript_SNCollectorBlock_End
	lockall
	applymovement LOCALID_SN_VALOR_COLLECTOR, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_SN_VALOR_COLLECTOR, SN_SPEED_FAST, 0, 0
	waitmovement LOCALID_SN_VALOR_COLLECTOR
	sn_playerface LOCALID_SN_VALOR_COLLECTOR, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox ValorLakefront_Text_SNBlackout, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, ValorLakefront_Movement_SNStepBackWest
	waitmovement 0
	sn_walkto LOCALID_SN_VALOR_COLLECTOR, 53, 58, SN_SPEED_NORMAL, DIR_WEST, 0, 0
	waitmovement LOCALID_SN_VALOR_COLLECTOR
	releaseall
ValorLakefront_EventScript_SNCollectorBlock_End:
	end

ValorLakefront_EventScript_SNCollector::
	msgbox ValorLakefront_Text_SNBlackout, MSGBOX_NPC
	end

ValorLakefront_Movement_SNStepBackWest:
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

ValorLakefront_Text_SNBlackout:
	.string "Stop, stop! Yes, you!\p"
	.string "Sunyshore City, which is down this\n"
	.string "road, had a major blackout!\p"
	.string "Crews are working on restoring power,\n"
	.string "but the road’s closed now.$"

ValorLakefront_Text_GruntButton:
	.string "I tell myself that every night,\n"
	.string "and every night it convinces me less.$"

ValorLakefront_Text_BarryWooper:
	.string "Barry: I stopped to move a Wooper\n"
	.string "out of the road, and I lost the trail.\l"
	.string "I don't know if I did the right thing.$"

ValorLakefront_Text_CynthiaFear:
	.string "Cynthia: The Pokémon from the marsh\n"
	.string "have come as far as the beach.\l"
	.string "Fear travels faster than news.$"

ValorLakefront_Text_CynthiaLeague:
	.string "Cynthia: You won the Hoenn League.\n"
	.string "I'm not asking you how.$"

ValorLakefront_Text_CynthiaNextDay:
	.string "Cynthia: I'm asking what\n"
	.string "you did the day after.$"

ValorLakefront_Text_AnswerTraveled:
	.string "I kept traveling$"

ValorLakefront_Text_AnswerDontKnow:
	.string "I don't know$"

ValorLakefront_Text_CynthiaAYear:
	.string "Cynthia: Hardly anyone knows\n"
	.string "how to answer. It took me a year.$"

ValorLakefront_Text_CynthiaPsyduck:
	.string "Cynthia: If you go up Route 210,\n"
	.string "you'll find some Psyduck in the way.\l"
	.string "Take this to them.\p"
	.string "They aren't angry,\n"
	.string "they have a headache. Sometimes\l"
	.string "it's enough to ask yourself\l"
	.string "why somebody won't step aside.$"
