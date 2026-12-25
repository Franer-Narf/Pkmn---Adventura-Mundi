-- The option list of a party Pokemon wraps: Up on the first option goes to the last one and Down on
-- the last goes back to the first, whatever the length of the list.
--
-- Task_HandleSelectionMenuInput (src/swsh_party_menu.c) used to wrap only lists of 4 to 9 options.
-- Each list is opened and moved through with real input:
--   long    Smeargle's 24 options, which scroll in a nine-row window
--   medium  Item's four options (Give, Take, Move, Cancel), which wrapped already
--   short   the three options of the party screen inside a battle (Send Out, Summary, Cancel)
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/PartyActionWrap.lua <rom>

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "PartyActionWrap")

local PARTY_SIZE, VISIBLE_ROWS = 6, 9
local SPECIES_MAGIKARP, SPECIES_SMEARGLE = 129, 235
local MOVE_TACKLE = 33
local MENU_SUMMARY, MENU_CANCEL1, MENU_ITEM = 0, 2, 3
local USM_ICO_PARTY = 1
local ACTION_POKEMON = 2

local function tap(key, settle) F.press(key, 2); F.idle(settle or 14) end
local function waitFor(done, frames)
  for _ = 1, frames or 400 do
    if done() then return true end
    F.idle(1)
  end
  return done()
end

local SCRIPT_BUF = S.gStringVar4 + 960
local function le16(t, v) t[#t + 1] = v & 0xFF; t[#t + 1] = (v >> 8) & 0xFF end
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, 0)
end
local function giveMon(species)
  local b = { 0x23 }
  le16(b, (S.ScrCmd_createmon | 1) & 0xFFFF); le16(b, S.ScrCmd_createmon >> 16)
  b[#b + 1] = 0; b[#b + 1] = PARTY_SIZE
  le16(b, species); le16(b, 30)
  le16(b, 0); le16(b, 30)   -- the four moves are supplied
  for _, move in ipairs({ MOVE_TACKLE, 0, 0, 0 }) do le16(b, move) end
  b[#b + 1] = 0x02
  runScript(b); F.idle(25)
end
local function startWild()
  local b = { 0xB6 }; le16(b, SPECIES_MAGIKARP); b[#b + 1] = 5; le16(b, 0)
  le16(b, 0); b[#b + 1] = 0; le16(b, 0)
  b[#b + 1] = 0xB7; b[#b + 1] = 0x02
  runScript(b)
end

local function inBattle() return F.cb2() == (S.BattleMainCB2 & ~1) end
local function isAction()
  local controller = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, p in ipairs(S.ActionInputFunctions) do if controller == (p & ~1) then return true end end
  return false
end
local function partyOpen() return F.cb2() == S.CB2_UpdatePartyMenu end
local function listOpen() return F.taskLive(S.Task_HandleSelectionMenuInput) end

-- The highlighted option, from 0, and the option at the top of the window.
local function index()
  local _, offset = F.partyActions()
  return offset + F.mcur(), offset
end
local function at(want, top)
  local i, offset = index()
  return i == want and offset == top, string.format("option %d, top %d", i, offset)
end

local function wraps(tag, count)
  local actions = F.partyActions()
  if not F.check(tag .. ": the list has " .. count .. " options", listOpen() and #actions == count,
      table.concat(actions, ",")) then return end
  local last, lastTop = count - 1, math.max(count - VISIBLE_ROWS, 0)
  F.check(tag .. ": opens on the first option", at(0, 0))
  F.shot(tag .. "_first")
  tap("Up")
  F.check(tag .. ": Up on the first option goes to the last", at(last, lastTop))
  F.shot(tag .. "_last")
  tap("Down")
  F.check(tag .. ": Down on the last option goes to the first", at(0, 0))

  local ordered = true
  for want = 1, last do tap("Down"); ordered = ordered and index() == want end
  F.check(tag .. ": Down visits every option in order", ordered and at(last, lastTop))
  tap("Down")
  F.check(tag .. ": and then returns to the first", at(0, 0))
  tap("Up")
  ordered = true
  for want = last - 1, 0, -1 do tap("Up"); ordered = ordered and index() == want end
  F.check(tag .. ": Up visits every option in order", ordered and at(0, 0))
end

F.run(function()
  if not F.check("boot", F.boot(100)) then F.finish(); return end
  for off = 0, PARTY_SIZE * S.Pokemon.size - 4, 4 do F.w32(S.gParties + off, 0) end
  F.w8(S.gPartiesCount, 0)
  giveMon(SPECIES_SMEARGLE); giveMon(SPECIES_SMEARGLE)
  F.setFlag(0x948)   -- FLAG_SYS_POKEMON_GET
  F.check("two Smeargle in the party", F.r8(S.gPartiesCount) == 2)

  tap("Start", 55)
  F.check("the Start menu offers the party", F.selectStartIcon(USM_ICO_PARTY))
  tap("A", 65)
  F.check("the party screen opens", partyOpen())
  tap("A", 40)
  wraps("long", 24)

  F.press("Down", 200); F.idle(14)
  local actions = F.partyActions()
  F.check("long: holding Down keeps the cursor inside the list", index() < #actions, select(2, at(0, 0)))
  F.check("long: Summary is still reachable", F.selectPartyAction(MENU_SUMMARY) and at(0, 0))
  tap("Up")
  F.check("long: the wrapped cursor is on Cancel", actions[index() + 1] == MENU_CANCEL1)
  tap("A", 40)
  F.check("long: A there cancels", partyOpen() and not listOpen())

  tap("A", 40)
  F.check("the cursor reaches Item", F.selectPartyAction(MENU_ITEM))
  tap("A", 40)
  wraps("medium", 4)
  for _ = 1, 10 do
    if F.ow() and F.r8(S.sLockFieldControls) == 0 then break end
    tap("B", 60)
  end

  F.dbg(); F.idle(30); F.bOut(4)
  startWild()
  F.check("a wild battle starts", waitFor(function() return inBattle() and F.battlers() >= 2 end, 1500))
  for _ = 1, 600 do
    if isAction() then break end
    tap("A", 6)
  end
  F.idle(20)
  for _ = 1, 8 do
    local cursor = F.r8(S.gActionSelectionCursor)
    if cursor == ACTION_POKEMON then break end
    tap((cursor & 1) ~= 0 and "Left" or "Down", 10)
  end
  tap("A", 2)
  F.check("the party screen opens in battle", waitFor(partyOpen, 300))
  F.idle(90)
  tap("Down"); tap("A", 40)
  wraps("short", 3)
  tap("Down")
  F.check("short: the second option is Summary", F.partyActions()[index() + 1] == MENU_SUMMARY)
  tap("Up"); tap("A", 2)
  F.check("short: the first option still sends the Pokemon out", waitFor(function()
    return inBattle() and F.r16(S.gBattlerPartyIndexes) == 1
  end, 900))
  F.check("no crash", not F.reportCrash("PartyActionWrap"))
  F.finish()
end)
