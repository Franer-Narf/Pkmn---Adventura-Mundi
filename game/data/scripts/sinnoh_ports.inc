@ The ferries of Sinnoh. S-11: the only link with the other regions is the ship between HOENN's BATTLE
@ FRONTIER and the FIGHT AREA. A port appears once its town can be reached without breaking the order of
@ the GYMS: SANDGEM with PROF. ROWAN's invitation, and CANALAVE and SNOWPOINT after talking to their sailor.
@
@ goto from a sailor, after lock and faceplayer. VAR_0x800B = SINNOH_PORT_* of this port.
SinnohPorts_EventScript_Choose::
	message SinnohPorts_Text_WhereTo
	waitmessage
	call_if_ne VAR_0x800B, SINNOH_PORT_FIGHT_AREA, SinnohPorts_EventScript_AddFightArea
	callnative Adventura_ScrSinnohAccess
	call_if_eq VAR_RESULT, SINNOH_ACCESS_OPEN, SinnohPorts_EventScript_AddMainland
	dynmultipush SinnohPorts_Text_Frontier, SINNOH_PORT_FRONTIER
	dynmultipush gText_Exit, SINNOH_PORTS_COUNT
	@ The list opens on the row whose id is given, and on the first one when no row has it.
	dynmultistack 0, 0, FALSE, 6, FALSE, SINNOH_PORTS_COUNT + 1, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8009, VAR_RESULT
	goto_if_ge VAR_0x8009, SINNOH_PORTS_COUNT, SinnohPorts_EventScript_Stay @ Exit or the B Button
	callnative RegionalTravel_ScrCaptureDeparture
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RegionalDepartureRefused
	msgbox SinnohPorts_Text_SetSail, MSGBOX_DEFAULT
	closemessage
	switch VAR_0x8009
	case SINNOH_PORT_FIGHT_AREA, SinnohPorts_EventScript_ToFightArea
	case SINNOH_PORT_SANDGEM, SinnohPorts_EventScript_ToSandgem
	case SINNOH_PORT_CANALAVE, SinnohPorts_EventScript_ToCanalave
	case SINNOH_PORT_SNOWPOINT, SinnohPorts_EventScript_ToSnowpoint
	@ The BATTLE FRONTIER belongs to no campaign, so it claims no region. Like its nurse, it is where the
	@ player wakes up from now on.
	setrespawn HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST
	warp MAP_BATTLE_FRONTIER_OUTSIDE_WEST, 19, 67
	waitstate
	release
	end

SinnohPorts_EventScript_Stay:
	closemessage
	release
	end

SinnohPorts_EventScript_AddFightArea:
	dynmultipush SinnohPorts_Text_FightArea, SINNOH_PORT_FIGHT_AREA
	return

SinnohPorts_EventScript_AddMainland:
	call_if_ne VAR_0x800B, SINNOH_PORT_SANDGEM, SinnohPorts_EventScript_AddSandgem
	call_if_ne VAR_0x800B, SINNOH_PORT_CANALAVE, SinnohPorts_EventScript_TryAddCanalave
	call_if_ne VAR_0x800B, SINNOH_PORT_SNOWPOINT, SinnohPorts_EventScript_TryAddSnowpoint
	return

SinnohPorts_EventScript_AddSandgem:
	dynmultipush SinnohPorts_Text_Sandgem, SINNOH_PORT_SANDGEM
	return

SinnohPorts_EventScript_TryAddCanalave:
	goto_if_unset FLAG_SINNOH_PORT_CANALAVE, Common_EventScript_NopReturn
	dynmultipush SinnohPorts_Text_Canalave, SINNOH_PORT_CANALAVE
	return

SinnohPorts_EventScript_TryAddSnowpoint:
	goto_if_unset FLAG_SINNOH_PORT_SNOWPOINT, Common_EventScript_NopReturn
	dynmultipush SinnohPorts_Text_Snowpoint, SINNOH_PORT_SNOWPOINT
	return

@ Like every cross-region arrival, each port claims its region first and its own respawn after it. Also
@ used by the ferry of the BATTLE FRONTIER.
SinnohPorts_EventScript_ToFightArea::
	call SinnohPorts_EventScript_ClaimSinnoh
	setrespawn HEAL_LOCATION_FIGHT_AREA
	warp MAP_FIGHT_AREA, 19, 18
	waitstate
	release
	end

SinnohPorts_EventScript_ToSandgem:
	call SinnohPorts_EventScript_ClaimSinnoh
	setrespawn HEAL_LOCATION_SANDGEM_TOWN
	warp MAP_ROUTE219, 20, 10
	waitstate
	release
	end

SinnohPorts_EventScript_ToCanalave:
	call SinnohPorts_EventScript_ClaimSinnoh
	setrespawn HEAL_LOCATION_CANALAVE_CITY
	warp MAP_CANALAVE_CITY, 14, 46
	waitstate
	release
	end

SinnohPorts_EventScript_ToSnowpoint:
	call SinnohPorts_EventScript_ClaimSinnoh
	setrespawn HEAL_LOCATION_SNOWPOINT_CITY
	warp MAP_SNOWPOINT_CITY, 4, 57
	waitstate
	release
	end

SinnohPorts_EventScript_ClaimSinnoh:
	setvar VAR_RESULT, 3 @ 3 = REGION_SINNOH
	callnative RegionHub_ScrSetCurrentRegion
	return

@ The sailor on the beach south of SANDGEM TOWN.
SinnohPorts_EventScript_BeachSailor::
	lock
	faceplayer
	setvar VAR_0x800B, SINNOH_PORT_SANDGEM
	goto SinnohPorts_EventScript_Choose

SinnohPorts_Text_WhereTo:
	.string "Ahoy! Where would you like to sail?$"

SinnohPorts_Text_SetSail:
	.string "Aye, aye! It's anchors aweigh, then!$"

SinnohPorts_Text_Frontier::
	.string "BATTLE FRONTIER$"

SinnohPorts_Text_FightArea::
	.string "Fight Area$"

SinnohPorts_Text_Sandgem:
	.string "Sandgem Town$"

SinnohPorts_Text_Canalave:
	.string "Canalave City$"

SinnohPorts_Text_Snowpoint:
	.string "Snowpoint City$"
