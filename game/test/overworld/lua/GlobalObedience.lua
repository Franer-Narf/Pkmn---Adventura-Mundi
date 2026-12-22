-- The Hoenn champion's own team keeps obeying after crossing to Johto and Kanto (10.8).
--
-- The team travels between regions, and Pokemon of the player's own obey by the level they were met
-- at. While the active region's badges were the ones counted, a Pokemon met at Lv. 60 disobeyed most
-- orders on the first day in Johto or Kanto. Now only Hoenn's badges count, wherever the battle is. Each case fights a harmless Lv. 5 Magikarp with a Lv. 60 lead met
-- at Lv. 60 that only knows Splash: a turn that spends no PP is a turn it refused.
--   * no badges at all: it refuses, in any region;
--   * Johto's and Kanto's sixteen badges without Hoenn's: it still refuses;
--   * Hoenn's eight badges: it always obeys, in Hoenn, Johto and Kanto.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/GlobalObedience.lua

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "GlobalObedience")

local HUB = 100
local KANTO, JOHTO, HOENN = 1, 2, 3
local SPECIES_SNORLAX, SPECIES_MAGIKARP, MOVE_SPLASH = 143, 129, 150
local FLAG_BADGE01_GET, FLAG_JOHTO_BADGE_1, FLAG_KANTO_BADGE_1 = 0x94F, 0x63F8, 0xA4B
local TURNS = 12
local SCRIPT_BUF = S.gStringVar4 + 960

local function le16(t, v) t[#t + 1] = v & 0xFF; t[#t + 1] = (v >> 8) & 0xFF end
local function le32(t, v) le16(t, v & 0xFFFF); le16(t, (v >> 16) & 0xFFFF) end
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(20)
end
local function giveLead()
  F.dbg(); F.sel(2); F.sel(8); F.bOut(4)   -- Party > Clear Party
  local b = { 0x23 }; le32(b, S.ScrCmd_createmon | 1)
  b[#b + 1] = 0; b[#b + 1] = 6
  le16(b, SPECIES_SNORLAX); le16(b, 60)
  le32(b, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for _, m in ipairs({ MOVE_SPLASH, 0, 0, 0 }) do le16(b, m) end
  b[#b + 1] = 0x02
  runScript(b)
  return F.r8(S.gPartiesCount) == 1
end
local function inBattle() return F.cb2() == (S.BattleMainCB2 & ~1) end
local function controller() return F.r32(S.gBattlerControllerFuncs) & ~1 end
local function choosingAction()
  for _, p in ipairs(S.ActionInputFunctions) do if controller() == (p & ~1) then return true end end
  return false
end
local function choosingMove() return controller() == (S.HandleInputChooseMove & ~1) end
local function await(pred, frames)
  for i = 1, frames do
    if pred() then return true end
    F.idle(1)
    if i % 20 == 0 then F.press("B", 2) end
  end
  return pred()
end

-- Fights TURNS turns and returns how many the lead refused.
local function refusals(tag, region)
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, region)
  F.w32(S.gCurrentRegion, region)
  local b = { 0xB6 }; le16(b, SPECIES_MAGIKARP); b[#b + 1] = 5; le16(b, 0)
  le16(b, 0); b[#b + 1] = 0; le16(b, 0); b[#b + 1] = 0xB7; b[#b + 1] = 0x02
  runScript(b)
  if not F.check(tag .. ": the battle starts", await(function() return inBattle() and choosingAction() end, 2400)) then return 0 end
  local lead, refused = S.gBattleMons, 0
  for turn = 1, TURNS do
    F.w8(lead + S.BattlePokemon.pp, 30)
    F.w32(lead + S.BattlePokemon.status1, 0)
    F.w16(lead + S.BattlePokemon.hp, F.r16(lead + S.BattlePokemon.maxHP))
    for _ = 1, 4 do F.press("Up", 2); F.idle(4); F.press("Left", 2); F.idle(4); if F.r8(S.gActionSelectionCursor) == 0 then break end end
    F.press("A", 2)
    if not await(choosingMove, 240) then F.check(tag .. ": move menu opens on turn " .. turn, false); return refused end
    F.idle(10); F.press("A", 2); F.idle(30)
    if not await(choosingAction, 2400) then F.check(tag .. ": turn " .. turn .. " ends", false); return refused end
    if F.r8(lead + S.BattlePokemon.pp) == 30 then refused = refused + 1 end
    if turn == 1 then F.shot(tag) end
  end
  F.w16(lead + 32, 50) -- Run Away, so leaving never fails
  for _ = 1, 4 do
    F.press("Down", 2); F.idle(6); F.press("Right", 2); F.idle(6); F.press("A", 2)
    if await(F.ow, 600) then break end
  end
  F.check(tag .. ": back on the field", F.ow())
  F.idle(60)
  F.L(string.format("  %s: refused %d of %d", tag, refused, TURNS))
  return refused
end

F.run(function()
  if not F.boot(HUB) then F.check("boot", false); F.finish(); return end
  F.check("a Lv. 60 lead met at Lv. 60", giveLead())
  local n = refusals("no_badges", HOENN)
  F.check("no badges: a Pokemon met at Lv. 60 refuses orders", n > 0, n .. " of " .. TURNS)
  for i = 0, 7 do F.setFlag(FLAG_JOHTO_BADGE_1 + i); F.setFlag(FLAG_KANTO_BADGE_1 + i) end
  n = refusals("johto_kanto_badges", JOHTO)
  F.check("Johto's and Kanto's badges do not count", n > 0, n .. " of " .. TURNS)
  for i = 0, 7 do F.setFlag(FLAG_JOHTO_BADGE_1 + i, false); F.setFlag(FLAG_KANTO_BADGE_1 + i, false) end
  for i = 0, 7 do F.setFlag(FLAG_BADGE01_GET + i) end
  for _, c in ipairs({ { "hoenn", HOENN }, { "johto", JOHTO }, { "kanto", KANTO } }) do
    n = refusals(c[1], c[2])
    F.check(c[1] .. ": Hoenn's eight badges keep the team obedient", n == 0, "refused " .. n .. " of " .. TURNS)
  end
  F.finish()
end)
