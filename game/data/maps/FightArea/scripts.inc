FightArea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FightArea_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FightArea_OnFrame
	.byte 0

FightArea_EventScript_PtNpc1::
	msgbox FightArea_Text_PtNpc1, MSGBOX_NPC
	end

FightArea_Text_PtNpc1:
	.string "Whenever I go to a new place, I get\n"
	.string "excited over what I might discover.\p"
	.string "But places I've visited before…\p"
	.string "Even those places thrill me with new\n"
	.string "discoveries!$"

FightArea_EventScript_PtNpc2::
	msgbox FightArea_Text_PtNpc2, MSGBOX_NPC
	end

FightArea_Text_PtNpc2:
	.string "Because of the volcano, the land\n"
	.string "around here is craggy.\p"
	.string "The rough terrain and all the ups and\n"
	.string "downs make it hard to hike.$"

FightArea_EventScript_PtNpc3::
	msgbox FightArea_Text_PtNpc3, MSGBOX_NPC
	end

FightArea_Text_PtNpc3:
	.string "The Battle Tower over in Hoenn…\p"
	.string "It's a wall every Trainer\n"
	.string "dreams of climbing.$"

FightArea_EventScript_PtNpc4::
	msgbox FightArea_Text_PtNpc4, MSGBOX_NPC
	end

FightArea_Text_PtNpc4:
	.string "I've battled many Trainers over the\n"
	.string "years.\p"
	.string "I've gained some confidence in my\n"
	.string "skill levels, too.\p"
	.string "But the world is still a huge place.\n"
	.string "It's not easy to win in life!$"

FightArea_EventScript_PtNpc5::
	msgbox FightArea_Text_PtNpc5, MSGBOX_NPC
	end

FightArea_Text_PtNpc5:
	.string "The POKéMON LEAGUE's Elite Four come\n"
	.string "here sometimes!$"

FightArea_EventScript_PtNpc6::
	msgbox FightArea_Text_PtNpc6, MSGBOX_NPC
	end

FightArea_Text_PtNpc6:
	.string "Your POKéMON are from SINNOH, aren't\n"
	.string "they?\p"
	.string "They're not what we're used to seeing\n"
	.string "around here.$"

FightArea_EventScript_PtNpc7::
	lock
	faceplayer
	setvar VAR_0x800B, SINNOH_PORT_FIGHT_AREA
	goto SinnohPorts_EventScript_Choose

FightArea_EventScript_PtNpc8::
	msgbox FightArea_Text_PtNpc8, MSGBOX_NPC
	end

FightArea_Text_PtNpc8:
	.string "There's no end to becoming tough!\p"
	.string "I just made that up, but it sounds\n"
	.string "kind of cool, huh?$"

FightArea_OnTransitionSN:
	call FightArea_EventScript_SNVis_FA_MULTI
	call FightArea_EventScript_SNVis_FA_PALMER
	call FightArea_EventScript_SNVis_FA_BUCK
	call FightArea_EventScript_PlaceIslandHost
	end

FightArea_OnFrame:
	map_script_2 VAR_TEMP_D, 1, FightArea_EventScript_IslandWelcome
	.2byte 0

@ PALMER stays by the pier until the player has caught SINNOH_ISLAND_SPECIES of the SINNOH POKéDEX. The
@ ones from before the trip count, too. Then BARRY brings PROF. ROWAN, who opens the way to SANDGEM TOWN.
@ BARRY waits with him the first time, looking for the TRAINER CARD he dropped in HOENN.
FightArea_EventScript_PlaceIslandHost:
	setflag FLAG_SINNOH_HIDE_ISLAND_HOST
	setflag FLAG_SINNOH_HIDE_ISLAND_BARRY
	setflag FLAG_SINNOH_HIDE_ISLAND_VISITORS
	callnative Adventura_ScrSinnohAccess
	goto_if_ne VAR_RESULT, SINNOH_ACCESS_ISLAND, Common_EventScript_NopReturn
	clearflag FLAG_SINNOH_HIDE_ISLAND_HOST
	goto_if_set FLAG_SINNOH_ISLAND_HOST_MET, Common_EventScript_NopReturn
	clearflag FLAG_SINNOH_HIDE_ISLAND_BARRY
	setvar VAR_TEMP_D, 1
	return

FightArea_EventScript_IslandWelcome::
	lockall
	setvar VAR_TEMP_D, 2
	applymovement LOCALID_FIGHT_AREA_BARRY, FightArea_Movement_BarrySearches
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_FIGHT_AREA_HOST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FIGHT_AREA_HOST, Common_Movement_Delay48
	waitmovement 0
	sn_walktoplayer LOCALID_FIGHT_AREA_HOST
	waitmovement 0
	sn_playerface LOCALID_FIGHT_AREA_HOST
	waitmovement 0
	msgbox FightArea_Text_IslandCardLost, MSGBOX_DEFAULT
	message FightArea_Text_IslandGiveCard
	waitmessage
	playse SE_SUCCESS
	waitse
	waitbuttonpress
	closemessage
	sn_walkto LOCALID_FIGHT_AREA_BARRY, 19, 19, SN_SPEED_FAST, SN_FACE_PLAYER
	waitmovement 0
	sn_playerface LOCALID_FIGHT_AREA_BARRY
	waitmovement 0
	msgbox FightArea_Text_IslandBarryCard, MSGBOX_DEFAULT
	applymovement LOCALID_FIGHT_AREA_BARRY, Common_Movement_FaceRight
	waitmovement 0
	msgbox FightArea_Text_IslandPalmerThanks, MSGBOX_DEFAULT
	applymovement LOCALID_FIGHT_AREA_BARRY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FightArea_Text_IslandBarryThanks, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_FIGHT_AREA_BARRY, 29, 19, SN_SPEED_FASTER
	waitmovement 0
	removeobject LOCALID_FIGHT_AREA_BARRY
	sn_playerface LOCALID_FIGHT_AREA_HOST
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, FightArea_EventScript_WelcomeMale
	call_if_eq VAR_RESULT, FEMALE, FightArea_EventScript_WelcomeFemale
	buffernumberstring STR_VAR_1, SINNOH_ISLAND_SPECIES
	msgbox FightArea_Text_IslandMission, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_ISLAND_HOST_MET
	sn_walkto LOCALID_FIGHT_AREA_HOST, 23, 18, SN_SPEED_NORMAL, DIR_WEST
	waitmovement 0
	releaseall
	end

FightArea_EventScript_WelcomeMale:
	msgbox FightArea_Text_IslandWelcomeMale, MSGBOX_DEFAULT
	return

FightArea_EventScript_WelcomeFemale:
	msgbox FightArea_Text_IslandWelcomeFemale, MSGBOX_DEFAULT
	return

FightArea_Movement_BarrySearches:
	face_down
	delay_16
	walk_left
	face_down
	delay_16
	walk_right
	face_down
	delay_16
	step_end

FightArea_EventScript_IslandHost::
	lockall
	applymovement LOCALID_FIGHT_AREA_HOST, Common_Movement_FacePlayer
	waitmovement 0
	callnative Adventura_ScrSinnohSpeciesCaught
	goto_if_ge VAR_RESULT, SINNOH_ISLAND_SPECIES, FightArea_EventScript_IslandDone
	copyvar VAR_0x8009, VAR_RESULT
	buffernumberstring STR_VAR_1, VAR_RESULT
	buffernumberstring STR_VAR_2, SINNOH_ISLAND_SPECIES
	msgbox FightArea_Text_IslandCount, MSGBOX_DEFAULT
	goto_if_lt VAR_0x8009, 10, FightArea_EventScript_IslandUnder10
	goto_if_lt VAR_0x8009, 20, FightArea_EventScript_IslandUnder20
	msgbox FightArea_Text_IslandUnder30, MSGBOX_DEFAULT
	goto FightArea_EventScript_IslandHostEnd

FightArea_EventScript_IslandUnder10:
	msgbox FightArea_Text_IslandUnder10, MSGBOX_DEFAULT
	goto FightArea_EventScript_IslandHostEnd

FightArea_EventScript_IslandUnder20:
	msgbox FightArea_Text_IslandUnder20, MSGBOX_DEFAULT
FightArea_EventScript_IslandHostEnd:
	closemessage
	releaseall
	end

FightArea_EventScript_IslandDone:
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox FightArea_Text_IslandDone, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_FIGHT_AREA_BARRY, 32, 19
	addobject LOCALID_FIGHT_AREA_BARRY
	addobject LOCALID_FIGHT_AREA_ROWAN
	sn_walktoplayer LOCALID_FIGHT_AREA_BARRY, SN_SPEED_FASTER, 0, 0
	delay 24
	sn_walkto LOCALID_FIGHT_AREA_ROWAN, 26, 18, SN_SPEED_FAST, DIR_WEST, 0, 1
	waitmovement 0
	waitmovement LOCALID_FIGHT_AREA_BARRY
	sn_playerface LOCALID_FIGHT_AREA_BARRY
	waitmovement 0
	msgbox FightArea_Text_IslandBarryArrives, MSGBOX_DEFAULT
	closemessage
	sn_walktoplayer LOCALID_FIGHT_AREA_ROWAN, SN_SPEED_NORMAL, 0, 1
	waitmovement 0
	sn_playerface LOCALID_FIGHT_AREA_ROWAN
	waitmovement 0
	msgbox FightArea_Text_IslandRowanAsks, MSGBOX_DEFAULT
	msgbox FightArea_Text_IslandPlayerFromHoenn, MSGBOX_DEFAULT
	callnative RivalVariant_ScrGet
	call_if_eq VAR_RESULT, RIVAL_VARIANT_FRANER, FightArea_EventScript_RowanMayor
	call_if_ne VAR_RESULT, RIVAL_VARIANT_FRANER, FightArea_EventScript_RowanBirch
	msgbox FightArea_Text_IslandRowanInvites, MSGBOX_DEFAULT
	sn_playerface LOCALID_FIGHT_AREA_HOST
	waitmovement 0
	msgbox FightArea_Text_IslandPalmerFerry, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SINNOH_ACCESS, SINNOH_ACCESS_OPEN
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FIGHT_AREA_BARRY
	removeobject LOCALID_FIGHT_AREA_ROWAN
	removeobject LOCALID_FIGHT_AREA_HOST
	delay 30
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@ To a girl named Ari, PROF. BIRCH is the mayor of the forest.
FightArea_EventScript_RowanMayor:
	msgbox FightArea_Text_IslandRowanMayor, MSGBOX_DEFAULT
	return

FightArea_EventScript_RowanBirch:
	msgbox FightArea_Text_IslandRowanBirch, MSGBOX_DEFAULT
	return

FightArea_EventScript_SNFisher::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RECEIVED_SUPER_ROD, FightArea_EventScript_SNFisher_Done
	msgbox FightArea_EventScript_SNFisher_Ask, MSGBOX_YESNO
	givekeyitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_RECEIVED_SUPER_ROD
FightArea_EventScript_SNFisher_Done:
	msgbox FightArea_EventScript_SNFisher_After, MSGBOX_DEFAULT
	release
	end
FightArea_EventScript_SNFisher_Ask:
	.string "Hmm! A Super Rod is really good!\p"
	.string "Wouldn’t you agree?$"

FightArea_EventScript_SNFisher_After:
	.string "What’s that? Any advice for fishing?\p"
	.string "Well, I’ll tell you. It’s all about the\n"
	.string "rod and technique!$"

FightArea_EventScript_SNVis_FA_MULTI:
	setflag FLAG_SINNOH_HIDE_FA_MULTI
	goto_if_set FLAG_SINNOH_FIGHT_MULTI_DONE, FightArea_EventScript_SNVis_FA_MULTI_End
	clearflag FLAG_SINNOH_HIDE_FA_MULTI
FightArea_EventScript_SNVis_FA_MULTI_End:
	return

FightArea_EventScript_SNVis_FA_PALMER:
	setflag FLAG_SINNOH_HIDE_FA_PALMER
	goto FightArea_EventScript_SNVis_FA_PALMER_End
	clearflag FLAG_SINNOH_HIDE_FA_PALMER
FightArea_EventScript_SNVis_FA_PALMER_End:
	return

FightArea_EventScript_SNVis_FA_BUCK:
	setflag FLAG_SINNOH_HIDE_FA_BUCK
	goto_if_unset FLAG_SINNOH_FIGHT_MULTI_DONE, FightArea_EventScript_SNVis_FA_BUCK_End
	goto_if_set FLAG_SINNOH_FA_MET_BUCK, FightArea_EventScript_SNVis_FA_BUCK_End
	clearflag FLAG_SINNOH_HIDE_FA_BUCK
FightArea_EventScript_SNVis_FA_BUCK_End:
	return

FightArea_EventScript_SNMulti::
	lock
	faceplayer
	msgbox FightArea_EventScript_SNMulti_B1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B2, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_F1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V1, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_F2, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V2, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B4, MSGBOX_DEFAULT
	closemessage
	switch VAR_SINNOH_STARTER_MON
	case 1, FightArea_EventScript_SNMulti_P1
	case 2, FightArea_EventScript_SNMulti_P2
	@ PENDIENTE CL-7: setfollowernpc LOCALID_SN_FIGHTAREA_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_CHIMCHAR
	goto FightArea_EventScript_SNMulti_Battle
FightArea_EventScript_SNMulti_P1:
	@ PENDIENTE CL-7: setfollowernpc LOCALID_SN_FIGHTAREA_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_PIPLUP
	goto FightArea_EventScript_SNMulti_Battle
FightArea_EventScript_SNMulti_P2:
	@ PENDIENTE CL-7: setfollowernpc LOCALID_SN_FIGHTAREA_BARRY, FNPC_ALL_LAND, 0, PARTNER_BARRY_TURTWIG
FightArea_EventScript_SNMulti_Battle:
	trainerbattle_two_trainers_sn TRAINER_SINNOH_ANGELINA, FightArea_EventScript_SNMulti_DF, TRAINER_SINNOH_KAI, FightArea_EventScript_SNMulti_DV
	@ PENDIENTE destroyfollowernpc
	@ PENDIENTE CL-7: setobjectxyperm LOCALID_SN_FIGHTAREA_BARRY, 49, 10
	clearflag FLAG_SINNOH_HIDE_FA_MULTI
	@ PENDIENTE CL-7: addobject LOCALID_SN_FIGHTAREA_BARRY
	msgbox FightArea_EventScript_SNMulti_F3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V3, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_V4, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_FLINT
	removeobject LOCALID_SN_FA_VOLKNER
	fadescreen FADE_FROM_BLACK
	msgbox FightArea_EventScript_SNMulti_B5, MSGBOX_DEFAULT
	closemessage
	playse SE_BANG
	clearflag FLAG_SINNOH_HIDE_FA_PALMER
	addobject LOCALID_SN_FA_PALMER
	msgbox FightArea_EventScript_SNMulti_Thud, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_P0, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_B6, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_P1T, MSGBOX_DEFAULT
	msgbox FightArea_EventScript_SNMulti_P2T, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_PALMER
	setflag FLAG_SINNOH_HIDE_FA_PALMER
	fadescreen FADE_FROM_BLACK
	msgbox FightArea_EventScript_SNMulti_B7, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_FIGHT_MULTI_DONE
	fadescreen FADE_TO_BLACK
	@ PENDIENTE CL-7: removeobject LOCALID_SN_FIGHTAREA_BARRY
	setflag FLAG_SINNOH_HIDE_FA_MULTI
	clearflag FLAG_SINNOH_HIDE_FA_BUCK
	addobject LOCALID_SN_FA_BUCK
	fadescreen FADE_FROM_BLACK
	release
	end

FightArea_EventScript_SNMulti_Palmer::
	msgbox FightArea_EventScript_SNMulti_P2T, MSGBOX_NPC
	end

FightArea_EventScript_SNMulti_Buck::
	lock
	faceplayer
	msgbox FightArea_EventScript_SNMulti_K1, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SINNOH_FA_MET_BUCK
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SN_FA_BUCK
	setflag FLAG_SINNOH_HIDE_FA_BUCK
	fadescreen FADE_FROM_BLACK
	release
	end

FightArea_EventScript_SNMulti_B1:
	.string "BARRY: Oh, hey, {PLAYER}! What took you\n"
	.string "so long?\p"
	.string "I’m fining you $100 million!\p"
	.string "Actually, never mind the fine. Come\n"
	.string "with me, will ya?$"

FightArea_EventScript_SNMulti_B2:
	.string "BARRY: {PLAYER}, I tried to get into the\n"
	.string "Battle Frontier,\p"
	.string "which happens to be right here.\p"
	.string "Then these guys came along and got in\n"
	.string "my face about it.\p"
	.string "Like, they’re saying they want to test\n"
	.string "me if I’m good enough and all that.\p"
	.string "Like, as if I need to prove anything.\n"
	.string "So, let’s team up.\p"
	.string "Like we did at the Spear Pillar. Let’s\n"
	.string "show those guys how good we are!$"

FightArea_EventScript_SNMulti_F1:
	.string "Flint: Yo, Trainer! It’s been too long,\n"
	.string "amigo!\p"
	.string "Now I don’t know what your pal speedy\n"
	.string "there’s been spouting…\p"
	.string "But we’re not doing this out of spite\n"
	.string "or anything bad natured like that.\p"
	.string "The Battle Frontier behind us is where\n"
	.string "the best Trainers gather.\p"
	.string "We’re being kind enough to let you see\n"
	.string "if you’re up to the challenge!\p"
	.string "You really ought to be grateful!$"

FightArea_EventScript_SNMulti_V1:
	.string "Volkner: You only want to go into the\n"
	.string "Frontier, don’t you?\p"
	.string "I’m sorry about my friend. He’s off on\n"
	.string "his own thing…$"

FightArea_EventScript_SNMulti_B3:
	.string "BARRY: Yeah, that’s what I’m talking\n"
	.string "about!\p"
	.string "So there’s an Elite Four and a Gym\n"
	.string "Leader. We can whoop ’em!$"

FightArea_EventScript_SNMulti_F2:
	.string "Flint: This situation just cooks! The\n"
	.string "drama and tension sizzles!\p"
	.string "Flint, the fiery master of fire\n"
	.string "POKéMON, is going to put you to the\l"
	.string "test!\p"
	.string "Let Flint see how hot your spirit\n"
	.string "burns!$"

FightArea_EventScript_SNMulti_V2:
	.string "Volkner: I don’t know how I managed to\n"
	.string "get myself into this, but…\p"
	.string "Show me the skills that got you\n"
	.string "through the POKéMON League!$"

FightArea_EventScript_SNMulti_B4:
	.string "BARRY: Come on, let’s show them how\n"
	.string "tough we really are!$"

FightArea_EventScript_SNMulti_DF:
	.string "Flint: Burned out…$"

FightArea_EventScript_SNMulti_DV:
	.string "Volkner: Now that was electrifying!$"

FightArea_EventScript_SNMulti_F3:
	.string "Flint: … …\p"
	.string "… …\p"
	.string "… …$"

FightArea_EventScript_SNMulti_V3:
	.string "Volkner: Hey! Don’t burn out on us! Now\n"
	.string "you’re just getting in the way.$"

FightArea_EventScript_SNMulti_V4:
	.string "Volkner: Hahaha! That was a blast!\p"
	.string "Our combination came up short, but\n"
	.string "you’re also a lot tougher as well.\p"
	.string "Promise me we’ll do this again. I’ll see\n"
	.string "to taking this husk home.$"

FightArea_EventScript_SNMulti_B5:
	.string "BARRY: See? I got a lot tougher, yeah?\p"
	.string "OK, I’m off to the Fronti…$"

FightArea_EventScript_SNMulti_Thud:
	.string "Thud!!$"

FightArea_EventScript_SNMulti_P0:
	.string "What’s this all about?!$"

FightArea_EventScript_SNMulti_B6:
	.string "BARRY: What the…\p"
	.string "…Daddy?!$"

FightArea_EventScript_SNMulti_P1T:
	.string "Palmer: Huh? Ah!\p"
	.string "If it isn’t BARRY! You’ve grown all\n"
	.string "sturdy!\p"
	.string "And {PLAYER}, too! I haven’t seen you in\n"
	.string "a long time, either!$"

FightArea_EventScript_SNMulti_P2T:
	.string "BARRY, your mother told me you’d gone\n"
	.string "off to the Battle Zone.\p"
	.string "So I had to come running looking for\n"
	.string "you.\p"
	.string "So, are you two going to take the\n"
	.string "Battle Frontier challenge?\p"
	.string "The Frontier has five facilities that\n"
	.string "are all dedicated to battling.\p"
	.string "Each one has a unique set of rules, so\n"
	.string "they’re all different.\p"
	.string "Of course, you have to be good to win\n"
	.string "at any of them.\p"
	.string "Anyway, I’m satisfied to see that\n"
	.string "you’re both doing well.\p"
	.string "I’ll go back to my usual place in the\n"
	.string "Battle Tower.\p"
	.string "I’ll be looking forward to your\n"
	.string "challenge.$"

FightArea_EventScript_SNMulti_B7:
	.string "BARRY: My dad is cool, huh? I mean, when\n"
	.string "it gets right down to it.\p"
	.string "You think so too, right?\p"
	.string "He’s a Frontier Brain, after all. He’s\n"
	.string "the Tower Tycoon!\p"
	.string "I want to be cool like my dad!\p"
	.string "{PLAYER}, that’s the one reason I\n"
	.string "decided to become a Trainer!$"

FightArea_EventScript_SNMulti_K1:
	.string "Hey, hey. I just watched you two\n"
	.string "battle.\p"
	.string "You’re something special, aren’t you?\n"
	.string "Beating an Elite Four like that.\p"
	.string "Oh, right, howdy. The name’s Buck.\p"
	.string "I’m usually training at the Survival\n"
	.string "Area or Stark Mountain.\p"
	.string "You should come up there. You’ll get\n"
	.string "toughened up for sure!$"

FightArea_Text_IslandDone:
	.string "Palmer: {STR_VAR_1} species.\n"
	.string "Now you can say you know the island.\p"
	.string "And just in time.\n"
	.string "My friend has come ashore, and\l"
	.string "somebody couldn't wait to bring him.$"

FightArea_Text_IslandBarryArrives:
	.string "Barry: Professor,\n"
	.string "this is the one who crossed\l"
	.string "the sea to give me back a card.\p"
	.string "A good battler as well,\n"
	.string "but I mention that second.$"

FightArea_Text_IslandCardLost:
	.string "Palmer: Excuse me, you haven't\n"
	.string "seen a Trainer Card, have you?\p"
	.string "My son says it was stolen.\n"
	.string "I say he dropped it.$"

FightArea_Text_IslandGiveCard:
	.string "{PLAYER} handed over\n"
	.string "Barry's Trainer Card.$"

FightArea_Text_IslandBarryCard:
	.string "Barry: That's mine.\n"
	.string "You crossed the sea to give it back?\l"
	.string "You could have left it at the port.$"

FightArea_Text_IslandPalmerThanks:
	.string "Palmer: That was an option,\n"
	.string "yes. Which is why thanks should\l"
	.string "come before explanations.$"

FightArea_Text_IslandBarryThanks:
	.string "Barry: He's right. Thank you.\n"
	.string "And you owe me a rematch.$"

FightArea_Text_IslandWelcomeMale:
	.string "Palmer: My son runs a lot and explains\n"
	.string "little. Welcome to the Fight Area.\p"
	.string "There are POKéMON here you\n"
	.string "never saw in Hoenn. Enjoy it!$"

FightArea_Text_IslandWelcomeFemale:
	.string "Palmer: My son runs a lot and explains\n"
	.string "little. Welcome to the Fight Area.\p"
	.string "There are POKéMON here you\n"
	.string "never saw in Hoenn. Enjoy it!$"

FightArea_Text_IslandMission:
	.string "People come to this island,\n"
	.string "win three battles and leave\l"
	.string "convinced they know it.\l"
	.string "Stay until you can say otherwise.\p"
	.string "Let's put a number on it: {STR_VAR_1}\n"
	.string "species of the Sinnoh Pokédex.\l"
	.string "The ones you had already count too.$"

FightArea_Text_IslandCount:
	.string "Palmer: You have {STR_VAR_1}\n"
	.string "species out of {STR_VAR_2}.$"

FightArea_Text_IslandUnder10:
	.string "There's tall grass up north. Don't\n"
	.string "look for the strongest thing in it.\l"
	.string "Look for the one you can't explain.$"

FightArea_Text_IslandUnder20:
	.string "They're already asking\n"
	.string "about you at the port.\l"
	.string "When somebody starts observing,\l"
	.string "everybody else starts looking too.$"

FightArea_Text_IslandUnder30:
	.string "You're almost there. I've written\n"
	.string "to a friend who has spent his\l"
	.string "whole life doing what you're doing.\l"
	.string "He says he's still getting started.$"

FightArea_Text_IslandRowanAsks:
	.string "Rowan: Where do you come from?$"

FightArea_Text_IslandPlayerFromHoenn:
	.string "{PLAYER} told him about Hoenn.$"

FightArea_Text_IslandRowanBirch:
	.string "Rowan: Birch wrote to me about you.\n"
	.string "He said you look after your\l"
	.string "POKéMON before your fame.\p"
	.string "That interests me\n"
	.string "more than your Badges.$"

FightArea_Text_IslandRowanMayor:
	.string "Rowan: The mayor of the forest wrote\n"
	.string "to me about you. He said you look\l"
	.string "after your POKéMON before your fame.\p"
	.string "That interests me\n"
	.string "more than your Badges.$"

FightArea_Text_IslandRowanInvites:
	.string "Rowan: I've spent years studying why\n"
	.string "POKéMON evolve. I still don't know\l"
	.string "why some of them would rather not.\p"
	.string "If that question interests you,\n"
	.string "my laboratory is in Sandgem Town.$"

FightArea_Text_IslandPalmerFerry:
	.string "Palmer: The sailor on the pier can\n"
	.string "take you to Sandgem Town. From here\l"
	.string "on, the sea is no longer an excuse.$"
