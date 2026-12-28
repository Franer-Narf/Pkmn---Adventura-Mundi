-- Regio on the fourth rotation day. The census accelerates retries, the timer test
-- uses the real cooldown, and field input starts the battles.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateIslandWild")
local B = require("bank_pc_lib")(F, S)

local ISLAND, OUTSIDE, CAVERNS = 101, 0, 5
local OWNED, HOENN_CHAMPION = 0xDD8, 0xA4A
local OE = S.ObjectEvent
local OWE_FIRST, OWE_LAST = 249, 252
local SAMPLES = tonumber(os.getenv("PW_WILD_SAMPLES") or "64")

-- Lowest and highest level by stage, from src/wild_scaling.c.
local BASIC, MIDDLE, LAST = { 1, 15 }, { 12, 35 }, { 30, 90 }
local GRASS = { [387] = BASIC, [390] = BASIC, [393] = BASIC, [329] = MIDDLE, [330] = LAST, [334] = LAST }
local CAVE = { [374] = BASIC, [371] = BASIC, [443] = BASIC, [375] = MIDDLE,
  [372] = MIDDLE, [444] = MIDDLE, [373] = LAST, [445] = LAST }
local WATER = { [147] = BASIC, [148] = MIDDLE, [230] = LAST, [149] = LAST }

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

local function placeAt(o, x, y)
  for _, off in ipairs({ OE.x - 4, OE.x, OE.x + 4 }) do F.w16(o + off, x + 7); F.w16(o + off + 2, y + 7) end
end

local function run(bytes)
  local buffer, context = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i, b in ipairs(bytes) do F.w8(buffer + i - 1, b) end
  F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buffer); F.w8(S.sGlobalScriptContextStatus, 0)
  return B.await(B.unlocked)
end

local function species(o) return F.r16(o + OE.graphicsId) & 0x8FFF end
local function level(o) return F.r8(o + OE.encounterLevel) & 0x7F end

local function waitWild(frames)
  for _ = 1, frames do
    local o = wild()
    if o then F.idle(1); return o end -- its level is written after the object is active
    F.w8(S.sOWESpawnCountdown, 0)
    F.idle(1)
  end
end

-- One arrival per sample: the first Pokemon in view.
local function census(tag, map, x, y, expected)
  local seen, kinds, wrong, missed = {}, 0, {}, 0
  for _ = 1, SAMPLES do
    if not B.warp(ISLAND, map, x, y) then missed = missed + 1 end
    F.w16(S.sRegioSpawnCooldown, 0)
    local o = waitWild(2400)
    if o then
      local s, l = species(o), level(o)
      if not seen[s] then
        kinds = kinds + 1
        if kinds <= 4 then F.idle(24); F.shot(tag .. "-" .. s) end
      end
      seen[s] = (seen[s] or 0) + 1
      local bounds = expected[s]
      if not bounds or l < bounds[1] or l > bounds[2] then wrong[#wrong + 1] = s .. " at level " .. l end
    else
      missed = missed + 1
    end
  end
  local list = {}
  for s, c in pairs(seen) do list[#list + 1] = s .. "x" .. c end
  table.sort(list)
  F.L("  " .. tag .. ": " .. table.concat(list, " "))
  F.check(tag .. ": a Pokemon appears on every visit", missed == 0, "missed=" .. missed)
  F.check(tag .. ": only the expected species and levels", #wrong == 0, table.concat(wrong, ", "))
  F.check(tag .. ": several species", kinds >= 3, "kinds=" .. kinds)
end

-- Even with no wait at all, a second one never joins the first.
local function alone(tag, map, x, y)
  B.warp(ISLAND, map, x, y)
  local most, battled = 0, false
  for _ = 1, 1500 do
    if not B.unlocked() then battled = true; break end -- it walked into the player
    F.w8(S.sOWESpawnCountdown, 0)
    F.w16(S.sRegioSpawnCooldown, 0)
    F.idle(1)
    local _, n = wild()
    most = math.max(most, n)
  end
  F.check(tag .. ": one at a time", most == 1, "most=" .. most .. (battled and " until contact" or ""))
end

-- The pause until the next one, with the game's own timer.
local function pause()
  B.warp(ISLAND, CAVERNS, 21, 8)
  if not F.check("caverns: one appears for the timer", waitWild(2400) ~= nil) then return end
  F.idle(2)
  local remaining = F.r16(S.sRegioSpawnCooldown)
  F.check("Regio: eight seconds after spawning", remaining > 470 and remaining <= 480, "countdown=" .. remaining)
  if not F.check("Regio: return to the meadow", B.warp(ISLAND, OUTSIDE, 43, 36)) then return end
  local pending = F.r16(S.sRegioSpawnCooldown)
  F.check("Regio: changing maps preserves the remaining delay",
    pending > 0 and pending <= remaining and wild() == nil, "countdown=" .. pending)
  local early = false
  for _ = 1, pending do
    F.idle(1)
    if wild() then early = true; break end
  end
  F.check("Regio: no early replacement after the warp", not early)
  F.check("Regio: spawning resumes after the delay", waitWild(2400) ~= nil)
end

local function battle(tag, map, x, y, dir, dx, dy, expected)
  if not F.check(tag .. ": arrives", B.warp(ISLAND, map, x, y)) then return end
  local o = waitWild(2400)
  if not F.check(tag .. ": a Pokemon to touch", o ~= nil) then return end
  local s, l, started = species(o), level(o), false
  for _ = 1, 400 do
    if not F.ow() then started = true; break end
    if B.unlocked() then placeAt(o, x + dx, y + dy); joypad.set({ [dir] = true }) end
    emu.frameadvance()
  end
  joypad.set({})
  if not F.check(tag .. ": touching it starts a battle", started) then return end
  F.idle(60)
  B.await(function() return F.r8(S.gBattlersCount) == 2 and F.r16(S.gBattleMons + S.BattlePokemon.size) ~= 0 end, nil, 1500)
  local foe = S.gBattleMons + S.BattlePokemon.size
  F.check(tag .. ": the battle keeps its species and level", F.r16(foe) == s and F.r8(foe + S.BattlePokemon.level) == l and expected[s] ~= nil,
    string.format("%d Lv%d -> %d Lv%d", s, l, F.r16(foe), F.r8(foe + S.BattlePokemon.level)))
  F.idle(400); F.shot(tag .. "-battle-" .. s)
  for _ = 1, 40 do
    if F.ow() then break end
    for _ = 1, 4 do F.press("B", 2); F.idle(20) end
    F.press("Down", 2); F.idle(8); F.press("Right", 2); F.idle(8); F.press("A", 2); F.idle(60)
  end
  -- The script of a visible wild Pokemon stays waiting after its battle, so only the controls count.
  local back = B.await(function() return F.ow() and F.r8(S.sLockFieldControls) == 0 end, "B", 900)
  F.idle(60)
  F.check(tag .. ": running returns to the island", back and F.grp() == ISLAND and F.mapn() == map,
    string.format("cb2=%08X lock=%d at %d/%d", F.cb2(), F.r8(S.sLockFieldControls), F.grp(), F.mapn()))
  local px, py = F.pos()
  for _, d in ipairs({ "Up", "Right", "Left", "Down" }) do
    F.press(d, 20); F.idle(20)
    local nx, ny = F.pos()
    if nx ~= px or ny ~= py then break end
  end
  local nx, ny = F.pos()
  F.check(tag .. ": the player walks again", nx ~= px or ny ~= py, string.format("%d,%d to %d,%d", px, py, nx, ny))
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  local create = S.ScrCmd_createmon | 1
  F.check("a level 60 Lapras leads the party", run({ 0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24,
    0, 6, 131, 0, 60, 0, 0, 0, 0, 0, 2 }) and F.r8(S.gPartiesCount) == 1)
  F.setFlag(HOENN_CHAMPION); F.setFlag(OWNED)
  F.setLocalTime(11, 30, 5)

  census("grass", OUTSIDE, 43, 36, GRASS)
  census("caverns", CAVERNS, 21, 8, CAVE)
  census("water", OUTSIDE, 66, 69, WATER)
  alone("caverns", CAVERNS, 21, 8)
  alone("water", OUTSIDE, 66, 69)
  pause()
  battle("grass", OUTSIDE, 43, 36, "Left", -1, 0, GRASS)
  battle("caverns", CAVERNS, 21, 8, "Down", 0, 1, CAVE)
  battle("water", OUTSIDE, 66, 69, "Down", 0, 1, WATER)
  F.finish()
end)
