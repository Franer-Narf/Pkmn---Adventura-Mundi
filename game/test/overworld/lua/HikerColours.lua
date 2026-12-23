-- The Hiker of Hoenn and Johto wears a palette of his own (tan hat, green shirt, brown trousers), like
-- his battle picture, instead of the pink and light blue he took from the shared NPC_1 palette.
--   1. In every map tried, his sprite uses the hiker tag with its colours.
--   2. NPC_1, when somebody else on screen wears it, still holds its own colours.
--   3. The other visible people still find the palette they ask for, also on the busiest maps.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/HikerColours.lua

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HikerColours")

local GFX_HIKER, TAG_HIKER, TAG_NPC_1 = 55, 0x1177, 0x1103
local function rgb(r, g, b) return r // 8 | g // 8 << 5 | b // 8 << 10 end
local HIKER = { rgb(214, 181, 99), rgb(173, 140, 74), rgb(99, 74, 41), rgb(123, 181, 90), rgb(82, 132, 66), rgb(33, 66, 33) }
local NPC_1 = { rgb(255, 164, 180), rgb(213, 106, 123), rgb(139, 65, 82), rgb(148, 197, 246), rgb(90, 139, 189), rgb(16, 49, 82) }
-- map group, map number, where to stand, name
local MAPS = {
  { 24, 13, 11, 8, "jagged_pass" }, { 0, 27, 24, 36, "route112" }, { 0, 29, 16, 67, "route114" },
  { 24, 12, 8, 9, "mt_chimney" }, { 93, 2, 18, 27, "route46" }, { 83, 0, 22, 32, "goldenrod" },
  { 84, 12, 17, 10, "game_corner" }, { 86, 4, 10, 8, "ecruteak_center" },
}

local function free()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end
local function warp(group, map, x, y)
  local address = S.gStringVar4 + 960
  for i, value in ipairs({ 0x39, group, map, 255, x, 0, y, 0, 0x27, 0x02 }) do F.w8(address + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0); F.w8(S.sGlobalScriptContext + 1, 1); F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, address); F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(60)
  for _ = 1, 1200 do
    if F.grp() == group and F.mapn() == map and F.ow() then F.idle(50); return true end
    F.idle(1)
  end
  return false
end
local function slotTag(slot) return F.r16(S.sSpritePaletteTags + slot * 2) end
-- Colours 5 to 10 of an object palette, as loaded, before the light of the hour.
local function holds(slot, colours)
  for i, colour in ipairs(colours) do
    if F.r16(S.gPlttBufferUnfaded + (256 + slot * 16 + 4 + i) * 2) & 0x7FFF ~= colour then return false end
  end
  return true
end

F.run(function()
  F.check("boot", F.boot(nil, true))
  -- Every trainer counts as beaten, so none of them starts a battle.
  for id = 0x500, 0x500 + 1095, 8 do F.w8(F.sb1() + S.SaveBlock1.flags + id // 8, 0xFF) end
  F.setFlag(0x36D, false)   -- the Mt. Chimney trainers are there
  local shared = 0
  for _, m in ipairs(MAPS) do
    local name = m[5]
    F.check(name .. ": arrive", warp(m[1], m[2], m[3], m[4]))
    local hikers, used, orphans = 0, 0, 0
    for i = 0, 15 do
      local o = S.gObjectEvents + i * S.ObjectEvent.stride
      if F.r8(o) & 1 ~= 0 then
        local sprite = S.gSprites + F.r8(o + 0x23) * S.Sprite.stride
        local slot = F.r16(sprite + 4) >> 12
        if slotTag(slot) == 0xFFFF then orphans = orphans + 1 end
        if F.r16(o + S.ObjectEvent.graphicsId) == GFX_HIKER then
          hikers = hikers + 1
          F.check(name .. ": hiker palette", slotTag(slot) == TAG_HIKER and holds(slot, HIKER),
            string.format("slot=%d tag=%04X", slot, slotTag(slot)))
        end
      end
    end
    for slot = 0, 15 do
      if slotTag(slot) ~= 0xFFFF then used = used + 1 end
      if slotTag(slot) == TAG_NPC_1 then
        shared = shared + 1
        F.check(name .. ": NPC_1 untouched", holds(slot, NPC_1))
      end
    end
    F.check(name .. ": a hiker on screen", hikers > 0)
    F.check(name .. ": everybody has a palette", orphans == 0, "slots used=" .. used .. "/16")
    F.shot(name)
  end
  F.check("NPC_1 was on screen somewhere", shared > 0)
  F.finish()
end)
