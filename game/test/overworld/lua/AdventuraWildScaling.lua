-- Directed trials from the disposable own v16 fixture. Run each PW_WILD_CASE separately.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraWildScaling")

local mode = assert(os.getenv("PW_WILD_CASE"), "set PW_WILD_CASE")
local scriptBuffer = S.gStringVar4 + 960
local route101 = {[252]=15, [255]=15, [258]=15, [261]=15, [263]=15, [265]=15}
local granite = {[41]=15, [63]=15, [74]=15, [296]=15}
-- A team averaging 5 keeps the scaled interval disjoint from the local 10–30.
local surf = {[278]=7, [279]=7}
local outbreakMoves = {106, 74, 267, 73} -- Existing Route 114 Nuzleaf outbreak.

local function le16(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = (value >> 8) & 255
end

local function le32(bytes, value)
  le16(bytes, value)
  le16(bytes, value >> 16)
end

local function startScript(address)
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, address)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function script(bytes)
  for i, value in ipairs(bytes) do F.w8(scriptBuffer + i - 1, value) end
  startScript(scriptBuffer)
end

local function callNative(fn, wait)
  local bytes = {0x23}
  le32(bytes, fn | 1)
  if wait then bytes[#bytes + 1] = 0x27 end
  bytes[#bytes + 1] = 0x02
  script(bytes)
end

local function var(id, value)
  F.w16(F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2, value)
end

local function flag(id)
  local at = F.sb1() + S.SaveBlock1.flags + id // 8
  F.w8(at, F.r8(at) | (1 << (id % 8)))
end

local function createLead(level)
  local bytes = {0x23}
  le32(bytes, S.ScrCmd_createmon | 1)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0, 6
  le16(bytes, 65)
  le16(bytes, level)
  le32(bytes, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for _, move in ipairs({94, 0, 0, 0}) do le16(bytes, move) end
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(25)
end

local function freeField()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function warp(group, map, x, y)
  local bytes = {0x39, group, map, 0xFF}
  le16(bytes, x)
  le16(bytes, y)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0x27, 0x02
  script(bytes)
  for i = 1, 900 do
    local actualX, actualY = F.pos()
    if freeField() and F.grp() == group and F.mapn() == map and actualX == x and actualY == y then
      return true
    end
    if i % 30 == 0 then F.press("B", 2) else F.idle(1) end
  end
  return false
end

local function inBattle()
  return F.cb2() == (S.BattleMainCB2 & ~1)
end

local function placeObject(object, x, y)
  for _, offset in ipairs({S.ObjectEvent.x - 4, S.ObjectEvent.x, S.ObjectEvent.x + 4}) do
    F.w16(object + offset, x + 7)
    F.w16(object + offset + 2, y + 7)
  end
end

local function waitBattle()
  for i = 1, 1500 do
    if inBattle() and F.r16(S.gBattleMons + S.BattlePokemon.size) ~= 0 then return true end
    if i % 30 == 0 then F.press("A", 2) else F.idle(1) end
  end
  return false
end

local function battleMon()
  local mon = S.gParties + 6 * S.Pokemon.size
  local species = F.r16(S.gBattleMons + S.BattlePokemon.size)
  return species, F.r8(mon + S.Pokemon.level)
end

local function resources(label)
  local heap, sprites, address = 0, 0, S.gHeap
  for _ = 1, 1024 do
    if F.r16(address) & 1 ~= 0 then heap = heap + (F.r32(address + S.MemBlock.size) & S.MemBlock.sizeMask) end
    address = F.r32(address + S.MemBlock.next)
    if address == S.gHeap then break end
  end
  for i = 0, S.Sprite.count - 1 do
    if F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1 ~= 0 then sprites = sprites + 1 end
  end
  F.L(string.format("RESOURCES %s heap=%d sprites=%d", label, heap, sprites))
end

local function verifyBattle(allowed, lower, originalLow, originalHigh)
  if not F.check(mode .. " enters a real wild battle", waitBattle()) then return end
  local species, level = battleMon()
  local detail = string.format("species=%d level=%d", species, level)
  F.check(mode .. " species from original habitat", allowed[species] ~= nil, detail)
  F.check(mode .. " level in scaled interval", level >= lower and level <= (allowed[species] or 0), detail)
  if originalLow then
    F.check(mode .. " sample differs from original local levels", level < originalLow or level > originalHigh, detail)
  end
  resources(mode .. " battle")
end

local function findVisible()
  for slot = 0, 15 do
    local object = S.gObjectEvents + slot * S.ObjectEvent.stride
    local localId = F.r8(object + S.ObjectEvent.localId)
    if F.r8(object) & 1 ~= 0 and localId >= 249 and localId <= 252 then
      return object, localId
    end
  end
end

local function waitVisible()
  for _ = 1, 240 do
    local object, localId = findVisible()
    if object then return object, localId end
    F.w8(S.sOWESpawnCountdown, 0)
    F.idle(1)
  end
end

local function visible(isOutbreak)
  if isOutbreak then
    local sb1, offsets = F.sb1(), S.SaveBlock1
    F.w16(sb1 + offsets.outbreakSpecies, 274)
    F.w8(sb1 + offsets.outbreakMapNum, 29)
    F.w8(sb1 + offsets.outbreakMapGroup, 0)
    F.w8(sb1 + offsets.outbreakLevel, 15)
    F.w8(sb1 + offsets.outbreakProbability, 100)
    for i, move in ipairs(outbreakMoves) do F.w16(sb1 + offsets.outbreakMoves + 2 * (i - 1), move) end
    if not F.check("warp to Nuzleaf outbreak habitat", warp(0, 29, 31, 35)) then return end
  else
    var(0x4021, 250)
    if not F.check("warp to Route 101 with Repel", warp(0, 16, 5, 10)) then return end
    F.check("Repel blocks level 1–15 visible spawns under the level 30 lead", waitVisible() == nil)
    var(0x4021, 0)
  end

  local object, localId = waitVisible()
  if not F.check(mode .. " generates a visible object", object ~= nil) then return end
  local species = F.r16(object + S.ObjectEvent.graphicsId) & 0x8FFF
  local level = F.r8(object + S.ObjectEvent.encounterLevel) & 127
  local detail = string.format("species=%d level=%d", species, level)
  if isOutbreak then
    F.check("visible Nuzleaf uses the existing outbreak category", species == 274
      and F.r8(object + S.ObjectEvent.encounterCategory) == 2, detail)
    F.check("visible outbreak level follows the common roll", level >= 12 and level <= 35, detail)
  else
    F.check("visible Route 101 encounter has a local species within 1–15", route101[species] and level >= 1 and level <= 15, detail)
  end
  resources(mode .. " field")
  local x, y = F.pos()
  for _ = 1, 60 do
    if not freeField() and F.r16(S.gSpecialVar_LastTalked) == localId then break end
    placeObject(object, x, y + 1)
    F.press("Down", 1)
  end
  F.check(mode .. " collision starts the visible encounter script",
    not freeField() and F.r16(S.gSpecialVar_LastTalked) == localId)
  if not F.check(mode .. " contact reaches a battle", waitBattle()) then return end
  local foe, battleLevel = battleMon()
  F.check(mode .. " keeps the exact displayed object's species and level", foe == species and battleLevel == level,
    string.format("%s -> species=%d level=%d", detail, foe, battleLevel))
  if isOutbreak then
    local unchanged = true
    for i, move in ipairs(outbreakMoves) do
      unchanged = unchanged and F.r16(S.gBattleMons + S.BattlePokemon.size + S.BattlePokemon.moves + 2 * (i - 1)) == move
    end
    F.check("Nuzleaf keeps all four outbreak moves", unchanged)
  end
  resources(mode .. " battle")
end

local function dexNav()
  if not F.check("warp to DexNav habitat", warp(0, 16, 5, 10)) then return end
  flag(0xA06)
  var(0x40FE, 263)
  var(0x4021, 250)
  local search
  for _ = 1, 6 do
    F.press("R", 2)
    for _ = 1, 60 do
      search = F.r32(S.sDexNavSearchDataPtr)
      if search ~= 0 then break end
      F.idle(1)
    end
    if search ~= 0 then break end
    F.press("B", 2)
    F.idle(90)
  end
  if not F.check("R starts a real DexNav search", search and search ~= 0) then return end
  local level = F.r8(search + S.DexNavSearch.monLevel)
  F.check("DexNav rolls a level within 1–15 and outside Route 101's original 2–3", level >= 1 and level <= 15 and (level < 2 or level > 3), tostring(level))
  F.idle(24)
  local bg0 = F.r16(S.sGpuRegBuffer + 8)
  local tilemap = 0x06000000 + ((bg0 >> 8) & 31) * 0x800
  F.check("DexNav level is shown in the onscreen HUD",
    F.r16(tilemap) == 0xD223 or F.r16(tilemap + 15 * 64) == 0xD223)
  resources("dexnav HUD")
  F.shot("dexnav-hud")

  -- Place the player adjacent to the generated search tile, then walk onto it.
  -- The species, level and tile in the live DexNav search are read-only.
  local targetX = F.r16(search + S.DexNavSearch.tileX) - 7
  local targetY = F.r16(search + S.DexNavSearch.tileY) - 7
  local player = S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride
  placeObject(player, targetX - 1, targetY)
  F.w16(F.sb1() + S.SaveBlock1.x, targetX - 1)
  F.w16(F.sb1() + S.SaveBlock1.y, targetY)
  F.press("Right", 26)
  if not F.check("DexNav contact enters a real battle", waitBattle()) then return end
  local species, battleLevel = battleMon()
  F.check("DexNav battle retains the HUD level", species == 263 and battleLevel == level,
    string.format("HUD=%d battle=%d species=%d", level, battleLevel, species))
  resources("dexnav battle")
end

local function fishingTask()
  for slot = 0, S.Task.count - 1 do
    local task = S.gTasks + slot * S.Task.stride
    if F.r8(task + S.Task.isActive) ~= 0 and (F.r32(task + S.Task.func) & ~1) == (S.Task_Fishing & ~1) then
      return task
    end
  end
end

local function fishing()
  if not F.check("warp to Route 104 shore", warp(0, 19, 24, 22)) then return end
  F.face("Up")
  local rod = 711
  script({0x44, rod & 255, rod >> 8, 1, 0, 0x02})
  F.idle(25)
  local registered = F.sb1() + S.SaveBlock1.registeredItem
  F.w16(registered, rod)
  for i = 1, 7 do F.w16(registered + 2 * i, 0) end
  for cast = 1, 12 do
    F.press("Select", 2)
    local hooked, lastState, states = 0, nil, {}
    for frame = 1, 800 do
      local task = fishingTask()
      if task then
        local state = F.r16(task + S.Task.data)
        if lastState ~= state then states[#states + 1] = state; lastState = state end
        if state == 8 or state == 9 then
          F.press("A", 2)
        elseif state == 12 then
          hooked = hooked + 1
          if hooked % 30 == 0 then F.press("A", 2) end
        end
      end
      if inBattle() then verifyBattle({[129]=15}, 1, 20, 45); return end
      if frame % 20 == 0 and not task then F.press("B", 2) else F.idle(1) end
    end
    F.L(string.format("Fishing cast %d states %s", cast, table.concat(states, ",")))
  end
  F.check("Super Rod fishing starts an encounter", false)
end

F.run(function()
  if not F.check("Continue loads the own v16 fixture", F.boot()) then F.finish(); return end
  flag(0x948)
  flag(0x949)
  for i = 0, 6 * S.Pokemon.size - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  local first, second = 30, 60
  if mode == "surf" then first, second = 4, 6 end
  createLead(first)
  createLead(second)
  F.w16(S.gParties + S.Pokemon.size + S.Pokemon.hp, 0)
  F.check("active party includes the fainted member, mean " .. (first + second) // 2,
    F.r8(S.gParties + S.Pokemon.level) == first
    and F.r8(S.gParties + S.Pokemon.size + S.Pokemon.level) == second
    and F.r16(S.gParties + S.Pokemon.size + S.Pokemon.hp) == 0)

  if mode == "owe" or mode == "swarm" then
    visible(mode == "swarm")
  elseif mode == "dexnav" then
    dexNav()
  elseif mode == "fishing" then
    fishing()
  elseif mode == "legendary" then
    if F.check("warp to Sky Pillar", warp(24, 85, 14, 8)) then
      startScript(S.SkyPillar_Top_EventScript_Rayquaza)
      verifyBattle({[384]=70}, 70)
    end
  else
    local habitat = ({
      grass = {0, 16, 4, 3, route101, 2, 3},
      cave = {24, 7, 18, 3, granite, 6, 10},
      surf = {0, 19, 20, 10, surf, 10, 30},
    })[mode]
    assert(habitat, "unknown wild scaling case " .. mode)
    if F.check(mode .. " warps to real encounter tile", warp(habitat[1], habitat[2], habitat[3], habitat[4])) then
      if mode == "surf" then F.check("player is surfing", F.r8(S.gPlayerAvatar) & 8 ~= 0) end
      callNative(S.SweetScentWildEncounter, true)
      verifyBattle(habitat[5], 1, habitat[6], habitat[7])
    end
  end
  F.finish()
end)
