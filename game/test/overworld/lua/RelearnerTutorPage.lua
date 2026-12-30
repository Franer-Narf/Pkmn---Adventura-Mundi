-- The relearner's Tutor page offers the moves that no TM or HM teaches, unlocked by level.
--
-- Each case gives a Pokemon, opens Relearn from the summary with real input and presses Select until
-- the Tutor page is up. The page must hold exactly the expected moves in the order that unlocks them:
-- none above the Pokemon's level, and none that its Level-up or Egg page already offers.
--   Magikarp 20: every page is empty, so the summary does not even open Relearn.
--   Raichu 54 and 55: Volt Tackle unlocks at 55.
--   Mew 100: the longest page. The cursor reaches Cancel, and the last move is taught.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/RelearnerTutorPage.lua <rom>
-- PW_TUTOR_ONLY=<text> runs matching cases.

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "RelearnerTutorPage")

local ONLY = os.getenv("PW_TUTOR_ONLY")
local HUB = 100
local FLAG_SYS_POKEMON_GET = 0x948
local TUTOR_PAGE = 3
local LIST_CANCEL = 0xFFFFFFFE
local CONTEXT_RUNNING = 0
local SCRIPT_BUF = S.gStringVar4 + 960
local VOLT_TACKLE = 344

local RAICHU_54 = {
  45, 189, 111, 86, 24, 99, 29, 209, 253, 270, 69, 282, 6, 205, 313, 5, 102, 129,
  174, 204, 186, 36, 34, 197, 21, 97, 207, 324, 164, 68, 66, 343, 364, 173, 283, 393,
  130, 435, 417, 214, 38, 223, 25,
}
local RAICHU_55 = { table.unpack(RAICHU_54) }
RAICHU_55[#RAICHU_55 + 1] = VOLT_TACKLE

local CASES = {
  { tag = "Magikarp 20", species = 129, level = 20 },
  { tag = "Raichu 54", species = 26, level = 54, list = RAICHU_54 },
  { tag = "Raichu 55", species = 26, level = 55, list = RAICHU_55 },
  { tag = "Mew 100", species = 151, level = 100, count = 162, teach = 143 },
}

local function tap(key, frames)
  F.press(key, 2)
  F.idle(frames or 120)
end

local function activeTask(fn)
  for i = 0, S.Task.count - 1 do
    local t = S.gTasks + i * S.Task.stride
    if F.r8(t + S.Task.isActive) ~= 0 and (F.r32(t + S.Task.func) & ~1) == fn then return true end
  end
  return false
end

local function waitFor(pred, frames)
  for _ = 1, frames // 5 do
    if pred() then return true end
    F.idle(5)
  end
  return pred()
end

local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, CONTEXT_RUNNING)
  waitFor(function() return F.r8(S.sGlobalScriptContextStatus) ~= CONTEXT_RUNNING end, 600)
  F.idle(30)
end

-- createmon with no optional fields: the species' default level-up moveset.
local function giveOnly(species, level)
  for off = 0, 6 * S.Pokemon.size - 4, 4 do F.w32(S.gParties + off, 0) end
  F.w8(S.gPartiesCount, 0)
  local fn = S.ScrCmd_createmon | 1
  runScript({ 0x23, fn & 0xFF, (fn >> 8) & 0xFF, (fn >> 16) & 0xFF, fn >> 24, 0, 6,
    species & 0xFF, species >> 8, level, 0, 0, 0, 0, 0, 0x02 })
end

local function knownMoves()
  local a = S.gParties
  local key = F.r32(a) ~ F.r32(a + 4)
  local w = a + 32 + F.r8(S.sSubstructOffsets + 24 + F.r32(a) % 24) * 12
  local first, second = F.r32(w) ~ key, F.r32(w + 4) ~ key
  return { first & 0x7FF, (first >> 16) & 0x7FF, second & 0x7FF, (second >> 16) & 0x7FF }
end
local function knows(move)
  for _, m in ipairs(knownMoves()) do if m == move then return true end end
  return false
end

local function relearner() return F.r32(S.sMoveRelearnerStruct) end
local function onList() return relearner() ~= 0 and activeTask(S.Task_MoveRelearner_HandleInput) end
local function choices() return F.r8(relearner() + S.MoveRelearner.numMenuChoices) end
local function cursor() return F.r16(S.sMoveRelearnerScrollState) + F.r16(S.sMoveRelearnerScrollState + 2) end
local function listMoves()
  local t = {}
  for k = 0, choices() - 2 do t[#t + 1] = F.r16(relearner() + S.MoveRelearner.movesToLearn + k * 2) end
  return t
end

local function openRelearn()
  tap("Start"); F.selectStartIcon(1); tap("A", 240); tap("A"); tap("A", 300)
  tap("Right", 180); tap("Right", 180); tap("Start", 240)
  return waitFor(onList, 300)
end

local function leaveRelearn()
  for _ = 1, 12 do
    if F.ow() then break end
    tap("B", 180)
  end
  F.bOut(3)
  return waitFor(F.ow, 300)
end

-- Select goes round the pages that have something to teach and comes back to the first.
local function openTutorPage()
  for _ = 1, 4 do
    if F.r8(S.gMoveRelearnerState) == TUTOR_PAGE then return true end
    tap("Select", 40)
  end
  return F.r8(S.gMoveRelearnerState) == TUTOR_PAGE
end

local function runCase(c)
  local tag = c.tag
  if ONLY and not tag:find(ONLY, 1, true) then return end
  F.L("== " .. tag .. " ==")
  giveOnly(c.species, c.level)
  local known = knownMoves()
  local relearn = openRelearn()
  if not c.list and not c.count then
    F.shot(tag:gsub("%W", "_"))
    F.check(tag .. ": nothing to relearn, so the summary offers no Relearn", not relearn)
    F.check(tag .. ": back on the field", leaveRelearn())
    return
  end
  if not F.check(tag .. ": Relearn opens from the summary", relearn, string.format("cb2=%08X", F.cb2())) then
    F.shot(tag:gsub("%W", "_") .. "_closed")
    return
  end
  local opened = openTutorPage()
  F.idle(30)
  F.shot(tag:gsub("%W", "_"))
  if not F.check(tag .. ": Select opens the Tutor page", opened, "page=" .. F.r8(S.gMoveRelearnerState)) then return end

  local got = listMoves()
  F.L(string.format("  list (%d): %s", #got, table.concat(got, ",")))
  if c.list then
    local expected = {}
    for _, m in ipairs(c.list) do
      local isKnown = false
      for _, k in ipairs(known) do isKnown = isKnown or k == m end
      if not isKnown then expected[#expected + 1] = m end
    end
    F.check(tag .. ": the page holds exactly the unlocked moves, in order", table.concat(got, ",") == table.concat(expected, ","),
      "expected " .. table.concat(expected, ","))
  else
    local seen, repeated = {}, false
    for _, m in ipairs(got) do repeated = repeated or seen[m] or m == 0; seen[m] = true end
    F.check(tag .. ": the page holds " .. c.count .. " different moves", #got == c.count and not repeated, "count=" .. #got)
    for _, k in ipairs(known) do F.check(tag .. ": the known move " .. k .. " is not offered", not seen[k]) end
  end

  if c.teach then
    for _ = 1, 400 do
      if cursor() == #got then break end
      F.press("Down", 2); F.idle(6)
    end
    F.idle(30)
    F.shot(tag:gsub("%W", "_") .. "_end")
    local cancel = F.r32(relearner() + S.MoveRelearner.menuItems + #got * S.MoveRelearner.menuItemStride + 4)
    F.check(tag .. ": the cursor reaches Cancel at the end", cursor() == #got and cancel == LIST_CANCEL,
      string.format("cursor=%d id=%08X", cursor(), cancel))
    tap("Up", 40)
    F.check(tag .. ": the last move is " .. c.teach, got[cursor() + 1] == c.teach, "move=" .. (got[cursor() + 1] or -1))
    for _ = 1, 40 do
      if knows(c.teach) then break end
      tap("A", 90)
    end
    F.idle(120)
    F.shot(tag:gsub("%W", "_") .. "_taught")
    F.check(tag .. ": it learns the last move", knows(c.teach), table.concat(knownMoves(), ","))
  end
  F.check(tag .. ": back on the field", leaveRelearn())
end

F.run(function()
  if not F.boot(HUB) then F.check("boot", false); F.finish(); return end
  runScript({ 0x29, FLAG_SYS_POKEMON_GET & 0xFF, FLAG_SYS_POKEMON_GET >> 8, 0x02 }) -- setflag: the party icon
  for _, c in ipairs(CASES) do runCase(c) end
  F.check("no crash", not F.crashScreen())
  F.finish()
end)
