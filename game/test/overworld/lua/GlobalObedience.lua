-- Every Pokemon obeys until the player first talks to their father in the Petalburg Gym; then
-- obedience follows friendship (v2.5).
--
-- From that talk on, a Pokemon with B_OBEDIENCE_FRIENDSHIP (100) or more always obeys; below it, it
-- disobeys 1% of the time for every point missing. Each case fights a harmless Lv. 5 Magikarp with a
-- Lv. 60 lead met at Lv. 60 that only knows Splash: a turn that spends no PP is a turn it refused.
--   * before the talk, friendship 0: it always obeys, in Hoenn, Johto, Kanto and Sinnoh;
--   * the talk is played with real input, catching lesson included, and ends in gym state 2;
--   * after it, friendship 0: it refuses every turn, in the four regions and with no badge;
--   * friendship 50: it refuses about half the turns; friendship 100: it always obeys;
--   * with badges, friendship 0: it still refuses every turn.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/GlobalObedience.lua

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "GlobalObedience")

local HUB = 100
local REGIONS = { { "hoenn", 3 }, { "johto", 2 }, { "kanto", 1 }, { "sinnoh", 4 } } -- enum Region
local HOENN = 3
local SPECIES_SNORLAX, SPECIES_MAGIKARP, MOVE_SPLASH = 143, 129, 150
local TURNS, FEW_TURNS = 30, 10 -- always or never shows in a few turns; a half needs more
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

-- Fights `turns` turns and returns how many the lead refused.
local function refusals(tag, region, turns)
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, region)
  F.w32(S.gCurrentRegion, region)
  local b = { 0xB6 }; le16(b, SPECIES_MAGIKARP); b[#b + 1] = 5; le16(b, 0)
  le16(b, 0); b[#b + 1] = 0; le16(b, 0); b[#b + 1] = 0xB7; b[#b + 1] = 0x02
  runScript(b)
  if not F.check(tag .. ": the battle starts", await(function() return inBattle() and choosingAction() end, 2400)) then return 0 end
  local lead, refused = S.gBattleMons, 0
  for turn = 1, turns do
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
  F.L(string.format("  %s: refused %d of %d", tag, refused, turns))
  return refused
end

F.ownFriendship = true
local VAR_PETALBURG_GYM_STATE = 0x4085
local function gymState() return F.r16(F.sb1() + S.SaveBlock1.vars + (VAR_PETALBURG_GYM_STATE - 0x4000) * 2) end

-- Walks up to Norman and talks. He sends the player to Wally's catching lesson and back.
local function talkToFather()
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, HOENN)
  F.w32(S.gCurrentRegion, HOENN)
  if not F.check("Petalburg Gym reached", F.warpTo(0, 0, 8, 0, 0, 1, 0, 0, 0, 8, 1, "petalburg_gym")) then return end
  F.idle(60)
  for _ = 1, 8 do F.step("Up") end
  F.check("no talk yet: the Gym state is 0", gymState() == 0, "state " .. gymState())
  F.shot("norman_before")
  local lesson = false
  for i = 1, 24000 do
    if i % 12 == 0 then F.press("A", 2) end
    F.idle(1)
    if inBattle() then lesson = true end
    if gymState() >= 2 then break end
  end
  F.check("Wally's lesson was played", lesson)
  F.check("the talk ends in Gym state 2", gymState() == 2, "state " .. gymState())
  F.idle(120)
  F.shot("norman_after")
end

F.run(function()
  if not F.boot(HUB) then F.check("boot", false); F.finish(); return end
  F.check("a Lv. 60 lead met at Lv. 60", giveLead())
  local function case(tag, region, friendship, turns, name, ok)
    F.setFriendship(0, friendship)
    local n = refusals(tag, region, turns)
    F.check(name, ok(n, turns), "refused " .. n .. " of " .. turns)
  end
  local function never(n) return n == 0 end
  local function always(n, turns) return n == turns end
  for _, c in ipairs(REGIONS) do
    case(c[1] .. "_before", c[2], 0, FEW_TURNS, c[1] .. ": before the talk even friendship 0 obeys", never)
  end
  talkToFather()
  for _, c in ipairs(REGIONS) do
    case(c[1] .. "_after", c[2], 0, FEW_TURNS, c[1] .. ": after the talk friendship 0 refuses every order", always)
  end
  case("half", HOENN, 50, TURNS, "friendship 50 refuses about half the orders", function(n) return n >= 5 and n <= 25 end)
  for _, c in ipairs(REGIONS) do
    case(c[1] .. "_friendly", c[2], 100, FEW_TURNS, c[1] .. ": friendship 100 always obeys", never)
  end
  F.grantBadges()
  case("badges", HOENN, 0, FEW_TURNS, "badges do not make it obey", always)
  F.finish()
end)
