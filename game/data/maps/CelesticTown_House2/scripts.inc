CelesticTown_House2_MapScripts::
	.byte 0

CelesticTown_House2_Text_PtNpc1_0:
	.string "…$"

CelesticTown_House2_Text_PtNpc1_1:
	.string "…$"

CelesticTown_House2_Text_PtNpc1_2:
	.string "…$"

CelesticTown_House2_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox CelesticTown_House2_Text_PtNpc1_0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CelesticTown_House2_EventScript_PtNpc1_YouWouldnt
	msgbox CelesticTown_House2_Text_PtNpc1_1, MSGBOX_DEFAULT
	goto CelesticTown_House2_EventScript_PtNpc1_ExpertMEnd
	release
	end

CelesticTown_House2_EventScript_PtNpc1_YouWouldnt:
	msgbox CelesticTown_House2_Text_PtNpc1_2, MSGBOX_DEFAULT
	goto CelesticTown_House2_EventScript_PtNpc1_ExpertMEnd
	release
	end

CelesticTown_House2_EventScript_PtNpc1_ExpertMEnd:
	release
	end

CelesticTown_House2_Text_PtNpc2:
	.string "…$"

CelesticTown_House2_EventScript_PtNpc2::
	msgbox CelesticTown_House2_Text_PtNpc2, MSGBOX_NPC
	end

CelesticTown_House2_Text_PtNpc3_0:
	.string "…$"

CelesticTown_House2_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox CelesticTown_House2_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end
