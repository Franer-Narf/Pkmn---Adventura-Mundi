FightArea_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FightArea_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FightArea_OnFrame
	.byte 0

@ PALMER opens his town when the player comes back from the League. Wherever they arrive, the party takes them
@ to the gate, and the neighbors make room.
FightArea_EventScript_PlaceParty:
	setflag FLAG_SINNOH_HIDE_FA_PARTY
	setflag FLAG_SINNOH_HIDE_FA_BUCK
	clearflag FLAG_SINNOH_HIDE_FA_NEIGHBORS
	goto_if_ne VAR_SINNOH_STORY, 34, Common_EventScript_NopReturn
	clearflag FLAG_SINNOH_HIDE_FA_PARTY
	setflag FLAG_SINNOH_HIDE_FA_NEIGHBORS
	return

FightArea_EventScript_Party::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 51, FightArea_EventScript_ToParty
	goto_if_ne VAR_0x8005, 12, FightArea_EventScript_ToParty
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	delay 30
	checkplayergender
	call_if_eq VAR_RESULT, MALE, FightArea_EventScript_PartyPalmerM
	call_if_eq VAR_RESULT, FEMALE, FightArea_EventScript_PartyPalmerF
	msgbox FightArea_Text_PartyBarryLost, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyPalmerFinal, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox FightArea_Text_PartyLucas, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyDawn, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox FightArea_Text_PartyMaria, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyManu, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyToast, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyArchie, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyMaxie, MSGBOX_DEFAULT
	closemessage
	delay 30
	clearflag FLAG_SINNOH_HIDE_FA_BUCK
	addobject LOCALID_PARTY_BUCK
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	sn_walktoplayer LOCALID_PARTY_BUCK, SN_SPEED_FASTER
	waitmovement 0
	sn_playerface LOCALID_PARTY_BUCK
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PARTY_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FightArea_Text_PartyBuck, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyMaxieGoes, MSGBOX_DEFAULT
	msgbox FightArea_Text_PartyPalmerWaits, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SINNOH_STORY, 35
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_PARTY_PALMER
	removeobject LOCALID_PARTY_BARRY
	removeobject LOCALID_PARTY_ROWAN
	removeobject LOCALID_PARTY_LUCAS
	removeobject LOCALID_PARTY_DAWN
	removeobject LOCALID_PARTY_MARIA
	removeobject LOCALID_PARTY_MANU
	removeobject LOCALID_PARTY_ARCHIE
	removeobject LOCALID_PARTY_MAXIE
	removeobject LOCALID_PARTY_BUCK
	clearflag FLAG_SINNOH_HIDE_FA_NEIGHBORS
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

FightArea_EventScript_ToParty:
	delay 30
	msgbox FightArea_Text_PartyMusic, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	warpsilent MAP_FIGHT_AREA, WARP_ID_NONE, 51, 12
	waitstate
	releaseall
	end

FightArea_EventScript_PartyPalmerM:
	msgbox FightArea_Text_PartyPalmerM, MSGBOX_DEFAULT
	setvar VAR_RESULT, 2
	return

FightArea_EventScript_PartyPalmerF:
	msgbox FightArea_Text_PartyPalmerF, MSGBOX_DEFAULT
	return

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
	call FightArea_EventScript_PlaceIslandHost
	call FightArea_EventScript_PlaceParty
	end

FightArea_OnFrame:
	map_script_2 VAR_TEMP_D, 1, FightArea_EventScript_IslandWelcome
	map_script_2 VAR_SINNOH_STORY, 34, FightArea_EventScript_Party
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

FightArea_Text_PartyMusic:
	.string "There's music by the gate\n"
	.string "of the town. Everyone seems\l"
	.string "to be waiting for somebody.$"

FightArea_Text_PartyPalmerM:
	.string "Palmer: I went to Hoenn to look for\n"
	.string "rivals, and I came back with a friend\l"
	.string "for my son. What a happy surprise!$"

FightArea_Text_PartyPalmerF:
	.string "Palmer: I went to Hoenn to look for\n"
	.string "rivals, and I came back with a friend\l"
	.string "for my son. What a happy surprise!$"

FightArea_Text_PartyBarryLost:
	.string "Barry: I challenged him. And I lost.$"

FightArea_Text_PartyPalmerFinal:
	.string "Palmer: He lost looking at me\n"
	.string "and not at the score. I'd been\l"
	.string "waiting for that battle for years.$"

FightArea_Text_PartyLucas:
	.string "Lucas: The professor let\n"
	.string "me choose the next route.\l"
	.string "It took me three days.$"

FightArea_Text_PartyDawn:
	.string "Dawn: And I didn't say a word in all\n"
	.string "three. It was harder than any battle.$"

FightArea_Text_PartyMaria:
	.string "María: We told Looker everything we\n"
	.string "knew, and Palmer offered us a job.\p"
	.string "I keep the accounts of the\n"
	.string "Pokéathlon. These ones add up.$"

FightArea_Text_PartyManu:
	.string "Manu: A Trainer from Eterna\n"
	.string "City recognized me yesterday.\l"
	.string "She asked me to look after\l"
	.string "her Buneary for a while.\p"
	.string "I didn't know what to say.$"

FightArea_Text_PartyToast:
	.string "Archie raises his glass.$"

FightArea_Text_PartyArchie:
	.string "Archie: To the one who stopped us.$"

FightArea_Text_PartyMaxie:
	.string "Maxie: And to having lived long\n"
	.string "enough to be thankful for it.$"

FightArea_Text_PartyBuck:
	.string "Buck: Stark Mountain… is shaking.\p"
	.string "There are Team Rocket\n"
	.string "uniforms at the entrance.\l"
	.string "I counted five and stopped counting.$"

FightArea_Text_PartyMaxieGoes:
	.string "Maxie: A volcano.\n"
	.string "It had to be a volcano.\p"
	.string "Archie and I are going on ahead.\n"
	.string "We'll wait for you at the\l"
	.string "door of the mountain.$"

FightArea_Text_PartyPalmerWaits:
	.string "Palmer: It's to the north.\n"
	.string "Take Route 225 and don't stop.\l"
	.string "The party can wait.$"
