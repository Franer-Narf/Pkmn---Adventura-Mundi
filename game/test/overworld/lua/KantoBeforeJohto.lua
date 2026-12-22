-- The Hoenn Champion goes to Kanto first; Johto opens when Oak recommends them after the Kanto League.
--   1. Birch and the rival count the captures still missing, and Birch signs at 107.
--   2. Before the recommendation, neither the hub gate nor the Vermilion launch leads to Johto.
--   3. Oak congratulates the Kanto Champion, hands over the S.S. TICKET and opens Johto, only once.
--   4. The launch and the gate both land in New Bark Town, and an earlier Johto save keeps its access.
-- Works in both languages: it reads flags, maps, items and the numbers in the messages.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/KantoBeforeJohto.lua

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "KantoBeforeJohto")

local HOENN_CHAMPION, KANTO_CHAMPION, INTERNATIONAL, JOHTO_OPEN = 0xA4A, 0xA48, 0xDD6, 0xDE3
local HUB_TOUR, HIDE_BIRCH, HIDE_RIVAL, HIDE_OAK = 0xDCF, 0x2D1, 0x379, 0xA40 + 0x2B
local SS_TICKET = 727
local HUB, PORT, OAK, BIRCH, NEW_BARK = { 100, 0 }, { 43, 2 }, { 38, 3 }, { 1, 4 }, { 75, 0 }

local function flag(id) return F.r8(F.sb1() + S.SaveBlock1.flags + id // 8) & (1 << id % 8) ~= 0 end
local function free()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end
local function run(bytes)
  local address = S.gStringVar4 + 960
  for i, value in ipairs(bytes) do F.w8(address + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0); F.w8(S.sGlobalScriptContext + 1, 1); F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, address); F.w8(S.sGlobalScriptContextStatus, 0)
end
local function on(map) return F.grp() == map[1] and F.mapn() == map[2] end
local function warp(map, x, y)
  run({ 0x39, map[1], map[2], 255, x, 0, y, 0, 0x27, 0x02 })   -- warp, waitstate, end
  F.idle(60)
  for i = 1, 2400 do
    if on(map) and free() then F.idle(20); return true end
    if i % 30 == 0 then F.press("B", 2) else F.idle(1) end
  end
  return false
end
-- The digits of the message on screen, in reading order (the charmap's '0' is 0xA1).
local function numbers()
  local out, current = {}, nil
  for i = 0, 900 do
    local c = F.r8(S.gStringVar4 + i)
    if c >= 0xA1 and c <= 0xAA then current = (current or 0) * 10 + c - 0xA1
    else
      if current then out[#out + 1] = current; current = nil end
      if c == 0xFF then break end
    end
  end
  return out
end
local function yesNo() return F.taskLive(S.Task_HandleYesNoInput) or F.taskLive(S.Task_CallYesOrNoCallback)
  or F.taskLive(S.Task_HandleMultichoiceInput) end
-- Talks to whoever stands in front and pages to the end. Returns whether a question came up and the
-- set of numbers read on the way; `answer` is the key for a question.
local function talk(answer, tag)
  local asked, seen, start = false, {}, { F.grp(), F.mapn() }
  F.press("A", 3); F.idle(30)
  if free() then return nil end
  F.shot(tag)
  for _ = 1, 400 do
    for _, n in ipairs(numbers()) do seen[n] = true end
    if free() or not on(start) then return asked, seen end
    if yesNo() then
      if not asked then F.shot(tag .. "_question") end
      asked = true; F.press(answer, 2)
    else F.press("A", 2) end
    F.idle(16)
  end
  F.shot(tag .. "_stuck")
  return nil
end
local function landed(map)
  for i = 1, 2400 do
    if on(map) and free() then return true end
    if i % 30 == 0 then F.press("B", 2) else F.idle(1) end
  end
  return false
end
local function facing(map, x, y) local ok = warp(map, x, y); F.face("Up"); F.idle(10); return ok end

F.run(function()
  F.check("boot", F.boot(nil, true))
  F.setFlag(HUB_TOUR); F.setFlag(HOENN_CHAMPION)
  F.setFlag(0x861)                                    -- FLAG_SYS_POKEDEX_GET
  F.w16(F.sb1() + S.SaveBlock1.vars + 0x84 * 2, 5)     -- VAR_BIRCH_LAB_STATE: every Hoenn scene is over
  F.setFlag(HIDE_BIRCH, false); F.setFlag(HIDE_RIVAL, false)

  -- 1. The research before the trip.
  F.check("Birch's lab", facing(BIRCH, 6, 5))
  local asked, seen = talk("B", "birch_pending")
  F.check("Birch tells the goal and what is missing", asked ~= nil and seen[107] and seen[0] and not flag(INTERNATIONAL))
  F.check("rival's side of the lab", facing(BIRCH, 7, 5))
  asked, seen = talk("B", "rival_pending")
  F.check("the rival mentions the research too", asked ~= nil and seen[107])
  F.check("hub before Birch's permission", facing(HUB, 11, 3))
  asked = talk("B", "kanto_locked")
  F.check("the Kanto gate waits for Birch", asked == false and on(HUB))
  F.grantInternational(); F.setFlag(INTERNATIONAL, false); F.setFlag(JOHTO_OPEN, false)
  F.check("back to Birch", facing(BIRCH, 6, 5))
  talk("B", "birch_signs")
  F.check("Birch recommends the Champion to Oak", flag(INTERNATIONAL) and not flag(JOHTO_OPEN))

  -- 2. Johto is still closed.
  F.check("hub with Birch's permission", facing(HUB, 16, 3))
  asked = talk("A", "johto_locked")
  F.check("the Johto gate explains itself and stays shut", asked == false and on(HUB))
  F.check("Vermilion port", facing(PORT, 8, 18))
  asked = talk("A", "launch_locked")
  F.check("the launch does not sail without the recommendation", asked == false and on(PORT))
  F.check("the Kanto gate is open", facing(HUB, 11, 3) and talk("B", "kanto_open") == true and on(HUB))

  -- 3. Oak after the Kanto League.
  F.setFlag(HIDE_OAK, false)
  F.check("Oak's lab before the League", warp(OAK, 6, 4))
  F.setFlag(HIDE_OAK, false)
  F.check("no recommendation before the League", not flag(JOHTO_OPEN) and F.itemCount(SS_TICKET) == 0)
  F.setFlag(KANTO_CHAMPION)
  F.face("Up"); F.idle(10)
  talk("B", "oak_recommends")
  F.check("Oak opens Johto and gives the ticket", flag(JOHTO_OPEN) and F.itemCount(SS_TICKET) == 1,
    "tickets=" .. F.itemCount(SS_TICKET))
  F.check("Oak's lab again", facing(OAK, 6, 4))
  F.check("Oak goes back to his usual topics", talk("B", "oak_usual") ~= nil and F.itemCount(SS_TICKET) == 1)

  -- 4. First trip, by either way.
  F.check("Vermilion port with the ticket", facing(PORT, 8, 18))
  asked = talk("B", "launch_declined")
  F.check("the launch can be declined", asked == true and on(PORT))
  F.face("Up"); F.idle(10)
  asked = talk("A", "launch_boards")
  F.check("the launch lands in New Bark Town", asked == true and landed(NEW_BARK), F.grp() .. "/" .. F.mapn())
  F.shot("new_bark")
  local x, y = F.pos()
  F.check("next to Elm's lab", x == 10 and y == 11, x .. "," .. y)
  F.idle(240); landed(NEW_BARK)   -- the town's arrival scene
  F.idle(60); landed(NEW_BARK)    -- Elm's assistant and the parcel
  F.check("the party is untouched by the trip", F.r8(S.gPartiesCount) <= 6)

  -- A save that had already been in Johto while the order was free never needs the recommendation.
  F.setFlag(JOHTO_OPEN, false); F.setFlag(KANTO_CHAMPION, false)
  F.check("hub on an earlier Johto save", facing(HUB, 16, 3))
  asked = talk("A", "johto_kept")
  F.check("the gate still opens for it", asked == true and landed(NEW_BARK), F.grp() .. "/" .. F.mapn())
  F.check("Vermilion on an earlier Johto save", facing(PORT, 8, 18))
  asked = talk("A", "launch_transit")
  F.check("the launch points to World Transit", asked == false and on(PORT))
  F.finish()
end)
