-- The Start menu must not open a party screen for an empty party: the summary of the empty slot froze
-- on its first page change (AdvanceMonIndex takes a modulo by maxMonIndex + 1, which is 0 there).
-- Crossing the hub used to box the party and leave FLAG_SYS_POKEMON_GET set, which showed it.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/EmptyPartyMenu.lua <rom>

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "EmptyPartyMenu")

local USM_ICO_PARTY = 1
local FLAG_SYS_POKEMON_GET = 0x948

local function tap(k) F.press(k, 2); F.idle(12) end

local function flagGet(n)
  return (F.r8(F.sb1() + S.SaveBlock1.flags + n // 8) >> (n % 8)) & 1 == 1
end

F.run(function()
  if not F.boot(100) then F.check("boot to the hub", false); F.finish(); return end
  -- No route of the game leaves a player empty-handed any more (the team is global), so the state is
  -- set by hand: Pokemon received, nobody in the party.
  F.setFlag(FLAG_SYS_POKEMON_GET)
  F.check("Pokemon received and an empty party", flagGet(FLAG_SYS_POKEMON_GET) and F.r8(S.gPartiesCount) == 0,
    "count=" .. F.r8(S.gPartiesCount))
  F.shot("arrived_empty")

  F.press("Start", 2); F.idle(60)
  local offered = F.selectStartIcon(USM_ICO_PARTY)
  F.shot("start_menu")
  F.check("the Start menu offers no party screen for an empty party", not offered)
  if offered then
    -- What a player can then do: open the slot, view its summary, change page, change Pokemon.
    tap("A"); F.idle(90)
    tap("A"); F.idle(30)
    tap("A"); F.idle(120)
    F.shot("empty_summary")
    tap("Right"); F.idle(40)
    tap("Down"); F.idle(40)
  end
  for _ = 1, 30 do tap("B"); F.idle(20) end
  local back = false
  for _ = 1, 40 do
    if F.ow() and F.ensureFree() then back = true; break end
    tap("B"); F.idle(20)
  end
  F.check("the player is back on a walkable field", back, string.format("cb2=%08X", F.cb2()))
  F.check("no crash screen", not F.reportCrash("empty_party"))

  F.dbg(); F.sel(3); F.sel(1); F.idle(20)
  F.spin(0, 0, 4); F.idle(20); F.spin(0, 0, 5); F.idle(60); F.bOut(4)
  F.ensureFree()
  F.press("Start", 2); F.idle(60)
  F.check("the party screen returns with the first Pokemon",
    F.r8(S.gPartiesCount) == 1 and F.selectStartIcon(USM_ICO_PARTY), "count=" .. F.r8(S.gPartiesCount))
  F.shot("start_menu_with_party")
  for _ = 1, 4 do tap("B") end
  F.finish()
end)
