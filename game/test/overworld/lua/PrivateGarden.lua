-- Use the 6.9 residential save. Movement, animated doors, bank and saves use actual inputs.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateGarden")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)
local ground, garden = 1, 3

local function bytes(addr, n)
  local data = {}
  for i = 0, n - 1 do data[#data + 1] = string.char(F.r8(addr + i)) end
  return table.concat(data)
end

local function flag(id, value)
  local addr = F.sb1() + S.SaveBlock1.flags + id // 8
  local mask = 1 << (id % 8)
  if value ~= nil then
    F.w8(addr, value and F.r8(addr) | mask or F.r8(addr) & ~mask)
  end
  return F.r8(addr) & mask ~= 0
end

local function at(map, x, y)
  local px, py = F.pos()
  return B.unlocked() and F.grp() == 101 and F.mapn() == map and px == x and py == y
end

local function gardenGraphicsMatchLayout()
  local layout = F.r32(S.gMapHeader + S.MapHeader.mapLayout)
  local source = F.r32(layout + S.MapLayout.map)
  local grid = F.r32(S.gBackupMapLayout + S.BackupMapLayout.map)
  local stride = F.r32(S.gBackupMapLayout + S.BackupMapLayout.width)
  local offset = S.BackupMapLayout.mapOffset
  for y = 0, 15 do
    local start = grid + 2 * ((y + offset) * stride + offset)
    if bytes(start, 40) ~= bytes(source + 40 * y, 40) then return false end
  end
  return true
end

local function gardenRoofMatchesAsset()
  local grid = F.r32(S.gBackupMapLayout + S.BackupMapLayout.map)
  local stride = F.r32(S.gBackupMapLayout + S.BackupMapLayout.width)
  local offset = S.BackupMapLayout.mapOffset
  for y = 0, 1 do
    local start = grid + 2 * ((y + offset - 2) * stride + offset + 6)
    if bytes(start, 18) ~= bytes(S.sPrivateGardenRoofMetatiles + y * 18, 18) then return false end
  end
  return true
end

local function facing()
  local obj = S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride
  return F.r8(obj + S.ObjectEvent.facing) & 15
end

local function played()
  local address = F.sb2() + 14
  return F.r16(address) * 3600 + F.r8(address + 2) * 60 + F.r8(address + 3)
end

local function localTime()
  local address = S.gLocalTime
  return F.r16(address) * 86400 + F.r8(address + 2) * 3600 + F.r8(address + 3) * 60 + F.r8(address + 4)
end

local function setPlayTime(minutes)
  local address = F.sb2() + 14
  F.w16(address, minutes // 60)
  F.w8(address + 2, minutes % 60)
  F.w8(address + 3, 0)
  F.w8(address + 4, 0)
  F.idle(360)
end

local function retained(fullParty)
  local team = {}
  for i = 0, F.r8(S.gPartiesCount) - 1 do
    local mon = S.gParties + i * S.Pokemon.size
    -- The normal walking step counter can update friendship and its checksum.
    team[#team + 1] = fullParty and bytes(mon, S.Pokemon.size) or bytes(mon, 28) .. bytes(mon + 80, 20)
  end
  return bytes(F.sb1() + 0x1E9C, 160) .. bytes(F.sb1() + 0x2B1C, 176)
    .. bytes(F.sb3() + S.SaveBlock3.regionalTravel, 168)
    .. bytes(F.r32(S.gPokemonStoragePtr), 34144)
    .. table.concat(team)
    .. bytes(F.sb2() + S.SaveBlock2.followerSlot, 1)
    .. bytes(F.sb1() + S.SaveBlock1.lastHealLocation, 8)
end

local function compatible(cash, balance, generation)
  return flag(0xDD8) and flag(0xDD9) and B.amounts(cash, balance)
    and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == 16
    and F.r32(F.sb2() + 0xF2C) == 0x444E4D41
    and F.r8(S.gCurrentRegion) == 3 and F.r32(S.gSaveCounter) == generation
end

local function fingerprint(state)
  local hash = 0x811C9DC5
  for i = 1, #state do hash = ((hash ~ state:byte(i)) * 0x01000193) & 0xFFFFFFFF end
  return string.format("%08x", hash)
end

local function correctPartyRepresentation()
  local residents, companions = {}, 0
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(obj) & 1 ~= 0 then
      local localId = F.r8(obj + S.ObjectEvent.localId)
      if localId == 0xFE then companions = companions + 1 end
      if localId >= 128 and localId < 134 then
        local slot = localId - 128
        if residents[slot] then return false end
        residents[slot] = true
      end
    end
  end
  if F.mapn() ~= garden then
    return next(residents) == nil and companions == 1 and follower.visibleCount() == 1
  end
  for i = 0, 5 do
    local expected = i < F.r8(S.gPartiesCount) and F.r8(S.gParties + i * S.Pokemon.size + 19) & 4 == 0
    if (residents[i] == true) ~= expected then return false end
  end
  return companions == 0
end

local function approachMeadowCenter()
  if not F.leg(10, 7) then return false end
  -- The center is optional circulation. Wait for a resident to pass if needed.
  for _ = 1, 16 do
    if F.step("Down") then return at(garden, 10, 8) end
    F.idle(24)
  end
  return false
end

local function door(from, to, x, y, label)
  F.shot(label .. "-closed")
  local opening, closing = 0, 0
  for frame = 1, 1200 do
    joypad.set({Up = frame <= 18})
    emu.frameadvance()
    if F.grp() == 101 and F.taskLive(S.Task_AnimateDoor) then
      if F.mapn() == from then
        opening = opening + 1
        if opening == 17 then F.shot(label .. "-opening") end
      elseif F.mapn() == to then
        closing = closing + 1
        if closing == 4 then F.shot(label .. "-closing") end
      end
    end
    if frame > 18 and at(to, x, y) then
      F.L(string.format("DOOR %s opening=%d closing=%d facing=%d", label, opening, closing, facing()))
      local orientation = facing()
      F.idle(90)
      return orientation == 1 and opening >= 10 and closing >= 4
    end
  end
  F.shot(label .. "-failed")
  return false
end

local function blocked(dir, map, x, y)
  F.press(dir, 18)
  F.idle(16)
  return at(map, x, y)
end

local function run()
  if not F.check("boots through Continue", F.boot(nil, true)) then return end
  local mode = os.getenv("PW_GARDEN_CASE")
  if mode == "locked" then
    for _, id in ipairs({0xDD9, 0xDD8}) do
      flag(0xDD8, true)
      flag(0xDD9, true)
      flag(id, false)
      F.check(string.format("the rear door is solid with flag 0x%X absent", id),
        B.warp(101, ground, 6, 2) and blocked("Up", ground, 6, 2) and not flag(id)
        and B.amounts(5001, 799999998))
    end
    return
  elseif mode == "art-legacy" then
    F.check("Continue from the first 7.1 candidate restores the same position, properties and balances",
      at(garden, 10, 8) and compatible(5002, 799999997, 18))
    F.check("Continue resolves the facade and beds from the current map even with the earlier cached view",
      gardenGraphicsMatchLayout() and gardenRoofMatchesAsset())
    F.shot("legacy-garden")
    return
  elseif mode == "recovery" then
    local hash, seconds = (os.getenv("PW_GARDEN_ORACLE") or ""):match("^(%x+),(%d+)$")
    F.check("Continue recovers the earlier ground floor generation and original balances",
      at(ground, 6, 2) and compatible(5001, 799999998, 17))
    F.check("party, boxes, follower, regional teams, decorated base and respawn match the earlier generation",
      fingerprint(retained(true)) == hash)
    F.check("the clock resumes at the earlier generation time", seconds and math.abs(played() - tonumber(seconds)) <= 3)
    F.check("the guarded garden door remains usable in the recovered generation",
      door(ground, garden, 10, 4, "recovery-entry") and F.leg(10,5) and correctPartyRepresentation())
    return
  end

  if not F.check("the own 6.9 save loads with both properties and the decorated base",
    at(ground, 2, 8) and compatible(5001, 799999998, 16)
    and F.r8(F.sb1() + 0x1E9C) == 1 and F.r8(F.sb1() + 0x1E9C + 18) == 1) then return end
  local state = retained()
  setPlayTime(10)
  if not F.check("walks to the rear door and writes the pre-garden generation through Save",
    F.route({{6,8},{6,2}}, "rear-door") and B.saveContinue() and at(ground, 6, 2)
    and compatible(5001, 799999998, 17) and retained() == state) then return end
  F.L("GARDEN_ORACLE=" .. fingerprint(retained(true)) .. "," .. played())

  local arrived = door(ground, garden, 10, 4, "entry")
  F.L(string.format("LANDING layout=%d followers=%d state=%s/%s", F.r16(S.gMapHeader + S.MapHeader.mapLayoutId),
    follower.visibleCount(), fingerprint(retained()), fingerprint(state)))
  if not F.check("animated rear door leads outdoors facing south at (10,4)",
    arrived and F.r16(S.gMapHeader + S.MapHeader.mapLayoutId) == 1048 and retained() == state) then return end
  F.L(string.format("LIGHT day period=%d weather=%d hour=%d",F.r8(S.gTimeOfDay),F.r8(S.gWeather+0x210),F.r8(S.gLocalTime+2)))
  F.check("the two added roof rows are loaded in the solid margin", gardenRoofMatchesAsset())
  F.shot("day-facade")
  follower.resources("garden landing")
  F.check("runs with daylight and ordinary weather",
    F.r8(S.gTimeOfDay) == 1 and F.r8(F.sb1() + 0x2E) == F.r8(S.gWeather + 0x210))

  if not F.check("well reachable from the path; pushing against it is blocked",
    F.leg(16, 4) and blocked("Up", garden, 16, 4) and correctPartyRepresentation()) then return end
  F.shot("well")
  if not F.check("upper beds may be approached from both sides with their soil blocking movement",
    blocked("Down", garden, 16, 4) and F.leg(10,4) and F.leg(4,4)
    and blocked("Down", garden, 4, 4) and F.route({{8,4},{8,7},{4,7}}, "upper-beds")
    and blocked("Up", garden, 4, 7)) then return end
  if not F.check("circulates around the lower beds with the residents present",
    F.route({{6,7},{13,7},{13,8},{16,8}}, "meadow") and blocked("Down", garden, 16, 8)
    and F.route({{13,8},{13,7},{6,7},{6,11},{4,11}}, "lower-beds")
    and blocked("Up", garden, 4, 11) and blocked("Down", garden, 4, 11)
    and F.route({{6,11},{6,7},{13,7},{13,11},{15,11}}, "lower-right") and blocked("Up", garden, 15, 11) and correctPartyRepresentation()) then return end
  F.shot("forest-and-lower-beds")
  if not F.check("returns to the east path beside the meadow", F.route({{13,11},{13,7}}, "center")) then return end
  if not F.check("walks the complete perimeter of the upper left bed",
    F.route({{10,4},{2,4},{6,4},{6,7},{2,7},{2,4}}, "upper-left-perimeter")) then return end
  F.route({{5,4},{5,2}}, "roof-west")
  F.shot("roof-west")
  if not F.check("walks the complete perimeter of the upper right bed",
    F.route({{5,4},{13,4},{17,4},{17,7},{13,7},{13,4}}, "upper-right-perimeter")) then return end
  F.route({{15,4},{15,2}}, "roof-east")
  F.shot("roof-east")
  if not F.check("walks the new west side aisle and the complete perimeter of the lower left bed",
    F.route({{15,4},{10,4},{10,7},{6,7},{6,8},{1,8},{1,11},{6,11},{6,8},{1,8}}, "lower-left-perimeter")) then return end
  F.route({{1,9}}, "west-aisle")
  F.shot("west-aisle")
  if not F.check("walks the new east side aisle and the complete perimeter of the lower right bed",
    F.route({{1,8},{6,8},{6,7},{13,7},{13,8},{18,8},{18,11},{13,11},{13,8},{18,8}}, "lower-right-perimeter")) then return end
  F.route({{18,9}}, "east-aisle")
  F.shot("east-aisle")
  if not F.check("returns to the path after walking between all four beds",
    F.route({{18,8},{13,8},{13,7},{10,7}}, "garden-center") and correctPartyRepresentation()) then return end
  local before = localTime()
  F.idle(240)
  F.check("virtual time advances normally outdoors", localTime() > before)
  F.shot("day-garden")
  follower.resources("garden daylight")
  local day = bytes(S.gPlttBufferFaded, 224)
  setPlayTime(21)
  F.check("night changes outdoor BG colors and keeps the ordinary weather and residents active",
    F.r8(S.gTimeOfDay) == 3 and bytes(S.gPlttBufferFaded, 224) ~= day
    and F.r8(F.sb1() + 0x2E) == F.r8(S.gWeather + 0x210) and correctPartyRepresentation())
  F.shot("night-garden")
  follower.resources("garden night")

  local returned = F.leg(10,4) and door(garden, ground, 6, 2, "return")
  if not F.check("the outdoor door opens and returns to (6,2), facing south",
    returned and retained() == state) then return end
  F.shot("return-landing")
  F.check("the same follower reappears on the first step back indoors", F.leg(6,3) and correctPartyRepresentation())
  if not F.check("the original domestic PC is intact and a real withdrawal changes only the two balances",
    F.route({{6,8},{2,8}}, "domestic-pc") and B.openBank(false) and B.await(B.bank)
    and B.choose(1) and B.await(B.selecting)) then return end
  B.tap("Up")
  B.tap("A")
  if not F.check("the withdrawal confirms and the revised bank generation differs from the earlier save",
    B.await(B.confirming) and B.choose(0) and B.await(B.bank) and B.leaveBank(false)
    and compatible(5002, 799999997, 17) and retained() == state) then return end
  if not F.check("re-enters through the same door and reaches the meadow on foot",
    F.route({{6,8},{6,2}}, "garden-revisit") and door(ground, garden, 10, 4, "revisit")
    and approachMeadowCenter() and correctPartyRepresentation()) then return end
  local last, savedParty = played(), retained(true)
  local resumed = B.saveContinue()
  F.L(string.format("CONTINUE ok=%s at=%s compatible=%s state=%s/%s playtime=%d/%d period=%d", tostring(resumed),
    tostring(at(garden, 10, 8)), tostring(compatible(5002, 799999997, 18)), fingerprint(retained(true)),
    fingerprint(savedParty), played(), last, F.r8(S.gTimeOfDay)))
  F.check("Save/Continue restores the night garden, position, property, revised balances, party, boxes, clock and decorated base",
    resumed and at(garden, 10, 8) and compatible(5002, 799999997, 18)
    and retained(true) == savedParty and played() >= last and played() - last <= 12 and F.r8(S.gTimeOfDay) == 3)
  F.shot("continue-night")
  F.check("the same party appears exactly once after walking from Continue", F.leg(10,7) and correctPartyRepresentation())
end

F.run(function()
  run()
  F.finish()
end)
