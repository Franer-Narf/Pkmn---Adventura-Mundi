Twinleaf_Town_RivalsHouse_F1_MapScripts::
	.byte 0

@ BARRY's mother.
Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_lt VAR_SINNOH_STORY, 17, Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S0
	goto_if_unset FLAG_SINNOH_BADGE_1, Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S2
	msgbox Twinleaf_Town_RivalsHouse_F1_Text_SNTookOff, MSGBOX_DEFAULT
	release
	end
Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S0:
	msgbox Twinleaf_Town_RivalsHouse_F1_Text_SNLooking, MSGBOX_DEFAULT
	release
	end
Twinleaf_Town_RivalsHouse_F1_EventScript_PtNpc1_S2:
	msgbox Twinleaf_Town_RivalsHouse_F1_Text_SNFriends, MSGBOX_DEFAULT
	release
	end

Twinleaf_Town_RivalsHouse_F1_Text_SNLooking:
	.string "Barry's mother: So you're the\n"
	.string "one with the card. He told me the\l"
	.string "whole story in eleven seconds.\p"
	.string "Then I asked if he'd said thank you,\n"
	.string "and that took him longer.$"

Twinleaf_Town_RivalsHouse_F1_Text_SNFriends:
	.string "Barry's mother: He's left for Oreburgh\n"
	.string "City. He says he's going to win eight\l"
	.string "Badges without using his surname.\p"
	.string "I didn't tell him that nobody\n"
	.string "had asked him to use it.$"

Twinleaf_Town_RivalsHouse_F1_Text_SNTookOff:
	.string "Barry's mother: Palmer calls me to\n"
	.string "ask how his son is, and my son calls\l"
	.string "me to ask what his father says.\p"
	.string "One of these days I'll hang up\n"
	.string "on both and they'll have to talk.$"
