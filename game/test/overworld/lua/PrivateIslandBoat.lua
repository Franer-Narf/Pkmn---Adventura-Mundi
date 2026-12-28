-- Regio's boat, the sea exits between the buoys and its place on the Fly map.
-- Instrumented: ownership, badges, visited ports, the party and the arrival at each starting point.
-- Every step, question, list of ports, trip and flight uses field input.
-- PW_BOAT_CASE runs one part: boat, sea or fly. The default runs them all.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateIslandBoat")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)

local ONLY = os.getenv("PW_BOAT_CASE")
local ISLAND, OUTSIDE = 101, 0
local CHAMPION, OWNED, CHALET, VISITED = 0xA4A, 0xDD8, 0xDD9, 0xDEC
local SLATEPORT_SEEN, VERMILION_SEEN, OLIVINE_SEEN = 0x95F, 0xD45, 0x6143
local LILYCOVE = { "Lilycove", 13, 10, 8, 11, 3 }
local PORTS = { LILYCOVE, { "Slateport", 9, 9, 8, 11, 3 }, { "Vermilion", 43, 2, 8, 16, 1 }, { "Olivine", 88, 8, 8, 16, 2 } }
local SURFING = 1 << 3
local PIDGEOT, LAPRAS, FLY = 18, 131, 30 + 5
local CITY_CANFLY = 2

local function at(group, map, x, y)
  local px, py = F.pos()
  return F.grp() == group and F.mapn() == map and px == x and py == y
end
local function onIsland(x, y) return at(ISLAND, OUTSIDE, x, y) end
local function place(x, y) return B.warp(ISLAND, OUTSIDE, x, y) and onIsland(x, y) end
local function surfing() return F.r8(S.gPlayerAvatar) & SURFING ~= 0 end
local function listOpen() return F.taskLive(S.Task_HandleScrollingMultichoiceInput) end
local function asking() return F.taskLive(S.Task_HandleYesNoInput) end

local function join(species)
  local create, buffer, context = S.ScrCmd_createmon | 1, S.gStringVar4 + 960, S.sGlobalScriptContext
  for i, b in ipairs({ 0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24, 0, 6, species, 0, 100, 0, 0, 0, 0, 0, 2 }) do
    F.w8(buffer + i - 1, b)
  end
  F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buffer); F.w8(S.sGlobalScriptContextStatus, 0)
  return B.await(B.unlocked)
end

local function openBoat()
  if not place(48, 68) then return false end
  F.face("Right"); F.press("A", 2)
  if not B.await(listOpen, nil, 200) then return false end
  F.idle(30)
  return true
end

-- Picks a row of the list and waits for the trip to that port.
local function sail(row, port)
  for _ = 1, row do B.tap("Down", 10) end
  F.press("A", 2)
  return B.await(function() return at(port[2], port[3], port[4], port[5]) and B.unlocked() end, nil, 1500)
end

local function boat()
  for _, flag in ipairs({ SLATEPORT_SEEN, VERMILION_SEEN, OLIVINE_SEEN, 0xDD6 }) do F.setFlag(flag, false) end
  F.check("the boat opens its list of ports at once", openBoat()); F.shot("ports-first")
  B.tap("B")
  F.check("B closes it without moving", B.await(B.unlocked) and onIsland(48, 68) and not listOpen())
  F.check("the first and the last option are Lilycove and Exit", openBoat() and (B.tap("Down", 10) or true) and (B.tap("A") or true)
    and B.await(B.unlocked) and onIsland(48, 68))
  F.check("Lilycove is always there", openBoat() and sail(0, LILYCOVE)); F.shot("lilycove")
  F.check("the player can walk there", F.step("Up") or F.step("Left") or F.step("Down"))

  F.grantInternational()
  for _, flag in ipairs({ SLATEPORT_SEEN, VERMILION_SEEN, OLIVINE_SEEN }) do F.setFlag(flag) end
  F.check("every visited port is listed", openBoat()); F.shot("ports-all")
  B.tap("B"); B.await(B.unlocked)
  for i, port in ipairs(PORTS) do
    -- Each trip starts with another region current.
    local other = port[6] % 3 + 1
    F.w8(F.sb2() + S.SaveBlock2.currentRegion, other); F.w32(S.gCurrentRegion, other)
    F.check(port[1] .. ": the boat arrives", openBoat() and sail(i - 1, port), string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), F.pos()))
    F.idle(60); F.shot("port-" .. port[1])
    F.check(port[1] .. ": its region is the current one", F.r8(F.sb2() + S.SaveBlock2.currentRegion) == port[6],
      F.r8(F.sb2() + S.SaveBlock2.currentRegion))
    F.check(port[1] .. ": on foot, with control", not surfing() and (F.step("Up") or F.step("Left") or F.step("Right") or F.step("Down")))
  end
  F.setFlag(OLIVINE_SEEN, false); F.setFlag(SLATEPORT_SEEN, false)
  F.check("a port that has not been visited is left out", openBoat() and sail(1, PORTS[3]))
  F.setFlag(OLIVINE_SEEN); F.setFlag(SLATEPORT_SEEN)
end

-- One tile while surfing; F.step would carry the player a second tile.
local function glide(dir)
  local x0, y0 = F.pos()
  for _ = 1, 40 do
    joypad.set({ [dir] = true }); emu.frameadvance()
    local x, y = F.pos()
    if x ~= x0 or y ~= y0 then F.idle(24); return true end
  end
  return false
end

local function answer(key)
  if not B.await(asking, nil, 300) then return false end
  F.idle(20)
  if key == "No" then B.tap("Down", 10) end
  B.tap(key == "B" and "B" or "A", 10)
  return true
end

local function sea()
  local music
  F.check("the boat's trip leaves the harbour's own music", openBoat() and sail(0, LILYCOVE) and (F.idle(60) or true))
  music = F.r16(S.sCurrentMapMusic)
  for _, exit in ipairs({ { "south", 45, 75, "Down", "Up", "Right", 45, 76 }, { "west", 5, 40, "Left", "Right", "Down", 4, 40 },
      { "east", 86, 40, "Right", "Left", "Down", 87, 40 } }) do
    local name, x, y, out, back, along, ex, ey = table.unpack(exit)
    if F.check(name .. ": surfs up to the buoys", place(x, y) and surfing()) then
      F.check(name .. ": the exit asks", glide(out) and B.await(asking, nil, 300)); F.shot("question-" .. name)
      F.check(name .. ": No leaves the player in the water", answer("No") and B.await(B.unlocked) and onIsland(ex, ey) and surfing())
      F.idle(60)
      F.check(name .. ": it does not ask again there", B.unlocked())
      F.check(name .. ": nor on the next tile", glide(along) and (F.idle(60) or true) and B.unlocked() and surfing())
      F.check(name .. ": it asks again after coming back", glide(back) and glide(back) and glide(out) and glide(out) and B.await(asking, nil, 300))
      F.check(name .. ": Yes and then B also stays", answer("Yes") and B.await(listOpen, nil, 300) and (F.idle(30) or true)
        and (F.shot("list-" .. name) or true) and (B.tap("B") or true) and B.await(B.unlocked) and surfing())
      F.check(name .. ": Yes and a port leaves the island", glide(back) and glide(out) and answer("Yes") and B.await(listOpen, nil, 300)
        and (F.idle(30) or true) and sail(0, LILYCOVE))
      F.idle(60); F.shot("arrival-" .. name)
      F.check(name .. ": on foot, with the harbour's music", not surfing() and F.r16(S.sCurrentMapMusic) == music, F.r16(S.sCurrentMapMusic))
      F.check(name .. ": the follower comes out", F.step("Left") and F.step("Left") and follower.visibleCount() == 1)
    end
  end
  F.check("a save between the buoys continues there", place(45, 75) and glide("Down") and answer("No") and B.await(B.unlocked)
    and B.saveContinue() and onIsland(45, 76) and surfing())
  F.check("and the player can come back", B.await(function() return asking() or B.unlocked() end) and (not asking() or answer("No"))
    and B.await(B.unlocked) and glide("Up") and onIsland(45, 75))
end

local function flyMap() return F.cb2() == S.CB2_FlyMap end
local function openFlyMap(slot)
  B.tap("Start", 60)
  if not F.selectStartIcon(1) then return false end
  B.tap("A", 65)
  for _ = 1, 8 do
    local current = F.r8(S.gPartyMenu + 9)
    if current == slot then break end
    B.tap(current > slot and "Up" or "Down", 14)
  end
  B.tap("A", 50)
  if not F.selectPartyAction(FLY) then return false end
  B.tap("A", 65)
  return B.await(flyMap, nil, 200) and (F.idle(90) or true)
end
local function pointAt(x, y)
  local map = F.r32(S.sRegionMap)
  for _ = 1, 65 do
    local cx, cy = F.r16(map + 0x54), F.r16(map + 0x56)
    if cx == x and cy == y then F.idle(20); return F.r8(map + 2) end -- the section's type
    B.tap(cx ~= x and (cx < x and "Right" or "Left") or (cy < y and "Down" or "Up"), 10)
  end
end

local function fly()
  local REGIO = { 23, 3 } -- the open sea to the north-east of Lilycove
  F.setFlag(0x948) -- the party icon
  for i = 0, 7 do F.setFlag(0x94F + i) end
  F.setFlag(0x963) -- FLAG_VISITED_LILYCOVE_CITY
  F.check("starts in Lilycove", B.warp(0, 5, 24, 15))
  F.setFlag(VISITED, false)
  F.check("the map opens", openFlyMap(1)); F.shot("map-before")
  local kind = pointAt(table.unpack(REGIO)); F.shot("map-before-cursor")
  F.check("before the first visit the sea is empty", kind == 0, tostring(kind))
  B.tap("A", 60); F.check("and A does nothing there", flyMap())
  B.tap("B"); F.check("closes the map", B.await(B.unlocked, "B", 1200))
  F.check("the first visit is remembered", place(48, 36) and B.warp(0, 5, 24, 15))
  F.check("the map opens again", openFlyMap(1))
  kind = pointAt(table.unpack(REGIO)); F.shot("map-after")
  F.check("Regio is a destination", kind == CITY_CANFLY, tostring(kind))
  B.tap("A", 30)
  F.check("the flight lands in front of the house", B.await(function() return onIsland(48, 34) and B.unlocked() end, nil, 3000)); F.idle(120); F.shot("landing")
  F.check("and the player can walk", F.step("Down"))
  F.check("Fly also leaves the island", openFlyMap(1)); F.shot("map-on-island")
  F.check("the map opens on Regio", F.r16(F.r32(S.sRegionMap) + 0x54) == REGIO[1] and F.r16(F.r32(S.sRegionMap) + 0x56) == REGIO[2])
  F.check("back to Lilycove", pointAt(19, 5) == CITY_CANFLY and (B.tap("A", 30) or true)
    and B.await(function() return F.grp() == 0 and F.mapn() == 5 and B.unlocked() end, nil, 3000))
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  F.noWildPokemon()
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  F.check("a Lapras and a Pidgeot in the party", join(LAPRAS) and join(PIDGEOT) and F.r8(S.gPartiesCount) == 2)
  for _, flag in ipairs({ CHAMPION, OWNED, CHALET }) do F.setFlag(flag) end
  F.setLocalTime(11, 30, 5)
  for _, part in ipairs({ { "boat", boat }, { "sea", sea }, { "fly", fly } }) do
    if not ONLY or ONLY == part[1] then part[2]() end
  end
  F.finish()
end)
