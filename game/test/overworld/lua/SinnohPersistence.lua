-- Use real field actions, victory, Save, power cycle and Continue.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = dofile(os.getenv("PW_SYMBOLS") or here .. "symbols.lua")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohPersistence")
local X = require("sinnoh_field")(F, S)
-- See the offset assertions in load_save.c and the indices in cleared_obstacles.h.
local SINNOH, TRAINERS, OBSTACLES = 14752, 292, 372
local function cleared(bit)
  return F.r8(F.sb1() + SINNOH + OBSTACLES + bit // 8) & (1 << (bit % 8)) ~= 0
end
local function defeated() return F.r8(F.sb1() + SINNOH + TRAINERS) & 1 ~= 0 end
local function tree()
  return F.r32(S.gPokemonStoragePtr) + 34144 + 8 + 0x1A * 8 -- Route208, Nanab
end
local function bytes(addr, count)
  local t = {}
  for i = 0, count - 1 do t[#t+1] = string.char(F.r8(addr+i)) end
  return table.concat(t)
end
local function hoenn()
  local s = S.SaveBlock1
  return bytes(F.sb1() + s.flags + 0x500 // 8, 137)
      .. bytes(F.sb3() + S.SaveBlock3.clearedObstacleBits, 64)
      .. bytes(F.sb1() + s.berryTrees, 128 * 8)
end
local function visible(id)
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(obj) & 1 == 1 and F.r8(obj + S.ObjectEvent.localId) == id then
      return F.r8(obj + 1) & 32 == 0
    end
  end
  return false
end
local function save()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  F.press("Start", 2)
  F.idle(60)
  if not F.selectStartIcon(7) or not X.await(function() return F.r16(S.gSaveAttemptStatus) == 1 end, "A", 1200) then
    return false
  end
  F.idle(100)
  client.reboot_core()
  F.idle(240)
  return F.boot(nil, true) and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
     and F.r32(F.sb2() + 0xF2C) == 0x444E4D41
end
F.run(function()
  if not X.boot() then return F.finish() end
  local before = hoenn()
  local initial = F.itemCount(531)
  local obstacles = {{"Route206",18,104,11,4}, {"OreburghGate_1F",15,5,5,89}}
  for _, e in ipairs(obstacles) do
    if not X.warp(e[1], e[2], e[3]) then return F.finish() end
    F.check(e[1] .. " presente", not cleared(e[5]) and visible(e[4]))
    F.check(e[1] .. " retirado", X.interact() and cleared(e[5]) and not visible(e[4]))
    F.shot(e[1])
  end
  if not X.warp("Route208",51,13) then return F.finish() end
  F.check("baya madura", F.r8(tree()) ~= 0 and F.r8(tree()+1) & 7 == 5)
  F.check("recogida", X.interact() and F.itemCount(531) > initial and F.r8(tree()) == 0)
  F.shot("baya")
  local count = F.itemCount(531)
  -- Walk into Tristan's sight instead of setting a trainer flag.
  if not X.warp("Route202",4,17) then return F.finish() end
  F.check("entrenador pendiente", not defeated())
  F.step("Up")
  local battle = X.await(function() return F.cb2() == S.BattleMainCB2 & ~1 and F.battleFlags() & 8 ~= 0 end, "A", 1000)
  if not F.check("combate", battle and F.r16(S.gTrainerBattleParameter+2) == 1806) then return F.finish() end
  F.shot("tristan")
  F.check("victoria", X.await(X.unlocked, "A", 4600) and F.outcome() == 1 and defeated())
  local savedX, savedY = F.pos()
  F.check("bancos de Hoenn antes de guardar", before == hoenn())
  if not F.check("guardar, apagar y continuar", save()) then return F.finish() end
  F.check("entrenador vencido", defeated() and X.at("Route202",savedX,savedY))
  F.check("baya y mochila", count > initial and F.itemCount(531) == count and F.r8(tree()) == 0)
  for _, e in ipairs(obstacles) do
    if not X.warp(e[1], e[2], e[3]) then return F.finish() end
    F.check(e[1] .. " sigue libre", cleared(e[5]) and not visible(e[4]))
  end
  F.check("entrenadores, obstáculos y bayas de Hoenn", before == hoenn())
  F.finish()
end)
