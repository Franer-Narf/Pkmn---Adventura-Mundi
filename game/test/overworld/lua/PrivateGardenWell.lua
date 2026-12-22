-- The garden well: a rare Berry on some days, one at most, the same one after a reload.
-- Instrumented: ownership flags, clock and arrival warps. The well uses field input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateGardenWell")
local B = require("bank_pc_lib")(F, S)

local FIRST_BERRY, LAST_BERRY = 567, 580
local WELL_DAY = 0x40BB
local DAYS = 16

local function wellDay() return F.r16(F.sb1() + S.SaveBlock1.vars + (WELL_DAY - 0x4000) * 2) end

-- Units of every rare Berry in the Bag. Quantities are stored against the save's encryption key.
local function berries()
  local held, total = {}, 0
  local key = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  for id = FIRST_BERRY, LAST_BERRY do held[id] = 0 end
  for pocket = 0, 4 do
    local slots = F.r32(S.gBagPockets + pocket * S.BagPocket.stride)
    for slot = 0, F.pocketCap(pocket) - 1 do
      local id = F.r16(slots + slot * 4)
      if held[id] then
        held[id] = F.r16(slots + slot * 4 + 2) ~ key
        total = total + held[id]
      end
    end
  end
  return held, total
end

-- Looks into the well and returns the Berry obtained, or 0, and the units gained.
local function look()
  local before, count = berries()
  F.face("Up"); F.press("A", 2)
  if not B.await(function() return not B.unlocked() end, nil, 90) then return nil end
  F.idle(100); F.shot("well")
  if not B.await(B.unlocked, "A", 2400) then return nil end
  local after, now = berries()
  for id = FIRST_BERRY, LAST_BERRY do
    if after[id] ~= before[id] then return id, now - count end
  end
  return 0, now - count
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  F.setFlag(0xA4A); F.setFlag(0xDD8); F.setFlag(0xDD9)
  local found, empty, kinds, single, again = 0, 0, {}, true, true
  for day = 5, 4 + DAYS do
    F.setLocalTime(10, 0, day)
    if not F.check("reaches the well on day " .. day, B.warp(101, 3, day % 2 == 0 and 22 or 23, 7)) then return F.finish() end
    local id, gained = look()
    if not id then F.check("the well answers", false); return F.finish() end
    F.L(string.format("  day %d: item %d x%d, well day %d", day, id, gained, wellDay()))
    if id ~= 0 then
      found = found + 1; kinds[id] = true
      F.check("the well is empty until tomorrow", wellDay() == day)
      single = single and gained == 1
      again = again and look() == 0
    else
      empty = empty + 1
    end
  end
  local n = 0
  for _ in pairs(kinds) do n = n + 1 end
  F.check("some days have a Berry and some do not", found >= 3 and empty >= 3, found .. "/" .. empty)
  F.check("different Berries fall in", n >= 3, n .. " kinds")
  F.check("one Berry each time", single)
  F.check("a second look the same day finds only water", again)

  -- The same day gives the same Berry after a reload.
  local day = 40
  local first
  repeat
    day = day + 1
    F.setLocalTime(10, 0, day)
    B.warp(101, 3, 22, 7)
    if not F.check("saves beside the well", B.saveContinue()) then return F.finish() end
    first = look()
  until first ~= 0 or day > 60
  client.reboot_core(); F.idle(245)
  F.check("continues without the Berry", F.boot(nil, true) and wellDay() ~= day)
  F.check("the reload finds the same Berry", look() == first, tostring(first))
  F.check("a save keeps the well empty", B.saveContinue() and look() == 0)
  F.finish()
end)
