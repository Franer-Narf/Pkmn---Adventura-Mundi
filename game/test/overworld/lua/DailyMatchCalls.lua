-- Rematch trainers phone at most twice per game day (30 minutes of play), and some days not at all.
-- With 22 numbers registered, it walks through 14 whole days in jumps of play time and counts the
-- calls of each one. Saving or changing maps cannot bring a call back.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/DailyMatchCalls.lua

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "DailyMatchCalls")

local DAYS, JUMPS = 14, 20
local ROUTE = { 0, 3, 27, 20 }
local function free()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end
local function warp(g, m, x, y)
  local address = S.gStringVar4 + 960
  for i, value in ipairs({ 0x39, g, m, 255, x, 0, y, 0, 0x27, 0x02 }) do F.w8(address + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0); F.w8(S.sGlobalScriptContext + 1, 1); F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, address); F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(60)
  for i = 1, 2400 do
    if F.grp() == g and F.mapn() == m and free() then F.idle(20); return true end
    if i % 30 == 0 then F.press("B", 2) else F.idle(1) end
  end
  return false
end
local function playTime(second)
  local pt = F.sb2() + 14
  F.w16(pt, second // 3600); F.w8(pt + 2, second // 60 % 60); F.w8(pt + 3, second % 60); F.w8(pt + 4, 0)
end

F.run(function()
  F.check("boot", F.boot(nil, true))
  F.check("walk area", warp(table.unpack(ROUTE)))
  for _, id in ipairs({ 0x94A, 0x12F, 0x130, 0x862 }) do F.setFlag(id) end
  for i = 0, 64, 3 do F.setFlag(0x15C + i) end   -- 22 registered trainers

  local direction, calls = "Left", {}
  -- Walks `count` steps and answers whatever phone call comes up. Returns how many came.
  local function walk(count)
    local rang, steps, frames, lx, ly = 0, 0, 0, F.pos()
    while steps < count and frames < 2000 do
      if not free() then
        local call = false
        for _ = 1, 900 do
          call = call or F.taskLive(S.ExecuteMatchCall)
          if free() then break end
          F.press("A", 2); F.idle(4)
        end
        if call then rang = rang + 1; if rang == 1 then F.L("  call after " .. steps .. " steps") end end
      end
      joypad.set({ [direction] = true }); emu.frameadvance(); frames = frames + 1
      if frames % 64 == 0 then direction = direction == "Left" and "Right" or "Left" end
      local x, y = F.pos()
      if x ~= lx or y ~= ly then steps, lx, ly = steps + 1, x, y end
    end
    return rang
  end

  local total, silent, most = 0, 0, 0
  for day = 2, DAYS + 1 do
    calls[day] = 0
    for jump = 0, JUMPS - 1 do
      playTime(day * 1800 + jump * (1800 // JUMPS))
      calls[day] = calls[day] + walk(12)
    end
    F.L(string.format("day %d: %d calls", day, calls[day]))
    total, most = total + calls[day], math.max(most, calls[day])
    if calls[day] == 0 then silent = silent + 1 end
  end
  F.check("never more than two calls in a day", most <= 2, "most=" .. most)
  F.check("the phone still rings", total >= DAYS // 3, "total=" .. total)
  F.check("the days differ", silent > 0 and most > 0, "silent days=" .. silent)

  -- Same second again after a map change: today's calls are over.
  playTime((DAYS + 1) * 1800 + 1700)
  walk(12)
  F.check("map change", warp(table.unpack(ROUTE)))
  F.check("a finished call does not repeat", walk(40) == 0)
  F.finish()
end)
