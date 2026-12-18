EventScript_PrivateGardenBerry::
	lockall
	callnative PrivateGarden_ScrInspectCrop
	switch VAR_0x8004
	case BERRY_STAGE_NO_BERRY, PrivateGardenCrop_Empty
	case BERRY_STAGE_PLANTED, PrivateGardenCrop_Planted
	case BERRY_STAGE_SPROUTED, PrivateGardenCrop_Sprouted
	case BERRY_STAGE_TALLER, PrivateGardenCrop_Taller
	case BERRY_STAGE_FLOWERING, PrivateGardenCrop_Flowering
	case BERRY_STAGE_BERRIES, PrivateGardenCrop_Ripe
	goto PrivateGardenCrop_Done

PrivateGardenCrop_Empty:
	specialvar VAR_RESULT, PlayerHasBerries
	goto_if_eq VAR_RESULT, FALSE, PrivateGardenCrop_NoSeed
	msgbox BerryTree_Text_WantToPlant, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, PrivateGardenCrop_Done
	fadescreen FADE_TO_BLACK
	closemessage
	setvar VAR_ITEM_ID, ITEM_NONE
	special Bag_ChooseBerry
	goto_if_eq VAR_ITEM_ID, ITEM_NONE, PrivateGardenCrop_Done
	goto PrivateGardenCrop_Plant

EventScript_PrivateGardenPlant::
	lockall
PrivateGardenCrop_Plant:
	callnative PrivateGarden_ScrPlantCrop
	goto_if_eq VAR_RESULT, FALSE, PrivateGardenCrop_Done
	incrementgamestat GAME_STAT_PLANTED_BERRIES
	special IncrementDailyPlantedBerries
	msgbox BerryTree_Text_PlantedOneBerry, MSGBOX_DEFAULT
	goto PrivateGardenCrop_Done

PrivateGardenCrop_NoSeed:
	msgbox PrivateGardenCrop_Text_NoSeed, MSGBOX_DEFAULT
	goto PrivateGardenCrop_Done

PrivateGardenCrop_Planted:
	msgbox BerryTree_Text_BerryGrowthStage1, MSGBOX_DEFAULT
	goto PrivateGardenCrop_WantToWater

PrivateGardenCrop_Sprouted:
	msgbox BerryTree_Text_BerryGrowthStage2, MSGBOX_DEFAULT
	goto PrivateGardenCrop_WantToWater

PrivateGardenCrop_Taller:
	msgbox BerryTree_Text_BerryGrowthStage3, MSGBOX_DEFAULT
	goto PrivateGardenCrop_WantToWater

PrivateGardenCrop_Flowering:
	msgbox PrivateGardenCrop_Text_Flowering, MSGBOX_DEFAULT
PrivateGardenCrop_WantToWater:
	checkitem ITEM_WAILMER_PAIL
	goto_if_eq VAR_RESULT, FALSE, PrivateGardenCrop_Done
	msgbox BerryTree_Text_WantToWater, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, PrivateGardenCrop_Done
	callnative PrivateGarden_ScrWaterCrop
	goto_if_eq VAR_RESULT, FALSE, PrivateGardenCrop_Done
	goto PrivateGardenCrop_Watered

EventScript_PrivateGardenWatered::
	lockall
	callnative PrivateGarden_ScrInspectCrop
PrivateGardenCrop_Watered:
	message BerryTree_Text_WateredTheBerry
	waitmessage
	special DoWateringBerryTreeAnim
	msgbox BerryTree_Text_PlantIsDelighted, MSGBOX_DEFAULT
	goto PrivateGardenCrop_Done

PrivateGardenCrop_Ripe:
	buffernumberstring STR_VAR_2, VAR_0x8006
	msgbox BerryTree_Text_WantToPick, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, PrivateGardenCrop_Done
	callnative PrivateGarden_ScrPickCrop
	goto_if_eq VAR_RESULT, FALSE, PrivateGardenCrop_BagFull
	special IncrementDailyPickedBerries
	playfanfare MUS_OBTAIN_BERRY
	msgbox BerryTree_Text_PickedTheBerry, MSGBOX_DEFAULT
	waitfanfare
	goto PrivateGardenCrop_Done

PrivateGardenCrop_BagFull:
	msgbox BerryTree_Text_BerryPocketFull, MSGBOX_DEFAULT
PrivateGardenCrop_Done:
	releaseall
	end

PrivateGardenCrop_Text_NoSeed:
	.string "It's soft, loamy soil.\nYou have no BERRIES to plant.$"

PrivateGardenCrop_Text_Flowering:
	.string "The {STR_VAR_1} plant is in bloom!$"
