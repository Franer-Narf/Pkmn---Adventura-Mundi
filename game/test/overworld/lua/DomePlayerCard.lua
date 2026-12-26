-- The Battle Dome card of the player: the class follows the player's sex, "ENTRENADORA ARI" in the
-- Spanish ROM. The tourney tree opens over the hub with the calls of the Dome's own scripts
-- (dome_inittrainers, dome_showtourneytree); the cards open with real input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "DomePlayerCard")

local FUNC_SHOW_TREE, FUNC_INIT_TRAINERS = 7, 22 -- BATTLE_DOME_FUNC_*
local FRONTIER_SELECTED_MONS = 0xCAA -- SaveBlock2.frontier.selectedPartyMons
local GAMES = { { "ARI", 1, "ENTRENADORA " }, { "FRANER", 0, "ENTRENADOR " } }

local function text(addr, max)
  local t = {}
  for i = 0, max - 1 do
    local c = F.r8(addr + i)
    if c == 0xFF then break end
    t[#t + 1] = c >= 0xBB and c <= 0xD4 and string.char(65 + c - 0xBB) or " "
  end
  return table.concat(t)
end
local function runScript(bytes)
  local at = S.gStringVar4 + 960
  for i, b in ipairs(bytes) do F.w8(at + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0); F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, at)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(40)
end
local function dome(func, ...)
  local fn = S.CallBattleDomeFunction | 1
  return { 0x16, 0x04, 0x80, func, 0, 0x23, fn & 255, (fn >> 8) & 255, (fn >> 16) & 255, fn >> 24, ... }
end

F.run(function()
  if not F.boot() then F.check("fresh start", false); return end
  local fn = S.ScrCmd_createmon | 1
  for slot, id in ipairs({ 255, 25, 133 }) do
    runScript({ 0x23, fn & 255, (fn >> 8) & 255, (fn >> 16) & 255, fn >> 24, 0, 6, id & 255, id >> 8, 50, 0, 0, 0, 0, 0, 2 })
    F.w16(F.sb2() + FRONTIER_SELECTED_MONS + (slot - 1) * 2, slot)
  end
  F.check("three Pokemon to enter with", F.r8(S.gPartiesCount) >= 3, F.r8(S.gPartiesCount))
  for _, g in ipairs(GAMES) do
    local name, gender, class = g[1], g[2], F.lang("TRAINER ", g[3])
    for i = 1, 8 do F.w8(F.sb2() + S.SaveBlock2.playerName + i - 1, name:byte(i) and 0xBB + name:byte(i) - 65 or 0xFF) end
    F.w8(F.sb2() + S.SaveBlock2.playerGender, gender)
    runScript(dome(FUNC_INIT_TRAINERS, 0x02))
    runScript(dome(FUNC_SHOW_TREE, 0x27, 0x02))
    F.idle(200); F.shot(name .. "_tree")
    local tree, title = F.cb2(), nil
    for i = 1, 16 do
      F.press("A", 2); F.idle(150)
      local t = text(S.gStringVar1, 40)
      if t:find(" " .. name .. "$") then title = t; F.shot(name .. "_card") end
      F.press("B", 2); F.idle(150)
      if title then break end
      -- Down the eight Trainers on the left, across to the last one on the right, and up.
      F.press(i < 8 and "Down" or i == 8 and "Left" or "Up", 2); F.idle(20)
    end
    F.check(name .. ": the card has the right class", title and title:find(class .. name, 1, true) ~= nil, title)
    for _ = 1, 20 do if F.ow() then break end F.press("B", 2); F.idle(60) end
    F.check(name .. ": back to the map", F.ow() and tree ~= nil)
  end
  F.finish()
end)
