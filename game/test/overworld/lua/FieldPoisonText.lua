-- Poison and burns hurt outside battle, and what people say about poison must match.
--
-- OW_POISON_DAMAGE is GEN_3 and OW_BURN_DAMAGE is on: while the player walks, poison takes 1 HP every
-- four steps and a burn 1 HP every eight (src/field_poison.c), until the POKéMON faints. When the
-- whole team is down, the player whites out.
--
-- The suite gives a poisoned, a burned and a fainted-but-poisoned POKéMON (status written the way a
-- battle leaves it), walks with real input and checks the HP of each one step by step, then how each
-- status makes a POKéMON faint, then the Petalburg, Vermilion and Cherrygrove NPCs, whose lines, read
-- from gStringVar4, must say that walking with a poisoned POKéMON makes it faint. Last, a burn takes
-- the last HP of the team, which must white out, come back healed and hand control over.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "FieldPoisonText")

local HUB_GROUP = 100
local PETALBURG_MART_G, PETALBURG_MART_M = 8, 5
local VERMILION_PC_G, VERMILION_PC_M = 43, 1
local CHERRYGROVE_MART_G, CHERRYGROVE_MART_M = 77, 1
local CONTEXT_SHUTDOWN = 2
local PARTY_SIZE = 6
local MON = S.Pokemon.size
local STATUS1_POISON = 1 << 3
local STATUS1_BURN = 1 << 4
local VAR_POISON_STEP_COUNTER = 0x402B
local POISON_STEPS, BURN_STEPS = 4, 8

local function where() local x, y = F.pos(); return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y) end
local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) == CONTEXT_SHUTDOWN
end
local function instantText()
  local a = F.sb2() + S.SaveBlock2.optionsU16
  F.w16(a, (F.r16(a) & ~7) | 3)
end

local function decode(addr, max)
  local out = {}
  for i = 0, (max or 400) - 1 do
    local c = F.r8(addr + i)
    if c == 0xFF then break end
    if c == 0x00 then out[#out + 1] = " "
    elseif c >= 0xBB and c <= 0xD4 then out[#out + 1] = string.char(65 + c - 0xBB)
    elseif c >= 0xD5 and c <= 0xEE then out[#out + 1] = string.char(97 + c - 0xD5)
    elseif c >= 0xA1 and c <= 0xAA then out[#out + 1] = string.char(48 + c - 0xA1)
    elseif c == 0xAB then out[#out + 1] = "!"
    elseif c == 0xAD then out[#out + 1] = "."
    elseif c == 0xAE then out[#out + 1] = "-"
    elseif c == 0xB8 then out[#out + 1] = ","
    elseif c == 0xB4 then out[#out + 1] = "'"
    elseif c == 0xFE or c == 0xFA or c == 0xFB then out[#out + 1] = " "
    else out[#out + 1] = "?" end
  end
  return table.concat(out)
end

local function backToControl()
  for _ = 1, 80 do
    if hasControl() then return true end
    F.press("B", 2); F.idle(20)
  end
  return hasControl()
end

local function zeroParty()
  for off = 0, PARTY_SIZE * MON - 4, 4 do F.w32(S.gParties + off, 0) end
  F.w8(S.gPartiesCount, 0)
end
local function digits(n) n = n - 1; return n // 100, (n // 10) % 10, n % 10 end
local function giveMon(species, level)
  local want = F.r8(S.gPartiesCount) + 1
  for _ = 1, 3 do
    F.dbg(); F.idle(30); F.bOut(4)
    F.dbg(); F.sel(3); F.sel(1); F.idle(20)
    F.spin(digits(species)); F.idle(20)
    F.spin(digits(level)); F.idle(60); F.bOut(4)
    if F.r8(S.gPartiesCount) == want then return true end
    F.idle(60)
  end
  return false
end

local function talkUntilControl(dir, tag)
  if dir then F.face(dir) end
  local before = decode(S.gStringVar4)
  F.press("A", 2)
  local all = { [before] = true }
  for i = 1, 900 do
    if i % 8 == 0 and F.reportCrash(tag) then break end
    local t = decode(S.gStringVar4)
    if not all[t] then
      all[t] = true; all[#all + 1] = t; F.L("  " .. tag .. ": " .. t)
      F.idle(20); F.shot(tag)
    end
    -- A press on the final movement frame can be ignored. Allow another
    -- input window before giving up on an interaction that produced no text.
    if i > 30 and hasControl() and (#all > 0 or i > 100) then break end
    if i % 40 == 0 then F.press("A", 2) else F.idle(1) end
  end
  backToControl()
  return table.concat(all, " | ")
end

local function mon(slot) return S.gParties + slot * MON end
local function hp(slot) return F.r16(mon(slot) + S.Pokemon.hp) end
local function status(slot) return F.r32(mon(slot) + S.Pokemon.status) end
local function afflict(slot, st, points)
  F.w32(mon(slot) + S.Pokemon.status, st)
  if points then F.w16(mon(slot) + S.Pokemon.hp, points) end
end
local function resetSteps()
  F.w16(F.sb1() + S.SaveBlock1.vars + (VAR_POISON_STEP_COUNTER - 0x4000) * 2, 0)
end

-- Paces the free row of the Petalburg Mart, one tile per call.
local heading = "Right"
local function pace()
  local x = F.pos()
  if x >= 10 then heading = "Left" elseif x <= 5 then heading = "Right" end
  return F.step(heading)
end

-- Walks until the message about the fainted POKéMON appears and closes it. Returns the text and the steps.
local function walkToMessage(word, tag)
  for i = 1, 2 * BURN_STEPS do
    pace(); F.idle(20)
    if not hasControl() then
      F.idle(90)
      local t = decode(S.gStringVar4)
      F.shot(tag)
      backToControl()
      return t:find(word, 1, true) ~= nil, i, t
    end
  end
  return false, 0, "no message"
end

F.run(function()
  if not F.boot(HUB_GROUP) then F.check("boot to the hub", false); F.finish(); return end
  instantText()
  zeroParty()
  F.check("give three party POKéMON", giveMon(1, 20) and giveMon(4, 20) and giveMon(7, 20))

  F.check("warp to the Petalburg Mart", F.warpTo(0, 0, 8, 0, 0, 5, 0, 0, 0, PETALBURG_MART_G, PETALBURG_MART_M, "petalburg_mart"))
  instantText()
  F.leg(5, 7)
  afflict(0, STATUS1_POISON); afflict(1, STATUS1_BURN); afflict(2, STATUS1_POISON, 0)
  resetSteps()
  local poison0, burn0 = hp(0), hp(1)
  local steps, exact, detail = 0, true, ""
  for i = 1, 40 do
    if pace() then steps = steps + 1 end
    local p, b = poison0 - i // POISON_STEPS, burn0 - i // BURN_STEPS
    if exact and (hp(0) ~= p or hp(1) ~= b) then
      exact, detail = false, string.format("step %d: %d/%d, want %d/%d", i, hp(0), hp(1), p, b)
    end
    if i == POISON_STEPS then F.shot("poison_step") end
  end
  F.check("walked 40 steps", steps == 40, "steps=" .. steps)
  F.check("poison takes 1 HP every 4 steps and a burn 1 every 8", exact and poison0 > 12 and burn0 > 12, detail)
  F.check("both are still poisoned and burned", status(0) == STATUS1_POISON and status(1) == STATUS1_BURN)
  F.check("the fainted POKéMON stays at 0 HP", hp(2) == 0, "hp=" .. hp(2))

  F.check("the fainted POKéMON is not poisoned any more", status(2) == 0)

  afflict(2, 0, 20)
  afflict(1, 0)
  afflict(0, STATUS1_POISON, 2)
  resetSteps()
  local shown, count, text = walkToMessage("fainted", "poison_message")
  F.check("poison: the POKéMON faints on step 8", shown and count == 2 * POISON_STEPS, count .. ": " .. text)
  F.check("poison: 0 HP and no status", hp(0) == 0 and status(0) == 0, hp(0) .. "/" .. status(0))
  afflict(1, STATUS1_BURN, 1)
  resetSteps()
  shown, count, text = walkToMessage("fainted", "burn_message")
  F.check("burn: the POKéMON faints on step 8", shown and count == BURN_STEPS, count .. ": " .. text)
  F.check("burn: 0 HP and no status", hp(1) == 0 and status(1) == 0, hp(1) .. "/" .. status(1))
  local after0, after1 = hp(0), hp(1)
  for _ = 1, BURN_STEPS do pace() end
  F.check("nobody else loses HP and there is no white out", hp(0) == after0 and hp(1) == after1 and hp(2) == 20
    and F.grp() == PETALBURG_MART_G and F.mapn() == PETALBURG_MART_M)

  F.check("walk to the Petalburg Mart man", F.route({ { 9, 7 }, { 9, 5 } }, "petalburg_man"), where())
  local t = talkUntilControl("Up", "petalburg_man")
  F.check("Petalburg: the poison advice was read", t:find("ANTIDOTES", 1, true) ~= nil, t)
  F.check("Petalburg: walking makes it faint", t:find("lose HP until it faints", 1, true) ~= nil, t)

  F.check("warp to the Vermilion Pokemon Center", F.warpTo(0, 4, 3, 0, 0, 1, 0, 0, 0, VERMILION_PC_G, VERMILION_PC_M, "vermilion_pc"))
  instantText()
  -- Approach facing his patrol from above. Poll the actual object each frame so
  -- he cannot walk off during the turn-and-wait that fixed-position NPCs allow.
  local reached = F.route({ { 6, 7 }, { 4, 7 }, { 4, 6 }, { 4, 7 } }, "vermilion_man")
  F.check("walk to the Vermilion man", reached, where())
  t = ""
  if reached then
    for _ = 1, 1800 do
      for _, obj in ipairs(F.objdump()) do
        local addr = S.gObjectEvents + obj.i * S.ObjectEvent.stride
        if F.r8(addr + S.ObjectEvent.localId) == 2 and obj.x == 4 and obj.y == 8 then
          t = talkUntilControl(nil, "vermilion_man")
          break
        end
      end
      if t ~= "" then break end
      F.idle(1)
    end
  end
  F.check("Vermilion: the poison story was read", t:find("was poisoned", 1, true) ~= nil, t)
  F.check("Vermilion: it fainted while walking", t:find("while we were walking", 1, true) ~= nil, t)

  F.check("warp to the Cherrygrove Mart", F.warpTo(0, 7, 7, 0, 0, 1, 0, 0, 0, CHERRYGROVE_MART_G, CHERRYGROVE_MART_M, "cherrygrove_mart"))
  instantText()
  F.check("walk to the Cherrygrove boy", F.route({ { 4, 5 } }, "cherrygrove_boy"), where())
  t = talkUntilControl("Left", "cherrygrove_boy")
  F.check("Cherrygrove: the poison story was read", t:find("poisoned my", 1, true) ~= nil, t)
  F.check("Cherrygrove: it fainted from walking on", t:find("kept going", 1, true) ~= nil and t:find("fainted", 1, true) ~= nil, t)

  -- The last POKéMON standing faints from a burn.
  F.check("control before the white out", backToControl())
  afflict(0, 0, 0); afflict(1, 0, 0); afflict(2, STATUS1_BURN, 1)
  F.w16(F.sb1() + S.SaveBlock1.vars + (VAR_POISON_STEP_COUNTER - 0x4000) * 2, BURN_STEPS - 1)
  local whited, fainted, healed = false, false, false
  if not F.step("Down") then F.step("Right") end
  for i = 1, 3000 do
    if i % 8 == 0 and F.reportCrash("whiteout") then break end
    local text4 = decode(S.gStringVar4)
    if text4:find("fainted", 1, true) and not fainted then fainted = true; F.idle(40); F.shot("last_faints") end
    if text4:find("whited out", 1, true) and not whited then whited = true; F.idle(60); F.shot("whiteout") end
    healed = hp(0) > 1 and hp(1) > 1 and hp(2) > 1
    if healed and hasControl() then break end
    if i % 30 == 0 then F.press("A", 2) else F.idle(1) end
  end
  F.check("the last POKéMON faints and the player whites out", fainted and whited)
  F.check("the team comes back healed", healed and status(2) == 0, string.format("%d/%d/%d", hp(0), hp(1), hp(2)))
  F.check("out of the Mart and in control", backToControl()
    and not (F.grp() == CHERRYGROVE_MART_G and F.mapn() == CHERRYGROVE_MART_M), where())
  F.shot("after_whiteout")
  F.finish()
end)
