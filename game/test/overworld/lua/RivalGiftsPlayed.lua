-- The first gifts of a girl named Ari as they are played, with real input from the title screen to the
-- Pokedex and no setup: the truck, the TV scene, the rescue, the battle on Route 103 and the walk back into
-- Birch's lab. RivalGifts.lua checks each gift apart. It runs on both ROMs.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "RivalGiftsPlayed")
F.starterEgg = true -- the name is Ari

local TOWN, ROUTE101, OLDALE, ROUTE103 = { 0, 9 }, { 0, 16 }, { 0, 10 }, { 0, 18 }
local HOME_1F, HOME_2F, RIVAL_1F, RIVAL_2F, LAB = { 1, 2 }, { 1, 3 }, { 1, 0 }, { 1, 1 }, { 1, 4 }
local TOWN_STATE, INTRO_STATE, LAB_STATE, ROUTE101_STATE = 0x4050, 0x4092, 0x4084, 0x4060
local POKE_BALL, LAPRAS, MOON_STONE, TMS = 1, 131, 217, { 607, 594, 632 }

local function where() local x, y = F.pos(); return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y) end
local function on(map) return F.ow() and F.grp() == map[1] and F.mapn() == map[2] end
local function var(id) return F.r16(F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2) end
local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) == 2
end
local partyKey = F.forcedSwitchKeys()
-- Reads on and battles with A until the player has been free for a moment. Takes a picture of each text.
local function read(tag)
  local last, free = nil, 0
  for _ = 1, 1500 do
    if hasControl() then
      free = free + 1
      if free == 6 then return true end
      F.idle(10)
    else
      free = 0
      local now = F.r32(S.gStringVar4) ~ F.r32(S.gStringVar4 + 8)
      if tag and F.ow() and now ~= last then last = now; F.idle(90); F.shot(tag) end
      if F.cb2() == S.CB2_NamingScreen & ~1 then
        F.idle(60); F.press("A", 2); F.idle(20); F.press("Start", 2); F.idle(20); F.press("A", 2); F.idle(180)
      else F.press(F.cb2() == S.CB2_UpdatePartyMenu & ~1 and partyKey() or "A", 2); F.idle(20) end
    end
  end
  return false
end
local function objects()
  local at = {}
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(o) & 1 == 1 then at[(F.rs16(o + S.ObjectEvent.x) - 7) .. "," .. (F.rs16(o + S.ObjectEvent.y) - 7)] = F.r8(o + S.ObjectEvent.localId) end
  end
  return at
end
local DIRS = { { "Up", 0, -1 }, { "Down", 0, 1 }, { "Left", -1, 0 }, { "Right", 1, 0 } }
-- The first step of the shortest way over the open tiles of the map, around whoever stands on it. `closed`
-- has the steps that turned out to be impossible, such as climbing a ledge.
local function firstStep(tx, ty, closed)
  local width, height = F.r32(S.gBackupMapLayout + S.BackupMapLayout.width), F.r32(S.gBackupMapLayout + S.BackupMapLayout.height)
  local grid, people = F.r32(S.gBackupMapLayout + S.BackupMapLayout.map), objects()
  local x, y = F.pos()
  local queue, seen, head = { { x, y } }, { [x .. "," .. y] = true }, 1
  while queue[head] do
    local at = queue[head]; head = head + 1
    if at[1] == tx and at[2] == ty then return at[3] end
    for _, d in ipairs(DIRS) do
      local nx, ny = at[1] + d[2], at[2] + d[3]
      local key = nx .. "," .. ny
      if not seen[key] and not closed[at[1] .. "," .. at[2] .. d[1]] and nx >= 0 and ny >= 0 and nx < width - 15 and ny < height - 14
        and F.r16(grid + ((ny + 7) * width + nx + 7) * 2) & 0xC00 == 0 and not people[key] then
        seen[key] = true; queue[#queue + 1] = { nx, ny, at[3] or d[1] }
      end
    end
  end
end
-- Out of a wild battle, with the last of its four commands.
local function flee()
  F.shot("wild")
  for _ = 1, 100 do
    if F.ow() then break end
    F.press("B", 2); F.idle(20); F.press("Down", 2); F.idle(10); F.press("Right", 2); F.idle(10); F.press("A", 2); F.idle(60)
  end
  F.idle(30)
end
local function walk(tx, ty)
  local map, tries, closed = { F.grp(), F.mapn() }, 0, {}
  while tries < 200 do
    local x, y = F.pos()
    if x == tx and y == ty then return true end
    if not F.ow() then
      F.idle(60)
      if F.cb2() == S.BattleMainCB2 & ~1 then flee() else read() end -- the Egg hatches on the way
    end
    if not on(map) then return false end
    if hasControl() then
      local dir = firstStep(tx, ty, closed)
      if not dir then F.idle(20)
      elseif not F.step(dir) and hasControl() then closed[x .. "," .. y .. dir] = true end
    else read() end
    tries = tries + 1
  end
  F.L("  stopped at " .. where()); F.shot("stopped")
  return false
end
-- Walks to a tile and leaves the map from it.
local function leave(tx, ty, dir, map, label)
  local there = walk(tx, ty)
  read() -- a scene may start on the last tile and move her
  if there and not on(map) then walk(tx, ty) end
  for _ = 1, 4 do if there and not on(map) then F.step(dir); F.idle(150) end end
  read()
  F.check(label, on(map), where())
end
local function use(dir) F.face(dir); F.press("A", 2); F.idle(30) end
local function quantity(id)
  local n, key = 0, F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  for p = 0, 4 do
    local at = F.r32(S.gBagPockets + p * S.BagPocket.stride)
    for s = 0, F.pocketCap(p) - 1 do if F.r16(at + s * 4) == id then n = n + (F.r16(at + s * 4 + 2) ~ key) end end
  end
  return n
end

F.run(function()
  F.idle(300)
  for _ = 1, 4000 do
    if F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then break end
    F.press("A", 2); F.idle(13); F.press("Start", 2); F.idle(13)
  end
  F.press("Down", 2); F.idle(200); F.press("A", 2); F.idle(90)
  F.check("a new game as a girl starts in the truck", F.boot(25, true) and F.r8(F.sb2() + S.SaveBlock2.playerGender) == 1, where())
  F.noWildPokemon()
  F.idle(1100)
  F.leg(3, 2); F.idle(120); F.leg(4, 2); F.idle(300); F.step("Right"); F.idle(300)
  read()
  F.check("her mother takes her home", on(HOME_1F), where())
  leave(2, 2, "Up", HOME_2F, "she goes up to her room")
  walk(3, 2); use("Up")
  for _ = 1, 60 do
    if var(INTRO_STATE) >= 6 then break end
    F.press("Up", 2); F.idle(8); F.press("A", 2); F.idle(30)
  end
  read()
  leave(1, 1, "Up", HOME_1F, "she sets the clock and comes down")
  F.check("after the TV scene she has Lapras, the Egg and the three TMs", var(INTRO_STATE) == 7 and F.r8(S.gPartiesCount) == 2
    and quantity(TMS[1]) == 1 and quantity(TMS[2]) == 1 and quantity(TMS[3]) == 1, F.r8(S.gPartiesCount))
  leave(2, 8, "Down", TOWN, "she leaves home")
  leave(5, 9, "Up", RIVAL_1F, "the rival's house")
  leave(8, 2, "Up", RIVAL_2F, "the rival's room")
  walk(3, 3); use("Down"); read()
  F.check("she meets the rival", var(0x408D) >= 3 or var(0x408C) >= 3, var(0x408D) .. "/" .. var(0x408C))
  leave(7, 1, "Up", RIVAL_1F, "down again")
  leave(8, 8, "Down", TOWN, "back in town")
  walk(11, 1); read()
  leave(11, 1, "Up", ROUTE101, "somebody needs help on Route 101")
  F.check("it is Birch", var(ROUTE101_STATE) == 2, var(ROUTE101_STATE))
  walk(7, 15); use("Up"); F.idle(180); F.press("A", 2); F.idle(120); F.press("A", 2); F.idle(500)
  F.check("the starter fights, not Lapras", F.r16(S.gBattleMons) ~= LAPRAS and F.r16(S.gBattleMons) ~= 0, F.r16(S.gBattleMons))
  for _ = 1, 400 do if on(LAB) then break end F.press("A", 2); F.idle(25) end
  read()
  F.check("Birch gives her the starter in the lab", on(LAB) and var(LAB_STATE) == 3 and F.r8(S.gPartiesCount) == 3, var(LAB_STATE))
  leave(6, 12, "Down", TOWN, "she sets out")
  leave(10, 0, "Up", ROUTE101, "Route 101")
  walk(16, 11); walk(16, 5) -- around the ledges, through the grass
  leave(10, 0, "Up", OLDALE, "Oldale Town")
  leave(10, 0, "Up", ROUTE103, "Route 103")
  walk(10, 4); use("Up")
  read()
  F.check("she battles the rival and gets the Eevee Egg", var(LAB_STATE) == 4 and F.r8(S.gPartiesCount) == 4,
    var(LAB_STATE) .. ", outcome " .. F.outcome())
  leave(10, 21, "Down", OLDALE, "back to Oldale Town")
  leave(10, 19, "Down", ROUTE101, "back to Route 101")
  leave(10, 19, "Down", TOWN, "back to Littleroot Town")
  F.check("no Moon Stone yet", quantity(MOON_STONE) == 0)
  -- In through the door. The scene starts by itself.
  walk(7, 17); F.shot("door"); F.step("Up"); F.idle(260)
  F.shot("lab_arrival")
  local people = objects()
  local x, y = F.pos()
  F.check("Birch and the rival are side by side, and she stops in front of Birch", on(LAB) and x == 6 and y == 5
    and people["6,4"] ~= nil and people["7,4"] ~= nil, where())
  F.check("the Pokedex scene ends", read("lab") and var(LAB_STATE) == 5, var(LAB_STATE))
  F.check("with one Moon Stone", quantity(MOON_STONE) == 1, quantity(MOON_STONE))
  F.check("and 15 Poke Balls from the rival", quantity(POKE_BALL) == 15, quantity(POKE_BALL))
  F.shot("lab_end")
  leave(6, 12, "Down", TOWN, "and she can leave")
  F.finish()
end)
