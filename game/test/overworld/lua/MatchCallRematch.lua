-- Match Call keeps registered contacts and conversations. Old saved invitations
-- cannot make a trainer ready or create an outstanding Buscapelea offer.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "MatchCallRematch")

local FLAG_SYS_POKENAV_GET = 0x94A
local FLAG_HAS_MATCH_CALL = 0x12F
local FLAG_ADDED_MATCH_CALL_TO_POKENAV = 0x130
local FLAG_ENABLE_ROXANNE_MATCH_CALL = 0x1D3
local TRAINER_REGISTERED_FLAGS_START = 0x15C
local REMATCH_CALVIN, REMATCH_ROXANNE = 34, 65
local SUBSTRUCT_MATCH_CALL_MAIN = 5
local MC = { numRegistered = 10, initFinished = 16, callback = 24 }

local function flag(id)
  local address, bit = F.sb1() + S.SaveBlock1.flags + id // 8, 1 << (id % 8)
  F.w8(address, F.r8(address) | bit)
end

local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function where()
  local x, y = F.pos()
  return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y)
end

local function decode(addr, max)
  local out = {}
  for i = 0, (max or 300) - 1 do
    local c = F.r8(addr + i)
    if c == 0xFF then break end
    if c == 0x00 or c == 0xFE or c == 0xFA or c == 0xFB then out[#out + 1] = " "
    elseif c >= 0xBB and c <= 0xD4 then out[#out + 1] = string.char(65 + c - 0xBB)
    elseif c >= 0xD5 and c <= 0xEE then out[#out + 1] = string.char(97 + c - 0xD5)
    elseif c >= 0xA1 and c <= 0xAA then out[#out + 1] = string.char(48 + c - 0xA1)
    elseif c == 0xAB then out[#out + 1] = "!"
    elseif c == 0xAD then out[#out + 1] = "."
    elseif c == 0xB4 then out[#out + 1] = "'"
    elseif c == 0xB8 then out[#out + 1] = ","
    elseif c == 0xF0 then out[#out + 1] = ":"
    else out[#out + 1] = "?" end
  end
  return table.concat(out)
end
local function matchCallMenu()
  local res = F.r32(S.gPokenavResources)
  if res < 0x02000000 or res >= 0x02040000 then return nil end
  local p = F.r32(res + 16 + SUBSTRUCT_MATCH_CALL_MAIN * 4)
  if p < 0x02000000 or p >= 0x02040000 then return nil end
  return p
end
local function listReady()
  local p = matchCallMenu()
  return p and F.r32(p + MC.initFinished) ~= 0 and (F.r32(p + MC.callback) & ~1) == (S.CB2_HandleMatchCallInput & ~1)
end
local function openMatchCall(tag)
  for _ = 1, 10 do if hasControl() then break end F.press("B", 2); F.idle(20) end
  local offered = false
  for _ = 1, 3 do
    F.press("Start", 2); F.idle(60)
    offered = F.selectStartIcon(3)
    if offered then break end
    for _ = 1, 4 do F.press("B", 2); F.idle(30) end
  end
  if not F.check(tag .. ": the Start menu offers the PokeNav", offered) then return false end
  F.press("A", 2); F.idle(240)
  F.press("Down", 2); F.idle(20); F.press("Down", 2); F.idle(20)
  F.press("A", 2)
  for _ = 1, 300 do if listReady() then break end F.idle(1) end
  F.idle(60)
  return F.check(tag .. ": the Match Call list opened", listReady(), where())
end
local function callAll(tag)
  local p = matchCallMenu()
  local n = F.r16(p + MC.numRegistered)
  local got = {}
  for i = 0, n - 1 do
    F.w8(S.gStringVar4, 0xFF)
    F.press("A", 2); F.idle(30)
    F.press("A", 2)
    for t = 1, 900 do
      if F.r8(S.gStringVar4) ~= 0xFF then break end
      if t % 40 == 0 then F.press("A", 2) else F.idle(1) end
    end
    local text = decode(S.gStringVar4)
    F.idle(90)
    F.shot(string.format("%s_call%d", tag, i))
    for _ = 1, 40 do
      if listReady() then break end
      F.press("A", 2); F.idle(40)
    end
    F.L(string.format("  %s #%d: %s", tag, i, text))
    got[#got + 1] = text
    F.press("Down", 2); F.idle(30)
  end
  return got
end
local function closePokenav(tag)
  for _ = 1, 10 do if F.ow() then break end F.press("B", 2); F.idle(90) end
  for _ = 1, 10 do if F.ensureFree() then break end F.press("B", 2); F.idle(20) end
  F.check(tag .. ": back on the field and walkable", F.ow() and F.ensureFree(), where())
end
local function travelToRustboro()
  -- Enter the normal overworld menu context when the fresh fixture is still in the truck.
  local address = S.gStringVar4 + 960
  for i, value in ipairs({0x39, 0, 3, 255, 27, 0, 20, 0, 0x27, 0x02}) do
    F.w8(address + i - 1, value)
  end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, address)
  F.w8(S.sGlobalScriptContextStatus, 0)
  for i = 1, 1000 do
    if F.grp() == 0 and F.mapn() == 3 and hasControl() then return true end
    if i % 30 == 0 then F.press("B", 2) else F.idle(1) end
  end
  return false
end

F.run(function()
  if not F.check("boot to field", F.boot(nil, true)) then F.finish(); return end
  if not F.check("reach Rustboro", travelToRustboro()) then F.finish(); return end
  for _, id in ipairs({FLAG_SYS_POKENAV_GET, FLAG_HAS_MATCH_CALL, FLAG_ADDED_MATCH_CALL_TO_POKENAV,
      FLAG_ENABLE_ROXANNE_MATCH_CALL, TRAINER_REGISTERED_FLAGS_START + REMATCH_CALVIN}) do
    flag(id)
  end
  local legacy = F.sb1() + S.SaveBlock1.trainerRematches
  F.w8(legacy + REMATCH_CALVIN, 1)
  F.w8(legacy + REMATCH_ROXANNE, 1)

  if openMatchCall("old save slots") then
    local rows = callAll("old save slots")
    local roxanne, calvin = false, false
    for _, row in ipairs(rows) do
      roxanne = roxanne or row:sub(1, 7) == "ROXANNE" and not row:find("GYM is ready", 1, true)
      calvin = calvin or row:find("CALVIN", 1, true) ~= nil
    end
    F.check("Roxanne answers without claiming an invitation from the save", roxanne)
    F.check("registered field trainer still answers Match Call", calvin)
    closePokenav("old save slots")
  end
  F.check("legacy bytes do not create a temporary offer", F.r8(S.sOfferCount) == 0)
  F.finish()
end)
