Route228_House2_MapScripts::
	.byte 0

Route228_House2_Text_PtNpc1_0:
	.string "That Badge… It's from the\n"
	.string "Sunyshore Gym, isn't it?\p"
	.string "Would you listen to an\n"
	.string "old man for a moment?$"

Route228_House2_Text_PtNpc1_1:
	.string "My grandson grew up in that city,\n"
	.string "by the sea.\p"
	.string "His parents expected so\n"
	.string "much of him that he ended up\l"
	.string "talking only to his machines.\p"
	.string "I saw it, and I thought that it\n"
	.string "wasn't my place to say anything.\p"
	.string "I still wonder what would have\n"
	.string "happened if I'd knocked on his door.\p"
	.string "If you know someone like that,\n"
	.string "don't wait until you're sure. Knock.$"

Route228_House2_Text_PtNpc1_2:
	.string "That's all right. It has waited many\n"
	.string "years. It can wait a little longer.$"

Route228_House2_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox Route228_House2_Text_PtNpc1_0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route228_House2_EventScript_PtNpc1_ShouldntBurdenYou
	goto_if_eq VAR_RESULT, NO, Route228_House2_EventScript_PtNpc1_PayMeNoHeed
	release
	end

Route228_House2_EventScript_PtNpc1_ShouldntBurdenYou:
	msgbox Route228_House2_Text_PtNpc1_1, MSGBOX_DEFAULT
	goto Route228_House2_EventScript_PtNpc1_GentlemanEnd
	release
	end

Route228_House2_EventScript_PtNpc1_PayMeNoHeed:
	msgbox Route228_House2_Text_PtNpc1_2, MSGBOX_DEFAULT
	goto Route228_House2_EventScript_PtNpc1_GentlemanEnd
	release
	end

Route228_House2_EventScript_PtNpc1_GentlemanEnd:
	release
	end

Route228_House2_EventScript_PtSign1::
	msgbox Route228_House2_Text_PtSign1, MSGBOX_SIGN
	end

Route228_House2_Text_PtSign1:
	.string "There are many old and\n"
	.string "difficult-looking books here.\p"
	.string "“Mind and Matter” “The Presence of\n"
	.string "Spirit”…$"

Route228_House2_EventScript_PtSign2::
	msgbox Route228_House2_Text_PtSign2, MSGBOX_SIGN
	end

Route228_House2_Text_PtSign2:
	.string "There are many old and\n"
	.string "difficult-looking books here.\p"
	.string "“Machines and Their Construction”\n"
	.string "“The Mechanism of Perfection”…$"

Route228_House2_EventScript_PtSign3::
	msgbox Route228_House2_Text_PtSign3, MSGBOX_SIGN
	end

Route228_House2_Text_PtSign3:
	.string "There are many old and\n"
	.string "difficult-looking books here.\p"
	.string "“Seas and Tides” “How\n"
	.string "to Read a Star Chart”…$"

Route228_House2_EventScript_PtSign4::
	msgbox Route228_House2_Text_PtSign4, MSGBOX_SIGN
	end

Route228_House2_Text_PtSign4:
	.string "There are many old and\n"
	.string "difficult-looking books here.\p"
	.string "“Clouds and Winds”\n"
	.string "“A Guide to Storms”…$"
