-- Test the island's real object and battle scripts. The fixture controls only
-- time, eligibility, the starting position and the player's battle supplies.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateIslandJirachi")
local B = require("bank_pc_lib")(F, S)

local ISLAND, EXTERIOR = 101, 0
local HOENN, JOHTO, KANTO = 0xA4A, 0xA49, 0xA48
local OWNED, CHALET, CAUGHT = 0xDD8, 0xDD9, 0xDE0
local JIRACHI, LOCALID = 385, 3
local ATTEMPT_LOW = 0x40DB

local function flag(id, on)
  local addr = F.sb1() + S.SaveBlock1.flags + id // 8
  local mask = 1 << (id % 8)
  if on ~= nil then F.w8(addr, on and (F.r8(addr) | mask) or (F.r8(addr) & ~mask)) end
  return (F.r8(addr) & mask) ~= 0
end

local function dayStamp()
  local addr = F.sb1() + S.SaveBlock1.vars + (ATTEMPT_LOW - 0x4000) * 2
  return F.r16(addr) | (F.r16(addr + 2) << 16)
end

local function setMinute(minutes)
  local sb = F.sb2()
  F.w16(sb + 14, minutes // 60)
  F.w8(sb + 16, minutes % 60)
  F.w8(sb + 17, 0)
  F.w8(sb + 18, 0)
  F.idle(240)
end

local function visible()
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(obj) & 1 ~= 0 and F.r8(obj + S.ObjectEvent.localId) == LOCALID
      and F.r16(obj + S.ObjectEvent.x) == 49 + 7 and F.r16(obj + S.ObjectEvent.y) == 9 + 7 then
      return true
    end
  end
  return false
end

local function dex(field)
  local bit = JIRACHI - 1
  return F.r8(F.sb1() + field + bit // 8) & (1 << (bit % 8)) ~= 0
end

local function armed()
  local fn = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, expected in ipairs(S.ActionInputFunctions) do
    if fn == expected then return true end
  end
  return false
end

local function approach()
  return B.warp(ISLAND, EXTERIOR, 49, 10)
end

local function startBattle()
  if not visible() then return false end
  F.face("Up")
  B.tap("A", 10)
  return B.await(armed, "A", 2400) and F.r16(S.gBattleMons + S.BattlePokemon.size) == JIRACHI
end

local function runAway()
  B.tap("Right", 8)
  B.tap("Down", 8)
  if F.r8(S.gActionSelectionCursor) ~= 3 then return false end
  B.tap("A", 8)
  return B.await(B.unlocked, "A", 3600) and F.outcome() == 4
end

local function win()
  B.tap("A", 32)
  B.tap("A", 32)
  return B.await(B.unlocked, "A", 4600) and F.outcome() == 1
end

local function seedSupplies()
  local buffer, ctx = S.gStringVar4 + 960, S.sGlobalScriptContext
  local call = S.ScrCmd_createmon | 1
  -- One level-100 Snorlax with Hyper Beam and low recorded met level.
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  local data = {0x23, call & 255, call >> 8 & 255, call >> 16 & 255, call >> 24,
    0, 6, 143, 0, 100, 0, 0, 0, 30, 0, 63, 0, 0, 0, 0, 0, 0, 0,
    0x44, 4, 0, 2, 0, 2}
  for i, b in ipairs(data) do F.w8(buffer + i - 1, b) end
  F.w8(ctx, 0); F.w8(ctx + 1, 1); F.w32(ctx + 4, 0)
  F.w32(ctx + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  B.await(B.unlocked)
  local addr = S.gParties
  local p, key = F.r32(addr), F.r32(addr) ~ F.r32(addr + 4)
  local misc = F.r8(S.sSubstructOffsets + 72 + p % 24) * 3
  local sum = 0
  for i = 0, 11 do
    local cell = addr + 32 + 4 * i
    local v = F.r32(cell) ~ key
    if i == misc then v = (v & ~(0x7F << 16)) | (1 << 16) end
    sum = sum + (v & 0xFFFF) + (v >> 16)
    F.w32(cell, v ~ key)
  end
  F.w16(addr + 28, sum & 0xFFFF)
  return F.r8(S.gPartiesCount) == 1 and F.itemCount(4) >= 1
end

F.run(function()
  if not F.check("loads own v16 fixture", F.boot(nil, true)) then F.finish(); return end
  F.noWildPokemon() -- PrivateIslandWild.lua covers them
  if os.getenv("PW_JIRACHI_RECOVERY") then
    F.check("older generation remembers the failed night without catch", dayStamp() == 2 and not flag(CAUGHT)
      and not dex(S.SaveBlock1.dexCaught) and not visible())
    setMinute(82)
    F.check("next night is still available after recovery", visible())
    F.finish(); return
  end

  if not F.check("test lead and balls ready", seedSupplies()) then F.finish(); return end
  flag(OWNED, false); flag(CHALET, false)
  flag(HOENN, true); flag(JOHTO, true); flag(KANTO, true)
  setMinute(21)
  F.check("night and three leagues without ownership are insufficient", approach() and not visible())
  flag(OWNED, true)
  for _, league in ipairs({HOENN, JOHTO, KANTO}) do
    flag(league, false); F.idle(190)
    F.check(string.format("night with league %X missing", league), not visible())
    flag(league, true); F.idle(190)
  end
  setMinute(2)
  F.check("daytime hides the encounter", not visible())
  setMinute(21)
  F.check("night reveals Jirachi without the chalet", visible())
  F.shot("jirachi-noche-sin-chalet")

  if not F.check("A starts the scripted Jirachi battle", startBattle()) then F.finish(); return end
  F.shot("jirachi-combate")
  if not F.check("run away without catching", runAway()) then F.finish(); return end
  F.check("fleeing consumes only this night", dayStamp() == 1 and not flag(CAUGHT) and not visible())
  F.check("no same-night retry after leaving the island", B.warp(13, 10, 8, 11) and approach() and not visible())

  flag(CHALET, true)
  setMinute(51)
  F.check("next night returns Jirachi with chalet built", visible())
  F.shot("jirachi-noche-con-chalet")
  if not F.check("second night starts another battle", startBattle()) then F.finish(); return end
  if not F.check("knock out Jirachi in battle", win()) then F.finish(); return end
  F.check("defeat hides Jirachi without marking caught", dayStamp() == 2 and not visible()
    and not flag(CAUGHT) and dex(S.SaveBlock1.dexSeen) and not dex(S.SaveBlock1.dexCaught))
  F.check("Save/Continue keeps the failed night blocked", B.saveContinue() and dayStamp() == 2
    and not flag(CAUGHT) and not visible())

  setMinute(81)
  if not F.check("third night starts a new battle", startBattle()) then F.finish(); return end
  F.press("R", 4); F.idle(240)
  F.check("catch Jirachi and register it in the Pokédex", B.await(B.unlocked, "A", 4200)
    and F.outcome() == 7 and flag(CAUGHT) and dex(S.SaveBlock1.dexCaught) and not visible())
  F.check("Save/Continue keeps the catch and suppresses the object", B.saveContinue() and flag(CAUGHT) and not visible())
  setMinute(111)
  F.check("next night remains empty after capture", flag(CAUGHT) and not visible())
  F.check("visits to Johto and Kanto preserve the catch and the completed night",
    B.warp(83, 7, 5, 6) and flag(CAUGHT) and dayStamp() == 3
    and B.warp(37, 1, 15, 20) and flag(CAUGHT) and dayStamp() == 3)
  F.check("another visit does not restore the caught Jirachi", B.warp(13, 10, 8, 11) and approach() and not visible())
  F.finish()
end)
