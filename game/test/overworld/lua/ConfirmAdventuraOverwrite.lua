-- Disposable incompatible flash only: verify the extra overwrite prompt before any write.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "ConfirmAdventuraOverwrite")
local confirm = os.getenv("PW_CONFIRM_OVERWRITE") == "1"

F.run(function()
  if not F.check("new game from incompatible fixture", F.boot()) then F.finish(); return end
  F.check("refusal stays recorded", F.r8(S.gSaveVersionRefusal) ~= 0)
  F.check("new game has a different file", F.r8(S.gDifferentSaveFile) ~= 0)
  F.tap("Start")
  if not F.check("Save icon available", F.selectStartIcon(7)) then F.finish(); return end
  F.tap("A")
  F.tap("A") -- display the initial save Yes/No menu
  F.idle(240)
  F.check("opening Save did not overwrite", F.r8(S.gDifferentSaveFile) ~= 0)
  -- The first A accepts saving. The original warning then spans four text pages;
  -- the sixth A only displays its final Yes/No menu, defaulting to No.
  for _ = 1, 6 do F.tap("A"); F.idle(240) end
  F.shot("overwrite_confirmation_default_no")
  F.check("warning and confirmation did not overwrite", F.r8(S.gDifferentSaveFile) ~= 0)
  if confirm then
    F.tap("Up") -- overwrite menu defaults to No
    F.tap("A") -- explicit overwrite confirmation
    F.idle(600)
    F.check("explicit overwrite completed", F.r8(S.gDifferentSaveFile) == 0)
  else
    F.tap("B") -- cancel overwrite
    F.idle(120)
    F.check("cancellation retains old file", F.r8(S.gDifferentSaveFile) ~= 0)
  end
  F.finish()
end)
