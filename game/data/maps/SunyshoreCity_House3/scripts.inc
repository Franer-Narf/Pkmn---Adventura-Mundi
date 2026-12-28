SunyshoreCity_House3_MapScripts::
	.byte 0

SunyshoreCity_House3_Text_PtNpc1_0:
	.string "Have you heard about the old tunnels?\p"
	.string "The miners used to reach different\n"
	.string "places from each entrance.\p"
	.string "I keep my old Explorer\n"
	.string "Kit as a souvenir.$"

SunyshoreCity_House3_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc2_0:
	.string "Miners used to find\n"
	.string "Spheres underground.\p"
	.string "They traded them for\n"
	.string "all sorts of goods.$"

SunyshoreCity_House3_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc3_0:
	.string "Some of the traps underground\n"
	.string "were so sensitive that even a\p"
	.string "whisper could set them off!$"

SunyshoreCity_House3_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc4_0:
	.string "The Underground Man in Eterna and\n"
	.string "Byron of Canalave are related.\p"
	.string "Add Byron’s son Roark, and you have a\n"
	.string "trio of dedicated diggers.$"

SunyshoreCity_House3_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc5_0:
	.string "If you bury Spheres, they grow a little\n"
	.string "every day.\p"
	.string "They’re really weird that way.\p"
	.string "Oh, right! I’d better dig mine up! I\n"
	.string "forgot I had some buried!$"

SunyshoreCity_House3_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc6_0:
	.string "My friends used to collect Flags\n"
	.string "to improve their Secret Bases.\p"
	.string "We had to hide our own bases and\n"
	.string "find the ones that belonged to\p"
	.string "our friends.$"

SunyshoreCity_House3_EventScript_PtNpc6::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc6_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_House3_Text_PtNpc7_0:
	.string "Digging used to be fun. Now\n"
	.string "those tunnels are closed.$"

SunyshoreCity_House3_EventScript_PtNpc7::
	lock
	faceplayer
	msgbox SunyshoreCity_House3_Text_PtNpc7_0, MSGBOX_DEFAULT
	release
	end
