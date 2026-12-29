OreburghCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OreburghCity_PokemonCenter_1F_OnTransition
	.byte 0

OreburghCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_OREBURGH_CITY
	end

OreburghCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_OREBURGH_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

OreburghCity_PokemonCenter_1F_EventScript_PtNpc1::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc1, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc1:
	.string "I sense a strong Trainer… Could\n"
	.string "it be you?$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc2::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc2, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc2:
	.string "Switch on the PC at any POKéMON\n"
	.string "CENTER.\p"
	.string "Connect to “Someone's PC” and access\n"
	.string "the POKéMON Storage System.\p"
	.string "That's all you need to do to store or\n"
	.string "bring out your POKéMON.$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc3::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc3, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc3:
	.string "Yay! I added another\n"
	.string "friend to my address book!$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc4::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_CHAMPION, OreburghCity_PokemonCenter_1F_EventScript_PtNpc4_SNVar0
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc4, MSGBOX_DEFAULT
	release
	end
OreburghCity_PokemonCenter_1F_EventScript_PtNpc4_SNVar0:
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc4_SNVar0, MSGBOX_DEFAULT
	release
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc4:
	.string "Team Rocket says it wants to\n"
	.string "bring cheap power to all of Sinnoh.\p"
	.string "I've worked down a mine for thirty\n"
	.string "years. When somebody promises you\l"
	.string "cheap power, ask who's paying for it.$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc5::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc5, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc5:
	.string "Do you know what I do\n"
	.string "when I battle a friend?\p"
	.string "I write down their best\n"
	.string "plays in my notebook!$"

OreburghCity_PokemonCenter_1F_EventScript_PtNpc6::
	msgbox OreburghCity_PokemonCenter_1F_Text_PtNpc6, MSGBOX_NPC
	end

OreburghCity_PokemonCenter_1F_Text_PtNpc6:
	.string "Wow! You have a great memory!\p"
	.string "Do you remember any\n"
	.string "exciting battles? Do you?$"

OreburghCity_PokemonCenter_1F_Text_PtNpc4_SNVar0:
	.string "Nobody talks about Team\n"
	.string "Rocket's cheap power anymore.\p"
	.string "In the end we found out who was\n"
	.string "paying for it. The POKéMON were.$"
