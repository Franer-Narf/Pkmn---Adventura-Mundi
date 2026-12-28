-- Wild Pokemon of the Ice Path. Its floor carried a behaviour without encounters, so its tables were
-- never used. Now its five floors have them, with one visible Pokemon at a time, a pause until the
-- next one and about a third of the usual rate for the unseen ones.
-- Instrumented: the party, the arrivals and a shorter wait while the species are counted. The steps
-- and the battles come from field input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "IcePathWild")
local B = require("bank_pc_lib")(F, S)

local ICE_PATH = 94
local OE = S.ObjectEvent
local OWE_FIRST, OWE_LAST = 249, 252
local SAMPLES = tonumber(os.getenv("PW_WILD_SAMPLES") or "24")
local FOE = S.gBattleMons + S.BattlePokemon.size

local ZUBAT, GOLBAT, JYNX, SNEASEL, SWINUB, DELIBIRD, SNORUNT, SNOVER = 41, 42, 124, 215, 220, 225, 361, 459
-- Lowest and highest level by stage, from src/wild_scaling.c.
local BASIC, MIDDLE, LAST, SINGLE = { 1, 15 }, { 12, 35 }, { 30, 90 }, { 30, 90 }
local DEEP = { [GOLBAT] = MIDDLE, [JYNX] = LAST, [SNEASEL] = BASIC, [SWINUB] = BASIC, [DELIBIRD] = SINGLE,
  [SNORUNT] = BASIC, [SNOVER] = BASIC }
local TOP = { [ZUBAT] = BASIC, [GOLBAT] = MIDDLE, [SNEASEL] = BASIC, [SWINUB] = BASIC, [DELIBIRD] = SINGLE,
  [SNORUNT] = BASIC, [SNOVER] = BASIC }
local FLOORS = { { "1F", 7, 45, 11, TOP }, { "B1F", 8, 11, 15, DEEP }, { "B2F", 9, 8, 20, DEEP }, { "B3F", 10, 17, 10, DEEP },
  { "B4F", 11, 13, 20, DEEP } }

local function run(bytes)
  local buffer, context = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i, b in ipairs(bytes) do F.w8(buffer + i - 1, b) end
  F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buffer); F.w8(S.sGlobalScriptContextStatus, 0)
  return B.await(B.unlocked)
end

local function wild()
  local found, count
  count = 0
  for i = 0, 15 do
    local o = S.gObjectEvents + i * OE.stride
    local id = F.r8(o + OE.localId)
    if F.r8(o) & 1 == 1 and id >= OWE_FIRST and id <= OWE_LAST then found, count = o, count + 1 end
  end
  return found, count
end

local function armed()
  local fn = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, expected in ipairs(S.ActionInputFunctions) do
    if fn == expected then return true end
  end
  return false
end

local seen = {} -- over the five floors

-- One arrival per sample: the first Pokemon in view, and never a second one.
local function census(floor)
  local tag, map, x, y, expected = table.unpack(floor)
  local wrong, missed, most, list, counts = {}, 0, 0, {}, {}
  for _ = 1, SAMPLES do
    local o = B.warp(ICE_PATH, map, x, y) and nil
    for _ = 1, 1200 do
      o = wild()
      if o then break end
      F.w8(S.sOWESpawnCountdown, 0); F.idle(1)
    end
    if o then
      F.idle(1) -- its level is written after the object is active
      local s, l = F.r16(o + OE.graphicsId) & 0x8FFF, F.r8(o + OE.encounterLevel) & 0x7F
      counts[s] = (counts[s] or 0) + 1
      if not seen[s] then F.idle(24); F.shot(tag .. "-" .. s) end
      seen[s] = true
      if not expected[s] or l < expected[s][1] or l > expected[s][2] then wrong[#wrong + 1] = s .. " at level " .. l end
      for _ = 1, 90 do
        if not B.unlocked() then break end -- it walked into the player
        F.w8(S.sOWESpawnCountdown, 0); F.idle(1)
        local _, n = wild()
        most = math.max(most, n)
      end
    else
      missed = missed + 1
    end
  end
  for s, c in pairs(counts) do list[#list + 1] = s .. "x" .. c end
  table.sort(list)
  F.L("  " .. tag .. ": " .. table.concat(list, " "))
  F.check(tag .. ": a Pokemon appears on every visit", missed == 0, "missed=" .. missed)
  F.check(tag .. ": only the expected species and levels", #wrong == 0, table.concat(wrong, ", "))
  F.check(tag .. ": one at a time", most == 1, "most=" .. most)
end

local function pause()
  if not F.check("arrives for the timer", B.warp(ICE_PATH, 8, 11, 15)) then return end
  for _ = 1, 1200 do
    if wild() then break end
    F.w8(S.sOWESpawnCountdown, 0); F.idle(1)
  end
  F.idle(2)
  F.check("the next one waits four seconds", F.r8(S.sOWESpawnCountdown) > 200, "countdown=" .. F.r8(S.sOWESpawnCountdown))
end

-- With the visible ones held back, only the steps start battles.
local function steps()
  F.holdWildSpawns(true)
  if not F.check("arrives for the walk", B.warp(ICE_PATH, 8, 11, 15)) then return end
  local walked, battles, legal, escaped = 0, 0, true, true
  while walked < 400 do
    for _, dir in ipairs({ "Left", "Left", "Right", "Right" }) do
      if F.ow() and F.step(dir) then walked = walked + 1 end
      F.idle(4)
      if not F.ow() or not B.unlocked() then
        if not B.await(function() return armed() and F.r16(FOE) ~= 0 end, "A", 2400) then escaped = false; break end
        battles = battles + 1
        local bounds, level = DEEP[F.r16(FOE)], F.r8(FOE + S.BattlePokemon.level)
        legal = legal and bounds ~= nil and level >= bounds[1] and level <= bounds[2]
        if battles == 1 then F.shot("battle-" .. F.r16(FOE)) end
        for _ = 1, 12 do
          if not armed() then break end
          B.tap("Right", 8); B.tap("Down", 8); B.tap("A", 8)
          B.await(function() return armed() or B.unlocked() end, "A", 1500)
        end
        escaped = escaped and B.await(B.unlocked, "A", 3600)
        F.idle(30)
      end
    end
    if not escaped then break end
  end
  F.check("walking meets Pokemon of the table now and then", battles >= 1 and battles <= 20 and legal,
    string.format("%d battles in %d steps", battles, walked))
  F.check("and running returns to the cave", escaped and F.grp() == ICE_PATH and F.mapn() == 8)
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  local create = S.ScrCmd_createmon | 1
  F.check("a level 60 Lapras leads the party", run({ 0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24,
    0, 6, 131, 0, 60, 0, 0, 0, 0, 0, 2 }) and F.r8(S.gPartiesCount) == 1)
  for _, floor in ipairs(FLOORS) do census(floor) end
  local missing = {}
  for s in pairs(TOP) do if not seen[s] then missing[#missing + 1] = s end end
  for s in pairs(DEEP) do if not seen[s] then missing[#missing + 1] = s end end
  F.check("every species of the tables was seen", #missing == 0, table.concat(missing, ", "))
  pause()
  steps()
  F.finish()
end)
