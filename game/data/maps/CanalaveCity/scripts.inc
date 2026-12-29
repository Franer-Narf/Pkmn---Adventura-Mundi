CanalaveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CanalaveCity_OnTransitionSN
	.byte 0

CanalaveCity_EventScript_PlaceBarry:
	setflag FLAG_SINNOH_HIDE_CANAL_BARRY
	goto_if_set FLAG_SINNOH_CANAL_BARRY_DONE, CanalaveCity_EventScript_PlaceBarryEnd
	clearflag FLAG_SINNOH_HIDE_CANAL_BARRY
	setvar VAR_TEMP_1, 1
CanalaveCity_EventScript_PlaceBarryEnd:
	return

CanalaveCity_EventScript_Barry::
	lockall
	setvar VAR_TEMP_1, 2
	applymovement LOCALID_CANALAVE_BARRY, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_CANALAVE_BARRY, SN_SPEED_FAST
	waitmovement 0
	sn_playerface LOCALID_CANALAVE_BARRY
	waitmovement 0
	msgbox CanalaveCity_Text_BarryIntro, MSGBOX_DEFAULT
	closemessage
	switch VAR_SINNOH_STARTER_MON
	case 0, CanalaveCity_EventScript_BarryChimchar
	case 1, CanalaveCity_EventScript_BarryPiplup
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_CANALAVE_TURTWIG, CanalaveCity_Text_BarryDefeat
	goto CanalaveCity_EventScript_BarryLeaves

CanalaveCity_EventScript_BarryChimchar:
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_CANALAVE_CHIMCHAR, CanalaveCity_Text_BarryDefeat
	goto CanalaveCity_EventScript_BarryLeaves

CanalaveCity_EventScript_BarryPiplup:
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_CANALAVE_PIPLUP, CanalaveCity_Text_BarryDefeat
CanalaveCity_EventScript_BarryLeaves:
	setflag FLAG_SINNOH_CANAL_BARRY_DONE
	msgbox CanalaveCity_Text_BarryAfter, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_CANALAVE_BARRY, 7, 18, SN_SPEED_FASTER
	waitmovement 0
	removeobject LOCALID_CANALAVE_BARRY
	releaseall
	end

CanalaveCity_EventScript_PtNpc1::
	lock
	faceplayer
	call CanalaveCity_EventScript_LakesTaken
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc1_SNVar0
	msgbox CanalaveCity_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc1_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc1_Text_SNVar0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc1:
	.string "What's up? Your clothes look damp.\p"
	.string "Maybe you took the boat to Iron\n"
	.string "Island to get a Hidden Machine, right?$"

CanalaveCity_EventScript_PtNpc2::
	lock
	faceplayer
	call CanalaveCity_EventScript_LakesTaken
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc2_SNVar0
	msgbox CanalaveCity_Text_PtNpc2, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc2_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc2_Text_SNVar0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc2:
	.string "My PSYDUCK is very close to me. That\n"
	.string "makes its Return move powerful!$"

CanalaveCity_EventScript_PtNpc3::
	lock
	faceplayer
	call CanalaveCity_EventScript_LakesTaken
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc3_SNVar0
	goto_if_unset FLAG_SINNOH_CANAL_BARRY_DONE, CanalaveCity_EventScript_PtNpc3_SNVar1
CanalaveCity_EventScript_PtNpc3_Base:
	msgbox CanalaveCity_Text_PtNpc3, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc3_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc3_Text_SNVar0, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc3_SNVar1:
	msgbox CanalaveCity_EventScript_PtNpc3_Text_SNVar1, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc3:
	.string "Welcome to Canalave City,\n"
	.string "the city of the canal.\p"
	.string "The big cargo ships don't stop\n"
	.string "here anymore, but we still raise\l"
	.string "the bridge for whoever asks.$"

CanalaveCity_EventScript_PtNpc4::
	lock
	faceplayer
	call CanalaveCity_EventScript_LakesTaken
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc4_SNVar0
	msgbox CanalaveCity_Text_PtNpc4, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc4_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc4_Text_SNVar0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc4:
	.string "I'm going to study at the library.\n"
	.string "They have a whole shelf on how\l"
	.string "Pokémon choose where to live.$"

CanalaveCity_EventScript_PtNpc5::
	lock
	faceplayer
	call CanalaveCity_EventScript_LakesTaken
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_PtNpc5_SNVar0
	msgbox CanalaveCity_Text_PtNpc5, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_PtNpc5_SNVar0:
	msgbox CanalaveCity_EventScript_PtNpc5_Text_SNVar0, MSGBOX_DEFAULT
	release
	end

CanalaveCity_Text_PtNpc5:
	.string "The Gym Leader and Trainers of this\n"
	.string "Gym often go out to Iron Island.\p"
	.string "They not only train their POKéMON, but\n"
	.string "they work out as well.$"

CanalaveCity_EventScript_PtSign1::
	msgbox CanalaveCity_Text_PtSign1, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign1:
	.string "CANALAVE Library$"

CanalaveCity_EventScript_PtSign2::
	msgbox CanalaveCity_Text_PtSign2, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign2:
	.string "CANALAVE CITY POKéMON Gym Leader:\n"
	.string "BYRON The Man with the Steel Body!$"

CanalaveCity_EventScript_PtSign3::
	msgbox CanalaveCity_Text_PtSign3, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign3:
	.string "CANALAVE Dock$"

CanalaveCity_EventScript_PtSign4::
	msgbox CanalaveCity_Text_PtSign4, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign4:
	.string "CANALAVE CITY Cargo Port$"

CanalaveCity_EventScript_PtSign5::
	msgbox CanalaveCity_Text_PtSign5, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign5:
	.string "Sailor Eldritch's House$"

CanalaveCity_EventScript_PtSign6::
	msgbox CanalaveCity_Text_PtSign6, MSGBOX_SIGN
	end

CanalaveCity_Text_PtSign6:
	.string "Harbor Inn A Roost for Restless\n"
	.string "Sailors “Enjoy sweet dreams in our\l"
	.string "sumptuous beds!”$"

CanalaveCity_Text_SailorAllAboard:
	.string "All right! All aboard!$"

CanalaveCity_Text_PtNpc6_0:
	.string "PSYDUCK: Gua?$"

CanalaveCity_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox CanalaveCity_Text_PtNpc6_0, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_PtNpc6_NPCEnd

CanalaveCity_EventScript_PtNpc6_NPCEnd:
	release
	end

CanalaveCity_EventScript_SailorEldritch::
	lock
	faceplayer
	setflag FLAG_SINNOH_PORT_CANALAVE
	goto_if_unset FLAG_SINNOH_CHAMPION, CanalaveCity_EventScript_SNEldritchMenu
	goto_if_set FLAG_SINNOH_ELDRITCH_SON_WOKE, CanalaveCity_EventScript_SNEldritchWoke
	sn_checkkey FLAG_SINNOH_KEY_LUNAR_WING
	goto_if_eq VAR_RESULT, TRUE, CanalaveCity_EventScript_SNEldritchTakeWing
	goto_if_set FLAG_SINNOH_ELDRITCH_ASKED, CanalaveCity_EventScript_SNEldritchMenu
	setflag FLAG_SINNOH_ELDRITCH_ASKED
	msgbox CanalaveCity_Text_SNGoingToFullmoon, MSGBOX_DEFAULT
	msgbox CanalaveCity_Text_SNCountingOnYou, MSGBOX_DEFAULT
	goto CanalaveCity_EventScript_SNEldritchMenu
CanalaveCity_EventScript_SNEldritchTakeWing:
	msgbox CanalaveCity_Text_SNTakeLunarWing, MSGBOX_DEFAULT
	release
	end
CanalaveCity_EventScript_SNEldritchWoke:
	goto_if_set FLAG_SINNOH_ELDRITCH_THANKED, CanalaveCity_EventScript_SNEldritchMenu
	setflag FLAG_SINNOH_ELDRITCH_THANKED
	msgbox CanalaveCity_Text_SNComeSailWithMe, MSGBOX_DEFAULT
CanalaveCity_EventScript_SNEldritchMenu:
	msgbox CanalaveCity_Text_DoYouWannaSetSail, MSGBOX_DEFAULT
	dynmultipush CanalaveCity_Text_DestIronIsland, 0
	goto_if_unset FLAG_SINNOH_CHAMPION, CanalaveCity_EventScript_SailorMenu
	dynmultipush CanalaveCity_Text_DestFullmoon, 1
	dynmultipush CanalaveCity_Text_DestNewmoon, 2
CanalaveCity_EventScript_SailorMenu:
	dynmultipush CanalaveCity_Text_DestAnotherPort, 4
	dynmultipush CanalaveCity_Text_DestCancel, 3
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, CanalaveCity_EventScript_SailIronIsland
	case 1, CanalaveCity_EventScript_SailFullmoon
	case 2, CanalaveCity_EventScript_SailNewmoon
	case 4, CanalaveCity_EventScript_SailAnotherPort
	msgbox CanalaveCity_Text_TellWheneverSetSail, MSGBOX_DEFAULT
	release
	end

CanalaveCity_EventScript_SailAnotherPort:
	setvar VAR_0x800B, SINNOH_PORT_CANALAVE
	goto SinnohPorts_EventScript_Choose

CanalaveCity_EventScript_SailIronIsland:
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_IRON_ISLAND, 4, 22
	waitstate
	release
	end

CanalaveCity_EventScript_SailFullmoon:
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_FULLMOON_ISLAND, 8, 20
	waitstate
	release
	end

CanalaveCity_EventScript_SailNewmoon:
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_NEWMOON_ISLAND, 23, 20
	waitstate
	release
	end

CanalaveCity_Text_DestIronIsland:
	.string "IRON ISLAND$"

CanalaveCity_Text_DestFullmoon:
	.string "FULLMOON ISLAND$"

CanalaveCity_Text_DestNewmoon:
	.string "NEWMOON ISLAND$"

CanalaveCity_Text_DestAnotherPort:
	.string "ANOTHER PORT$"

CanalaveCity_Text_DestCancel:
	.string "CANCEL$"
CanalaveCity_Text_DoYouWannaSetSail:
	.string "Ahoy! I’m Eldritch, a sailor. Do you\n"
	.string "wanna set sail?$"

CanalaveCity_Text_TellWheneverSetSail:
	.string "You just tell me whenever you need to\n"
	.string "set sail!$"

CanalaveCity_OnTransitionSN:
	call CanalaveCity_EventScript_PlaceBarry
	call CanalaveCity_EventScript_SNVis_CANAL_SAILOR
	end

CanalaveCity_EventScript_SNVis_CANAL_SAILOR:
	setflag FLAG_SINNOH_HIDE_CANAL_SAILOR
	goto CanalaveCity_EventScript_SNVis_CANAL_SAILOR_End
	clearflag FLAG_SINNOH_HIDE_CANAL_SAILOR
CanalaveCity_EventScript_SNVis_CANAL_SAILOR_End:
	return

CanalaveCity_Text_SNGoingToFullmoon:
	.string "…You… You’re going to Fullmoon Island\n"
	.string "for us?$"

CanalaveCity_Text_SNCountingOnYou:
	.string "We’re both counting on you!\p"
	.string "Only you can awaken my son from his\n"
	.string "awful nightmare…\p"
	.string "Please, I need the Lunar Wing from\n"
	.string "Fullmoon Island to awaken him!\p"
	.string "I went, but I failed to find it…$"

CanalaveCity_Text_SNTakeLunarWing:
	.string "That Lunar Wing… Please! Take it to my\n"
	.string "son…$"

CanalaveCity_Text_SNComeSailWithMe:
	.string "Seeing you back to normal makes me\n"
	.string "feel great!\p"
	.string "I’ve regained my spirit as a Sailor!\n"
	.string "Come sail with me later!$"

CanalaveCity_EventScript_LakesTaken::
	setvar VAR_RESULT, FALSE
	goto_if_ne VAR_SINNOH_STORY, 31, CanalaveCity_EventScript_LakesTakenEnd
	goto_if_set FLAG_SINNOH_KEY_GALACTIC_KEY, CanalaveCity_EventScript_LakesTakenEnd
	setvar VAR_RESULT, TRUE
CanalaveCity_EventScript_LakesTakenEnd:
	return

CanalaveCity_EventScript_PtNpc1_Text_SNVar0:
	.string "Three trucks crossed the bridge\n"
	.string "without plates. The last one\l"
	.string "was moving from the inside.$"

CanalaveCity_EventScript_PtNpc2_Text_SNVar0:
	.string "My Psyduck hasn't let go of my leg\n"
	.string "since this morning. It must have\l"
	.string "heard something that I can't.$"

CanalaveCity_EventScript_PtNpc4_Text_SNVar0:
	.string "A boy came out of the library without\n"
	.string "touching the steps. He didn't even\l"
	.string "say sorry, and he always does.$"

CanalaveCity_EventScript_PtNpc5_Text_SNVar0:
	.string "Byron has closed the mine and\n"
	.string "sent everybody to watch the port.\l"
	.string "He doesn't raise his voice\l"
	.string "when he's truly worried.$"

CanalaveCity_EventScript_PtNpc3_Text_SNVar0:
	.string "They asked me to raise the\n"
	.string "bridge for some trucks.\l"
	.string "I took a long time to do it. It's\l"
	.string "the only thing that occurred to me.$"

CanalaveCity_EventScript_PtNpc3_Text_SNVar1:
	.string "There's a boy on the bridge who has\n"
	.string "read the same letter four times.\p"
	.string "I asked him if it was bad news.\n"
	.string "He said that it was short.$"

CanalaveCity_Text_BarryIntro:
	.string "Barry: My father wrote to me.\n"
	.string "He asks how I am and, on the next\l"
	.string "line, how many Badges I have.\p"
	.string "Battle me. I need to have\n"
	.string "something to answer.$"

CanalaveCity_Text_BarryDefeat:
	.string "I'll tell him the truth.\n"
	.string "That there's somebody who\l"
	.string "beats me and makes me think.$"

CanalaveCity_Text_BarryAfter:
	.string "Barry: Hey, how do you\n"
	.string "manage not to be in a hurry?\p"
	.string "You don't have to answer now.\n"
	.string "I'll be in the library.\l"
	.string "Look at that, I'm learning.$"
