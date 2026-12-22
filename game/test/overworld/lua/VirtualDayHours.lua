-- The game's day starts at 6:00 and its night at 22:00; no clock ever asks for the time.
--   1. A new day of play (second 0) shows 6:00; second 1200 shows 22:00 and night begins.
--   2. The bedroom clock of a new game only shows the time: it moves nothing and the story goes on.
--   3. The save window shows the weekday (screenshots).
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/VirtualDayHours.lua

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "VirtualDayHours")

local SET_CLOCK = 0x51
local ROOM, TOWN = { 1, 1 }, { 0, 9 }
local function flag(id) return F.r8(F.sb1() + S.SaveBlock1.flags + id // 8) & (1 << id % 8) ~= 0 end
local function free()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end
local function warp(map, x, y)
  local address = S.gStringVar4 + 960
  for i, value in ipairs({ 0x39, map[1], map[2], 255, x, 0, y, 0, 0x27, 0x02 }) do F.w8(address + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0); F.w8(S.sGlobalScriptContext + 1, 1); F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, address); F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(60)
  for i = 1, 2400 do
    if F.grp() == map[1] and F.mapn() == map[2] and free() then F.idle(20); return true end
    if i % 30 == 0 then F.press("B", 2) else F.idle(1) end
  end
  return false
end
-- Puts the play time at `second` of game day `day` (30 real minutes each).
local function playTime(day, second)
  local pt, total = F.sb2() + 14, day * 1800 + second
  F.w16(pt, total // 3600); F.w8(pt + 2, total // 60 % 60); F.w8(pt + 3, total % 60); F.w8(pt + 4, 0)
end
local function clock() return F.rs8(S.gLocalTime + S.Time.hours), F.rs8(S.gLocalTime + S.Time.minutes) end

F.run(function()
  F.check("boot", F.boot(nil, true))
  F.check("town", warp(TOWN, 10, 10))
  for _, c in ipairs({ { 0, 6, 0 }, { 300, 10, 0 }, { 1195, 21, 56 }, { 1200, 22, 0 }, { 1350, 0, 0 }, { 1795, 5, 56 } }) do
    playTime(3, c[1])
    F.check("town reloads", warp(TOWN, 10, 10))
    playTime(3, c[1]); F.idle(70)
    local h, m = clock()
    local late = (h * 60 + m - c[2] * 60 - c[3]) % 1440
    F.check(string.format("second %d of the day is %02d:%02d", c[1], c[2], c[3]), late <= 8,
      string.format("%02d:%02d", h, m))
    F.shot(string.format("town_%02d%02d", c[2], c[3]))
  end

  -- The weekday in the save window: two consecutive days, then a week later.
  for _, day in ipairs({ 1, 2, 8 }) do
    playTime(day, 600); F.idle(70)
    F.press("Start", 3); F.idle(90)
    F.check("save window opens", F.selectStartIcon(7)); F.press("A", 3)
    F.idle(120); F.shot("save_day_" .. day)
    for _ = 1, 12 do F.press("B", 2); F.idle(20); if free() then break end end
    F.check("save window closes", free())
  end

  -- The first look at the bedroom clock.
  playTime(4, 750)
  F.setFlag(SET_CLOCK, false); F.setFlag(0x2F8); F.setFlag(0x2F5)
  F.w16(F.sb1() + S.SaveBlock1.vars + 0x92 * 2, 4)   -- VAR_LITTLEROOT_INTRO_STATE
  F.w8(F.sb2() + 8, 0)   -- Brendan's room is the player's
  F.check("own bedroom", warp(ROOM, 5, 2))
  F.face("Up"); F.idle(10); F.press("A", 3); F.idle(40)
  local shown = false
  for _ = 1, 60 do
    if not F.ow() then
      F.idle(90)
      if not F.ow() and not shown then shown = true; F.shot("bedroom_clock") end
    end
    F.press("A", 2); F.idle(16)
    if shown and free() then break end
  end
  F.dismiss(20)
  F.check("the bedroom clock opens", shown)
  F.check("and counts as set", flag(SET_CLOCK))
  local total = F.r16(F.sb2() + 14) * 3600 + F.r8(F.sb2() + 16) * 60 + F.r8(F.sb2() + 17)
  F.check("without moving the play time", total >= 4 * 1800 + 750 and total < 4 * 1800 + 900, "seconds=" .. total)
  F.finish()
end)
