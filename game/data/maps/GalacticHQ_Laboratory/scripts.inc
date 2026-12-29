GalacticHQ_Laboratory_MapScripts::
	.byte 0

GalacticHQ_Laboratory_Text_PtNpc1_0:
	.string "We were told that it was\n"
	.string "to find lost Pokémon.\l"
	.string "And it works. It finds them all.\p"
	.string "It never occurred to us\n"
	.string "to ask how many were lost.$"

GalacticHQ_Laboratory_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GalacticHQ_Laboratory_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_Laboratory_Text_PtNpc2_0:
	.string "I recorded the sound at the lake,\n"
	.string "one morning. It was the most\l"
	.string "beautiful thing I'd ever recorded.\p"
	.string "Now I can't listen to it.$"

GalacticHQ_Laboratory_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox GalacticHQ_Laboratory_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_Laboratory_EventScript_PtSign1::
	msgbox GalacticHQ_Laboratory_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign1:
	.string "An empty tank. The label says:\n"
	.string "“Wooper, Great Marsh, two days.”$"

GalacticHQ_Laboratory_EventScript_PtSign2::
	msgbox GalacticHQ_Laboratory_Text_PtSign2, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign2:
	.string "An empty tank. The label says:\n"
	.string "“Croagunk, Great Marsh, one day.”$"

GalacticHQ_Laboratory_EventScript_PtSign3::
	msgbox GalacticHQ_Laboratory_Text_PtSign3, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign3:
	.string "An empty tank. The label says:\n"
	.string "“Buneary, Eterna City. Returned.”\p"
	.string "Someone has drawn a smile beside it.$"

GalacticHQ_Laboratory_EventScript_PtSign4::
	msgbox GalacticHQ_Laboratory_Text_PtSign4, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign4:
	.string "An empty tank. The label says:\n"
	.string "“Piplup, Lake Acuity. Won't eat.”$"

GalacticHQ_Laboratory_EventScript_PtSign5::
	msgbox GalacticHQ_Laboratory_Text_PtSign5, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign5:
	.string "An empty tank. The label says:\n"
	.string "“Chimchar, Lake Valor.\l"
	.string "Asks for company.”$"

GalacticHQ_Laboratory_EventScript_PtSign6::
	msgbox GalacticHQ_Laboratory_Text_PtSign6, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign6:
	.string "An empty tank. The label says:\n"
	.string "“Turtwig, Lake Verity.\l"
	.string "Sleeps by the window.”$"

GalacticHQ_Laboratory_EventScript_PtSign7::
	msgbox GalacticHQ_Laboratory_Text_PtSign7, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign7:
	.string "A clean tank with no label.\n"
	.string "It hasn't been used yet.$"

GalacticHQ_Laboratory_EventScript_PtSign8::
	msgbox GalacticHQ_Laboratory_Text_PtSign8, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign8:
	.string "A clean tank with no label.\n"
	.string "It hasn't been used yet.$"

GalacticHQ_Laboratory_EventScript_PtSign9::
	msgbox GalacticHQ_Laboratory_Text_PtSign9, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign9:
	.string "A clean tank.\n"
	.string "In the dust on the glass,\l"
	.string "someone has written: “What for?”$"

GalacticHQ_Laboratory_EventScript_PtSign10::
	msgbox GalacticHQ_Laboratory_Text_PtSign10, MSGBOX_SIGN
	end

GalacticHQ_Laboratory_Text_PtSign10:
	.string "A clean tank with no label.\n"
	.string "It hasn't been used yet.$"
