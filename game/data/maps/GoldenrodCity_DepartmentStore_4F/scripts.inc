GoldenrodCity_DepartmentStore_4F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GoldenrodDeptElevator_OnFrame
	.byte 0

GoldenrodDeptStore4_EventScript_Cooltrainer::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore4_Pokemart_TrainingItems
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
GoldenrodDeptStore4_Pokemart_TrainingItems::
	@ Rose Incense is the ONLY route to Budew and therefore to Roserade: Budew appears in no wild
	@ table, and AlterEggSpeciesWithIncenseItem downgrades a Budew egg back to Roselia unless a
	@ parent holds this. It had zero references outside its own item definition -- no mart, no
	@ ground item, no gift -- so both were unobtainable. Sold here because the Day Care this
	@ serves is next door on Route 34. (The other incenses are sold at SafariZoneGate.)
	.2byte ITEM_ROSE_INCENSE
	.2byte ITEM_POWER_WEIGHT
	.2byte ITEM_POWER_BRACER
	.2byte ITEM_POWER_BELT
	.2byte ITEM_POWER_LENS
	.2byte ITEM_POWER_BAND
	.2byte ITEM_POWER_ANKLET
	pokemartlistend

GoldenrodDeptStore4_EventScript_BugCatcher::
	lock
	faceplayer
	msgbox GoldenrodDeptStore_Text_4FBugCatcher, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodDeptStore4_EventScript_GBAKid::
	lock
	faceplayer
	msgbox GoldenrodDeptStore_Text_4FGameboyKid, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodDeptStore4_EventScript_Sign::
	lock
	faceplayer
	msgbox GoldenrodDeptStore_Text_4FDirectory, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodDeptStore_Text_4FBugCatcher:
    .string "IRON adds to your POKéMON's\n"
    .string "DEFENSE.$"

GoldenrodDeptStore_Text_4FGameboyKid:
    .string "There were rumours that some\n"
    .string "POKéMON evolve only by\l"
    .string "being traded via a Game Link\l"
    .string "cable.\p"
    .string "Pfft…\p"
    .string "You just need a LINKING CORD.\p"
    .string "I know some of the rumoured\n"
    .string "POKéMON:\l"
    .string "MACHOKE, KADABRA, HAUNTER and,\l"
    .string "um, GRAVELER.\p"
    .string "They even sell LINKING CORDS\n"
    .string "in MAHOGANY TOWN.$"

GoldenrodDeptStore_Text_4FDirectory:
    .string "Let Us Pump Up Your POKéMON!\p"
    .string "4F MEDICINE BOX$"
