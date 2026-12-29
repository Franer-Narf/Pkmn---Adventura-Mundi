-- Complement SinnohWalk with continuous Surf paths, waterfall climbs and Cycling Road.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = dofile(os.getenv("PW_SYMBOLS") or here .. "symbols.lua")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohTraversal")
local X = require("sinnoh_field")(F, S)
local dirs = {U={"Up",0,-1}, D={"Down",0,1}, L={"Left",-1,0}, R={"Right",1,0}}
local function avatar() return F.r8(S.gPlayerAvatar) end
local function where()
  local x, y = F.pos()
  return string.format("%d/%d (%d,%d) avatar=%02x", F.grp(), F.mapn(), x, y, avatar())
end

-- Release the key as soon as the target tile is reached, including on the bicycle.
local function path(name, x, y, steps, mask)
  local count = 0
  for key, n in steps:gmatch("([UDLR])(%d+)") do
    local dir = dirs[key]
    for _ = 1, tonumber(n) do
      x, y = x + dir[2], y + dir[3]
      for frame = 1, 38 do
        joypad.set({[dir[1]]=true})
        emu.frameadvance()
        if X.at(name,x,y) then break end
      end
      if not X.at(name,x,y) or avatar() & mask == 0 then
        F.shot(name .. "_stop")
        return F.check(name .. " destino " .. x .. "," .. y, false, where())
      end
      count = count + 1
    end
    F.idle(24)
  end
  F.shot(name)
  return F.check(name .. " recorrido", X.at(name,x,y) and X.unlocked() and avatar() & mask ~= 0, count .. " pasos")
end

local function surf(name,x,y,steps)
  if not X.warp(name,x,y) then return end
  if F.check(name .. " Surf", avatar() & 8 ~= 0, where()) then path(name,x,y,steps,8) end
end
local function climb(name,x,y,top)
  if not X.warp(name,x,y) then return end
  F.check(name .. " Cascada", avatar() & 8 ~= 0 and X.interact() and X.at(name,x,top) and avatar() & 8 ~= 0, where())
  F.shot(name)
end

F.run(function()
  if not X.boot() then return F.finish() end
  -- Keep sight battles out of this traversal, as in SinnohWalk.
  for i = 0,79 do F.w8(F.sb1()+14752+292+i,255) end
  surf("Route220",60,19,"U6L21D1L9D2L3D1L1D5L3U1L1U1L8D5L6U1L1U4L1U4R2U2R2U13R7D4R25D1R19")
  surf("Route223",12,123,"U1L3U2L1U17L1U2L4U6L3U90R12")
  surf("Route226",90,20,"D5L31D1L2D1L2D1L14U2L1")
  surf("Route230",95,11,"D11L59U5L13U1L7U1L8")
  climb("MtCoronet_4F_Room1",16,16,14)
  climb("SinnohVictoryRoad_B1F",13,11,7)
  if X.warp("Route206",16,7) then
    local bike = 706
    F.runBytes({0x44, bike & 255, bike >> 8, 1, 0, 2})
    F.idle(12)
    F.w16(F.sb1() + S.SaveBlock1.registeredItem, bike)
    F.press("Select", 2)
    F.idle(90)
    if F.check("bicicleta", avatar() & 6 ~= 0, where()) then
      path("Route206",16,7,"D83L1D6",6)
    end
  end
  F.finish()
end)
