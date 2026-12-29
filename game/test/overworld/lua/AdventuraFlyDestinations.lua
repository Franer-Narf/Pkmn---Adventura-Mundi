-- RF-20. Fixtures position the player and prepare prerequisites. Menus, cursor,
-- acceptance, takeoff, landing, Save and Continue run through real game input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraFlyDestinations")
local scenario = os.getenv("PW_FLY_CASE") or "hoenn"
local fresh = scenario == "fresh"
local newFile = fresh or scenario == "global"
local buf = S.gStringVar4 + 960
local flySlot
local locations = {
  oldale = {5, 11, 0, 0, 6, 17}, littleroot = {5, 13, 0, 9, 5, 9},
  everGrandeSouth = {28, 11, 0, 8, 27, 49}, everGrandeNorth = {28, 10, 0, 8, 18, 6},
  frontier = {23, 14, 26, 14, 3, 52}, southern = {13, 16},
  newBark = {20, 12, 75, 0, 20, 12}, cherrygrove = {15, 12, 75, 1, 47, 8}, johtoIndigo = {25, 5, 99, 3, 11, 7},
  pallet = {5, 13, 37, 0, 6, 8}, kantoIndigo = {3, 5, 37, 9, 11, 7},
  oneIsland = {2, 10, 37, 12, 14, 6}, twoIsland = {10, 11, 37, 13, 21, 8},
}

local function waitFor(test, limit, key)
  for i = 1, limit or 500 do
    if test() then return true end
    if key and i % 20 == 0 then F.press(key, 2) else F.idle(1) end
  end
  return test()
end

local function awake()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function tap(key, settle)
  F.press(key, 2); F.idle(settle or 14)
end

local function put16(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = value >> 8
end

local function script(bytes)
  for i, byte in ipairs(bytes) do F.w8(buf + i - 1, byte) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, buf)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(20)
end

local function flag(id, value)
  local addr = id >= 0x6000 and F.sb3() + S.SaveBlock3.johtoFlags + (id - 0x6000) // 8
                                or F.sb1() + S.SaveBlock1.flags + id // 8
  local mask = 1 << (id % 8)
  if value ~= nil then F.w8(addr, value and F.r8(addr) | mask or F.r8(addr) & ~mask) end
  return F.r8(addr) & mask ~= 0
end

local function give(id)
  local bytes = {0x44}; put16(bytes, id); put16(bytes, 1); bytes[#bytes + 1] = 2
  script(bytes)
end

local function giveMon(species)
  local fn = S.ScrCmd_createmon | 1
  local bytes = {0x23}; put16(bytes, fn & 0xFFFF); put16(bytes, fn >> 16)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0, 6
  put16(bytes, species); put16(bytes, 32)
  put16(bytes, 0); put16(bytes, 2) -- optional moves (createmon bit 17)
  put16(bytes, 33) -- Tackle, deliberately no Fly
  bytes[#bytes + 1] = 2
  script(bytes)
end

local function createFlyMon()
  flySlot = F.r8(S.gPartiesCount)
  giveMon(18)
  flag(0x948, true) -- The party icon is available once a Pokémon has been received.
  local addr = S.gParties + flySlot * S.Pokemon.size
  local preFlyHp = F.r16(addr + S.Pokemon.maxHP) - 7
  F.w16(addr + S.Pokemon.hp, preFlyHp)
  if scenario ~= "global" then F.w8(F.sb2() + S.SaveBlock2.followerSlot, flySlot) end
  F.check("legal flyer prepared with non-full HP", F.r8(S.gPartiesCount) == flySlot + 1 and preFlyHp > 0)
end

local function warp(group, map, x, y)
  local bytes = {0x39, group, map, 255}; put16(bytes, x); put16(bytes, y)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0x27, 2
  script(bytes)
  local ok = waitFor(function() return F.grp() == group and F.mapn() == map and awake() end, 1000, "B")
  F.idle(100)
  return ok
end

local function region(value)
  F.w32(S.gCurrentRegion, value)
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, value)
end

local function flyMap()
  return F.cb2() == S.CB2_FlyMap
end

local function usePartyAction(slot, action)
  tap("Start", 60)
  if not F.selectStartIcon(1) then return false end
  tap("A", 65)
  if F.cb2() ~= S.CB2_UpdatePartyMenu then return false end
  for _ = 1, 8 do
    local current = F.r8(S.gPartyMenu + 9)
    if current == slot then break end
    tap(current > slot and "Up" or "Down")
  end
  if F.r8(S.gPartyMenu + 9) ~= slot then return false end
  tap("A", 50)
  if not F.selectPartyAction(action) then return false end
  tap("A", 65)
  return true
end

local function useFly()
  if not usePartyAction(flySlot, 30 + 5) then return false end
  return flyMap() or waitFor(flyMap, 45), true
end

local function cursor()
  local p = F.r32(S.sRegionMap)
  return F.r16(p + 0x54), F.r16(p + 0x56), F.r8(p + 2), F.r8(p + 0x84)
end

local function selectTile(location)
  for _ = 1, 65 do
    if not flyMap() then return false end
    local x, y = cursor()
    if x == location[1] and y == location[2] then return true end
    local key = x ~= location[1] and (x < location[1] and "Right" or "Left")
                          or (y < location[2] and "Down" or "Up")
    tap(key, 7)
  end
  return false
end

local function readBytes(addr, size)
  local bytes = {}
  for i = 0, size - 1 do bytes[#bytes + 1] = string.char(F.r8(addr + i)) end
  return table.concat(bytes)
end

local function spriteCount()
  local count = 0
  for i = 0, S.Sprite.count - 1 do
    count = count + (F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1)
  end
  return count
end

local function heapUsed()
  -- The field loader can temporarily repurpose EWRAM. Sample only a complete allocator chain.
  local bytes, addr = 0, S.gHeap
  local heapEnd = S.gHeap + 0x1C500
  for _ = 1, 512 do
    if F.r16(addr + 2) ~= 0xA3A3 then return nil end
    local size = F.r32(addr + S.MemBlock.size) & S.MemBlock.sizeMask
    local blockEnd = addr + S.MemBlock.header + size
    if blockEnd > heapEnd then return nil end
    if F.r16(addr) & 1 ~= 0 then bytes = bytes + size end
    local nextBlock = F.r32(addr + S.MemBlock.next)
    if nextBlock == S.gHeap then return blockEnd == heapEnd and bytes or nil end
    if nextBlock ~= blockEnd or nextBlock + S.MemBlock.header > heapEnd then return nil end
    addr = nextBlock
  end
end

local function shownFollowers()
  local count = 0
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(obj) & 1 ~= 0 and F.r8(obj + S.ObjectEvent.localId) == 0xFE
      and F.r8(obj + S.ObjectEvent.flags1) & 32 == 0 then
      count = count + 1
    end
  end
  return count
end

local function cancel()
  tap("B", 75)
  local returned = F.cb2() == S.CB2_UpdatePartyMenu
  for _ = 1, 3 do tap("B", 45) end
  return returned and awake()
end

local function rejected(tag, location, mapType)
  if not F.check(tag .. ": cursor reaches the real map cell", selectTile(location)) then return end
  local _, _, typ = cursor()
  tap("A", 60)
  F.check(tag .. ": remains on the map", flyMap() and (mapType == nil or typ == mapType), "style=" .. typ)
end

local function land(tag, loc)
  if not F.check(tag .. ": cursor reaches the real map cell", selectTile(loc)) then return false end
  local mapSprites, mapHeap = spriteCount(), heapUsed()
  local out, into, maxSprites, maxHeap = false, false, 0, 0
  F.press("A", 2)
  for frame = 1, 1000 do
    out = out or F.taskLive(S.Task_UseFly)
    into = into or F.taskLive(S.Task_FlyIntoMap)
    if out and not flyMap() and frame % 4 == 0 then
      maxSprites = math.max(maxSprites, spriteCount())
      maxHeap = math.max(maxHeap, heapUsed() or 0)
    end
    if into and not F.taskLive(S.Task_FlyIntoMap) and awake() then break end
    F.idle(1)
  end
  local x, y = F.pos()
  F.L(string.format("RESOURCES %s selector heap=%d sprites=%d field heap=%d sprites=%d",
    tag, mapHeap, mapSprites, maxHeap, maxSprites))
  F.check(tag .. ": both original flight tasks run", out and into)
  -- Littleroot lands in front of the player's own house: Brendan's (5,9) or May's (14,9)
  -- (region_map.c picks the heal location by gender). 9.5 reruns this suite as a female player.
  local wantX = loc[5]
  if loc == locations.littleroot and F.r8(F.sb2() + S.SaveBlock2.playerGender) == 1 then wantX = 14 end
  return F.check(tag .. ": lands with control at the original point", awake() and F.grp() == loc[3] and
    F.mapn() == loc[4] and x == wantX and y == loc[6] and F.r8(S.gPlayerAvatar) & 31 == 1,
    string.format("%d/%d (%d,%d), map=%s", F.grp(), F.mapn(), x, y, tostring(flyMap())))
end

local function begin(tag, page)
  return F.check(tag .. ": opens the traditional Fly menu", useFly() and select(4, cursor()) == page)
end

local function saveContinue()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  tap("Start", 60)
  if not F.selectStartIcon(7) or not waitFor(function() return F.r16(S.gSaveAttemptStatus) == 1 end, 1000, "A") then return false end
  F.idle(100)
  client.reboot_core(); F.idle(240)
  return F.boot(nil, true) and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
    and F.r32(F.sb2() + 0xF2C) == 0x444E4D41
end

local function hoenn()
  region(3)
  flag(0x954, true) -- Feather Badge, only for controlled Fly tests.
  local sourceMap, sourceX, sourceY = 16, 8, 10
  if fresh then sourceMap, sourceX, sourceY = 25, 15, 16 end
  F.check("reaches an outdoor Hoenn map", warp(0, sourceMap, sourceX, sourceY))
  flag(0x957, true); flag(0x958, false); flag(0x990, false)
  flag(0x991, true) -- The event island has been seen but does not permit Fly arrivals.
  give(707); give(714)
  F.w16(F.sb1() + S.SaveBlock1.registeredItem, 707)
  tap("Select", 95)
  F.check("player is riding before opening Fly", F.r8(S.gPlayerAvatar) & 6 ~= 0)
  if not begin("Hoenn", 0) then return end
  rejected("unvisited Oldale", locations.oldale, 3)
  rejected("undiscovered Battle Frontier", locations.frontier, 0)
  rejected("Southern Island requires its event ferry", locations.southern, 1)
  rejected("ordinary Route 101", {5, 12}, 1)
  tap("L"); tap("R")
  F.check("page buttons do not open another region", flyMap() and select(4, cursor()) == 0)
  F.check("B returns without flying", cancel() and F.grp() == 0 and F.mapn() == sourceMap)
  if not fresh then
    flag(0x958, true)
    if not begin("flag revalidation", 0) then return end
    F.check("Oldale was available when drawn", selectTile(locations.oldale) and select(3, cursor()) == 2)
    flag(0x958, false)
    rejected("Oldale with a stale available marker", locations.oldale, 2)
    F.check("cancelling the stale choice leaves the origin intact", cancel() and F.grp() == 0 and F.mapn() == sourceMap)
  end
  F.w8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter, 61)
  local party = readBytes(S.gParties, (flySlot + 1) * S.Pokemon.size)
  local box = readBytes(F.r32(S.gPokemonStoragePtr), 34144)
  local money = F.r32(F.sb1() + S.SaveBlock1.money) ~ F.r32(F.sb2() + S.SaveBlock2.encryptionKey)
  local clock = F.r32(F.sb2() + S.SaveBlock2.localTimeOffset)
  local regional = readBytes(F.sb3() + S.SaveBlock3.regionalTravel, 168)
  if not begin("Littleroot", 0) then return end
  if not land("Littleroot", locations.littleroot) then return end
  F.check("destination weather matches the active field", F.r8(F.sb1() + 0x2E) == F.r8(S.gWeather + 0x210))
  F.check("keeps party bytes and HP", readBytes(S.gParties, (flySlot + 1) * S.Pokemon.size) == party)
  F.check("keeps global storage and the three travel teams", readBytes(F.r32(S.gPokemonStoragePtr), 34144) == box
    and readBytes(F.sb3() + S.SaveBlock3.regionalTravel, 168) == regional)
  F.check("keeps items, money and Feather Badge", F.itemCount(707) == 1 and F.itemCount(714) == 1
    and (F.r32(F.sb1() + S.SaveBlock1.money) ~ F.r32(F.sb2() + S.SaveBlock2.encryptionKey)) == money and flag(0x954),
    string.format("Mach=%d Seeker=%d", F.itemCount(707), F.itemCount(714)))
  F.check("keeps time offset, Buscapelea charge and selected follower", F.r32(F.sb2() + S.SaveBlock2.localTimeOffset) == clock
    and F.r8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter) == 61
    and F.r8(F.sb2() + S.SaveBlock2.followerSlot) == flySlot)
  if fresh then return end
  F.check("save and Continue keep the discovered destinations and charge", saveContinue()
    and F.grp() == 0 and F.mapn() == 9 and flag(0x957) and not flag(0x958)
    and F.r8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter) == 61)
  F.check("walking after landing restores one visible follower", F.step("Down")
    and waitFor(function() return shownFollowers() == 1 end, 100))
  F.check("Fly origin is an ordinary Hoenn route", warp(0, 16, 8, 10))
  flag(0x966, true); flag(0x99C, false)
  if not begin("Ever Grande before League discovery", 0) then return end
  if not land("Ever Grande north cell falls back to southern Center", {28, 10, 0, 8, 27, 49}) then return end
  flag(0x99C, true)
  if begin("Ever Grande after League discovery", 0) then land("Ever Grande League apron", locations.everGrandeNorth) end
  flag(0x990, true)
  if begin("known Battle Frontier", 0) then land("Battle Frontier", locations.frontier) end
  F.check("reaches an indoor Fly restriction", warp(2, 3, 5, 6))
  local opened, attempted = useFly()
  F.check("real Fly action indoors is rejected", attempted and not opened and F.cb2() == S.CB2_UpdatePartyMenu)
  for _ = 1, 5 do tap("B", 45) end
  F.check("reaches Safari outdoors for the Fly restriction", warp(26, 1, 22, 24))
  flag(0x974, true)
  opened, attempted = useFly()
  F.check("real Fly action during Safari is rejected", attempted and not opened and F.cb2() == S.CB2_UpdatePartyMenu)
end

local function johto()
  region(2); flag(0x63FC, true); flag(0x6025, true); flag(0x61F0, true)
  F.check("reaches Johto", warp(75, 2, 10, 8))
  if not begin("Johto", 5) or not land("New Bark", locations.newBark) then return end
  if begin("Johto League", 5) then land("Johto Indigo Plateau", locations.johtoIndigo) end
end

local function kanto()
  region(1); flag(0xA4D, true); flag(0xD40, true); flag(0xD49, true)
  F.check("reaches Kanto", warp(37, 1, 13, 20))
  if not begin("Kanto", 1) or not land("Pallet", locations.pallet) then return end
  if not begin("Indigo", 1) or not land("Kanto Indigo Plateau", locations.kantoIndigo) then return end
  F.check("reaches the Islands 1–3 map", warp(37, 12, 13, 7))
  flag(0xD4C, false)
  if not begin("Sevii 1–3", 2) then return end
  rejected("unvisited Two Island", locations.twoIsland, 3)
  if not F.check("cancel returns to One Island", cancel() and F.grp() == 37 and F.mapn() == 12) then return end
  flag(0xD4C, true)
  if not begin("Two Island discovered", 2) then return end
  land("Two Island", locations.twoIsland)
end

local function shared()
  region(2); flag(0x954, true); flag(0x957, true); flag(0xDD6, false)
  F.check("shared Battle Frontier fixture retains Johto context", warp(26, 14, 3, 52)
    and F.r32(S.gCurrentRegion) == 2)
  if not begin("Frontier", 0) then return end
  rejected("mainland Hoenn before international clearance", locations.littleroot)
  F.check("cancel keeps the active campaign", cancel() and F.r32(S.gCurrentRegion) == 2)
  flag(0xDD6, true); flag(0xA4A, true)
  for i = 0, 128 do F.w8(F.sb1() + S.SaveBlock1.dexCaught + i, 255) end
  if begin("Frontier with international clearance", 0) then
    F.check("existing mainland exit claims Hoenn", land("Frontier to Littleroot", locations.littleroot)
      and F.r32(S.gCurrentRegion) == 3 and F.r8(F.sb2() + S.SaveBlock2.currentRegion) == 3)
  end
end

-- Exercise real ferries, gates and the Hub Pass. Only the campaign prerequisites
-- for the ferry and the three controls for the badge query are prepared.
local function selectTravelOption(row)
  if not waitFor(function()
    return F.taskLive(S.Task_HandleMultichoiceInput) or F.taskLive(S.Task_HandleYesNoInput)
      or F.taskLive(S.Task_CallYesOrNoCallback)
  end, 1000, "A") then return false end
  for _ = 1, 8 do
    local current = F.mcur()
    if current == row then tap("A", 45); return true end
    tap(current > row and "Up" or "Down")
  end
  return false
end

local function atMap(group, map)
  return F.grp() == group and F.mapn() == map and F.ow()
end

local function leaveMenus()
  for _ = 1, 4 do tap("B", 45) end
end

local function allForeignBadgesClear()
  for badge = 0, 7 do
    if flag(0x63F8 + badge) or flag(0xA4B + badge) then return false end
  end
  return true
end

local function globalTravel()
  region(3)
  for badge = 0, 7 do
    flag(0x94F + badge, false)
    flag(0x63F8 + badge, false)
    flag(0xA4B + badge, false)
  end
  if not F.check("reaches Route 101 in Hoenn", warp(0, 16, 8, 10)) then return end
  F.check("the starter egg has no Follow action", not usePartyAction(0, 28))
  leaveMenus()
  local companionSlot = flySlot - 1
  local companion = S.gParties + companionSlot * S.Pokemon.size
  local chose = usePartyAction(companionSlot, 28)
  if chose then tap("A", 50) end
  leaveMenus()
  F.check("selects a companion other than the Pokémon that will Fly", chose,
    string.format("fly slot %d, party %d, follower %d", flySlot, F.r8(S.gPartiesCount),
      F.r8(F.sb2() + S.SaveBlock2.followerSlot)))
  local function partyIdentities()
    local identities = {}
    for i = 0, F.r8(S.gPartiesCount) - 1 do
      identities[#identities + 1] = readBytes(S.gParties + i * S.Pokemon.size, 8)
    end
    return table.concat(identities)
  end
  local departureParty = partyIdentities()
  local followerPid, followerOt = F.r32(companion), F.r32(companion + 4)
  local function followerStillChosen()
    return F.r8(F.sb2() + S.SaveBlock2.followerSlot) == companionSlot + 1
      and F.r32(companion) == followerPid and F.r32(companion + 4) == followerOt
  end
  F.check("the chosen Pokémon has its own party identity", followerStillChosen() and flySlot ~= 0)
  flag(0x957, true)
  local opened, attempted = useFly()
  F.check("Fly is refused before any of the three badges", attempted and not opened)
  leaveMenus()
  flag(0x955, true) -- Mind Badge alone does not qualify.
  opened, attempted = useFly()
  F.check("an unrelated Hoenn badge does not unlock Fly", attempted and not opened)
  leaveMenus()

  flag(0x954, true)
  if not begin("Feather Badge on the Hoenn chart", 0) then return end
  F.check("select a discovered landing before removing the badge in the fixture", selectTile(locations.littleroot))
  flag(0x954, false)
  tap("A", 90)
  F.check("confirmation rechecks the badge and returns to the party", F.cb2() == S.CB2_UpdatePartyMenu
    and F.grp() == 0 and F.mapn() == 16)
  leaveMenus()
  flag(0x954, true)
  if not begin("Feather Badge restored", 0) or not land("Hoenn before the ferry", locations.littleroot) then return end

  -- A post-League file eligible for Birch's travel permission. The separate
  -- HoennInternational suite exercises Birch and the exact caught threshold.
  for badge = 0, 7 do flag(0x94F + badge, true) end
  flag(0xDCF, true); flag(0xA4A, true); flag(0xDD6, true); flag(0x61, true)
  flag(0x95F, true) -- Slateport already visited in this post-League fixture.
  for i = 0, 128 do F.w8(F.sb1() + S.SaveBlock1.dexCaught + i, 255) end
  if not F.check("reach the Slateport harbor through its original arrival point",
    F.warpTo(0,0,9,0,0,9,0,0,0,9,9,"global_slateport") and F.leg(8,11)) then return end
  F.face("Up"); tap("A", 90)
  if not F.check("boards the original ferry to the international hub", selectTravelOption(0)
    and waitFor(function() return atMap(100, 0) and awake() end, 1500, "A"),
    string.format("at %d/%d, script %d", F.grp(), F.mapn(), F.r8(S.sGlobalScriptContextStatus))) then return end

  for _, stop in ipairs({
    {name = "Johto", x = 16, chart = 5, town = locations.newBark},
    {name = "Kanto", x = 11, chart = 1, town = locations.pallet},
  }) do
    local x = stop.x
    if not F.check("walk to the original " .. stop.name .. " gate",
      F.route({{16,4},{x,4},{x,3}}, stop.name .. "_gate")) then return end
    F.face("Up"); tap("A", 60)
    if not F.check("gate and arrival scene reach " .. stop.name, selectTravelOption(0)
      and waitFor(function()
        local arrival = F.r16(F.sb1() + S.SaveBlock1.vars + 0xFD * 2)
        return atMap(stop.town[3], 0) and awake() and arrival == 0
      end, 2400, "A")) then return end
    F.idle(90)
    F.check(stop.name .. " arrival preserves Hoenn's badge and awards no local badges",
      flag(0x954) and allForeignBadgesClear())
    if not begin(stop.name .. " with just the Feather Badge as the Fly badge", stop.chart) then return end
    tap("L"); tap("R")
    F.check(stop.name .. " selector remains on its local chart", flyMap() and select(4, cursor()) == stop.chart)
    if stop.name == "Johto" then
      -- The visitor arrival is separate from the original Mom script that
      -- marks New Bark as a Fly destination. Discover the next city normally.
      rejected("Johto New Bark remains undiscovered after the visitor scene", locations.newBark, 3)
      if not F.check("cancel returns to New Bark", cancel() and atMap(75, 0)) then return end
      if not F.check("reach the Cherrygrove approach for its original discovery trigger",
        warp(75, 1, 58, 10)) then return end
      F.step("Left")
      if not F.check("Cherrygrove guide discovery runs through real movement",
        waitFor(function() return flag(0x6026) and awake() end, 1000, "B")) then return end
      if not begin("Johto after Cherrygrove discovery", stop.chart) then return end
    end
    local destination = stop.name == "Johto" and locations.cherrygrove or stop.town
    if not land(stop.name .. " original town landing", destination) then return end
    F.check(stop.name .. " keeps the original companion through ferry, gate and flight", followerStillChosen())
    local interaction = require("follower_interaction_lib")(F, S, awake)
    local ready = F.step("Down") and waitFor(function() return shownFollowers() == 1 end, 150)
    F.check(stop.name .. " landing restores one visible companion", ready)
    local line, nick
    if ready then line, nick = interaction.talk(nil, stop.name .. " after flight") end
    F.check(stop.name .. " A interacts with the chosen Bulbasaur after landing",
      line and nick:upper() == "BULBASAUR" and followerStillChosen() and partyIdentities() == departureParty,
      tostring(nick))
    if stop.name == "Kanto" then
      if not F.check("Continue keeps the foreign Fly unlock via the existing badge", saveContinue()
        and flag(0x954) and allForeignBadgesClear()) then return end
      F.check("Continue in Kanto restores the party and companion identities",
        followerStillChosen() and partyIdentities() == departureParty)
      if not begin("Kanto after Continue", stop.chart) then return end
      F.check("cancelling after Continue returns to Kanto", cancel() and atMap(37, 0))
    end
    F.w16(F.sb1() + S.SaveBlock1.registeredItem, 893)
    tap("Select", 90)
    if not F.check(stop.name .. " Hub Pass returns to the hub", selectTravelOption(0)
      and waitFor(function() return atMap(100, 0) and awake() end, 2000, "A")) then return end
  end

  if not F.check("walk to the original Hoenn gate", F.route({{16,4},{21,4},{21,3}},"hoenn_gate")) then return end
  F.face("Up"); tap("A", 60)
  if not F.check("original hub route returns to Slateport", selectTravelOption(1) and selectTravelOption(0)
    and waitFor(function() return atMap(9, 9) and awake() end, 2400, "A"),
    string.format("at %d/%d", F.grp(), F.mapn())) then return end
  F.check("the round trip retains the same companion in Hoenn", followerStillChosen())
  F.check("return retains the Feather Badge and regional independence", flag(0x954) and allForeignBadgesClear())
  tap("Down", 90)
  if not F.check("leave the ferry terminal through its original door", waitFor(function() return atMap(0, 1) and awake() end, 400)) then return end
  if begin("Hoenn again after the return", 0) then land("Hoenn after the ferry", locations.littleroot) end
end

local function existingSave()
  if not F.check("the 5.4 save already contains only the Hoenn Fly badge",
    F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION and flag(0x954)
    and not flag(0xA4D) and not flag(0x63FC)) then return end
  -- Controlled Kanto origin; preserve the saved badges.
  F.check("positions the existing file at a Kanto outdoor location", warp(37, 1, 13, 20))
  flag(0xD40, true)
  if begin("the previous save unlocks Fly immediately in Kanto", 1) then
    land("previous save to Pallet", locations.pallet)
  end
end

local function offers()
  region(3)
  flag(0x954, true); flag(0x957, true); flag(0x953, true)
  -- Route 102, in view of Youngster Calvin. Seed only defeated status and charge.
  script({0x61, 62, 1, 0x61, 103, 2, 0x02}) -- Trainers 318 and 615.
  F.check("reaches Route 102 and the defeated trainer", warp(0, 17, 33, 15))
  give(714)
  F.w16(F.sb1() + S.SaveBlock1.registeredItem, 714)
  local charge = F.sb1() + S.SaveBlock1.trainerRematchStepCounter
  for _ = 1, 18 do
    F.w8(charge, 100)
    tap("Select", 140)
    if not waitFor(awake, 600, "B") then break end
    if F.r8(S.sOfferCount) ~= 0 then break end
  end
  if not F.check("the real Buscapelea has a pending offer", F.r8(S.sOfferCount) ~= 0 and F.r8(charge) == 0) then return end
  if begin("Fly with a pending offer", 0) and land("leave the rematch map", locations.littleroot) then
    F.check("map change expires only the offer and retains charge", F.r8(S.sOfferCount) == 0
      and F.r8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter) == 0)
  end
end

local function sinnoh()
  local X = require("sinnoh_field")(F, S)
  if not X.boot() then return end
  require("sinnoh_story_lib")(F, S, require("bank_pc_lib")(F, S)).setStory(40)
  flySlot = 0
  if not X.warp("SandgemTown", 17, 9) then return end
  -- Cursor cell, map group and number, outdoor landing tile, fixture name.
  local places = {
    {5,16,102,0,16,19,"TwinleafTown"},
    {7,15,102,1,17,9,"SandgemTown"},
    {6,13,102,2,55,37,"JubilifeCity"},
    {10,13,102,5,51,23,"OreburghCity"},
    {7,10,102,6,18,29,"FloaromaTown"},
    {10,8,102,7,16,18,"EternaCity"},
    {14,12,102,19,14,20,"HearthomeCity"},
    {17,10,102,20,24,25,"SolaceonTown"},
    {15,8,102,21,27,28,"CelesticTown"},
    {20,10,102,30,41,37,"VeilstoneCity"},
    {17,15,102,31,26,15,"PastoriaCity"},
    {3,12,102,8,28,23,"CanalaveCity"},
    {13,2,102,38,29,46,"SnowpointCity"},
    {23,13,102,32,32,43,"SunyshoreCity"},
    {18,5,102,51,39,15,"FightArea"},
    {19,3,102,52,17,19,"SurvivalArea"},
    {23,6,102,53,4,18,"ResortArea"},
    {24,9,102,42,11,59,"PokmonLeague"},
  }
  if not begin("Sinnoh", 6) then return end
  rejected("unvisited Twinleaf", places[1], 3)
  cancel()
  for _, loc in ipairs(places) do
    if not X.warp(loc[7], loc[5], loc[6]) then return end
  end
  for _, loc in ipairs(places) do
    if not begin(loc[7], 6) or not land(loc[7], loc) then F.shot("fail_" .. loc[7]); return end
    F.idle(65)
    F.shot(loc[7])
  end
end

F.run(function()
  if scenario == "sinnoh" then sinnoh(); return F.finish() end
  if not F.check("boots the scenario", F.boot(newFile and 25 or nil, true)) then F.finish(); return end
  if newFile then
    F.idle(1100)
    F.check("fresh Hoenn file has no discovered Kanto cities", not flag(0xD40) and not flag(0xDD6))
    F.check("positions the fresh fixture at Birch's lab", F.warpTo(0,0,1,0,0,4,0,0,0,1,4,"fresh_lab"))
    F.idle(100)
  end
  if scenario == "global" then giveMon(1) end
  createFlyMon()
  if scenario == "global" then globalTravel()
  elseif scenario == "existing" then existingSave()
  elseif scenario == "johto" then johto()
  elseif scenario == "kanto" then kanto()
  elseif scenario == "shared" then shared()
  elseif scenario == "offers" then offers()
  else hoenn() end
  F.finish()
end)
