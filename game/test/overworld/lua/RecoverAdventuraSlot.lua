-- A newer torn slot must recover the previous intact Adventura Mundi slot.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "RecoverAdventuraSlot")

F.run(function()
  local expectedGroup = tonumber(os.getenv("PW_EXPECT_GROUP") or "39")
  if not F.check("Continue loads own intact slot", F.boot(expectedGroup)) then F.finish(); return end
  F.check("no version refusal", F.r8(S.gSaveVersionRefusal) == 0)
  local sb2 = F.sb2()
  F.check("recovered version 16", F.r8(sb2 + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION)
  local marker = ""
  for i = 0, 3 do marker = marker .. string.char(F.r8(sb2 + 0xF2C + i)) end
  F.check("recovered AMND", marker == "AMND", marker)
  F.finish()
end)
