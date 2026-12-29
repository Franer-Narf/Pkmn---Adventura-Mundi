EternaCity_GalacticBuilding_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EternaCity_GalacticBuilding_4F_OnTransition
	.byte 0

EternaCity_GalacticBuilding_4F_OnTransition:
	setflag FLAG_SINNOH_HIDE_ETERNA_MAXIE
	end

EternaCity_GalacticBuilding_4F_EventScript_Celia::
	lockall
	applymovement LOCALID_GB4F_CELIA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EternaCity_GalacticBuilding_4F_Text_CeliaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_CELIA, EternaCity_GalacticBuilding_4F_Text_CeliaDefeat
	setvar VAR_SINNOH_STORY, 28
	sn_walkto LOCALID_GB4F_CELIA, 12, 2, SN_SPEED_FAST, DIR_NORTH
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_GB4F_CELIA
	delay 30
	clearflag FLAG_SINNOH_HIDE_ETERNA_MAXIE
	addobject LOCALID_GB4F_MAXIE
	sn_walktoplayer LOCALID_GB4F_MAXIE, SN_SPEED_NORMAL
	waitmovement 0
	sn_playerface LOCALID_GB4F_MAXIE
	waitmovement 0
	playse SE_BRIDGE_WALK
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	applymovement LOCALID_GB4F_CLEFAIRY, EternaCity_GalacticBuilding_4F_Movement_Happy
	applymovement LOCALID_GB4F_BUNEARY, EternaCity_GalacticBuilding_4F_Movement_Happy
	waitmovement 0
	waitmoncry
	msgbox EternaCity_GalacticBuilding_4F_Text_MaxieCages, MSGBOX_DEFAULT
	msgbox EternaCity_GalacticBuilding_4F_Text_OwnerGoesHome, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_GB4F_OWNER
	removeobject LOCALID_GB4F_CLEFAIRY
	removeobject LOCALID_GB4F_BUNEARY
	removeobject LOCALID_GB4F_MAXIE
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

EternaCity_GalacticBuilding_4F_Movement_Happy:
	jump_in_place_down
	jump_in_place_down
	step_end

EternaCity_GalacticBuilding_4F_EventScript_Owner::
	msgbox EternaCity_GalacticBuilding_4F_Text_OwnerWorried, MSGBOX_NPC
	end

EternaCity_GalacticBuilding_4F_EventScript_Clefairy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox EternaCity_GalacticBuilding_4F_Text_ClefairyCry, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EternaCity_GalacticBuilding_4F_EventScript_Buneary::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BUNEARY, CRY_MODE_NORMAL
	msgbox EternaCity_GalacticBuilding_4F_Text_BunearyCry, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EternaCity_GalacticBuilding_4F_Text_OwnerWorried:
	.string "Owner: Don't look at me. Look at them.\n"
	.string "They've been in there since Tuesday,\l"
	.string "and they still cheer up\l"
	.string "when I speak to them.$"

EternaCity_GalacticBuilding_4F_Text_ClefairyCry:
	.string "Clefairy: Pi…$"

EternaCity_GalacticBuilding_4F_Text_BunearyCry:
	.string "Buneary: Myun…$"

EternaCity_GalacticBuilding_4F_Text_CeliaIntro:
	.string "Celia: So you're the one who shut\n"
	.string "Sara up. I've been trying for years.\p"
	.string "Tell me something.\n"
	.string "Did you come for them, or for how\l"
	.string "good you're going to feel afterward?$"

EternaCity_GalacticBuilding_4F_Text_CeliaDefeat:
	.string "You battle for them as if\n"
	.string "they knew you. How curious.$"

EternaCity_GalacticBuilding_4F_Text_MaxieCages:
	.string "Maxie: Look. Nobody told them where\n"
	.string "to go, and every one of them found\l"
	.string "its own in a room full of people.$"

EternaCity_GalacticBuilding_4F_Text_OwnerGoesHome:
	.string "Owner: Come by the shop, please.\n"
	.string "I'd like to thank you properly,\l"
	.string "and here I can't find the words.$"
