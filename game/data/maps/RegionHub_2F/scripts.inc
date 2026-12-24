@ Battle Net flagship floor (issue #5 P2) — the hub's PC 2F. Entered from the RegionHub
@ back-counter console (bg event at (20,12) -> warp anchor (20,13)); exit = stairs tile (1,6).
@ The old (20,9)/(20,10) pair was impassable-but-UNREACHABLE (sealed counter pocket), which made
@ this whole floor dead content — see the reachability note in data/scripts/battle_net.inc.
@ Specials live in src/battle_net.c (P2 section). Gate: IsNRegionChampion(1) at the hub console.
RegionHub_2F_MapScripts::
	.byte 0

@ ---------- Director: free SHARDS + one held item to choose, first visit as a champion ----------
BattleNet_EventScript_Director::
	lock
	faceplayer
	goto_if_set FLAG_BNET_DIRECTOR_INTRO, BattleNet_EventScript_DirectorRepeat
	msgbox BattleNet_Text_DirectorIntro, MSGBOX_DEFAULT
	@ A full bag gets its own text, so it is clear that the SHARDS were not handed over.
	checkitemspace ITEM_RED_SHARD, BNET_DIRECTOR_SHARDS
	goto_if_eq VAR_RESULT, FALSE, BattleNet_EventScript_DirectorShardsBagFull
	giveitem ITEM_RED_SHARD, BNET_DIRECTOR_SHARDS
	goto_if_eq VAR_RESULT, FALSE, BattleNet_EventScript_DirectorShardsBagFull
	@ The SHARDS are handed over HERE, so their guard flag advances HERE: the two non-give
	@ exits below must not let the next talk hand out a second bundle.
	setflag FLAG_BNET_DIRECTOR_INTRO
@ The free item gets its OWN flag so declining it (or hitting a full pocket) leaves it
@ claimable on a later talk. Re-entered from DirectorRepeat.
BattleNet_EventScript_DirectorStoneOffer::
	msgbox BattleNet_Text_DirectorStoneOffer, MSGBOX_DEFAULT
	@ Script-level multichoice, NOT a special: a menu opened from a special is asynchronous,
	@ so the script would read VAR_RESULT before the player picked. multichoice blocks.
	@ Its eight rows reach tile row 17, over the message box, so close the offer first.
	closemessage
	multichoice 0, 0, MULTI_BNET_STARTER_STONE, FALSE
	special BattleNetStarterStoneFromChoice  @ VAR_RESULT index -> VAR_0x8008 item, VAR_RESULT 1/0
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_DirectorStoneLater
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, BattleNet_EventScript_DirectorBagFull
	setflag FLAG_BNET_DIRECTOR_STONE
	msgbox BattleNet_Text_DirectorDone, MSGBOX_DEFAULT
	release
	end
BattleNet_EventScript_DirectorStoneLater::
	msgbox BattleNet_Text_DirectorStoneLater, MSGBOX_DEFAULT
	release
	end
BattleNet_EventScript_DirectorBagFull::
	msgbox BattleNet_Text_DirectorBagFull, MSGBOX_DEFAULT
	release
	end
BattleNet_EventScript_DirectorShardsBagFull::
	msgbox BattleNet_Text_DirectorShardsBagFull, MSGBOX_DEFAULT
	release
	end
BattleNet_EventScript_DirectorRepeat::
	@ Item still unclaimed (declined, or a full pocket last time) -> re-offer it.
	goto_if_unset FLAG_BNET_DIRECTOR_STONE, BattleNet_EventScript_DirectorStoneOffer
	msgbox BattleNet_Text_DirectorRepeat, MSGBOX_DEFAULT
	release
	end

@ ---------- Vendor: 10 held items and boosters for shards (any color mix) ----------
BattleNet_EventScript_StoneVendor::
	lock
	faceplayer
	msgbox BattleNet_Text_VendorIntro, MSGBOX_DEFAULT
@ Two pages: a single 11-row list rendered 22 tile rows tall on a 20-row screen. In each list
@ index 5 is the page toggle and index 6 is EXIT (and MULTI_B_PRESSED = 127 also lands >= 6).
@ The gotos below keep the menu flow readable, but they are NO LONGER the only thing standing
@ between a page-toggle row and a free item: VAR_RESULT now stays PAGE-LOCAL and the page goes
@ in VAR_0x8005, so BattleNetVendorStoneFromChoice range-checks the row itself. (Previously the
@ script rebased page 2 with `addvar VAR_RESULT, 5` and the special saw an absolute index, where
@ rows 5 and 6 were valid sVendorStones[] entries.)
@ Both seven-row pages reach tile row 15, over the message box, so close the message first.
BattleNet_EventScript_VendorLoop::
	setvar VAR_0x8005, 0
	closemessage
	multichoice 0, 0, MULTI_BNET_VENDOR_STONE, FALSE
	goto_if_eq VAR_RESULT, 5, BattleNet_EventScript_VendorPage2
	goto_if_ge VAR_RESULT, 6, BattleNet_EventScript_VendorDone
	goto BattleNet_EventScript_VendorBuy

BattleNet_EventScript_VendorPage2::
	setvar VAR_0x8005, 1
	multichoice 0, 0, MULTI_BNET_VENDOR_STONE_2, FALSE
	goto_if_eq VAR_RESULT, 5, BattleNet_EventScript_VendorLoop
	goto_if_ge VAR_RESULT, 6, BattleNet_EventScript_VendorDone

BattleNet_EventScript_VendorBuy::
	special BattleNetVendorStoneFromChoice  @ index -> VAR_0x8008 item, VAR_0x8009 price, VAR_RESULT 1/0
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_VendorDone
	special GetBattleNetShardCount          @ -> VAR_RESULT total shards across the 4 colors
	goto_if_lt VAR_RESULT, VAR_0x8009, BattleNet_EventScript_VendorPoor
	checkitemspace VAR_0x8008, 1
	goto_if_eq VAR_RESULT, FALSE, BattleNet_EventScript_VendorBagFull
	special DeductBattleNetShards           @ removes VAR_0x8009 shards, greedy across colors
	giveitem VAR_0x8008
	msgbox BattleNet_Text_VendorAnother, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, BattleNet_EventScript_VendorLoop
BattleNet_EventScript_VendorDone::
	msgbox BattleNet_Text_VendorBye, MSGBOX_DEFAULT
	release
	end
BattleNet_EventScript_VendorPoor::
	msgbox BattleNet_Text_VendorPoor, MSGBOX_DEFAULT
	release
	end
BattleNet_EventScript_VendorBagFull::
	msgbox BattleNet_Text_VendorBagFull, MSGBOX_DEFAULT
	release
	end

@ ---------- BP clerk: 1 shard = 4 BP, pick the color ----------
BattleNet_EventScript_BpClerk::
	lock
	faceplayer
	msgbox BattleNet_Text_BpClerkIntro, MSGBOX_DEFAULT
BattleNet_EventScript_BpClerkLoop::
	multichoice 0, 0, MULTI_BNET_SHARD_COLOR, FALSE
	special BattleNetShardColorFromChoice   @ index -> VAR_0x8008 shard item, VAR_RESULT 1/0
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_BpClerkBye
	@ Check bag space BEFORE spending BP, the same order the stone vendor above uses.
	@ TryBuyBattleNetShard deducts immediately, so a failed giveitem would destroy the payment.
	checkitemspace VAR_0x8008, 1
	goto_if_eq VAR_RESULT, FALSE, BattleNet_EventScript_BpClerkBagFull
	special TryBuyBattleNetShard            @ battlePoints >= 4? deduct 4 -> VAR_RESULT 1, else 0
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_BpClerkPoor
	giveitem VAR_0x8008
	msgbox BattleNet_Text_BpClerkAnother, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, BattleNet_EventScript_BpClerkLoop
BattleNet_EventScript_BpClerkBye::
	msgbox BattleNet_Text_BpClerkBye, MSGBOX_DEFAULT
	release
	end
BattleNet_EventScript_BpClerkPoor::
	msgbox BattleNet_Text_BpClerkPoor, MSGBOX_DEFAULT
	release
	end

BattleNet_EventScript_BpClerkBagFull::
	msgbox BattleNet_Text_VendorBagFull, MSGBOX_DEFAULT
	release
	end

@ ---------- Records board ----------
BattleNet_EventScript_RecordsBoard::
	lockall
	special BufferBattleNetRecords          @ STR_VAR_1 = HARD wins, STR_VAR_2 = leaders beaten /39, STR_VAR_3 = signature items claimed /30
	msgbox BattleNet_Text_Records, MSGBOX_DEFAULT
	special BufferBattleNetStreak           @ STR_VAR_1 = best Tower Streak
	msgbox BattleNet_Text_Records2, MSGBOX_DEFAULT
	releaseall
	end

@ ---------- Streak attendant (P3): Tower Streak + the three ruleset rooms ----------
@ Sim battles only (Battle Tower type): full EXP (issue #15), no money/whiteout, party healed around every
@ round. Streak: up to 7 straight scaling battles vs random types; 1 BP per win paid at
@ the end, +BNET_STREAK_BONUS for a perfect run; best run sits on the records board.
@ Rooms: one battle under a party rule (checked by CheckBattleNetRuleParty), win = 2 BP.
BattleNet_EventScript_StreakAttendant::
	lock
	faceplayer
	msgbox BattleNet_Text_StreakIntro, MSGBOX_DEFAULT
BattleNet_EventScript_StreakMenu:
	multichoice 0, 0, MULTI_BNET_STREAK_MENU, FALSE
	switch VAR_RESULT
	case 0, BattleNet_EventScript_StreakRun
	case 1, BattleNet_EventScript_RoomLv50
	case 2, BattleNet_EventScript_RoomMonotype
	case 3, BattleNet_EventScript_RoomLc
BattleNet_EventScript_StreakBye::
	msgbox BattleNet_Text_StreakByeMsg, MSGBOX_DEFAULT
	release
	end

BattleNet_EventScript_StreakRun::
	msgbox BattleNet_Text_StreakConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleNet_EventScript_StreakMenu
	setvar VAR_TEMP_2, 0
BattleNet_EventScript_StreakLoop:
	special HealPlayerParty
	setvar VAR_0x8004, BNET_MODE_STREAK
	setvar VAR_0x8005, 0
	special DoBattleNetSimBattle
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_StreakCantStart
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, BattleNet_EventScript_StreakOver
	addvar VAR_TEMP_2, 1
	buffernumberstring 0, VAR_TEMP_2
	msgbox BattleNet_Text_StreakWinN, MSGBOX_DEFAULT
	goto_if_ne VAR_TEMP_2, BNET_STREAK_ROUNDS, BattleNet_EventScript_StreakLoop
BattleNet_EventScript_StreakOver:
	copyvar VAR_0x8005, VAR_TEMP_2
	special UpdateBattleNetStreak
	special AddBattleNetPoints              @ 1 BP per win (0 wins pays nothing)
	buffernumberstring 0, VAR_TEMP_2
	@ A perfect run keeps its own path: StreakCleared awards the bonus and does its own
	@ cap check, so it reports the cap without losing the "A PERFECT 7!" line.
	goto_if_eq VAR_TEMP_2, BNET_STREAK_ROUNDS, BattleNet_EventScript_StreakCleared
	@ Branch the 0-win run: "1 BP paid per win" after zero wins read as a payment.
	goto_if_eq VAR_TEMP_2, 0, BattleNet_EventScript_StreakNoWins
	@ Wins > 0 but AddBattleNetPoints applied 0: the 9999 cap ate the payout - say so.
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_StreakCapped
	msgbox BattleNet_Text_StreakEnded, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_StreakCapped:
	msgbox BattleNet_Text_StreakCapped, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_StreakNoWins:
	msgbox BattleNet_Text_StreakNoWins, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_StreakCleared:
	setvar VAR_0x8005, BNET_STREAK_BONUS
	special AddBattleNetPoints
	@ VAR_RESULT = bonus BP actually applied. Anything short of the full bonus means the
	@ 9999 cap ate part of it (or the wins payout was itself only partly applied), so the
	@ "7 BP plus a 5 BP bonus" line would be promising BP the player never received.
	goto_if_ne VAR_RESULT, BNET_STREAK_BONUS, BattleNet_EventScript_StreakPerfectCapped
	msgbox BattleNet_Text_StreakPerfect, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_StreakPerfectCapped:
	msgbox BattleNet_Text_StreakPerfectCapped, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_StreakCantStart:
	msgbox BattleNet_Text_StreakNoParty, MSGBOX_DEFAULT
	release
	end

BattleNet_EventScript_RoomLv50::
	setvar VAR_0x8004, BNET_MODE_LV50
	setvar VAR_0x8005, 0
	goto BattleNet_EventScript_RoomCommon
BattleNet_EventScript_RoomMonotype::
	call BattleNet_EventScript_PickType
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_StreakMenu
	setvar VAR_0x8004, BNET_MODE_MONOTYPE
	goto BattleNet_EventScript_RoomCommon
BattleNet_EventScript_RoomLc::
	setvar VAR_0x8004, BNET_MODE_LC
	setvar VAR_0x8005, 0
BattleNet_EventScript_RoomCommon:
	special CheckBattleNetRuleParty
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_RoomRuleFail
	special HealPlayerParty
	special DoBattleNetSimBattle
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_StreakCantStart
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, BattleNet_EventScript_RoomLost
	setvar VAR_0x8005, 2
	special AddBattleNetPoints
	@ VAR_RESULT = BP actually applied; 0 means the 9999 cap ate the award - say so.
	goto_if_eq VAR_RESULT, 0, BattleNet_EventScript_RoomWonCapped
	msgbox BattleNet_Text_RoomWon, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_RoomWonCapped:
	msgbox BattleNet_Text_RoomWonCapped, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_RoomLost:
	msgbox BattleNet_Text_RoomLost, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_RoomRuleFail:
	goto_if_eq VAR_0x8004, BNET_MODE_LV50, BattleNet_EventScript_RuleFailLv50
	goto_if_eq VAR_0x8004, BNET_MODE_MONOTYPE, BattleNet_EventScript_RuleFailMono
	msgbox BattleNet_Text_RuleLc, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_RuleFailLv50:
	msgbox BattleNet_Text_RuleLv50, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu
BattleNet_EventScript_RuleFailMono:
	msgbox BattleNet_Text_RuleMono, MSGBOX_DEFAULT
	goto BattleNet_EventScript_StreakMenu

@ ---------- Texts ----------
BattleNet_Text_DirectorIntro:
	.string "Welcome to the BATTLE NET!\p"
	.string "This floor's old link hardware now runs\n"
	.string "a battle simulation network.\p"
	.string "A Champion like you deserves a good\n"
	.string "start. Take these SHARDS!$"
BattleNet_Text_DirectorStoneOffer:
	.string "SHARDS alone don't win battles.\p"
	.string "Pick one item for your POKéMON\n"
	.string "to hold - on the house!$"
BattleNet_Text_DirectorDone:
	.string "Shards buy even more at our vendor.\n"
	.string "Leaders in rematches hand over their\l"
	.string "signature items - go collect them all!$"
BattleNet_Text_DirectorStoneLater:
	.string "Changed your mind? Come back anytime\n"
	.string "for your free item.$"
BattleNet_Text_DirectorBagFull:
	.string "Your BAG is full! Make room and\n"
	.string "come back for your free item.$"
BattleNet_Text_DirectorShardsBagFull:
	.string "Your BAG is full! Make room so\n"
	.string "I can hand you the SHARDS.$"
BattleNet_Text_DirectorRepeat:
	.string "How are the rematches going?\p"
	.string "Winning pays shards, and each\n"
	.string "leader's first win gives an item.$"
BattleNet_Text_VendorIntro:
	.string "Rare items for SHARDS - any color\n"
	.string "spends the same here.$"
BattleNet_Text_VendorPoor:
	.string "Not enough SHARDS, sorry.\p"
	.string "Rematches, the sim terminals,\n"
	.string "and cave corners all pay out.$"
BattleNet_Text_VendorBagFull:
	.string "No BAG space for it!$"
BattleNet_Text_VendorAnother:
	.string "Anything else?$"
BattleNet_Text_VendorBye:
	.string "Put it to good use!$"
BattleNet_Text_BpClerkIntro:
	.string "I exchange BATTLE POINTS for SHARDS.\n"
	.string "4 BP per SHARD, any color.$"
BattleNet_Text_BpClerkPoor:
	.string "You need at least 4 BP.$"
BattleNet_Text_BpClerkAnother:
	.string "Another SHARD?$"
BattleNet_Text_BpClerkBye:
	.string "Spend them well!$"
@ Denominators glossed: 39 = 24 leaders + 12 ELITE FOUR + 3 champions; 30 = 28 signature
@ items + the champion trio's pair. Opaque "/39" and "/30" read as noise.
BattleNet_Text_Records:
	.string "BATTLE NET RECORDS\p"
	.string "Leader rematch wins: {STR_VAR_1}\p"
	.string "Leaders, ELITE FOUR and champions\n"
	.string "bested: {STR_VAR_2}/39\p"
	.string "Signature items claimed:\n"
	.string "{STR_VAR_3}/30$"
BattleNet_Text_Records2:
	.string "Best TOWER STREAK: {STR_VAR_1}/7$"
BattleNet_Text_StreakIntro:
	.string "Welcome to the deep sims!\p"
	.string "TOWER STREAK chains up to 7 wins.\n"
	.string "The ruleset ROOMS demand a matching\l"
	.string "party and pay 2 BP a win.$"
BattleNet_Text_StreakByeMsg:
	.string "Come test your streak again!$"
BattleNet_Text_StreakConfirm:
	.string "TOWER STREAK: up to 7 sims in a row\n"
	.string "vs random types.\p"
	.string "1 BP per win, +5 BP for a perfect run.\n"
	.string "A loss ends the run. Begin?$"
BattleNet_Text_StreakWinN:
	.string "Win {STR_VAR_1} of 7!$"
BattleNet_Text_StreakEnded:
	.string "Run over - {STR_VAR_1} straight wins.\n"
	.string "1 BP paid per win.$"
BattleNet_Text_StreakNoWins:
	.string "Run over - no wins this time,\n"
	.string "so no BP. Try again!$"
BattleNet_Text_StreakCapped:
	.string "Run over - {STR_VAR_1} straight wins!\p"
	.string "…but your BP CASE is maxed out\n"
	.string "at 9,999. No BP added.$"
BattleNet_Text_RoomWonCapped:
	.string "RULESET CLEARED - you win!\p"
	.string "…but your BP CASE is maxed out\n"
	.string "at 9,999. No BP added.$"
BattleNet_Text_StreakPerfect:
	.string "A PERFECT 7!\p"
	.string "7 BP for the wins plus a 5 BP bonus.\n"
	.string "The records board will remember this.$"
BattleNet_Text_StreakPerfectCapped:
	.string "A PERFECT 7!\p"
	.string "…but your BP CASE is maxed out\n"
	.string "at 9,999, so BP was lost to the cap.\p"
	.string "The records board will remember this.$"
BattleNet_Text_StreakNoParty:
	.string "ERROR: no battle-ready POKéMON\n"
	.string "detected in your party.$"
BattleNet_Text_RoomWon:
	.string "RULESET CLEARED - you win!\n"
	.string "2 BATTLE POINTS awarded.$"
BattleNet_Text_RoomLost:
	.string "The room's champion sim holds.\n"
	.string "No BP this time.$"
BattleNet_Text_RuleLv50:
	.string "LV50 ROOM RULE:\n"
	.string "every party POKéMON must be Lv50\l"
	.string "or below.$"
BattleNet_Text_RuleMono:
	.string "MONOTYPE ROOM RULE:\n"
	.string "every party POKéMON must share the\l"
	.string "chosen type.$"
BattleNet_Text_RuleLc:
	.string "LITTLE CUP RULE:\n"
	.string "only Lv5 POKéMON that have not\l"
	.string "evolved but still can.$"
