VeilstoneCity_GalacticWarehouse_MapScripts::
	.byte 0

VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor::
	goto_if_set FLAG_SINNOH_VEIL_STORAGE_OPEN, VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End
	lockall
	msgbox VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Locked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
VeilstoneCity_GalacticWarehouse_EventScript_SNBackDoor_End:
	end

VeilstoneCity_GalacticWarehouse_EventScript_SNLooker_Locked:
	.string "Looker: Hmm… A key is necessary for us\n"
	.string "to go on.\p"
	.string "For the time being, we cannot give\n"
	.string "chase to those who run away.$"
