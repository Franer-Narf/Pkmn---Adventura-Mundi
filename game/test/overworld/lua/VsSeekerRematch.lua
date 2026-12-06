-- RF-17. Fixtures prepare eligibility and the player's party. The item, movement,
-- battle, EXP, payment and Continue each use the normal engine entry points.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "VsSeekerRematch")

local mode = os.getenv("PW_SEEKER_CASE") or "hoenn"
local seeker = 714
local buffer = S.gStringVar4 + 960

local function le16(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = value >> 8
end

local function le32(bytes, value)
  le16(bytes, value & 65535)
  le16(bytes, value >> 16)
end

local function script(bytes)
  for i, value in ipairs(bytes) do F.w8(buffer + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function setRecords(trainers, flags)
  local bytes = {}
  for _, trainer in ipairs(trainers) do
    bytes[#bytes + 1] = 0x61
    le16(bytes, trainer)
  end
  for _, flag in ipairs(flags or {}) do
    bytes[#bytes + 1] = 0x29
    le16(bytes, flag)
  end
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(20)
end

local function awake()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function waitFor(predicate, key, limit)
  for i = 1, limit do
    if predicate() then return true end
    if key and i % 20 == 0 then F.press(key, 2) else F.idle(1) end
  end
  return predicate()
end

local function warp(group, map, x, y)
  local bytes = {0x39, group, map, 255}
  le16(bytes, x)
  le16(bytes, y)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0x27, 0x02
  script(bytes)
  return waitFor(function()
    local px, py = F.pos()
    return awake() and F.grp() == group and F.mapn() == map and px == x and py == y
  end, "B", 900)
end

local function charge()
  return F.r8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter)
end

local function fixtureCharge(value)
  F.w8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter, value)
end

local function offerCount() return F.r8(S.sOfferCount) end

local function offer(localId)
  for i = 0, offerCount() - 1 do
    local entry = F.r32(S.sOffers + i * 4)
    if ((entry >> 22) & 255) == localId then return entry & 2047 end
  end
end

local function useSeeker()
  local registered = F.sb1() + S.SaveBlock1.registeredItem
  F.w16(registered, seeker)
  for i = 1, 7 do F.w16(registered + i * 2, 0) end
  F.press("Select", 2)
  F.idle(100)
  return waitFor(awake, "B", 900)
end

local function seedRng(seed)
  local a, b, c, n = 0, 0, seed, 1
  for _ = 1, 16 do
    local result = (a + b + n) & 0xFFFFFFFF
    a, b, c, n = b ~ (b >> 9), (c * 9) & 0xFFFFFFFF,
      (result + ((c << 21) | (c >> 11))) & 0xFFFFFFFF, n + 1
  end
  for i, value in ipairs({a, b, c, n}) do F.w32(S.gRngValue + (i - 1) * 4, value) end
end

local function request(localId)
  for attempt = 1, 18 do
    fixtureCharge(100)
    seedRng(0x4510 + attempt)
    if not useSeeker() or charge() ~= 0 then return false end
    if offer(localId) then return true end
  end
  return false
end

local function mon(slot) return S.gParties + slot * S.Pokemon.size end

local function createMon(species, level, move)
  local bytes = {0x23}
  le32(bytes, S.ScrCmd_createmon | 1)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0, 6
  le16(bytes, species)
  le16(bytes, level)
  le32(bytes, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for _, value in ipairs({move, 0, 0, 0}) do le16(bytes, value) end
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(25)
end

local function prepare()
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  -- Four badges in each active campaign allow this level-50 party to obey.
  setRecords({}, {0x94F, 0x950, 0x951, 0x952, 0xA4B, 0xA4C, 0xA4D, 0xA4E,
                  0x63F8, 0x63F9, 0x63FA, 0x63FB})
  createMon(150, 50, 585)
  createMon(150, 45, 585)
  for slot = 0, 1 do
    F.w16(mon(slot) + 86, 700)
    F.w16(mon(slot) + 88, 700)
    F.w16(mon(slot) + 96, 999) -- Special Attack for decisive hits through the real battle.
    F.w16(mon(slot) + 94, 999) -- Speed.
  end
  if F.itemCount(seeker) == 0 then script({0x44, 202, 2, 1, 0, 0x02}); F.idle(25) end
end

local function resources(label)
  local heap, sprites, address = 0, 0, S.gHeap
  for _ = 1, 1024 do
    if F.r16(address) & 1 ~= 0 then heap = heap + (F.r32(address + S.MemBlock.size) & S.MemBlock.sizeMask) end
    address = F.r32(address + S.MemBlock.next)
    if address == S.gHeap then break end
  end
  for i = 0, S.Sprite.count - 1 do
    if F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1 ~= 0 then sprites = sprites + 1 end
  end
  F.L(string.format("RESOURCES %s heap=%d sprites=%d", label, heap, sprites))
end

local function inBattle()
  return F.cb2() == (S.BattleMainCB2 & ~1) and F.battlers() >= 2
end

local function activeBattle()
  if not inBattle() then return false end
  local controller = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, action in ipairs(S.ActionInputFunctions) do
    if controller == (action & ~1) then return true end
  end
  return false
end

local function foeLevels()
  local levels = {}
  for slot = 6, 11 do
    local level = F.r8(mon(slot) + S.Pokemon.level)
    if level ~= 0 then levels[#levels + 1] = level end
  end
  return levels
end

local function getBattleState()
  local foe = S.gBattleMons + S.BattlePokemon.size
  return string.format("callback=%08X state=%08X outcome=%d turn=%d HP=%d move=%d pp=%d cursor=%d/%d",
    F.cb2(), F.r32(S.gBattlerControllerFuncs) & ~1, F.outcome(), F.r16(S.gBattleTurnCounter),
    F.r16(foe + S.BattlePokemon.hp), F.r16(S.gBattleMons + S.BattlePokemon.moves),
    F.r8(S.gBattleMons + S.BattlePokemon.pp), F.r8(S.gActionSelectionCursor), F.r8(S.gMoveSelectionCursor))
end

local function finishBattle()
  local lastTurn = -1
  for frame = 1, 12500 do
    if awake() then return true end
    local turn = F.r16(S.gBattleTurnCounter)
    if activeBattle() and turn ~= lastTurn then
      lastTurn = turn
      F.L(getBattleState())
      if turn <= 1 then F.shot("turn_" .. turn) end
    end
    if frame % 16 == 1 then
      if activeBattle() and F.r8(S.gActionSelectionCursor) ~= 0 then F.press("Left", 2) else F.press("A", 2) end
    else
      F.idle(1)
    end
  end
  F.shot("battle_timeout")
  return false
end

local function battle(localId, direction, expected, doubles)
  local money = F.money()
  F.face(direction)
  F.press("A", 2)
  if not F.check(mode .. " real battle starts", waitFor(activeBattle, "A", 2400),
      "pending=" .. offerCount() .. " trainer=" .. F.r16(S.gTrainerBattleParameter + 2)) then return end
  F.L(string.format("SETUP hp=%d atk=%d spatk=%d move=%d pp=%d enemy=%d",
    F.r16(S.gBattleMons + S.BattlePokemon.hp), F.r16(S.gBattleMons + S.BattlePokemon.attack),
    F.r16(S.gBattleMons + S.BattlePokemon.spAttack), F.r16(S.gBattleMons + S.BattlePokemon.moves),
    F.r8(S.gBattleMons + S.BattlePokemon.pp), F.r16(S.gBattleMons + S.BattlePokemon.size)))
  local levels = foeLevels()
  local bounded = #levels > 0
  for _, level in ipairs(levels) do bounded = bounded and level >= 43 and level <= 57 end
  F.check("original opponent and battle format", F.r16(S.gTrainerBattleParameter + 2) == expected
      and F.battlers() == (doubles and 4 or 2), "trainer=" .. F.r16(S.gTrainerBattleParameter + 2))
  F.check("scaled enemy levels are within 43–57", bounded, table.concat(levels, ","))
  resources("battle")
  F.check("battle returns safely to same field", finishBattle() and F.outcome() == 1, getBattleState())
  F.check("normal money reward is paid", F.money() > money, money .. " -> " .. F.money())
  F.check("completed offer is removed", offer(localId) == nil)
  return table.concat(levels, ",")
end

local function saveContinue()
  F.press("Start", 2); F.idle(55)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 8 do F.press("A", 2); F.idle(100) end
  F.idle(300)
  client.reboot_core()
  F.idle(240)
  return F.boot(nil, true)
end

local locations = {
  hoenn = {0, 17, 33, 15, 2, "Up", 318, 328, {615, 0x953}},
  kanto = {37, 21, 17, 5, 9, "Up", 1097, 1109, {1113, 1123, 1124, 1114, 1098, 1115, 1125, 0xA4B, 0xA4C, 0xA4D}, 7},
  cave = {24, 43, 33, 23, 1, "Up", 79, 79, {}},
  johto = {78, 8, 11, 4, 4, "Up", 860, 860, {}},
  gym = {11, 3, 5, 3, 1, "Up", 265, 265, {320,321}, 5},
  elite = {16, 0, 6, 6, 1, "Up", 261, 261, {0x4FB}, 0},
}

local function testBattle()
  local l = locations[mode]
  local trainers, flags = {l[7]}, {}
  for _, value in ipairs(l[9]) do
    if value >= 0x948 or mode == "elite" then flags[#flags + 1] = value
    else trainers[#trainers + 1] = value end
  end
  setRecords(trainers, flags)
  if mode == "elite" then
    F.w16(F.sb1() + S.SaveBlock1.vars + (0x409C - 0x4000) * 2, 1)
  end
  if not F.check("warp to original trainer", warp(l[1], l[2], l[3], l[4])) then return end
  F.idle(50)
  if not F.check("loaded party and Buscapelea available", F.r8(S.gPartiesCount) == 2 and F.itemCount(seeker) == 1) then return end

  if not F.check("normal use obtains the defeated trainer's offer", request(l[5]),
      "charge=" .. charge() .. " offers=" .. offerCount()) then return end
  F.check("activation consumes charge", charge() == 0)
  resources("field after activation")
  battle(l[5], l[6], l[8], false)
end

local function fresh()
  F.check("new game holds exactly one fully charged Buscapelea", F.itemCount(seeker) == 1 and charge() == 100)
end

local function chargeTest()
  if not F.check("warp to clear Route 101 path", warp(0, 16, 8, 10)) then return end
  fixtureCharge(100)
  F.idle(40)
  F.check("empty valid activation consumes full charge", useSeeker() and charge() == 0 and offerCount() == 0,
    "charge=" .. charge() .. " offers=" .. offerCount() .. " lock=" .. F.r8(S.sLockFieldControls))
  F.check("attempt at low charge preserves the counter", useSeeker() and charge() == 0)
  local steps = 0
  for i = 1, 101 do
    if not F.step(i % 2 == 1 and "Down" or "Up") then break end
    steps = steps + 1
    if i == 99 or i >= 100 then
      F.check("walking " .. i .. " steps saturates at 100", charge() == math.min(i, 100), charge())
    end
  end
  F.check("101 actual steps completed", steps == 101, steps)
  fixtureCharge(73)
  F.check("warp to Johto preserves charge", warp(75, 0, 6, 7) and charge() == 73, charge())
  F.check("Johto increments charge", F.step("Down") and charge() == 74, charge())
  F.check("warp to Kanto preserves charge", warp(37, 0, 9, 8) and charge() == 74, charge())
  F.check("Kanto increments charge", F.step("Down") and charge() == 75, charge())
  F.check("normal Save and Continue preserve charge", saveContinue() and charge() == 75 and F.itemCount(seeker) == 1, charge())
end

F.run(function()
  if not F.check("boot to field", mode == "fresh" and F.boot(25, true) or mode ~= "fresh" and F.boot()) then
    F.finish(); return
  end
  if mode == "fresh" then
    fresh()
  else
    F.check("older own v16/AMND save loads", F.r8(F.sb2() + S.SaveBlock2.saveVersion) == 16 and F.r32(F.sb2() + 0xF2C) == 0x444E4D41)
    prepare()
    if mode == "charge" then chargeTest() else testBattle() end
  end
  F.finish()
end)
