-- Real PokeNav menu, wall maps and Fly. The fixture supplies a party and badges.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = dofile(os.getenv("PW_SYMBOLS") or here .. "symbols.lua")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohRegionMap")
local X = require("sinnoh_field")(F, S)

local function tap(key, frames)
  F.press(key, 2)
  F.idle(frames or 20)
end

local function close()
  for i = 1, 15 do
    if F.ow() and X.unlocked() and F.r32(S.sUsmMemory) == 0 then return true end
    tap("B", 50)
  end
  return false
end

local function current()
  local p = F.r32(S.sRegionMap)
  if p < 0x02000000 or p >= 0x02040000 then return false end
  local sec = F.r16(S.gMapHeader + S.MapHeader.regionMapSectionId)
  return not F.ow() and F.r8(p + 0x84) == 6 and F.r8(p + 0x85) == 1 and F.r16(p) == sec
end

local function wall(name)
  if not X.warp(name, 11, 2) then return end
  F.face("Up")
  tap("A", 40)
  local opened = X.await(current, "A", 650)
  F.idle(65)
  F.shot(name)
  F.check("wall map " .. name, opened and current())
  F.check("close wall map", close())
end

F.run(function()
  if not X.boot() then return F.finish() end
  F.runBytes({0x29, 0x4A, 9, 0x29, 0xC7, 0xD, 2})
  F.idle(12)
  F.w8(F.sb2() + S.SaveBlock2.introDoneBits, F.r8(F.sb2() + S.SaveBlock2.introDoneBits) | 7)
  wall("SandgemTown_PokemonCenter_1F")
  wall("FightArea_PokemonCenter_1F")
  if not X.warp("SandgemTown", 17, 9) then return F.finish() end
  tap("Start", 60)
  if F.check("PokeNav icon", F.selectStartIcon(3)) then
    tap("A", 160)
    tap("A", 160)
    F.shot("pokenav")
    F.check("PokeNav locates Sandgem", current())
    tap("A", 100)
    F.check("zoom", current())
    F.shot("zoom")
  end
  F.check("exit PokeNav", close())
  tap("Start", 60)
  if F.check("party", F.selectStartIcon(1)) then
    tap("A", 75)
    tap("A", 55)
    if F.check("Fly action", F.selectPartyAction(35)) then
      tap("A", 140)
      F.shot("fly")
      F.check("Fly locates Sandgem", F.cb2() == S.CB2_FlyMap and current())
      -- Never visited. Moving up one cell must not land or switch regions.
      tap("Up")
      tap("A")
      F.check("route rejected", F.cb2() == S.CB2_FlyMap and F.r8(F.r32(S.sRegionMap) + 2) == 1)
    end
  end
  F.check("return to Sandgem", close() and X.at("SandgemTown",17,9))
  F.finish()
end)
