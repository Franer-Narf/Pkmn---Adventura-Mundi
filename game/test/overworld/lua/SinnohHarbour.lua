-- The ships of FIGHT AREA are made of 15 pieces each. With only 64 entries of OAM in the field they
-- left out the characters and the follower for a few frames, on the way from the pier to ROUTE 225.
-- Walks past them and checks that every character inside the screen is really being drawn.
local here = debug.getinfo(1, "S").source:match("^@?(.*)/[^/]*$") or "."
package.path = here .. "/?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "SinnohHarbour")
local X = require("sinnoh_field")(F, S)
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)

local OBJ, SPR, OAM = S.gObjectEvents, S.gSprites, 0x07000000
local missing, worst, most = {}, 0, 0

local function look()
  local seen, used = {}, 0
  for i = 0, 127 do
    local a0, a1, a2 = F.r16(OAM + i * 8), F.r16(OAM + i * 8 + 2), F.r16(OAM + i * 8 + 4)
    if not (a0 & 0xFF == 160 and a1 & 0x1FF == 304) and a0 & 0x300 ~= 0x200 then
      used = used + 1
      seen[a2 & 0x3FF] = true
    end
  end
  most = math.max(most, used)
  local px, py = F.pos()
  for i = 0, 15 do
    local obj = OBJ + i * 0x24
    local x, y = F.r16(obj + 0x10) - 7, F.r16(obj + 0x12) - 7
    if F.r8(obj) & 1 ~= 0 and math.abs(x - px) <= 6 and math.abs(y - py) <= 3 then
      local spr = SPR + F.r8(obj + 0x23) * 68
      local tile, drawn = F.r16(spr + 4) & 0x3FF, false
      for t = tile, tile + 7 do drawn = drawn or seen[t] end
      if F.r8(spr + 0x3E) & 5 == 1 and F.r8(obj + 1) & 0x20 == 0 and not drawn then
        missing[i] = (missing[i] or 0) + 1
        if missing[i] == 2 then F.shot("missing") end
        worst = math.max(worst, missing[i])
      else
        missing[i] = 0
      end
    end
  end
end

local function to(x, y)
  for _ = 1, 60 do
    local px, py = F.pos()
    if px == x and py == y then return true end
    local key = px < x and "Right" or px > x and "Left" or py < y and "Down" or "Up"
    for _ = 1, 20 do
      joypad.set({ [key] = true, B = true }); emu.frameadvance(); look()
      local a, b = F.pos()
      if a ~= px or b ~= py then break end
    end
  end
  return false
end

F.run(function()
  if not X.boot() then return F.finish() end
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, 4); F.w32(S.gCurrentRegion, 4)
  F.runBytes({ 0x39, 102, 51, 255, 24, 0, 16, 0, 0x27, 2 }); F.idle(400)
  F.check("in the harbour", F.mapn() == 51)
  if L.party() == 0 then L.join(25, 50); F.idle(60) end
  for lap = 1, 4 do
    F.check("lap " .. lap, to(24, 16) and to(24, 9) and to(22, 9) and to(23, 16))
    if lap == 1 then F.shot("harbour") end
  end
  F.L("most entries " .. most)
  F.check("the pieces outside the screen take no entries", most < 64)
  F.check("nobody is left out", worst < 2)
  F.finish()
end)
