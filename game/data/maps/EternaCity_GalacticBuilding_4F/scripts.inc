EternaCity_GalacticBuilding_4F_MapScripts::
	.byte 0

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
	.string "What is it with this TEAM GALACTIC?\p"
	.string "Why did they take our POKéMON? What\n"
	.string "are they trying to accomplish?$"

EternaCity_GalacticBuilding_4F_Text_ClefairyCry:
	.string "CLEFAIRY: Pi…$"

EternaCity_GalacticBuilding_4F_Text_BunearyCry:
	.string "BUNEARY: Myun…$"
