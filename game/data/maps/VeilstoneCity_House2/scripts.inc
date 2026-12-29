VeilstoneCity_House2_MapScripts::
	.byte 0

VeilstoneCity_House2_Text_PtNpc1:
	.string "That building with no windows\n"
	.string "on our side keeps me awake.\p"
	.string "It isn't the noise. It's that I\n"
	.string "asked what they do there, and\l"
	.string "three people gave me three answers.$"

VeilstoneCity_House2_Text_PtNpc2_0:
	.string "They use more electricity than\n"
	.string "the rest of the city put together,\l"
	.string "and they always pay on time.\p"
	.string "Everybody in the neighborhood\n"
	.string "says that's a good sign.\l"
	.string "I used to say it too.$"

VeilstoneCity_House2_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox VeilstoneCity_House2_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_House2_EventScript_SNPorygon::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_RECEIVED_PORYGON, VeilstoneCity_House2_EventScript_SNPorygonDone
	goto_if_unset FLAG_SINNOH_CHAMPION, VeilstoneCity_House2_EventScript_SNPorygonDone
	msgbox VeilstoneCity_House2_Text_SNPory1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VeilstoneCity_House2_EventScript_SNPorygonEnd
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VeilstoneCity_House2_EventScript_SNPorygonFull
	givemon SPECIES_PORYGON, 25
	playfanfare MUS_OBTAIN_ITEM
	message VeilstoneCity_House2_Text_SNPory2
	waitmessage
	waitfanfare
	setflag FLAG_SINNOH_RECEIVED_PORYGON
	msgbox VeilstoneCity_House2_Text_SNPory3, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_House2_EventScript_SNPorygonFull:
	msgbox VeilstoneCity_House2_Text_SNPoryFull, MSGBOX_DEFAULT
VeilstoneCity_House2_EventScript_SNPorygonEnd:
	release
	end

VeilstoneCity_House2_EventScript_SNPorygonDone:
	msgbox VeilstoneCity_House2_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end
VeilstoneCity_House2_Text_SNPory1:
	.string "You’re a Trainer, aren’t you?\p"
	.string "You see, there’s this POKéMON I’d like\n"
	.string "someone to look after.\p"
	.string "It’s a POKéMON called PORYGON. Can you\n"
	.string "take it off my hands?$"

VeilstoneCity_House2_Text_SNPory2:
	.string "{PLAYER} accepted the PORYGON!$"

VeilstoneCity_House2_Text_SNPory3:
	.string "Thank you! Porygon will be happier\n"
	.string "with you than hiding under my table.\p"
	.string "It came in one night, frightened,\n"
	.string "with a warehouse label stuck on its\l"
	.string "back. I never took it back there.$"

VeilstoneCity_House2_Text_SNPoryFull:
	.string "Thanks!\p"
	.string "…But, oops, you already have a whole\n"
	.string "team of POKéMON with you.\p"
	.string "If you want this PORYGON, you’d better\n"
	.string "put one in a PC Box first.$"
