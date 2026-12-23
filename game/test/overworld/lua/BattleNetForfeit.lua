-- Walking out of a simulation at a Pokemon Center terminal hands the party back restored, as the
-- terminal promises, and the first Pokemon is the one that follows afterwards. The party used to be
-- healed only once the field was back, so a lead that had fainted left the next Pokemon following
-- until another map loaded.
--
-- Real input from the Oldale terminal: a Scaling match and then a Leader Sim. In the middle of each,
-- the lead is written as fainted and the second Pokemon as hurt, poisoned and out of PP; then Run, Yes.
-- Everything is set up with event commands, so the suite also runs on the ROM to play.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "BattleNetForfeit")

local ROUTE = { { 9, 8 }, { 9, 5 }, { 11, 5 }, { 11, 2 } }
local B_OUTCOME_FORFEITED = 9
local MARILL, SKITTY = 183, 300
local FLAG_HOENN_CHAMPION = 0xA4A
local FOLLOWER, OBJ_EVENT_MON = 0xFE, 0x4000
local scriptBuffer = S.gStringVar4 + 960

local function script(bytes)
  for i, byte in ipairs(bytes) do F.w8(scriptBuffer + i - 1, byte) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, scriptBuffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function mon(i) return S.gParties + i * S.Pokemon.size end
local function ppAddr(i) return mon(i) + 32 + F.r8(S.sSubstructOffsets + 24 + F.r32(mon(i)) % 24) * 12 + 8 end
local function pp(i) return F.r32(ppAddr(i)) ~ F.r32(mon(i)) ~ F.r32(mon(i) + 4) end

local function give(species, level)
  local create = S.ScrCmd_createmon | 1
  local bytes = { 0x23 }
  for shift = 0, 24, 8 do bytes[#bytes + 1] = (create >> shift) & 255 end
  for _, b in ipairs({ 0, 6, species & 255, species >> 8, level, 0, 0, 0, 0, 0, 2 }) do bytes[#bytes + 1] = b end
  script(bytes); F.idle(40)
end

local function followerSpecies()
  for i = 0, 15 do
    local b = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(b) & 1 == 1 and F.r8(b + S.ObjectEvent.localId) == FOLLOWER then
      local gfx = F.r16(b + S.ObjectEvent.graphicsId)
      return gfx & OBJ_EVENT_MON ~= 0 and gfx & 0x0FFF or -1
    end
  end
  return -1
end

local function choosingAction()
  local controller = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, fn in ipairs(S.ActionInputFunctions) do if controller == (fn & ~1) then return true end end
  return false
end

local function party()
  local t = {}
  for i = 0, F.r8(S.gPartiesCount) - 1 do
    t[#t + 1] = string.format("%d/%d status=%X pp=%08X", F.r16(mon(i) + S.Pokemon.hp),
      F.r16(mon(i) + S.Pokemon.maxHP), F.r32(mon(i) + S.Pokemon.status), pp(i))
  end
  return table.concat(t, " | ")
end

local function quitMatch(tag, rows)
  F.face("Up"); F.press("A", 2); F.idle(45)
  for n, row in ipairs(rows) do F.check(tag .. ": menu " .. n, F.pick(row, tag .. n, 30)) end
  local started = false
  for _ = 1, 60 do
    if F.battlers() > 0 and not F.ow() then started = true; break end
    F.press("A", 2); F.idle(30)
  end
  if not F.check(tag .. ": the match started", started) then F.shot(tag .. "_nostart"); return end
  for i = 1, 4000 do
    if choosingAction() then break end
    if i % 60 == 0 then F.press("A", 2) else F.idle(1) end
  end
  F.idle(30)
  local full = { pp(0), pp(1) }
  F.w16(mon(0) + S.Pokemon.hp, 0)
  F.w16(mon(1) + S.Pokemon.hp, 3)
  F.w32(mon(1) + S.Pokemon.status, 8)
  -- The PP word is encrypted, so the checksum of the box data moves with it.
  local sum = F.r16(mon(1) + 28)
  F.w32(ppAddr(1), F.r32(mon(1)) ~ F.r32(mon(1) + 4))
  F.w16(mon(1) + 28, (sum - (full[2] & 0xFFFF) - (full[2] >> 16)) & 0xFFFF)
  F.L("  " .. tag .. " in battle: " .. party())
  F.press("Down", 2); F.idle(12); F.press("Right", 2); F.idle(12)
  F.press("A", 2); F.idle(120)
  for _ = 1, 40 do
    if F.ow() or F.outcome() ~= 0 then break end
    -- The question opens on No.
    F.press("Up", 2); F.idle(12); F.press("A", 2); F.idle(30)
  end
  for i = 1, 3000 do
    if F.ow() then break end
    if i % 60 == 0 then F.press("A", 2) else F.idle(1) end
  end
  F.check(tag .. ": walked out of the match", F.ow() and F.outcome() == B_OUTCOME_FORFEITED, "outcome=" .. F.outcome())
  F.idle(60)
  local healed = true
  for i = 0, 1 do
    if F.r16(mon(i) + S.Pokemon.hp) ~= F.r16(mon(i) + S.Pokemon.maxHP) or F.r32(mon(i) + S.Pokemon.status) ~= 0
        or pp(i) ~= full[i + 1] then healed = false end
  end
  F.check(tag .. ": HP, status and PP restored", healed, party())
  F.check(tag .. ": the first Pokemon follows", followerSpecies() == MARILL, "species=" .. followerSpecies())
  for _ = 1, 40 do if F.ensureFree() then break end; F.press("B", 2); F.idle(30) end
  F.step("Down"); F.step("Down"); F.idle(20); F.shot(tag .. "_walk")
  F.check(tag .. ": it still does after walking", F.ow() and followerSpecies() == MARILL, "species=" .. followerSpecies())
  F.step("Up"); F.step("Up")
end

F.run(function()
  if not F.check("boot to the field", F.boot(25, true)) then F.finish(); return end
  F.idle(1100)
  if not F.check("field ready", F.ensureFree()) then F.finish(); return end
  for i = 0, S.Pokemon.size * 6 - 4, 4 do F.w32(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  give(MARILL, 15); give(SKITTY, 15)
  F.setFlag(FLAG_HOENN_CHAMPION, true)
  script({ 0x39, 2, 2, 0xFF, 9, 0, 8, 0, 0x27, 0x02 }); F.idle(400)
  F.check("in Oldale's Pokemon Center with two Pokemon", F.grp() == 2 and F.mapn() == 2 and F.r8(S.gPartiesCount) == 2)
  if not F.check("reached the terminal", F.route(ROUTE, "terminal")) then F.finish(); return end
  quitMatch("scaling", { 0, 0 })
  quitMatch("leader", { 1, 0, 0 })
  F.finish()
end)
