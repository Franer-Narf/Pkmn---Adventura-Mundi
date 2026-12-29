-- The enlarged garden: back door, stone wall, inner trees, the four beds, the residents and saves
-- made in the smaller one. Instrumented: ownership, clock, party, ripe crops and arrival warps.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateGardenPlot")
local B = require("bank_pc_lib")(F, S)

local ISLAND, HOUSE, GARDEN = 101, 1, 3
local FIRST_BERRY, RIPE = 514, 5
local MARKER = 0x34445247
local FIRST_RESIDENT, MEADOW = 128, { 9, 12, 20, 17 }

local function at(map, x, y)
  local px, py = F.pos()
  return F.grp() == ISLAND and F.mapn() == map and px == x and py == y
end
local function place(x, y) return B.warp(ISLAND, GARDEN, x, y) and at(GARDEN, x, y) end

local function through(dir, map, x, y)
  for i = 1, 900 do
    joypad.set({ [dir] = i <= 20 }); emu.frameadvance()
    if i > 20 and at(map, x, y) and B.unlocked() then F.idle(20); return true end
  end
  return false
end

local function blocked(...)
  local x, y = F.pos()
  for _, dir in ipairs({ ... }) do
    F.face(dir); F.press(dir, 24); F.idle(24)
    if not at(GARDEN, x, y) then F.L(string.format("  %s is open at (%d,%d)", dir, x, y)); return false end
  end
  return true
end

local function crop(i)
  if i < 3 then return F.sb1() + S.SaveBlock1.berryTrees + (125 + i) * 8 end
  return F.sb1() + S.SaveBlock1.privateGardenTrees + (i - 3) * 8
end
local function stage(i) return F.r8(crop(i) + 1) & 7 end

local function harvest(berry)
  local item = FIRST_BERRY + berry - 1
  F.press("A", 2)
  return B.await(function() return F.itemCount(item) == 1 end, "A", 1500) and B.await(B.unlocked, "B", 900)
end

local function residents()
  local count, inside = 0, true
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    local id = F.r8(o + S.ObjectEvent.localId)
    if F.r8(o) & 1 ~= 0 and id >= FIRST_RESIDENT and id < FIRST_RESIDENT + 6 then
      local x, y = F.r16(o + S.ObjectEvent.x) - 7, F.r16(o + S.ObjectEvent.y) - 7
      count = count + 1
      inside = inside and x >= MEADOW[1] and y >= MEADOW[2] and x <= MEADOW[3] and y <= MEADOW[4]
    end
  end
  return count, inside
end

local function layout()
  F.check("the back door leads to the path", B.warp(ISLAND, HOUSE, 10, 2) and through("Up", GARDEN, 14, 4))
  F.shot("facade")
  F.check("and back into the house", through("Up", HOUSE, 10, 2) and through("Up", GARDEN, 14, 4))
  F.check("the wall meets both sides of the house", place(8, 4) and blocked("Up") and place(20, 4) and blocked("Up"))
  F.check("north-west corner", place(3, 4) and blocked("Up", "Left")); F.shot("north-west")
  F.check("west side", F.leg(3, 17) and blocked("Left", "Down")); F.shot("south-west")
  F.check("south side", F.leg(9, 17) and blocked("Down") and F.leg(26, 17)); F.shot("south-east")
  F.check("south-east corner", blocked("Down", "Right"))
  F.check("east side", F.leg(26, 13) and blocked("Right") and F.leg(26, 6) and blocked("Right", "Up")); F.shot("north-east")
  F.check("the trees inside are solid", place(9, 8) and blocked("Up") and place(12, 15) and blocked("Left")
    and place(18, 14) and blocked("Right"))
  for _, v in ipairs({ { 22, 7, "Up" }, { 21, 6, "Right" }, { 22, 4, "Down" }, { 24, 5, "Left" } }) do
    place(v[1], v[2]); F.face(v[3]); F.press("A", 2)
    F.check("the well answers facing " .. v[3], B.await(function() return not B.unlocked() end, nil, 60)
      and B.await(B.unlocked, "A", 2400))
  end
end

-- The image of Our Lady of Mount Carmel, across the garden from the well.
local function oratory()
  F.check("the oratory is solid from every side", place(4, 6) and blocked("Right") and F.leg(4, 4) and blocked("Right")
    and F.leg(4, 7) and F.leg(8, 7) and F.leg(8, 4) and blocked("Left") and F.leg(8, 6) and blocked("Left"))
  F.press("A", 2)
  F.check("it does not answer from the side", not B.await(function() return not B.unlocked() end, nil, 60))
  for x = 5, 7 do
    place(x, 7); F.face("Up"); F.press("A", 2)
    F.check("the image answers from tile " .. x, B.await(function() return not B.unlocked() end, nil, 60)
      and (F.idle(150) or true) and (x ~= 6 or F.shot("oratory-text") or true) and B.await(B.unlocked, "A", 900) and at(GARDEN, x, 7))
  end
  F.shot("oratory")
end

-- Plants keep their place inside each bed: {first crop, width, x, y}.
local function beds()
  F.check("the save has the garden's crops", F.r32(F.sb1() + S.SaveBlock1.privateGardenMarker) == MARKER)
  for n, bed in ipairs({ { 0, 3, 5, 8 }, { 6, 3, 22, 9 }, { 12, 4, 4, 14 }, { 20, 4, 22, 14 } }) do
    local first, width, x, y = table.unpack(bed)
    local near, far = 2 * n - 1, 2 * n -- one kind of Berry per tested plant
    for berry, index in pairs({ [near] = first, [far] = first + 2 * width - 1 }) do
      local c = crop(index)
      for i = 0, 7 do F.w8(c + i, 0) end
      F.w8(c, berry); F.w8(c + 1, RIPE); F.w8(c + 4, berry)
    end
    place(x, y - 1); F.shot("bed-" .. n)
    F.check("bed " .. n .. ": a path of its own on every side", F.leg(x - 1, y - 1) and F.leg(x - 1, y + 2)
      and F.leg(x + width, y + 2) and F.leg(x + width, y - 1) and F.leg(x, y - 1))
    F.face("Down")
    F.check("bed " .. n .. ": its first plant is picked", harvest(near) and stage(first) == 0 and stage(first + 2 * width - 1) == RIPE)
    F.check("bed " .. n .. ": and its last one", place(x + width - 1, y + 2) and (F.face("Up") or true)
      and harvest(far) and stage(first + 2 * width - 1) == 0)
  end
end

local function party(join)
  for _, species in ipairs({ 25, 123, 1, 4, 7 }) do join(species) end
  F.check("six Pokemon in the party", F.r8(S.gPartiesCount) == 6)
  place(15, 11); F.idle(120); F.shot("residents")
  local count, inside = residents()
  F.check("all of them are in the meadow", count == 6 and inside, count)
  for _ = 1, 8 do F.idle(240); local _, still = residents(); inside = inside and still end
  F.check("and stay in it", inside); F.shot("residents-later")
  F.check("Save/Continue in the meadow", F.leg(14, 11) and B.saveContinue() and at(GARDEN, 14, 11) and residents() == 6)
end

-- Places of the smaller garden that are now a tree, a bed or the oratory.
local function olderSaves()
  for _, v in ipairs({ { 9, 6, "a tree" }, { 5, 8, "a bed" }, { 6, 5, "the oratory" } }) do
    F.check("a save where there is now " .. v[3] .. " restarts at the door",
      place(v[1], v[2]) and B.saveContinue() and at(GARDEN, 14, 4) and F.step("Down"))
  end
  F.check("a save on the grass stays in place", place(7, 7) and B.saveContinue() and at(GARDEN, 7, 7))
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  local create, buffer, context = S.ScrCmd_createmon | 1, S.gStringVar4 + 960, S.sGlobalScriptContext
  local function join(species)
    for i, b in ipairs({ 0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24, 0, 6, species, 0, 50, 0, 0, 0, 0, 0, 2 }) do
      F.w8(buffer + i - 1, b)
    end
    F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
    F.w32(context + S.ScriptCtx.scriptPtr, buffer); F.w8(S.sGlobalScriptContextStatus, 0)
    return B.await(B.unlocked)
  end
  F.check("a Lapras leads the party", join(131) and F.r8(S.gPartiesCount) == 1)
  for _, flag in ipairs({ 0xA4A, 0xDD8, 0xDD9 }) do F.setFlag(flag) end
  F.setLocalTime(11, 30, 5)
  layout(); oratory(); beds(); party(join); olderSaves()
  F.setLocalTime(23, 30, 5); place(16, 5); F.idle(120); F.shot("night")
  place(6, 7); F.idle(60); F.shot("oratory-night")
  F.finish()
end)
