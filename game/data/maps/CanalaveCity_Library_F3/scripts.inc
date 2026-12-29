CanalaveCity_Library_F3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CanalaveCity_Library_F3_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CanalaveCity_Library_F3_OnFrame
	.byte 0

@ ROWAN calls everyone together once the three clues are known: the meadow, the marsh and the warehouse.
CanalaveCity_Library_F3_OnTransition:
	setflag FLAG_SINNOH_HIDE_LIBRARY_TEAM
	setflag FLAG_SINNOH_HIDE_LIBRARY_BARRY
	goto_if_ge VAR_SINNOH_STORY, 31, CanalaveCity_Library_F3_OnTransitionEnd
	goto_if_unset FLAG_SINNOH_CANAL_BARRY_DONE, CanalaveCity_Library_F3_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_LIBRARY_BARRY
	goto_if_lt VAR_SINNOH_STORY, 28, CanalaveCity_Library_F3_OnTransitionEnd
	goto_if_unset FLAG_SINNOH_VEIL_WAREHOUSE_DONE, CanalaveCity_Library_F3_OnTransitionEnd
	goto_if_unset FLAG_SINNOH_PAST_BOMB_DONE, CanalaveCity_Library_F3_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_LIBRARY_TEAM
	goto_if_unset FLAG_SINNOH_BADGE_6, CanalaveCity_Library_F3_OnTransitionEnd
	setvar VAR_TEMP_1, 1
CanalaveCity_Library_F3_OnTransitionEnd:
	end

CanalaveCity_Library_F3_OnFrame:
	map_script_2 VAR_TEMP_1, 1, CanalaveCity_Library_F3_EventScript_Meeting
	.2byte 0

CanalaveCity_Library_F3_EventScript_Barry::
	lock
	faceplayer
	goto_if_lt VAR_SINNOH_STORY, 28, CanalaveCity_Library_F3_EventScript_BarryEterna
	goto_if_unset FLAG_SINNOH_VEIL_WAREHOUSE_DONE, CanalaveCity_Library_F3_EventScript_BarryWarehouse
	goto_if_unset FLAG_SINNOH_PAST_BOMB_DONE, CanalaveCity_Library_F3_EventScript_BarryMarsh
	msgbox CanalaveCity_Library_F3_Text_RowanWaits, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Library_F3_EventScript_BarryEterna:
	msgbox CanalaveCity_Library_F3_Text_BarryEterna, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Library_F3_EventScript_BarryWarehouse:
	msgbox CanalaveCity_Library_F3_Text_BarryWarehouse, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Library_F3_EventScript_BarryMarsh:
	msgbox CanalaveCity_Library_F3_Text_BarryMarsh, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Library_F3_EventScript_Rowan::
	lock
	faceplayer
	msgbox CanalaveCity_Library_F3_Text_RowanWaits, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Library_F3_EventScript_Meeting:
	lockall
	setvar VAR_TEMP_1, 2
	sn_walkto OBJ_EVENT_ID_PLAYER, 7, 3, SN_SPEED_NORMAL, DIR_NORTH
	waitmovement 0
	msgbox CanalaveCity_Library_F3_Text_RowanMachine, MSGBOX_DEFAULT
	msgbox CanalaveCity_Library_F3_Text_LeonNotes, MSGBOX_DEFAULT
	msgbox CanalaveCity_Library_F3_Text_RowanLiveWithIt, MSGBOX_DEFAULT
	closemessage
	playse SE_POKENAV_CALL
	waitse
	delay 20
	msgbox CanalaveCity_Library_F3_Text_MaxieCalls, MSGBOX_DEFAULT
	msgbox CanalaveCity_Library_F3_Text_MayaVerity, MSGBOX_DEFAULT
	msgbox CanalaveCity_Library_F3_Text_BarryAcuity, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_LIBRARY_BARRY, 1, 2, SN_SPEED_FASTER, DIR_NORTH
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_LIBRARY_BARRY
	msgbox CanalaveCity_Library_F3_Text_RowanNobodyAlone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LIBRARY_ROWAN, Common_Movement_FaceLeft
	waitmovement 0
	delay 90
	setvar VAR_SINNOH_STORY, 31
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LIBRARY_ROWAN
	removeobject LOCALID_LIBRARY_LEON
	removeobject LOCALID_LIBRARY_MAYA
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

CanalaveCity_Library_F3_Text_PtNpc1_0:
	.string "Every book contains someone’s\n"
	.string "memories of various places and times.\p"
	.string "Libraries aren’t just buildings where\n"
	.string "books are kept, you know.\p"
	.string "They’re where different places and\n"
	.string "times are gathered together.$"

CanalaveCity_Library_F3_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox CanalaveCity_Library_F3_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Library_F3_Text_PtNpc2_0:
	.string "Someone’s always checked out the book\n"
	.string "I want to read…$"

CanalaveCity_Library_F3_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox CanalaveCity_Library_F3_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Library_F3_EventScript_PtSign1::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign2::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign3::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohRegionsMythology
	end

CanalaveCity_Library_F3_EventScript_PtSign4::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohRegionsMythology
	end

CanalaveCity_Library_F3_EventScript_PtSign5::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohsMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign6::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohsMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign7::
	goto CanalaveCity_Library_F3_EventScript_SNBookVeilstonesMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign8::
	goto CanalaveCity_Library_F3_EventScript_SNBookVeilstonesMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign9::
	goto CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory
	end

CanalaveCity_Library_F3_EventScript_PtSign10::
	goto CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory
	end

CanalaveCity_Library_F3_EventScript_PtSign11::
	goto CanalaveCity_Library_F3_EventScript_SNBookHorrificMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign12::
	goto CanalaveCity_Library_F3_EventScript_SNBookHorrificMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign13::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories
	end

CanalaveCity_Library_F3_EventScript_PtSign14::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories
	end

CanalaveCity_Library_F3_EventScript_PtSign15::
	msgbox CanalaveCity_Library_F3_Text_PtSign15, MSGBOX_SIGN
	end

CanalaveCity_Library_F3_Text_PtSign15:
	.string "…$"

CanalaveCity_Library_F3_EventScript_PtSign16::
	goto CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory
	end

CanalaveCity_Library_F3_EventScript_PtSign17::
	goto CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory
	end

CanalaveCity_Library_F3_EventScript_PtSign18::
	goto CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory
	end

CanalaveCity_Library_F3_EventScript_PtSign19::
	goto CanalaveCity_Library_F3_EventScript_SNBookHorrificMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign20::
	goto CanalaveCity_Library_F3_EventScript_SNBookHorrificMyth
	end

CanalaveCity_Library_F3_EventScript_PtSign21::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories
	end

CanalaveCity_Library_F3_EventScript_PtSign22::
	goto CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories
	end

@ Libros de la 3.ª planta (como en Platino)
CanalaveCity_Library_F3_EventScript_SNBookHorrificMyth::
	lockall
	msgbox CanalaveCity_Library_F3_Text_SNAskReadHorrificMyth, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookHorrificMyth_Back
	msgbox CanalaveCity_Library_F3_Text_SNHorrificMyth, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookHorrificMyth_Back:
	msgbox CanalaveCity_Library_F3_Text_SNPutHorrificMythBack, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Library_F3_Text_SNAskReadHorrificMyth:
	.string "…$"

CanalaveCity_Library_F3_Text_SNPutHorrificMythBack:
	.string "{PLAYER} put the book back.$"

CanalaveCity_Library_F3_Text_SNHorrificMyth:
	.string "…$"

CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories::
	lockall
	msgbox CanalaveCity_Library_F3_Text_SNSinnohFolkStories, MSGBOX_DEFAULT
	message CanalaveCity_Library_F3_Text_SNReadWhichStory
	waitmessage
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, CanalaveCity_Library_F3_Text_SNPart1, CanalaveCity_Library_F3_Text_SNPart2, CanalaveCity_Library_F3_Text_SNPart3, CanalaveCity_Library_F3_Text_SNExit
	switch VAR_RESULT
	case 0, CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories_1
	case 1, CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories_2
	case 2, CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories_3
	msgbox CanalaveCity_Library_F3_Text_SNPutSinnohFolkStoriesBack, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories_1:
	msgbox CanalaveCity_Library_F3_Text_SNSinnohFolkStory1, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories_2:
	msgbox CanalaveCity_Library_F3_Text_SNSinnohFolkStory2, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookSinnohFolkStories_3:
	msgbox CanalaveCity_Library_F3_Text_SNSinnohFolkStory3, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Library_F3_Text_SNSinnohFolkStories:
	.string "This book is titled “Sinnoh Folk\n"
	.string "Stories.”$"

CanalaveCity_Library_F3_Text_SNReadWhichStory:
	.string "Which story would you like to read?$"

CanalaveCity_Library_F3_Text_SNPutSinnohFolkStoriesBack:
	.string "{PLAYER} put the book back.$"

CanalaveCity_Library_F3_Text_SNSinnohFolkStory1:
	.string "“A Sinnoh tale, part 1”\p"
	.string "A fisher once found a\n"
	.string "Pokémon tangled in a net.\p"
	.string "She cut the knots one\n"
	.string "by one and set it free.\p"
	.string "From that day on, she always\n"
	.string "carried a small knife on the boat\p"
	.string "in case it happened again.\p"
	.string "By spring, the other fishers\n"
	.string "had all started doing the same.$"

CanalaveCity_Library_F3_Text_SNSinnohFolkStory2:
	.string "“A Sinnoh tale, part 2”\p"
	.string "A Pokémon lived deep in the forest.\p"
	.string "It lined its nest with leaves\n"
	.string "and sheltered a lost traveller.\p"
	.string "In spring, the traveller left\n"
	.string "a warm scarf for its friend.$"

CanalaveCity_Library_F3_Text_SNSinnohFolkStory3:
	.string "“A Sinnoh tale, part 3”\p"
	.string "A traveller and a Pokémon\n"
	.string "once shared a meal.\p"
	.string "Neither had enough to eat alone, but\n"
	.string "together they made a fine soup.\p"
	.string "The friends still meet\n"
	.string "for supper every winter.$"

CanalaveCity_Library_F3_Text_SNPart1:
	.string "PART 1$"

CanalaveCity_Library_F3_Text_SNPart2:
	.string "PART 2$"

CanalaveCity_Library_F3_Text_SNPart3:
	.string "PART 3$"

CanalaveCity_Library_F3_Text_SNExit:
	.string "EXIT$"

CanalaveCity_Library_F3_EventScript_SNBookSinnohMyth::
	lockall
	msgbox CanalaveCity_Library_F3_Text_SNAskReadSinnohMyth, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookSinnohMyth_Back
	msgbox CanalaveCity_Library_F3_Text_SNSinnohMyth, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookSinnohMyth_Back:
	msgbox CanalaveCity_Library_F3_Text_SNPutSinnohMythBack, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Library_F3_Text_SNAskReadSinnohMyth:
	.string "…$"

CanalaveCity_Library_F3_Text_SNPutSinnohMythBack:
	.string "{PLAYER} put the book back.$"

CanalaveCity_Library_F3_Text_SNSinnohMyth:
	.string "…$"

CanalaveCity_Library_F3_EventScript_SNBookSinnohRegionsMythology::
	lockall
	msgbox CanalaveCity_Library_F3_Text_SNAskReadSinnohRegionsMythology, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookSinnohRegionsMythology_Back
	msgbox CanalaveCity_Library_F3_Text_SNSinnohRegionsMythology, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookSinnohRegionsMythology_Back:
	msgbox CanalaveCity_Library_F3_Text_SNPutSinnohRegionsMythologyBack, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Library_F3_Text_SNAskReadSinnohRegionsMythology:
	.string "…$"

CanalaveCity_Library_F3_Text_SNPutSinnohRegionsMythologyBack:
	.string "{PLAYER} put the book back.$"

CanalaveCity_Library_F3_Text_SNSinnohRegionsMythology:
	.string "…$"

CanalaveCity_Library_F3_EventScript_SNBookSinnohsMyth::
	lockall
	msgbox CanalaveCity_Library_F3_Text_SNAskReadSinnohsMyth, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookSinnohsMyth_Back
	msgbox CanalaveCity_Library_F3_Text_SNSinnohsMyth, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookSinnohsMyth_Back:
	msgbox CanalaveCity_Library_F3_Text_SNPutSinnohsMythBack, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Library_F3_Text_SNAskReadSinnohsMyth:
	.string "…$"

CanalaveCity_Library_F3_Text_SNPutSinnohsMythBack:
	.string "{PLAYER} put the book back.$"

CanalaveCity_Library_F3_Text_SNSinnohsMyth:
	.string "…$"

CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory::
	lockall
	msgbox CanalaveCity_Library_F3_Text_SNAskReadTheOriginalStory, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory_Back
	msgbox CanalaveCity_Library_F3_Text_SNTheOriginalStory1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory_Back
	msgbox CanalaveCity_Library_F3_Text_SNTheOriginalStory2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory_Back
	msgbox CanalaveCity_Library_F3_Text_SNTheOriginalStory3, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookTheOriginalStory_Back:
	msgbox CanalaveCity_Library_F3_Text_SNPutTheOriginalStoryBack, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Library_F3_Text_SNAskReadTheOriginalStory:
	.string "…$"

CanalaveCity_Library_F3_Text_SNPutTheOriginalStoryBack:
	.string "{PLAYER} put the book back.$"

CanalaveCity_Library_F3_Text_SNTheOriginalStory1:
	.string "…$"

CanalaveCity_Library_F3_Text_SNTheOriginalStory2:
	.string "…$"

CanalaveCity_Library_F3_Text_SNTheOriginalStory3:
	.string "…$"

CanalaveCity_Library_F3_EventScript_SNBookVeilstonesMyth::
	lockall
	msgbox CanalaveCity_Library_F3_Text_SNAskReadVeilstonesMyth, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookVeilstonesMyth_Back
	msgbox CanalaveCity_Library_F3_Text_SNVeilstonesMyth1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookVeilstonesMyth_Back
	msgbox CanalaveCity_Library_F3_Text_SNVeilstonesMyth2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanalaveCity_Library_F3_EventScript_SNBookVeilstonesMyth_Back
	msgbox CanalaveCity_Library_F3_Text_SNVeilstonesMyth3, MSGBOX_DEFAULT
	releaseall
	end
CanalaveCity_Library_F3_EventScript_SNBookVeilstonesMyth_Back:
	msgbox CanalaveCity_Library_F3_Text_SNPutVeilstonesMythBack, MSGBOX_DEFAULT
	releaseall
	end

CanalaveCity_Library_F3_Text_SNAskReadVeilstonesMyth:
	.string "…$"

CanalaveCity_Library_F3_Text_SNPutVeilstonesMythBack:
	.string "{PLAYER} put the book back.$"

CanalaveCity_Library_F3_Text_SNVeilstonesMyth1:
	.string "…$"

CanalaveCity_Library_F3_Text_SNVeilstonesMyth2:
	.string "…$"

CanalaveCity_Library_F3_Text_SNVeilstonesMyth3:
	.string "…$"

CanalaveCity_Library_F3_Text_BarryEterna:
	.string "Barry: The professor can't begin yet.\n"
	.string "Maxie is still waiting in Eterna City,\l"
	.string "in front of a door.\p"
	.string "He says he's in no hurry. I couldn't\n"
	.string "tell you whether he means it.$"

CanalaveCity_Library_F3_Text_BarryWarehouse:
	.string "Barry: We're missing Dawn and Lucas.\n"
	.string "They're still in Veilstone City,\l"
	.string "in front of a warehouse.\p"
	.string "If you're passing by,\n"
	.string "I'd go with them. He counts the exits,\l"
	.string "but he doesn't like using them.$"

CanalaveCity_Library_F3_Text_BarryMarsh:
	.string "Barry: The professor wants to\n"
	.string "hear about the Great Marsh first.\l"
	.string "Something is happening\l"
	.string "in Pastoria City.$"

CanalaveCity_Library_F3_Text_RowanWaits:
	.string "Rowan: I still have a notebook\n"
	.string "to compare. Byron is expecting\l"
	.string "you at the Gym. Go and see him,\l"
	.string "and come back afterward.\p"
	.string "I'd like to be sure\n"
	.string "before I worry you all.$"

CanalaveCity_Library_F3_Text_RowanMachine:
	.string "Rowan: I've compared my notebooks\n"
	.string "with what you have all seen.\l"
	.string "The meadow, the marsh,\l"
	.string "the warehouse. It's a single machine.\p"
	.string "It imitates the sound of their home,\n"
	.string "and they come because they trust it.$"

CanalaveCity_Library_F3_Text_LeonNotes:
	.string "Lucas: Then the trap is made\n"
	.string "out of your notes, Professor.$"

CanalaveCity_Library_F3_Text_RowanLiveWithIt:
	.string "Rowan: Yes. I'll have to live with\n"
	.string "that. You see to stopping it.$"

CanalaveCity_Library_F3_Text_MaxieCalls:
	.string "Maxie: They've occupied the three\n"
	.string "lakes. There are cages on all three\l"
	.string "shores and trucks on the road.\p"
	.string "If we wait until we're all together,\n"
	.string "we'll arrive at three empty lakes.$"

CanalaveCity_Library_F3_Text_MayaVerity:
	.string "Dawn: Lucas and I will take\n"
	.string "Lake Verity. Together.$"

CanalaveCity_Library_F3_Text_BarryAcuity:
	.string "Barry: Lake Acuity is the farthest,\n"
	.string "and I'm the fastest.\l"
	.string "There's nothing to discuss.$"

CanalaveCity_Library_F3_Text_RowanNobodyAlone:
	.string "Rowan: I'm not asking you to win.\n"
	.string "I'm asking that nobody be alone\l"
	.string "for longer than necessary.\p"
	.string "{PLAYER}, Lake Valor is yours.\n"
	.string "Archie is already on his way.$"
