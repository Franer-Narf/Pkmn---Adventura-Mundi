-- Subtask 9.5: disposable chalet and garden saves for the integrated Phase 9 regression.
--
-- The 6.9 residential save the Phase 7 garden suites were written against lives only in an
-- earlier workstation cache. This suite rebuilds the two starting points they need from the
-- versioned own-v16-story fixture:
--   PW_FIXTURE=chalet  the player stands on the chalet ground floor at (2,8) and owns the island
--   PW_FIXTURE=garden  the same save after walking through the north door into the garden
--   PW_FIXTURE=hub     the player stands in the World Transit hub (7,8) with the debug party
-- Instrumented: the island and chalet ownership flags and FLAG_SYS_POKEMON_GET are written directly and one script warp
-- places the player in the chalet. The garden door, the walk and the Save menu use real inputs.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "Phase9Fixtures")
local B = require("bank_pc_lib")(F, S)

local MODE = os.getenv("PW_FIXTURE") or "chalet"
local FLAG_ISLAND_OWNED, FLAG_ISLAND_CHALET = 0xDD8, 0xDD9
-- The own-v16-story save predates the first Pokemon, so its Start menu has no POKEMON entry.
-- The garden suites build their teams in memory and open that entry, so the fixture sets it.
local FLAG_SYS_POKEMON_GET = 0x948
local group, ground, garden = 101, 1, 3

local function setFlag(id)
  local a = F.sb1() + S.SaveBlock1.flags + (id >> 3)
  F.w8(a, F.r8(a) | (1 << (id & 7)))
end
local function at(map, x, y)
  local px, py = F.pos()
  return F.grp() == group and F.mapn() == map and B.unlocked() and (not x or (x == px and y == py))
end
local function save()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  B.tap("Start", 55)
  if not F.selectStartIcon(7) then return false end
  return B.await(function() return F.r16(S.gSaveAttemptStatus) == 1 end, "A", 1250)
end

F.run(function()
  if not F.check("own v16 save boots through Continue", F.boot(nil, true)) then return F.finish() end
  if MODE == "hub" then
    F.L("  instrumented: POKEMON menu flag, debug menu party, script warp to the hub")
    setFlag(FLAG_SYS_POKEMON_GET)
    F.dbg(); F.idle(60)
    for _ = 1, 2 do F.press("Down", 3); F.idle(16) end
    F.press("A", 3); F.idle(60)
    for _ = 1, 9 do F.press("Down", 3); F.idle(16) end
    F.press("A", 3); F.idle(180)
    for _ = 1, 10 do if B.unlocked() then break end F.press("B", 3); F.idle(30) end
    F.check("debug party present", F.r8(S.gPartiesCount) >= 1, "party=" .. F.r8(S.gPartiesCount))
    F.check("warps into the hub", B.warp(100, 0, 7, 8) and B.await(function()
      return B.unlocked() and F.grp() == 100 and F.mapn() == 0 end, nil, 900))
    for _ = 1, 40 do if B.unlocked() then break end F.press("B", 3); F.idle(30) end
    F.shot("fixture_hub")
    F.check("the Save menu writes the fixture", save())
    F.idle(180)
    return F.finish()
  end
  F.L("  instrumented: island, chalet and POKEMON menu flags, script warp to the chalet ground floor")
  setFlag(FLAG_ISLAND_OWNED); setFlag(FLAG_ISLAND_CHALET); setFlag(FLAG_SYS_POKEMON_GET)
  F.check("warps onto the chalet ground floor at (2,8)",
    B.warp(group, ground, 2, 8) and B.await(function() return at(ground, 2, 8) end, nil, 900))
  if MODE == "garden" then
    F.check("walks through the north door into the garden",
      F.route({{6, 8}, {6, 2}}, "garden-door") and (function()
        F.press("Up", 18)
        return B.await(function() return at(garden, 10, 4) end, nil, 900)
      end)())
    F.check("the garden marker is initialised", F.r32(F.sb1() + S.SaveBlock1.privateGardenMarker) ~= 0,
      string.format("marker=%08X", F.r32(F.sb1() + S.SaveBlock1.privateGardenMarker)))
  end
  F.shot("fixture_" .. MODE)
  F.check("the Save menu writes the fixture", save())
  F.idle(180)
  F.finish()
end)
