@ The battles for the four places, see src/sinnoh_sites.c. SinnohSites_OnMapLoad puts the people in place
@ and fills VAR_TEMP_3 (the boss), VAR_TEMP_4 (SINNOH_SITE_*) and VAR_TEMP_6 to VAR_TEMP_B (local IDs).
.set SITE_MEMBER_1, VAR_TEMP_6
.set SITE_MEMBER_2, VAR_TEMP_7
.set SITE_BOSS, VAR_TEMP_8
.set SITE_LEADER_1, VAR_TEMP_9
.set SITE_LEADER_2, VAR_TEMP_A
.set SITE_SPOUSE, VAR_TEMP_B

SinnohSites_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_E, 2
	goto_if_ge VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_LOST, SinnohSites_EventScript_ComeBack
	setvar VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_GREETED
	sn_walktoplayer SITE_LEADER_1, SN_SPEED_FAST
	waitmovement 0
	sn_playerface SITE_LEADER_1
	waitmovement 0
	goto_if_eq VAR_SINNOH_SITE_PHASE, SINNOH_SITE_OCCUPIED, SinnohSites_EventScript_ArriveOccupied
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_ArchieArrives
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_AQUA, SinnohSites_EventScript_MaxieArrives
	goto SinnohSites_EventScript_ArriveSpouse

SinnohSites_EventScript_ArriveOccupied:
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_ArchieExpelled
	call_if_eq VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_MaxieExpelled
SinnohSites_EventScript_ArriveSpouse:
	callnative Companion_ScrGetSpouse
	call_if_ne VAR_RESULT, 0, SinnohSites_EventScript_SpouseArrives
	call_if_ne VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_SPOUSE, SinnohSites_EventScript_AskLeader
	closemessage
	releaseall
	end

SinnohSites_EventScript_ArchieArrives:
	msgbox SinnohSites_Text_ArchieArrives, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_MaxieArrives:
	msgbox SinnohSites_Text_MaxieArrives, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_ArchieExpelled:
	msgbox SinnohSites_Text_ArchieExpelled, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_MaxieExpelled:
	msgbox SinnohSites_Text_MaxieExpelled, MSGBOX_DEFAULT
	return

@ After a defeat, on the same day.
SinnohSites_EventScript_ComeBack:
	subvar VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_LOST
	sn_playerface SITE_LEADER_1
	waitmovement 0
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_ArchieComeBack
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_AQUA, SinnohSites_EventScript_MaxieComeBack
	closemessage
	releaseall
	end

SinnohSites_EventScript_ArchieComeBack:
	msgbox SinnohSites_Text_ArchieComeBack, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_MaxieComeBack:
	msgbox SinnohSites_Text_MaxieComeBack, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_SpouseArrives:
	closemessage
	playse SE_EXIT
	clearflag FLAG_SINNOH_HIDE_SITE_SPOUSE
	addobject SITE_SPOUSE
	sn_walktoplayer SITE_SPOUSE, SN_SPEED_FASTER
	waitmovement 0
	sn_playerface SITE_SPOUSE
	waitmovement 0
	msgbox SinnohSites_Text_SpouseArrives, MSGBOX_DEFAULT
	call SinnohSites_EventScript_AskSpouse
	return

@ The spouse can be told no at no cost: they stay and still heal the team.
SinnohSites_EventScript_AskSpouse:
	msgbox SinnohSites_Text_AskSpouse, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohSites_EventScript_SpouseJoins
	msgbox SinnohSites_Text_SpouseStays, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_SpouseJoins:
	setvar VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_SPOUSE
	msgbox SinnohSites_Text_SpouseJoins, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_AskLeader:
	goto_if_eq VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_AskMaxie
	msgbox SinnohSites_Text_AskArchie, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohSites_EventScript_ArchieJoins
	setvar VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_ALONE
	msgbox SinnohSites_Text_ArchieStays, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_ArchieJoins:
	setvar VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_LEADER
	msgbox SinnohSites_Text_ArchieJoins, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_AskMaxie:
	msgbox SinnohSites_Text_AskMaxie, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SinnohSites_EventScript_MaxieJoins
	setvar VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_ALONE
	msgbox SinnohSites_Text_MaxieStays, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_MaxieJoins:
	setvar VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_LEADER
	msgbox SinnohSites_Text_MaxieJoins, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_Leader::
	lock
	faceplayer
	goto_if_eq VAR_TEMP_4, SINNOH_SITE_FIGHT, SinnohSites_EventScript_LeaderAsks
	goto_if_eq VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_MaxieAfter
	copyvar VAR_0x8004, SITE_LEADER_2
	goto_if_eq VAR_LAST_TALKED, VAR_0x8004, SinnohSites_EventScript_MaxieAfter
	msgbox SinnohSites_Text_ArchieAfter, MSGBOX_DEFAULT
	release
	end

SinnohSites_EventScript_MaxieAfter:
	msgbox SinnohSites_Text_MaxieAfter, MSGBOX_DEFAULT
	release
	end

SinnohSites_EventScript_LeaderAsks:
	call SinnohSites_EventScript_AskLeader
	release
	end

SinnohSites_EventScript_Spouse::
	lock
	faceplayer
	callnative Companion_ScrGetSpouse
	goto_if_ne VAR_TEMP_4, SINNOH_SITE_FIGHT, SinnohSites_EventScript_SpouseHeals
	call_if_ne VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_SPOUSE, SinnohSites_EventScript_AskSpouse
SinnohSites_EventScript_SpouseHeals:
	goto_if_ge VAR_SINNOH_SITE_HEALS, SINNOH_SITE_SPOUSE_HEALS, SinnohSites_EventScript_SpouseNoHeals
	setvar VAR_0x8006, SINNOH_SITE_SPOUSE_HEALS
	copyvar VAR_0x8007, VAR_SINNOH_SITE_HEALS
	subvar VAR_0x8006, VAR_0x8007
	buffernumberstring STR_VAR_2, VAR_0x8006
	call_if_ne VAR_0x8006, 1, SinnohSites_EventScript_AskHeal
	call_if_eq VAR_0x8006, 1, SinnohSites_EventScript_AskLastHeal
	goto_if_eq VAR_RESULT, NO, SinnohSites_EventScript_SpouseWaits
	msgbox SinnohSites_Text_SpouseHeals, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SINNOH_SITE_HEALS, 1
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end

SinnohSites_EventScript_AskHeal:
	msgbox SinnohSites_Text_AskHeal, MSGBOX_YESNO
	return

SinnohSites_EventScript_AskLastHeal:
	msgbox SinnohSites_Text_AskLastHeal, MSGBOX_YESNO
	return

SinnohSites_EventScript_SpouseWaits:
	msgbox SinnohSites_Text_SpouseWaits, MSGBOX_DEFAULT
	release
	end

SinnohSites_EventScript_SpouseNoHeals:
	msgbox SinnohSites_Text_SpouseNoHeals, MSGBOX_DEFAULT
	release
	end

@ The two people of the place, whoever holds it.
SinnohSites_EventScript_Member1::
	goto_if_eq VAR_TEMP_4, SINNOH_SITE_FIGHT, SinnohSites_EventScript_Grunts
	goto_if_eq VAR_TEMP_4, SINNOH_SITE_QUIET_ROCKET, SinnohSites_EventScript_QuietRocket1
	msgbox SinnohSites_Text_QuietAqua, MSGBOX_NPC
	end

SinnohSites_EventScript_QuietRocket1:
	msgbox SinnohSites_Text_QuietRocket1, MSGBOX_NPC
	end

SinnohSites_EventScript_Member2::
	goto_if_eq VAR_TEMP_4, SINNOH_SITE_FIGHT, SinnohSites_EventScript_Grunts
	goto_if_eq VAR_TEMP_4, SINNOH_SITE_QUIET_ROCKET, SinnohSites_EventScript_QuietRocket2
	msgbox SinnohSites_Text_QuietMagma, MSGBOX_NPC
	end

SinnohSites_EventScript_QuietRocket2:
	msgbox SinnohSites_Text_QuietRocket2, MSGBOX_NPC
	end

SinnohSites_EventScript_Grunts:
	lockall
	applymovement SITE_MEMBER_1, Common_Movement_FacePlayer
	applymovement SITE_MEMBER_2, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SinnohSites_Text_Grunt1Intro, MSGBOX_DEFAULT
	msgbox SinnohSites_Text_Grunt2Intro, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_LOST
	call_if_le VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_ALONE, SinnohSites_EventScript_GruntsAlone
	call_if_gt VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_ALONE, SinnohSites_EventScript_GruntsTogether
	setvar VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_CLEAR
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject SITE_MEMBER_1
	removeobject SITE_MEMBER_2
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

SinnohSites_EventScript_GruntsAlone:
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_SITE_1, SinnohSites_Text_Grunt1Defeat
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_SITE_2, SinnohSites_Text_Grunt2Defeat
	return

SinnohSites_EventScript_GruntsTogether:
	call Sinnoh_EventScript_ChooseTeam
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_SITE_1, SinnohSites_Text_Grunt1Defeat, TRAINER_SINNOH_ROCKET_SITE_2, SinnohSites_Text_Grunt2Defeat, PARTNER_SINNOH_SITE
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	return

SinnohSites_EventScript_Boss::
	lockall
	applymovement SITE_BOSS, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_CLEAR, SinnohSites_EventScript_BossFights
	msgbox SinnohSites_Text_GruntsFirst, MSGBOX_DEFAULT
	releaseall
	end

SinnohSites_EventScript_BossFights:
	addvar VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_LOST
	call_if_eq VAR_TEMP_3, TRAINER_SINNOH_ROCKET_SARA_SITE, SinnohSites_EventScript_Sara
	call_if_eq VAR_TEMP_3, TRAINER_SINNOH_ROCKET_CELIA_SITE, SinnohSites_EventScript_Celia
	call_if_eq VAR_TEMP_3, TRAINER_SINNOH_ROCKET_OSCAR_SITE, SinnohSites_EventScript_Oscar
	setvar VAR_SINNOH_SITE_SCENE, SINNOH_SITE_SCENE_CLEAR
	setvar VAR_TEMP_4, SINNOH_SITE_QUIET_ALLIES
	callnative SinnohSites_ScrWin
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject SITE_BOSS
	fadescreenswapbuffers FADE_FROM_BLACK
	sn_walktoplayer SITE_LEADER_1, SN_SPEED_FAST
	waitmovement 0
	sn_playerface SITE_LEADER_1
	waitmovement 0
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_ArchieWins
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_AQUA, SinnohSites_EventScript_MaxieWins
	addmoney SINNOH_SITE_REWARD
	playse SE_SHOP
	msgbox SinnohSites_Text_Reward, MSGBOX_DEFAULT
	call_if_ne VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_ArchieEgg
	call_if_eq VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_MAGMA, SinnohSites_EventScript_MaxieEgg
	callnative SinnohSites_ScrGiveEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SinnohSites_EventScript_NoRoomForEgg
	copyvar VAR_TEMP_2, VAR_RESULT
	message SinnohSites_Text_ReceivedEgg
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	waitbuttonpress
	call_if_eq VAR_TEMP_2, MON_GIVEN_TO_PC, SinnohSites_EventScript_EggToPC
SinnohSites_EventScript_GiveFood:
	msgbox SinnohSites_Text_FoodBox, MSGBOX_DEFAULT
	checkitem ITEM_POKEBLOCK_CASE
	call_if_eq VAR_RESULT, FALSE, SinnohSites_EventScript_GiveCase
	callnative SinnohSites_ScrGivePokeblocks
	goto_if_eq VAR_RESULT, 0, SinnohSites_EventScript_CaseFull
	message SinnohSites_Text_ReceivedPokeblocks
	playfanfare MUS_OBTAIN_BERRY
	waitfanfare
	waitbuttonpress
	closemessage
	releaseall
	end

SinnohSites_EventScript_GiveCase:
	giveitem ITEM_POKEBLOCK_CASE
	return

SinnohSites_EventScript_CaseFull:
	msgbox SinnohSites_Text_CaseFull, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SinnohSites_EventScript_NoRoomForEgg:
	msgbox SinnohSites_Text_NoRoomForEgg, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_GiveFood

SinnohSites_EventScript_EggToPC:
	msgbox SinnohSites_Text_EggToPC, MSGBOX_DEFAULT
	return

@ An Egg of any POKéMON, always shiny, and the food that was ready for it.
SinnohSites_EventScript_ArchieEgg:
	msgbox SinnohSites_Text_ArchieEgg, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_MaxieEgg:
	msgbox SinnohSites_Text_MaxieEgg, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_ArchieWins:
	msgbox SinnohSites_Text_ArchieWins, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_MaxieWins:
	msgbox SinnohSites_Text_MaxieWins, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_Sara:
	msgbox SinnohSites_Text_SaraIntro, MSGBOX_DEFAULT
	closemessage
	goto_if_gt VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_ALONE, SinnohSites_EventScript_SaraTogether
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_SARA_SITE, SinnohSites_Text_SaraDefeat
	return

SinnohSites_EventScript_SaraTogether:
	call Sinnoh_EventScript_ChooseTeam
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_SARA_SITE, SinnohSites_Text_SaraDefeat, TRAINER_SINNOH_ROCKET_SITE_3, SinnohSites_Text_Grunt3Defeat, PARTNER_SINNOH_SITE
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	return

SinnohSites_EventScript_Celia:
	msgbox SinnohSites_Text_CeliaIntro, MSGBOX_DEFAULT
	closemessage
	goto_if_gt VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_ALONE, SinnohSites_EventScript_CeliaTogether
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_CELIA_SITE, SinnohSites_Text_CeliaDefeat
	return

SinnohSites_EventScript_CeliaTogether:
	call Sinnoh_EventScript_ChooseTeam
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_CELIA_SITE, SinnohSites_Text_CeliaDefeat, TRAINER_SINNOH_ROCKET_SITE_3, SinnohSites_Text_Grunt3Defeat, PARTNER_SINNOH_SITE
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	return

@ If TEAM ROCKET fell in Kanto and in Johto, he speaks to his people first.
SinnohSites_EventScript_Oscar:
	call Sinnoh_EventScript_RocketDefeats
	call_if_eq VAR_RESULT, 3, SinnohSites_EventScript_OscarSpeech
	msgbox SinnohSites_Text_OscarIntro, MSGBOX_DEFAULT
	closemessage
	goto_if_gt VAR_SINNOH_SITE_PARTNER, SINNOH_SITE_PARTNER_ALONE, SinnohSites_EventScript_OscarTogether
	trainerbattle_no_intro TRAINER_SINNOH_ROCKET_OSCAR_SITE, SinnohSites_Text_OscarDefeat
	return

SinnohSites_EventScript_OscarSpeech:
	msgbox GalacticHQ_Hall_Text_OscarBoth, MSGBOX_DEFAULT
	return

SinnohSites_EventScript_OscarTogether:
	call Sinnoh_EventScript_ChooseTeam
	multi_2_vs_2 TRAINER_SINNOH_ROCKET_OSCAR_SITE, SinnohSites_Text_OscarDefeat, TRAINER_SINNOH_ROCKET_SITE_3, SinnohSites_Text_Grunt3Defeat, PARTNER_SINNOH_SITE
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Sinnoh_EventScript_WhiteOut
	return

@ One person in each POKéMON CENTER of Sinnoh.
SinnohSites_EventScript_Informant::
	lock
	faceplayer
	callnative SinnohSites_ScrReport
	switch VAR_RESULT
	case SINNOH_SITE_REPORT_ROCKET_ATTACKS, SinnohSites_EventScript_RocketAttacks
	case SINNOH_SITE_REPORT_ALLIES_ATTACK, SinnohSites_EventScript_AlliesAttack
	case SINNOH_SITE_REPORT_WON, SinnohSites_EventScript_ReportWon
	case SINNOH_SITE_REPORT_ALLIES_STAY, SinnohSites_EventScript_AlliesStay
	msgbox SinnohSites_Text_RocketStays, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_AskOwners

SinnohSites_EventScript_RocketAttacks:
	goto_if_eq VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_BOTH, SinnohSites_EventScript_RocketAttacksBoth
	msgbox SinnohSites_Text_RocketAttacks, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_AskOwners

SinnohSites_EventScript_RocketAttacksBoth:
	msgbox SinnohSites_Text_RocketAttacksBoth, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_AskOwners

SinnohSites_EventScript_AlliesAttack:
	goto_if_eq VAR_SINNOH_SITE_SIDES, SINNOH_SIDE_BOTH, SinnohSites_EventScript_AlliesAttackBoth
	msgbox SinnohSites_Text_AlliesAttack, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_AskOwners

SinnohSites_EventScript_AlliesAttackBoth:
	msgbox SinnohSites_Text_AlliesAttackBoth, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_AskOwners

SinnohSites_EventScript_ReportWon:
	msgbox SinnohSites_Text_ReportWon, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_AskOwners

SinnohSites_EventScript_AlliesStay:
	msgbox SinnohSites_Text_AlliesStay, MSGBOX_DEFAULT
SinnohSites_EventScript_AskOwners:
	msgbox SinnohSites_Text_AskOwners, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SinnohSites_EventScript_InformantEnd
	callnative SinnohSites_ScrListOwners
	msgbox gStringVar4, MSGBOX_DEFAULT
SinnohSites_EventScript_InformantEnd:
	release
	end

@ What the neighbors say while TEAM ROCKET holds a place.
SinnohSites_EventScript_Neighbor::
	msgbox SinnohSites_Text_Neighbor, MSGBOX_NPC
	end

@ BARRY and his father, by the sea. One battle a week.
SinnohSites_EventScript_Barry::
	lock
	faceplayer
	callnative SinnohSites_ScrIsNewWeek
	goto_if_eq VAR_RESULT, FALSE, SinnohSites_EventScript_BarryNextWeek
	switch VAR_0x8005
	case 0, SinnohSites_EventScript_BarrySea
	case 1, SinnohSites_EventScript_BarryBreakfast
	msgbox SinnohSites_Text_BarryApology, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_BarryAsks

SinnohSites_EventScript_BarrySea:
	msgbox SinnohSites_Text_BarrySea, MSGBOX_DEFAULT
	goto SinnohSites_EventScript_BarryAsks

SinnohSites_EventScript_BarryBreakfast:
	msgbox SinnohSites_Text_BarryBreakfast, MSGBOX_DEFAULT
SinnohSites_EventScript_BarryAsks:
	msgbox SinnohSites_Text_BarryAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SinnohSites_EventScript_BarryWaits
	closemessage
	switch VAR_SINNOH_STARTER_MON
	case 0, SinnohSites_EventScript_BarryChimchar
	case 1, SinnohSites_EventScript_BarryPiplup
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_LEAGUE_TURTWIG, SinnohSites_Text_BarryDefeat
	goto SinnohSites_EventScript_BarryLost

SinnohSites_EventScript_BarryChimchar:
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_LEAGUE_CHIMCHAR, SinnohSites_Text_BarryDefeat
	goto SinnohSites_EventScript_BarryLost

SinnohSites_EventScript_BarryPiplup:
	trainerbattle_no_intro TRAINER_SINNOH_BARRY_LEAGUE_PIPLUP, SinnohSites_Text_BarryDefeat
SinnohSites_EventScript_BarryLost:
	callnative SinnohSites_ScrEndWeek
SinnohSites_EventScript_BarryNextWeek:
	msgbox SinnohSites_Text_BarryNextWeek, MSGBOX_DEFAULT
	release
	end

SinnohSites_EventScript_BarryWaits:
	msgbox SinnohSites_Text_BarryWaits, MSGBOX_DEFAULT
	release
	end

SinnohSites_EventScript_Palmer::
	msgbox SinnohSites_Text_Palmer, MSGBOX_NPC
	end

SinnohSites_Text_NameWindworks::
	.string "the Valley Windworks$"

SinnohSites_Text_ToWindworks::
	.string "the Valley Windworks$"

SinnohSites_Text_ListWindworks::
	.string "Valley Windworks:$"

SinnohSites_Text_NameEterna::
	.string "the Eterna building$"

SinnohSites_Text_ToEterna::
	.string "the Eterna building$"

SinnohSites_Text_ListEterna::
	.string "Eterna building:$"

SinnohSites_Text_NameWarehouse::
	.string "the Veilstone warehouse$"

SinnohSites_Text_ToWarehouse::
	.string "the Veilstone warehouse$"

SinnohSites_Text_ListWarehouse::
	.string "Veilstone warehouse:$"

SinnohSites_Text_NameHQ::
	.string "the Veilstone headquarters$"

SinnohSites_Text_ToHQ::
	.string "the Veilstone headquarters$"

SinnohSites_Text_ListHQ::
	.string "Rocket HQ:$"

SinnohSites_Text_Aqua::
	.string "Aqua$"

SinnohSites_Text_Magma::
	.string "Magma$"

SinnohSites_Text_AquaAndMagma::
	.string "Aqua and Magma$"

SinnohSites_Text_Rocket::
	.string "Team Rocket$"

SinnohSites_Text_RocketAttacks:
	.string "Trucks with no plates got\n"
	.string "to {STR_VAR_2}\l"
	.string "this morning.\p"
	.string "{STR_VAR_3} is on the way,\n"
	.string "but there aren't many of them.$"

SinnohSites_Text_RocketAttacksBoth:
	.string "Trucks with no plates got\n"
	.string "to {STR_VAR_2}\l"
	.string "this morning.\p"
	.string "{STR_VAR_3} are on the way.\n"
	.string "A year ago they'd have\l"
	.string "fought each other first.$"

SinnohSites_Text_AlliesAttack:
	.string "{STR_VAR_3} left at dawn\n"
	.string "for {STR_VAR_1}.\p"
	.string "They want to give it back to its\n"
	.string "people. Team Rocket has more hands.\l"
	.string "They have more reasons.$"

SinnohSites_Text_AlliesAttackBoth:
	.string "{STR_VAR_3} left at dawn\n"
	.string "for {STR_VAR_1}.\p"
	.string "They went together, without\n"
	.string "looking at each other. It's a start.$"

SinnohSites_Text_ReportWon:
	.string "Are you going\n"
	.string "to {STR_VAR_2}?\l"
	.string "It's all quiet now.\p"
	.string "Someone got there in time.\n"
	.string "And from the look on your face,\l"
	.string "I'd say you know who.$"

SinnohSites_Text_AlliesStay:
	.string "Are you going\n"
	.string "to {STR_VAR_2}?\l"
	.string "Aqua and Magma are there,\l"
	.string "and nobody is expected today.\p"
	.string "Tomorrow is another matter.$"

SinnohSites_Text_RocketStays:
	.string "Team Rocket spent the night\n"
	.string "in {STR_VAR_1}.\p"
	.string "If anyone wants to throw them out,\n"
	.string "today is the day. Tomorrow they'll\l"
	.string "be fighting somewhere else.$"

SinnohSites_Text_AskOwners:
	.string "Shall I tell you who holds each place?$"

SinnohSites_Text_Neighbor:
	.string "They pay on time and they don't\n"
	.string "bother anyone. That's the worst part:\l"
	.string "you get used to it.$"

SinnohSites_Text_QuietAqua:
	.string "Aqua Grunt: We used to break into\n"
	.string "places like this to take things.\l"
	.string "Now we look after them.\p"
	.string "You get less sleep,\n"
	.string "but it's better sleep.$"

SinnohSites_Text_QuietMagma:
	.string "Magma Grunt: I share my shift\n"
	.string "with someone from Team Aqua.\p"
	.string "We don't talk about the weather.\n"
	.string "It's the sensible thing to do.$"

SinnohSites_Text_QuietRocket1:
	.string "Grunt: There's no fight here today.\n"
	.string "It says so on the schedule.$"

SinnohSites_Text_QuietRocket2:
	.string "Grunt: If you've come to throw us out,\n"
	.string "wait your turn.\l"
	.string "There's a queue even for that.$"

SinnohSites_Text_ArchieArrives:
	.string "Archie: We could lose today.\n"
	.string "I'm telling you so that\l"
	.string "you know it going in.$"

SinnohSites_Text_MaxieArrives:
	.string "Maxie: There are more of them\n"
	.string "than of us. There always are.\p"
	.string "Luckily, hardly any of them\n"
	.string "knows why they're there.$"

SinnohSites_Text_ArchieExpelled:
	.string "Archie: They threw us out yesterday.\n"
	.string "I slept badly, and it wasn't the bed.\p"
	.string "If you go in today, we all go in.$"

SinnohSites_Text_MaxieExpelled:
	.string "Maxie: We lost this place yesterday.\n"
	.string "I've gone over every mistake.\p"
	.string "The first one was not waiting for you.$"

SinnohSites_Text_ArchieComeBack:
	.string "Archie: It took me years to come back\n"
	.string "from a defeat. It's taken you a while.$"

SinnohSites_Text_MaxieComeBack:
	.string "Maxie: Rest. Those who don't\n"
	.string "know how to withdraw don't\l"
	.string "know how to come back either.$"

SinnohSites_Text_AskArchie:
	.string "Archie: Shall we fight side by side?\n"
	.string "If you'd rather do it your way,\l"
	.string "I'll hold the door.$"

SinnohSites_Text_ArchieJoins:
	.string "Archie: Good. You go in front.\n"
	.string "I'm too big and I block the view.$"

SinnohSites_Text_ArchieStays:
	.string "Archie: Then the door is mine.\n"
	.string "Nobody's leaving in a\l"
	.string "hurry through here.$"

SinnohSites_Text_AskMaxie:
	.string "Maxie: Shall we fight together?\n"
	.string "If you'd rather do it alone,\l"
	.string "I understand. It took me a long\l"
	.string "time to learn to ask for help.$"

SinnohSites_Text_MaxieJoins:
	.string "Maxie: I'll do the calculations\n"
	.string "and you'll make the decisions.\l"
	.string "I've tried it the other way around.$"

SinnohSites_Text_MaxieStays:
	.string "Maxie: Very well. I'll be here,\n"
	.string "in case you change your mind.$"

SinnohSites_Text_SpouseArrives:
	.string "{STR_VAR_1}: I came as fast as\n"
	.string "I could. I'm with you, my Love.\l"
	.string "Yes to everything with you.$"

SinnohSites_Text_AskSpouse:
	.string "Fight side by side with {STR_VAR_1}?$"

SinnohSites_Text_SpouseJoins:
	.string "{STR_VAR_1}: Then let's go. You look\n"
	.string "ahead, and I'll look out for you.$"

SinnohSites_Text_SpouseStays:
	.string "{STR_VAR_1}: All right. I'll stay close.\n"
	.string "Taking care of you also means\l"
	.string "knowing when to let you do it.$"

SinnohSites_Text_AskHeal:
	.string "{STR_VAR_1}: I can still heal\n"
	.string "your team {STR_VAR_2} times.\l"
	.string "Shall I take a look?$"

SinnohSites_Text_AskLastHeal:
	.string "{STR_VAR_1}: I have enough\n"
	.string "left to heal your team once.\l"
	.string "Shall we use it now?$"

SinnohSites_Text_SpouseHeals:
	.string "{STR_VAR_1}: Give me your team.\n"
	.string "And breathe for a moment,\l"
	.string "because you matter, too.$"

SinnohSites_Text_SpouseWaits:
	.string "{STR_VAR_1}: I'll keep it for later,\n"
	.string "then. I'm not moving from here.$"

SinnohSites_Text_SpouseNoHeals:
	.string "{STR_VAR_1}: I've run out of supplies.\n"
	.string "Be careful, Darling.\l"
	.string "We have to go home.$"

SinnohSites_Text_Grunt1Intro:
	.string "Grunt: You people again. We have\n"
	.string "shifts to finish too, you know.$"

SinnohSites_Text_Grunt1Defeat:
	.string "For the record,\n"
	.string "I was only covering for someone.$"

SinnohSites_Text_Grunt2Intro:
	.string "Grunt: I asked to be sent here\n"
	.string "because they said it was quiet.$"

SinnohSites_Text_Grunt2Defeat:
	.string "Quiet, they said.$"

SinnohSites_Text_Grunt3Defeat:
	.string "They told me I only had\n"
	.string "to make up the numbers.$"

SinnohSites_Text_GruntsFirst:
	.string "First come the two at the front.\n"
	.string "There is an order to these things.$"

SinnohSites_Text_SaraIntro:
	.string "Sara: You again.\n"
	.string "I'm going to end up missing you, and\l"
	.string "I no longer know if that's sarcasm.$"

SinnohSites_Text_SaraDefeat:
	.string "I saw you coming this time,\n"
	.string "and it made no difference.\l"
	.string "That's what bothers me most.$"

SinnohSites_Text_CeliaIntro:
	.string "Celia: I was offered another job,\n"
	.string "and I said no. If you beat me,\l"
	.string "I'll tell you why.$"

SinnohSites_Text_CeliaDefeat:
	.string "Because here, at least,\n"
	.string "someone comes to tell me I'm wrong.$"

SinnohSites_Text_OscarIntro:
	.string "Óscar: I've opened a new column\n"
	.string "for what I saw in your team.\l"
	.string "For now, it's empty.$"

SinnohSites_Text_OscarDefeat:
	.string "I'm beginning to think the\n"
	.string "mistake isn't in the sum,\l"
	.string "but in what I chose not to add.$"

SinnohSites_Text_ArchieWins:
	.string "Archie: Tomorrow\n"
	.string "they'll open as usual,\l"
	.string "and hardly anyone will know what\l"
	.string "happened here today. That's fine.$"

SinnohSites_Text_MaxieWins:
	.string "Maxie: This place belongs to those\n"
	.string "who work in it again. It won't change\l"
	.string "any map. I no longer need it to.$"

SinnohSites_Text_Reward:
	.string "Between them all, they've put\n"
	.string "together ¥13,000 for {PLAYER}.$"

SinnohSites_Text_ArchieAfter:
	.string "Archie: Go and get some rest. I'll do\n"
	.string "the sweeping. It's what a boss is for.$"

SinnohSites_Text_MaxieAfter:
	.string "Maxie: They'll be back. The day after\n"
	.string "tomorrow, no doubt. But not today,\l"
	.string "and that's enough for me.$"

SinnohSites_Text_BarrySea:
	.string "Barry: I got here early.\n"
	.string "It turns out you can look at the sea\l"
	.string "while you wait. Nobody had told me.$"

SinnohSites_Text_BarryBreakfast:
	.string "Barry: My father and I have\n"
	.string "breakfast together on Sundays.\l"
	.string "The rule is not to talk about battles.\p"
	.string "It's harder than it sounds.$"

SinnohSites_Text_BarryApology:
	.string "Barry: I'm training again with the\n"
	.string "ones I left out in Hearthome City.\l"
	.string "I owed them an apology.\p"
	.string "You be the judge of whether\n"
	.string "they've forgiven me.$"

SinnohSites_Text_BarryAsks:
	.string "Battle against Barry?$"

SinnohSites_Text_BarryDefeat:
	.string "Good. That gives me something\n"
	.string "to think about until next week.$"

SinnohSites_Text_BarryNextWeek:
	.string "Barry: Next week, right here.\n"
	.string "And if you're late, I won't say\l"
	.string "anything. I'll look at the sea.$"

SinnohSites_Text_BarryWaits:
	.string "Barry: No hurry. It feels\n"
	.string "strange to say it, and I like it.$"

SinnohSites_Text_Palmer:
	.string "Palmer: He got here before me.\n"
	.string "Twice now. Don't tell him I've noticed.$"

SinnohSites_Text_ArchieCallsRaid::
	.string "Archie: {PLAYER},\n"
	.string "Team Rocket has gone\l"
	.string "into {STR_VAR_1}.\p"
	.string "We're on our way. If it isn't\n"
	.string "out of yours, I won't say no.$"

SinnohSites_Text_MaxieCallsRaid::
	.string "Maxie: {PLAYER},\n"
	.string "Team Rocket has gone\l"
	.string "into {STR_VAR_1}.\p"
	.string "I've done the sums three times. In\n"
	.string "all three, we could use your help.$"

SinnohSites_Text_ArchieCallsReturn::
	.string "Archie: {PLAYER},\n"
	.string "today we're going\l"
	.string "for {STR_VAR_1}.\l"
	.string "They've been in there long enough.\p"
	.string "If you come,\n"
	.string "there's room for you at the front.$"

SinnohSites_Text_MaxieCallsReturn::
	.string "Maxie: {PLAYER},\n"
	.string "today we'll try to win\l"
	.string "back {STR_VAR_1}.\p"
	.string "The plan is good. With you,\n"
	.string "it would be better. It isn't hard\l"
	.string "for me to say so. Well, a little.$"

SinnohSites_Text_ArchieCallsHeld::
	.string "Archie: We've\n"
	.string "held {STR_VAR_1}.\l"
	.string "That's all I'm calling for.\p"
	.string "You should call when\n"
	.string "things go well, too.$"

SinnohSites_Text_MaxieCallsHeld::
	.string "Maxie: We've\n"
	.string "held {STR_VAR_1}.\l"
	.string "You didn't need to know today.\p"
	.string "I felt like telling someone.$"

SinnohSites_Text_ArchieCallsLost::
	.string "Archie: They've beaten us\n"
	.string "in {STR_VAR_1}.\l"
	.string "They'll be there until tomorrow.\p"
	.string "If you go in today,\n"
	.string "we go in with you.$"

SinnohSites_Text_MaxieCallsLost::
	.string "Maxie: We've lost\n"
	.string "{STR_VAR_1}. They\l"
	.string "can still be thrown out today.\p"
	.string "By tomorrow, they'll have\n"
	.string "made themselves at home.$"

SinnohSites_Text_ArchieEgg:
	.string "Archie: We found it in there,\n"
	.string "wrapped in a blanket.\l"
	.string "Not even they knew what's inside.\p"
	.string "It isn't a prize. It's someone\n"
	.string "who is going to need a home.$"

SinnohSites_Text_MaxieEgg:
	.string "Maxie: It was in there,\n"
	.string "with its number rubbed out.\l"
	.string "We don't know what's inside.\p"
	.string "It's better this way. The first\n"
	.string "thing it's given shouldn't be a label.$"

SinnohSites_Text_ReceivedEgg:
	.string "{PLAYER} received the Egg!$"

SinnohSites_Text_EggToPC:
	.string "Your team is full,\n"
	.string "so the Egg went to the PC.$"

SinnohSites_Text_NoRoomForEgg:
	.string "There's no room for the Egg\n"
	.string "in your team or in the PC.\l"
	.string "Someone else will look after it.$"

SinnohSites_Text_FoodBox:
	.string "Beside the Egg there was a\n"
	.string "box of food. Someone had it\l"
	.string "ready for the day it hatched.$"

SinnohSites_Text_ReceivedPokeblocks:
	.string "{PLAYER} received\n"
	.string "{STR_VAR_1} rare {POKEBLOCK}S!$"

SinnohSites_Text_CaseFull:
	.string "The {POKEBLOCK} Case is full.\n"
	.string "The box stays here, for the next one.$"
