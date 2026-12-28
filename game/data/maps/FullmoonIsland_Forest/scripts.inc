FullmoonIsland_Forest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FullmoonIsland_Forest_OnTransitionSN
	.byte 0

FullmoonIsland_Forest_OnTransitionSN:
	call FullmoonIsland_Forest_EventScript_SNVis_CRESSELIA
	end

FullmoonIsland_Forest_EventScript_SNVis_CRESSELIA:
	setflag FLAG_SINNOH_HIDE_CRESSELIA
	goto_if_unset FLAG_SINNOH_CHAMPION, FullmoonIsland_Forest_EventScript_SNVis_CRESSELIA_End
	goto_if_set FLAG_SINNOH_DONE_CRESSELIA, FullmoonIsland_Forest_EventScript_SNVis_CRESSELIA_End
	clearflag FLAG_SINNOH_HIDE_CRESSELIA
FullmoonIsland_Forest_EventScript_SNVis_CRESSELIA_End:
	return

FullmoonIsland_Forest_EventScript_SNCRESSELIA::
	@ PENDIENTE CX-14: activar la especie
	end
	@ lock
	@ faceplayer
	@ waitse
	@ playmoncry SPECIES_CRESSELIA, CRY_MODE_ENCOUNTER
	@ delay 40
	@ waitmoncry
	@ msgbox FullmoonIsland_Forest_EventScript_SNCRESSELIA_TFled, MSGBOX_DEFAULT
	@ closemessage
	@ playse SE_M_TELEPORT
	@ fadescreen FADE_TO_WHITE
	@ removeobject VAR_LAST_TALKED
	@ setflag FLAG_SINNOH_DONE_CRESSELIA
	@ setflag FLAG_SINNOH_HIDE_CRESSELIA
	@ fadescreen FADE_FROM_WHITE
	@ waitse
	@ setvar VAR_0x8004, SPECIES_CRESSELIA
	@ setvar VAR_0x8005, 50
	@ special SinnohAddRoamer
	@ msgbox FullmoonIsland_Forest_Text_SNLunarWing, MSGBOX_DEFAULT
	@ sn_givekey FLAG_SINNOH_KEY_LUNAR_WING, Sinnoh_Text_KeyLunarWing
	@ release
	@ end

FullmoonIsland_Forest_EventScript_SNCRESSELIA_TFled:
	.string "CRESSELIA fled!\p"
	.string "It seems to be wandering all over\n"
	.string "Sinnoh!$"

FullmoonIsland_Forest_Text_SNLunarWing:
	.string "Something is glittering where\n"
	.string "CRESSELIA was standing…$"
