-- Ordinary trees of Hoenn and Kanto answer Headbutt like the Johto ones, each map with its own
-- headbutt_mons table. With real input at trees of six maps:
--   * a Magikarp alone, which can never learn Headbutt, gets the "small tree" refusal;
--   * with a Pidgey the tree says "Pidgey used Headbutt!" and within 40 tries a wild battle starts
--     against a species of that map's table. Route 111 also has breakable rocks with their own
--     table, so a Geodude there would mean the tree read the wrong one;
--   * controls: a treetop the player can walk under, a Dewford palm and open ground run no script.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HeadbuttHoennKanto")

local MAGIKARP, PIDGEY = 129, 16
local HERACROSS, PINSIR = 214, 127
local EARLY = { [276] = true, [273] = true, [265] = true, [287] = true, [HERACROSS] = true }
local MOUNTAIN = { [204] = true, [167] = true, [276] = true, [190] = true, [HERACROSS] = true }
local COAST = { [276] = true, [204] = true, [352] = true, [190] = true, [HERACROSS] = true }
local KANTO = { [10] = true, [13] = true, [16] = true, [102] = true, [PINSIR] = true }

local TREES = {
  { "Route 101", 0, 16, 11, 15, "Right", EARLY },
  { "Route 111", 0, 26, 11, 20, "Up", MOUNTAIN },
  { "Mossdeep City", 0, 6, 15, 9, "Up", COAST },
  { "Route 1", 37, 19, 12, 17, "Up", KANTO },
  { "Viridian Forest", 35, 0, 13, 5, "Up", KANTO },
}
local SILENT = {
  { "treetop over the path, Route 103", 0, 18, 53, 5, "Right" },
  { "palm, Dewford Town", 0, 11, 1, 5, "Left" },
  { "open ground, Route 101", 0, 16, 11, 15, "Down" },
}

local scriptBuffer = S.gStringVar4 + 960
local function script(bytes)
  for i, byte in ipairs(bytes) do F.w8(scriptBuffer + i - 1, byte) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, scriptBuffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function give(species, level)
  local create = S.ScrCmd_createmon | 1
  local bytes = { 0x23 }
  for shift = 0, 24, 8 do bytes[#bytes + 1] = (create >> shift) & 255 end
  for _, b in ipairs({ 0, 6, species & 255, species >> 8, level, 0, 0, 0, 0, 0, 2 }) do bytes[#bytes + 1] = b end
  script(bytes); F.idle(40)
end

local function goTo(place)
  local name, group, map, x, y = table.unpack(place)
  script({ 0x39, group, map, 0xFF, x, 0, y, 0, 0x27, 0x02 }); F.idle(400)
  for _ = 1, 20 do if F.ensureFree() then break end; F.press("B", 2); F.idle(30) end
  local px, py = F.pos()
  local ok = F.grp() == group and F.mapn() == map and px == x and py == y
  F.check(name .. ": standing next to it", ok, string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), px, py))
  F.face(place[6]); F.idle(10)
  return ok
end

local GLYPH = { [0x00] = " ", [0xAB] = "!", [0xAD] = ".", [0xFE] = " ", [0xFA] = " ", [0xFB] = " " }
for i = 0, 25 do GLYPH[0xBB + i] = string.char(65 + i); GLYPH[0xD5 + i] = string.char(97 + i) end
local function message()
  local out = {}
  for i = 0, 200 do
    local c = F.r8(S.gStringVar4 + i)
    if c == 0xFF then break end
    out[#out + 1] = GLYPH[c] or "?"
  end
  return table.concat(out)
end

-- One A at the faced tile: whether a script ran, all it said, and whether a battle began.
local function hit(shotName)
  local ran, said, seen = false, "", {}
  F.w8(S.gStringVar4, 0xFF)
  F.press("A", 2)
  for f = 1, 900 do
    F.idle(1)
    if not F.ow() then return true, said, true end
    if F.r32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr) ~= 0 then ran = true
    elseif f > 60 then break end
    local m = message()
    if ran and m ~= "" and not seen[m] then seen[m] = true; said = said .. m .. " / " end
    if shotName and ran and f == 100 then F.shot(shotName) end
    if ran and f > 110 and f % 24 == 0 then F.press("B", 2) end
  end
  return ran, said, false
end

local function runAway()
  for _ = 1, 40 do
    if F.ow() then break end
    for _ = 1, 4 do F.press("B", 2); F.idle(20) end
    F.press("Down", 2); F.idle(8); F.press("Right", 2); F.idle(8); F.press("A", 2); F.idle(60)
  end
  F.idle(120)
  return F.ow()
end

F.run(function()
  if not F.check("boot to the field", F.boot(25, true)) then F.finish(); return end
  F.idle(1100)
  if not F.check("field ready", F.ensureFree()) then F.finish(); return end
  F.holdWildSpawns(true)
  for i = 0, S.Pokemon.size * 6 - 4, 4 do F.w32(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  give(MAGIKARP, 100)

  goTo(TREES[1])
  local ran, said, battle = hit("small_tree")
  F.check("only a Magikarp: the small-tree refusal and no battle",
    ran and not battle and said:find("small tree", 1, true) ~= nil, said)

  give(PIDGEY, 100)
  for _, place in ipairs(SILENT) do
    goTo(place)
    F.shot("silent_" .. place[1]:gsub("%W+", "_"))
    ran = hit()
    F.check(place[1] .. ": no script", not ran)
  end

  for n, place in ipairs(TREES) do
    local name, table_ = place[1], place[7]
    if goTo(place) then
      local used, tries = false, 0
      battle = false
      for i = 1, 40 do
        tries = i
        ran, said, battle = hit(i == 1 and "headbutt" .. n or nil)
        used = used or said:find("Pidgey used Headbutt!", 1, true) ~= nil
        if battle or not ran then break end
      end
      F.check(name .. ": Pidgey used Headbutt!", used, said)
      F.check(name .. ": something falls within 40 tries", battle, "tries=" .. tries)
      if battle then
        for _ = 1, 900 do if F.battlers() > 0 then break end; F.idle(1) end
        F.idle(240)
        local foe = S.gBattleMons + S.BattlePokemon.size
        F.check(name .. ": the wild Pokemon is from its tree table", table_[F.r16(foe)] == true, "species=" .. F.r16(foe))
        F.shot("battle" .. n)
        F.check(name .. ": back on the field", runAway())
      end
    end
  end
  F.finish()
end)
