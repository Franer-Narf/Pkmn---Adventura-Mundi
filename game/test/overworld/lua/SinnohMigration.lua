-- Load a disposable copy of an Adventura v16 save. Fill both slots using
-- the ordinary save menu, then inspect the flash with VerifySinnohMigration.py.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = dofile(os.getenv("PW_SYMBOLS") or here .. "symbols.lua")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohMigration")
local B = require("bank_pc_lib")(F, S)
local function emptyProgress()
  if S.SAVE_FORMAT_VERSION == 16 then return true end
  -- Balance word and migrated TM pocket are not regional progress.
  for i = 4, 411 do
    if F.r8(F.sb1() + 14752 + i) ~= 0 then return false end
  end
  return true
end
F.run(function()
  if not F.check("Continue loads the old party", F.boot(nil, true) and F.r8(S.gPartiesCount) == 6) then
    return F.finish()
  end
  F.check("no Sinnoh progress on load", emptyProgress())
  for slot = 1, 2 do
    local previous = F.r32(S.gSaveCounter)
    if not F.check("Save, reboot and Continue " .. slot, B.saveContinue()) then return F.finish() end
    F.check("new generation in v" .. S.SAVE_FORMAT_VERSION, F.r32(S.gSaveCounter) == previous + 1
      and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION)
    F.check("no Sinnoh progress after reload", emptyProgress())
  end
  F.finish()
end)
