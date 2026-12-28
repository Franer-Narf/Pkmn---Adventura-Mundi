-- Private Island fixes: collisions, tall grass, fishing, the front door and the furniture.
-- Instrumented: ownership flags, clock, one Lapras, three rods and the arrival warps. Every
-- step, cast, door and conversation uses field input. PW_HOME_CASE runs one part: island,
-- fishing, tour, furniture, views or continue. The default runs them all.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateIslandHome")
local B = require("bank_pc_lib")(F, S)

local ONLY = os.getenv("PW_HOME_CASE")
local ISLAND, OUTSIDE, GROUND, BEDROOM, GARDEN = 101, 0, 1, 2, 3
local CORRIDOR, BOYS, GIRLS, GUEST, BATH = 7, 8, 9, 10, 11
local HOENN_CHAMPION, OWNED, CHALET = 0xA4A, 0xDD8, 0xDD9
local OLD_ROD, GOOD_ROD, SUPER_ROD = 709, 710, 711
local WAIT_FOR_A, PRESS_NO_MINIGAME, START_ENCOUNTER = 8, 9, 12
local FISH = {
  [OLD_ROD] = { [129] = true, [72] = true },
  [GOOD_ROD] = { [129] = true, [72] = true, [320] = true },
  [SUPER_ROD] = { [320] = true, [116] = true, [120] = true, [319] = true },
}

local function runScript(bytes)
  local buffer, context = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i, b in ipairs(bytes) do F.w8(buffer + i - 1, b) end
  F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  return B.await(B.unlocked)
end

local function at(map, x, y)
  local px, py = F.pos()
  return F.grp() == ISLAND and F.mapn() == map and px == x and py == y
end

local function place(map, x, y)
  return B.warp(ISLAND, map, x, y) and at(map, x, y)
end

local function text()
  local out = {}
  for i = 0, 200 do
    local c = F.r8(S.gStringVar4 + i)
    if c == 0xFF then break end
    if c >= 0xBB and c <= 0xD4 then out[#out + 1] = string.char(c - 0xBB + 65)
    elseif c >= 0xD5 and c <= 0xEE then out[#out + 1] = string.char(c - 0xD5 + 97)
    elseif c == 0 or c >= 0xFA then out[#out + 1] = " " else out[#out + 1] = "." end
  end
  return table.concat(out)
end

-- Faces a piece of furniture, presses A and returns the first message.
local function talk(dir)
  F.w8(S.gStringVar4, 0xFF)
  F.face(dir)
  F.press("A", 2)
  local spoke = B.await(function() return not B.unlocked() and F.r8(S.gStringVar4) ~= 0xFF end, nil, 90)
  F.idle(90)
  return spoke and text() or nil
end

local function blockedStep(x, y, dir)
  if not place(OUTSIDE, x, y) then return false end
  F.face(dir); F.press(dir, 20); F.idle(20)
  return at(OUTSIDE, x, y)
end

local function pushes(dir)
  local x, y = F.pos()
  F.face(dir); F.press(dir, 20); F.idle(20)
  local px, py = F.pos()
  return px == x and py == y
end

local function island()
  for _, x in ipairs({ 36, 40, 47 }) do
    F.check(string.format("the hedge behind the house is solid at x=%d", x), blockedStep(x, 26, "Up"))
  end
  F.shot("hedge")
  F.check("the western rock face is solid", blockedStep(28, 35, "Up"))
  F.check("the wall of the estate is solid outside", blockedStep(40, 34, "Up") and blockedStep(58, 34, "Up"))
  F.check("the foot of the redrawn outcrops is grass", place(OUTSIDE, 54, 37) and F.step("Right")
    and place(OUTSIDE, 70, 35) and F.step("Right"))
  for name, spot in pairs({ outcrops = { 30, 48 }, falls = { 23, 40 }, coast = { 73, 39 }, west = { 18, 47 }, sand = { 21, 55 }, pond = { 63, 34 } }) do
    if place(OUTSIDE, spot[1], spot[2]) then F.shot("terrain-" .. name) end
  end
  F.check("the upper tall grass can be crossed", place(OUTSIDE, 39, 35)
    and F.step("Right") and F.step("Right") and (F.shot("upper-grass") or true) and F.step("Right") and at(OUTSIDE, 42, 35))
  F.check("the lower tall grass can be crossed", place(OUTSIDE, 47, 47)
    and F.step("Right") and F.step("Right") and at(OUTSIDE, 49, 47))
end

local function fishingStep()
  for i = 0, S.Task.count - 1 do
    local t = S.gTasks + i * S.Task.stride
    if F.r8(t + S.Task.isActive) ~= 0 and (F.r32(t + S.Task.func) & ~1) == (S.Task_Fishing & ~1) then
      return F.rs16(t + S.Task.data)
    end
  end
end

local function cast(rod, label)
  local inBattle = function() return (F.cb2() & ~1) == (S.BattleMainCB2 & ~1) end
  F.w16(F.sb1() + S.SaveBlock1.registeredItem, rod)
  for k = 0, 6 do F.w16(F.sb1() + S.SaveBlock1.registeredItem + 2 + 2 * k, 0) end
  F.press("Select", 2)
  local seen, hooked = false, 0
  for i = 1, 2400 do
    local step = fishingStep()
    if step then
      seen = true
      if step == WAIT_FOR_A or step == PRESS_NO_MINIGAME then F.press("A", 2)
      elseif step == START_ENCOUNTER then
        hooked = hooked + 1
        if hooked == 25 then F.shot(label .. "-hooked") end
        if hooked % 30 == 0 then F.press("A", 2) end
      elseif step > START_ENCOUNTER and i % 20 == 0 then F.press("B", 2) end
    elseif seen and B.unlocked() then return 0 end
    if inBattle() then break end
    if seen and not step and i % 20 == 0 then F.press("B", 2) else F.idle(1) end
  end
  if not inBattle() then
    F.shot(label .. "-no-battle"); F.L(string.format("  no battle: seen=%s step=%s", tostring(seen), tostring(fishingStep())))
    return nil
  end
  local foe = 0
  B.await(function() foe = F.r16(S.gBattleMons + S.BattlePokemon.size); return foe ~= 0 end, nil, 900)
  for i = 1, 6000 do
    if B.unlocked() then return foe end
    if inBattle() then F.w8(S.gActionSelectionCursor, 3) end
    if i % 10 == 0 then F.press("A", 2) else F.idle(1) end
  end
  F.shot(label .. "-battle-stuck")
end

local function fishing()
  for _, spot in ipairs({ { "lake", 58, 43, SUPER_ROD, 3 }, { "sea", 69, 61, GOOD_ROD, 2 }, { "lake", 58, 43, OLD_ROD, 1 } }) do
    local name, x, y, rod, wanted = table.unpack(spot)
    if not F.check(name .. ": reaches the shore", place(OUTSIDE, x, y)) then return end
    F.face("Right")
    local caught, legal = 0, true
    for _ = 1, 12 do
      local foe = cast(rod, name .. rod)
      if not foe then F.check(name .. ": the cast ends", false); return end
      if foe ~= 0 then
        F.L(string.format("  %s rod %d: species %d", name, rod, foe))
        caught = caught + 1
        legal = legal and FISH[rod][foe] == true
      end
      if caught == wanted then break end
    end
    F.check(string.format("%s: rod %d hooks Pokemon from the island table", name, rod), caught == wanted and legal,
      string.format("hooked=%d", caught))
    F.check(name .. ": control returns on the shore", at(OUTSIDE, x, y) and F.step("Left"))
  end
end

local function doorFrames(dir, map, x, y, label)
  local frames = 0
  for i = 1, 900 do
    joypad.set({ [dir] = i <= 18 }); emu.frameadvance()
    if F.taskLive(S.Task_AnimateDoor) then
      frames = frames + 1
      if frames == 8 then F.shot(label) end
    end
    if i > 18 and at(map, x, y) and B.unlocked() then return frames end
  end
  return 0
end

local function through(dir, map, x, y)
  for i = 1, 900 do
    joypad.set({ [dir] = i <= 34 }); emu.frameadvance()
    if i > 34 and at(map, x, y) and B.unlocked() then F.idle(20); return true end
  end
  local px, py = F.pos()
  F.L(string.format("  %s led to %d/%d (%d,%d)", dir, F.grp(), F.mapn(), px, py))
  return false
end

-- Every room from the front door to the garden, on foot.
local function tour()
  if not F.check("arrives at the front door", place(OUTSIDE, 48, 34)) then return end
  F.check("the front door swings open on the way in", doorFrames("Up", GROUND, 10, 12, "door-in") >= 8)
  F.check("and again on the way out", doorFrames("Down", OUTSIDE, 48, 34, "door-out") >= 4)
  F.check("walks from the door to the stairs", through("Up", GROUND, 10, 12)
    and F.route({ { 10, 9 }, { 9, 9 }, { 9, 3 }, { 18, 3 } }, "to-stairs"))
  for _, x in ipairs({ 18, 19 }) do
    F.check("climbs the stairs at x=" .. x, F.leg(x, 3) and through("Up", CORRIDOR, x, 2)); F.shot("landing-" .. x)
    F.check("steps off the landing and goes down again", F.step("Down") and through("Up", GROUND, x, 2))
  end
  if not F.check("back in the corridor", through("Up", CORRIDOR, 19, 2) and F.leg(19, 3) and F.leg(15, 3)) then return end
  for _, room in ipairs({ { "boys", BOYS, 15, 6, 9 }, { "girls", GIRLS, 12, 6, 9 }, { "bathroom", BATH, 9, 5, 8 }, { "guests", GUEST, 6, 6, 9 } }) do
    local name, map, x, inX, inY = table.unpack(room)
    F.check(name .. ": the door opens", F.leg(x, 3) and F.leg(x, 2) and doorFrames("Up", map, inX, inY, "door-" .. name) >= 8); F.shot(name)
    F.check(name .. ": walks in", F.step("Up") and F.step("Up"))
    F.check(name .. ": and leads back to its own door", F.leg(inX, inY) and doorFrames("Down", CORRIDOR, x, 2, "exit-" .. name) >= 4)
  end
  for _, x in ipairs({ 3, 2 }) do
    F.check("the double door opens from its leaf at x=" .. x, F.leg(x, 3) and F.leg(x, 2)
      and doorFrames("Up", BEDROOM, 8, 10, "double-door-" .. x) >= 8)
    F.check("and the bedroom leads back to the corridor", through("Down", CORRIDOR, 2, 2)); F.shot("bedroom-exit-" .. x)
  end
  F.check("the bedroom, the dressing table and the bathroom are connected", through("Up", BEDROOM, 8, 10)
    and F.route({ { 8, 6 }, { 12, 6 }, { 12, 5 }, { 16, 5 }, { 16, 4 }, { 17, 4 }, { 17, 3 } }, "to-desk")
    and F.route({ { 17, 5 }, { 12, 5 }, { 12, 6 }, { 3, 6 }, { 3, 9 }, { 1, 9 } }, "to-bathroom")); F.shot("main-bathroom")
  place(GROUND, 10, 2)
  F.check("the back door opens onto the garden", doorFrames("Up", GARDEN, 14, 4, "garden-door") >= 8)
  F.check("and leads back into the house", doorFrames("Up", GROUND, 10, 2, "garden-return") >= 4)
end

local function furniture()
  local said = {}
  F.holdRandom(1) -- no Rotom in the kitchen: ChaletRotom.lua covers it
  local function try(map, x, y, dir, name)
    local message = place(map, x, y) and talk(dir) or nil
    F.L("  " .. name .. ": " .. tostring(message))
    F.shot("text-" .. name)
    F.check(name .. " answers and returns control", message ~= nil and #message > 8 and B.await(B.unlocked, "B", 1800))
    return message
  end
  for _, f in ipairs({ { GROUND, 1, 2, "Up", "fridge" }, { GROUND, 3, 2, "Up", "sink" }, { GROUND, 4, 2, "Up", "stove" },
      { GROUND, 6, 2, "Up", "cupboard" }, { GROUND, 3, 2, "Down", "kitchen-island" }, { GROUND, 9, 2, "Up", "shelf" },
      { GROUND, 14, 3, "Up", "fireplace" }, { GROUND, 16, 2, "Up", "painting" }, { GROUND, 13, 7, "Left", "sofa" },
      { BEDROOM, 8, 2, "Up", "picture-books" }, { BEDROOM, 17, 3, "Right", "desk" }, { BEDROOM, 15, 3, "Up", "vanity" },
      { BEDROOM, 10, 8, "Down", "dresser" }, { BEDROOM, 2, 2, "Up", "washbasin" }, { BEDROOM, 3, 2, "Right", "toilet" },
      { BEDROOM, 3, 7, "Left", "bathtub" }, { CORRIDOR, 5, 5, "Down", "sideboard" },
      { BOYS, 3, 4, "Left", "bunk-bed" }, { BOYS, 4, 4, "Up", "homework" }, { BOYS, 6, 2, "Up", "boat-painting" },
      { BOYS, 5, 5, "Down", "train" }, { BOYS, 7, 5, "Down", "teddy-bear" }, { BOYS, 2, 7, "Down", "toy-chest" },
      { BOYS, 8, 7, "Down", "telescope" }, { BOYS, 9, 7, "Right", "drawers" }, { GIRLS, 4, 2, "Up", "garden-painting" },
      { GIRLS, 4, 5, "Down", "rabbit" }, { GIRLS, 9, 7, "Right", "dollhouse" }, { GUEST, 1, 2, "Up", "guest-wardrobe" },
      { GUEST, 8, 2, "Right", "letters" }, { GUEST, 1, 5, "Down", "suitcase" }, { GUEST, 9, 5, "Down", "armchair" },
      { GUEST, 10, 5, "Down", "tea" }, { BATH, 8, 4, "Up", "shower" }, { BATH, 8, 7, "Right", "laundry" } }) do
    local message = try(table.unpack(f))
    F.check(f[5] .. " has its own text", message ~= nil and not said[message])
    if message then said[message] = true end
  end
  F.holdRandom(nil)
  try(GROUND, 17, 8, "Right", "tv")
  try(GROUND, 2, 9, "Down", "corner-shelf")
  try(BEDROOM, 11, 2, "Up", "bedroom-shelf")
  try(GIRLS, 7, 4, "Right", "girls-bunk-bed")
  F.check("the PC starts from the north", place(GROUND, 3, 10) and talk("Down") ~= nil and B.await(B.unlocked, "B", 1800))
  place(BEDROOM, 6, 2)
  local left = talk("Up"); F.check("the wardrobe closes from its left half", B.await(B.unlocked, "B", 1800))
  place(BEDROOM, 7, 2)
  local right = talk("Up"); F.check("the wardrobe closes from its right half", B.await(B.unlocked, "B", 1800))
  F.check("both halves open the wardrobe", left ~= nil and left == right, tostring(right))
  for name, spot in pairs({ bed = { BEDROOM, 9, 4 }, ["guest bed"] = { GUEST, 4, 4 } }) do
    place(table.unpack(spot))
    local message = talk("Right")
    F.check("the " .. name .. " can be used from the side", message ~= nil and B.await(B.unlocked, "B", 900), tostring(message))
  end
end

-- A save keeps the terrain around the player. One made before the hedge was closed still says
-- that it is open, so Continue must take the island from the ROM.
local function continue()
  if not F.check("stands beside the hedge", place(OUTSIDE, 40, 26)) then return end
  local width, map = F.r32(S.gBackupMapLayout), F.r32(S.gBackupMapLayout + 8)
  local hedge = map + ((25 + 7) * width + 40 + 7) * 2
  F.check("the hedge is solid in memory", F.r16(hedge) & 0xC00 ~= 0)
  F.w16(hedge, F.r16(hedge) & ~0xC00)
  F.check("saves and continues on the island", B.saveContinue() and at(OUTSIDE, 40, 26))
  F.check("the hedge is solid again", F.r16(F.r32(S.gBackupMapLayout + 8) + (hedge - map)) & 0xC00 ~= 0)
  F.face("Up"); F.press("Up", 20); F.idle(20)
  F.check("and still stops the player", at(OUTSIDE, 40, 26))
  F.check("the player keeps control", F.step("Left") and at(OUTSIDE, 39, 26))

  -- The house was redrawn: a save from the old one can be inside a wall or some furniture.
  for _, v in ipairs({ { "ground floor", GROUND, 4, 8, 10, 12, "Up" }, { "bedroom", BEDROOM, 11, 4, 8, 10, "Up" },
      { "estate", OUTSIDE, 45, 30, 48, 34, "Down" }, { "cliff", OUTSIDE, 14, 49 } }) do
    local name, floor, x, y, safeX, safeY, dir = table.unpack(v)
    F.check(name .. ": a save inside a wall restarts in the open", place(floor, x, y) and B.saveContinue()
      and (at(floor, safeX, safeY) or not safeX and not at(floor, x, y)))
    F.shot("moved-" .. name)
    F.check(name .. ": and the player can walk", dir and F.step(dir) or not dir and (F.step("Down") or F.step("Up") or F.step("Left") or F.step("Right")))
    x, y = F.pos()
    F.check(name .. ": a save on the floor stays in place", B.saveContinue() and at(floor, x, y))
  end

  -- The garden had no characters before the partner could wait there.
  local TEMPLATE = 3988 -- SaveBlock1.objectEventTemplates
  F.check("stands in the garden", place(GARDEN, 4, 5) and F.r8(F.sb1() + TEMPLATE) == 1)
  for i = 0, 23 do F.w8(F.sb1() + TEMPLATE + i, 0) end
  F.check("a garden save without the partner's template continues", B.saveContinue() and at(GARDEN, 4, 5))
  F.check("and gets it back", F.r8(F.sb1() + TEMPLATE) == 1)
  F.shot("garden-old-save")
end

local function views()
  -- Day 4 rolls calm weather in every region.
  for _, v in ipairs({ { 11, "day", 1 }, { 23, "night", 3 } }) do
    F.setLocalTime(v[1], 30, 5)
    place(OUTSIDE, 48, 35); F.idle(60)
    F.check(v[2] .. " has arrived", F.r8(S.gTimeOfDay) == v[3], "time of day " .. F.r8(S.gTimeOfDay)); F.shot("house-" .. v[2])
    place(GROUND, 9, 6); F.idle(60); F.shot("ground-" .. v[2])
    for name, room in pairs({ bedroom = { BEDROOM, 9, 6 }, corridor = { CORRIDOR, 10, 4 }, boys = { BOYS, 6, 5 }, girls = { GIRLS, 6, 5 },
        guests = { GUEST, 7, 6 }, bathroom = { BATH, 5, 5 } }) do
      place(table.unpack(room)); F.idle(30); F.shot(name .. "-" .. v[2])
    end
    place(GARDEN, 13, 5); F.idle(60); F.shot("garden-" .. v[2])
  end
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  F.noWildPokemon() -- PrivateIslandWild.lua covers them
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  local create = S.ScrCmd_createmon | 1
  runScript({ 0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24, 0, 6, 131, 0, 100, 0, 0, 0, 0, 0, 2 })
  F.check("a Lapras leads the party", F.r8(S.gPartiesCount) == 1)
  for _, rod in ipairs({ OLD_ROD, GOOD_ROD, SUPER_ROD }) do runScript({ 0x44, rod & 255, rod >> 8, 1, 0, 2 }) end
  F.check("three rods in the bag", F.itemCount(OLD_ROD) == 1 and F.itemCount(GOOD_ROD) == 1 and F.itemCount(SUPER_ROD) == 1)
  F.setFlag(HOENN_CHAMPION); F.setFlag(OWNED); F.setFlag(CHALET)
  for _, part in ipairs({ { "island", island }, { "fishing", fishing }, { "tour", tour }, { "furniture", furniture }, { "views", views },
      { "continue", continue } }) do
    if not ONLY or ONLY == part[1] then part[2]() end
  end
  F.finish()
end)
