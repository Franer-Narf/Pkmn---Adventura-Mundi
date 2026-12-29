GalacticHQ_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GalacticHQ_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GalacticHQ_1F_OnFrame
	.byte 0

GalacticHQ_1F_OnFrame:
	map_script_2 VAR_TEMP_E, 1, SinnohSites_EventScript_Arrive
	.2byte 0

GalacticHQ_1F_OnTransition:
	setflag FLAG_SINNOH_HIDE_HQ_LOOKER
	goto_if_ge VAR_SINNOH_STORY, 33, GalacticHQ_1F_OnTransitionEnd
	clearflag FLAG_SINNOH_HIDE_HQ_LOOKER
	goto_if_set FLAG_SINNOH_HQ_SPEECH_DONE, GalacticHQ_1F_OnTransitionEnd
	setvar VAR_TEMP_1, 1
GalacticHQ_1F_OnTransitionEnd:
	end

@ LOOKER is a plant.
GalacticHQ_1F_EventScript_Plant::
	lockall
	setvar VAR_TEMP_1, 2
	playse SE_BERRY_BLENDER
	delay 20
	sn_playerface LOCALID_HQ_PLANT
	waitmovement 0
	msgbox GalacticHQ_1F_Text_PlantActNormal, MSGBOX_DEFAULT
	goto_if_set FLAG_SINNOH_HQ_SPEECH_DONE, GalacticHQ_1F_EventScript_PlantEnd
	msgbox GalacticHQ_1F_Text_PlantSpeech, MSGBOX_DEFAULT
GalacticHQ_1F_EventScript_PlantEnd:
	releaseall
	end

GalacticHQ_1F_EventScript_Grunt::
	trainerbattle_single TRAINER_SINNOH_GRUNT_SEAFLOOR_CAVERN_3, GalacticHQ_1F_Text_GruntIntro, GalacticHQ_1F_Text_GruntDefeat
	msgbox GalacticHQ_1F_Text_GruntPost, MSGBOX_AUTOCLOSE
	end

GalacticHQ_1F_Text_GruntIntro:
	.string "You don't have a pass,\n"
	.string "and I don't have a good\l"
	.string "excuse for having let you in.$"

GalacticHQ_1F_Text_GruntDefeat:
	.string "I'll say that I was on my break.$"

GalacticHQ_1F_Text_GruntPost:
	.string "The panels on the floor connect the\n"
	.string "rooms. Nobody has ever drawn a map.\l"
	.string "I suggested it once,\l"
	.string "and they gave me the night shift.$"

GalacticHQ_1F_EventScript_Fredrick::
	trainerbattle_single TRAINER_SINNOH_GABRIELLE_1, GalacticHQ_1F_Text_FredrickIntro, GalacticHQ_1F_Text_FredrickDefeat
	msgbox GalacticHQ_1F_Text_FredrickPost, MSGBOX_AUTOCLOSE
	end

GalacticHQ_1F_Text_FredrickIntro:
	.string "I only do the maintenance. That's\n"
	.string "what I tell my mother, at least.$"

GalacticHQ_1F_Text_FredrickDefeat:
	.string "I'll have to call her.$"

GalacticHQ_1F_Text_FredrickPost:
	.string "The antenna uses more electricity\n"
	.string "than a whole city. I did the\l"
	.string "calculation. I didn't ask which city.$"

GalacticHQ_1F_Text_PtNpc1_0:
	.string "Welcome. Do you have an appointment?\n"
	.string "No? Then I haven't seen you.\p"
	.string "I'm very good at that.\n"
	.string "It's in my contract.$"

GalacticHQ_1F_Text_PtNpc1_1:
	.string "The telephone hasn't rung\n"
	.string "for two days. I didn't know\l"
	.string "that this hall had an echo.$"

GalacticHQ_1F_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GALACTIC_LEFT_LAKE_VALOR, GalacticHQ_1F_EventScript_PtNpc1_WeHaveNoPlansNow
	msgbox GalacticHQ_1F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_EventScript_PtNpc1_WeHaveNoPlansNow:
	msgbox GalacticHQ_1F_Text_PtNpc1_1, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_Text_PtNpc2_0:
	.string "We measure how long a Pokémon\n"
	.string "takes to answer a call.\l"
	.string "The ones that take longest are\l"
	.string "the ones that have someone.$"

GalacticHQ_1F_Text_PtNpc2_1:
	.string "I'm sorting the files to hand them\n"
	.string "over to the police. It's the first\l"
	.string "useful report I've written here.$"

GalacticHQ_1F_EventScript_PtNpc2::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GALACTIC_LEFT_LAKE_VALOR, GalacticHQ_1F_EventScript_PtNpc2_ThisIsWhereWeWork
	msgbox GalacticHQ_1F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_EventScript_PtNpc2_ThisIsWhereWeWork:
	msgbox GalacticHQ_1F_Text_PtNpc2_1, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_Text_PtNpc3_0:
	.string "If you've come about the job,\n"
	.string "think it over. If you haven't,\l"
	.string "think it over too.$"

GalacticHQ_1F_Text_PtNpc3_1:
	.string "They all left by the roof,\n"
	.string "and nobody told us. I've been asking\l"
	.string "myself why that surprises me.$"

GalacticHQ_1F_EventScript_PtNpc3::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GALACTIC_LEFT_LAKE_VALOR, GalacticHQ_1F_EventScript_PtNpc3_IWonderWhereBossWent
	msgbox GalacticHQ_1F_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_EventScript_PtNpc3_IWonderWhereBossWent:
	msgbox GalacticHQ_1F_Text_PtNpc3_1, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_Text_PtNpc4_0:
	.string "Here everything is written down:\n"
	.string "what comes in,\l"
	.string "what goes out and who carried it.\l"
	.string "I sleep better if I don't read it.$"

GalacticHQ_1F_Text_PtNpc4_1:
	.string "I've read it all. Now I\n"
	.string "understand why I didn't want to.$"

GalacticHQ_1F_EventScript_PtNpc4::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GALACTIC_LEFT_LAKE_VALOR, GalacticHQ_1F_EventScript_PtNpc4_NothingLeftNow
	msgbox GalacticHQ_1F_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_EventScript_PtNpc4_NothingLeftNow:
	msgbox GalacticHQ_1F_Text_PtNpc4_1, MSGBOX_DEFAULT
	release
	end

GalacticHQ_1F_EventScript_PtSign1::
	msgbox GalacticHQ_1F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_1F_Text_PtSign1:
	.string "House rules.\p"
	.string "1. Nothing is lost. 2. Nothing is given\n"
	.string "away. 3. Everything is written down.$"

GalacticHQ_1F_Text_PlantActNormal:
	.string "Looker: Act normal. I'm a plant.\n"
	.string "…A plant from the police.$"

GalacticHQ_1F_Text_PlantSpeech:
	.string "Looker: Óscar is speaking in the large\n"
	.string "hall in a minute. Listen to all of it.\l"
	.string "He isn't a madman, and it's as well\l"
	.string "to know that before you go up.$"
