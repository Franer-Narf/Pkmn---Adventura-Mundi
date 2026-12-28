ValorLakefront_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ValorLakefront_OnTransitionSN
	.byte 0

ValorLakefront_EventScript_PtSign1::
	msgbox ValorLakefront_Text_PtSign1, MSGBOX_SIGN
	end

ValorLakefront_Text_PtSign1:
	.string "Seven Stars Restaurant More Flavor\n"
	.string "Than You Can Wish For$"

ValorLakefront_OnTransitionSN:
	call ValorLakefront_EventScript_SNVis_VALOR_BARRY
	call ValorLakefront_EventScript_SNLakeWarp
	call ValorLakefront_EventScript_SNVis_VL_GRUNT
	call ValorLakefront_EventScript_SNVis_VALOR_CYNTHIA
	setflag FLAG_SINNOH_HIDE_VALOR_COLLECTOR
	goto_if_ge VAR_SINNOH_STORY, 33, ValorLakefront_OnTransitionSN_End
	clearflag FLAG_SINNOH_HIDE_VALOR_COLLECTOR
ValorLakefront_OnTransitionSN_End:
	end

ValorLakefront_EventScript_SNVis_VALOR_CYNTHIA:
	goto_if_unset FLAG_SINNOH_BADGE_5, ValorLakefront_EventScript_SNVis_VALOR_CYNTHIA_End
	goto_if_not_defeated TRAINER_SINNOH_ROBERT_2, ValorLakefront_EventScript_SNVis_VALOR_CYNTHIA_End
	goto_if_set FLAG_SINNOH_RECEIVED_SECRET_POTION, ValorLakefront_EventScript_SNVis_VALOR_CYNTHIA_End
ValorLakefront_EventScript_SNVis_VALOR_CYNTHIA_End:
	return

ValorLakefront_EventScript_SNLakeWarp:
	goto_if_eq VAR_SINNOH_STORY, 31, ValorLakefront_EventScript_SNLakeDrained
	setdynamicwarp MAP_LAKE_VALOR, 0
	return
ValorLakefront_EventScript_SNLakeDrained:
	@ PENDIENTE CL-7: setdynamicwarp MAP_LAKE_VALOR_DRAINED, 2
	return

ValorLakefront_EventScript_SNVis_VL_GRUNT:
	setflag FLAG_SINNOH_HIDE_VL_GRUNT
	goto_if_unset FLAG_SINNOH_BADGE_5, ValorLakefront_EventScript_SNVis_VL_GRUNT_End
	goto_if_defeated TRAINER_SINNOH_ROBERT_2, ValorLakefront_EventScript_SNVis_VL_GRUNT_End
	clearflag FLAG_SINNOH_HIDE_VL_GRUNT
ValorLakefront_EventScript_SNVis_VL_GRUNT_End:
	return

ValorLakefront_EventScript_SNGrunt::
	trainerbattle_single TRAINER_SINNOH_ROBERT_2, ValorLakefront_EventScript_SNGrunt_Intro, ValorLakefront_EventScript_SNGrunt_Defeat, ValorLakefront_EventScript_SNGrunt_Won
	end
ValorLakefront_EventScript_SNGrunt_Won:
	lock
	msgbox ValorLakefront_EventScript_SNGrunt_Post, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_HIDE_VL_GRUNT
	goto_if_set FLAG_SINNOH_RECEIVED_SECRET_POTION, ValorLakefront_EventScript_SNNoCyn
	@ PENDIENTE CL-7: addobject LOCALID_SN_VALOR_CYNTHIA
ValorLakefront_EventScript_SNNoCyn:
	fadescreen FADE_FROM_BLACK
	release
	end
ValorLakefront_EventScript_SNGrunt_Intro:
	.string "Aww, no… You’re still on my tail…?\p"
	.string "The lake’s within sight…\p"
	.string "You leave me no choice… My POKéMON\n"
	.string "will KO you…$"

ValorLakefront_EventScript_SNGrunt_Defeat:
	.string "Gweh! I’m running on fumes…$"

ValorLakefront_EventScript_SNGrunt_Post:
	.string "I can’t battle anymore… I’m running on\n"
	.string "fumes…\p"
	.string "I’ll have to give this to the\n"
	.string "Commander…\p"
	.string "I wish… I got to use it at the lake…$"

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

ValorLakefront_EventScript_SNVis_VALOR_BARRY:
	goto_if_unset FLAG_SINNOH_BADGE_5, ValorLakefront_EventScript_SNVis_VALOR_BARRY_End
	goto_if_not_defeated TRAINER_SINNOH_ROBERT_2, ValorLakefront_EventScript_SNVis_VALOR_BARRY_End
	goto_if_set FLAG_SINNOH_RECEIVED_SECRET_POTION, ValorLakefront_EventScript_SNVis_VALOR_BARRY_End
ValorLakefront_EventScript_SNVis_VALOR_BARRY_End:
	return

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
