-- Instrument the one-way arrival only. Explore and take both ferries with field input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateIsland")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)
local island, port, harbor = 101, 13, 10

local function bytes(addr, count)
  local out = {}
  for i = 0, count - 1 do out[#out + 1] = string.char(F.r8(addr + i)) end
  return table.concat(out)
end

local function flag(id, enabled)
  local addr = F.sb1() + S.SaveBlock1.flags + id // 8
  local mask = 1 << (id % 8)
  if enabled ~= nil then
    F.w8(addr, enabled and (F.r8(addr) | mask) or (F.r8(addr) & ~mask))
  end
  return F.r8(addr) & mask ~= 0
end

local function script(data)
  local buffer, context = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i, b in ipairs(data) do F.w8(buffer + i - 1, b) end
  F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  return B.await(B.unlocked)
end

local function give(item)
  return F.itemCount(item) > 0 or script({0x44, item & 255, item >> 8, 1, 0, 2}) and F.itemCount(item) == 1
end

local function giveLapras()
  local create = S.ScrCmd_createmon | 1
  local size = S.Pokemon.size
  -- The chosen follower is slot 5. Only replace slot 6 to arrange a known field-move user.
  for i = 0, size - 1 do F.w8(S.gParties + 5 * size + i, 0) end
  F.w8(S.gPartiesCount, 5)
  return script({0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24, 0, 6, 131, 0, 30, 0, 0, 0, 0, 0, 2})
    and F.r8(S.gPartiesCount) == 6
end

local function clock(minutes)
  local sb = F.sb2()
  F.w16(sb + 14, minutes // 60)
  F.w8(sb + 16, minutes % 60); F.w8(sb + 17, 0); F.w8(sb + 18, 0)
end

local function reportResources(label)
  follower.resources(label)
  local visibleTiles, objects = {}, 0
  for bg = 1, 3 do
    local control = F.r16(0x04000008 + bg * 2)
    local base = 0x06000000 + ((control >> 8) & 31) * 0x800
    local charBase = (control >> 2) & 3
    for tile = 0, 1023 do
      visibleTiles[charBase * 1024 + (F.r16(base + tile * 2) & 1023)] = true
    end
  end
  for i = 0, 15 do
    if F.r8(S.gObjectEvents + i * S.ObjectEvent.stride) & 1 ~= 0 then objects = objects + 1 end
  end
  local count = 0
  for _ in pairs(visibleTiles) do count = count + 1 end
  F.L(string.format("ISLAND_BG %s map_referenced_tiles=%d objects=%d", label, count, objects))
end

local function islandFerryX()
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(obj) & 1 ~= 0 and F.r8(obj + S.ObjectEvent.localId) == 2 then
      return F.r16(obj + S.ObjectEvent.x)
    end
  end
end

local function arrived(group, map)
  return F.grp() == group and F.mapn() == map and B.unlocked()
end

local function at(x,y) return F.pos()==x and select(2,F.pos())==y end

local function waterStep(key)
  local x,y = F.pos()
  for _ = 1, 50 do
    joypad.set({[key] = true}); emu.frameadvance()
    if not at(x,y) then joypad.set({}); F.idle(20); return true end
  end
  joypad.set({})
  return false
end

local function surf() return F.r8(S.gPlayerAvatar) & 8 ~= 0 end
local function ferryMenu() return F.taskLive(S.Task_HandleMultichoiceInput) end
local function yesNo() return F.taskLive(S.Task_HandleYesNoInput) end

local function originalFerry()
  flag(0xA4A,false)
  flag(0xDD6,false)
  for _, id in ipairs({0x99B, 0x9BD, 0x9BE, 0x9C8}) do flag(id,false) end
  -- Prepare the existing public service NPCs in this early-game save.
  flag(0x38C,false); flag(0x38D,true); flag(0x2EC,true); flag(0x35D,false)
  if not F.check("reaches the original Lilycove ferry attendant", B.warp(port,harbor,8,11)) then return end
  F.face("Up")
  B.tap("A",65)
  F.check("the original pre-League attendant denies travel", not B.unlocked() and not ferryMenu()
    and B.await(B.unlocked,"A") and arrived(port,harbor))

  flag(0xA4A,true)
  flag(0x1D0,true) -- prepare the original meeting with Scott on the SS Tidal.
  F.face("Up")
  B.tap("A",85)
  local menu = B.await(ferryMenu,"A",1800)
  if not menu then F.shot("ferry_menu_missing") end
  if not F.check("post-League board has Slateport, Frontier, purchase service and Exit",
    menu and F.r8(S.sMenu+S.Menu.maxCursorPos)==3,
    string.format("menu=%s last row=%d result=%d pos=(%d,%d)",tostring(menu),
      F.r8(S.sMenu+S.Menu.maxCursorPos),F.r16(S.gSpecialVar_Result),F.pos())) then return end
  B.tap("B")
  F.check("cancel closes the unchanged board", B.await(B.unlocked,"A") and arrived(port,harbor))

  F.check("prepares the existing Eon Ticket",give(728))
  flag(0x99B,true) -- FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
  flag(0x1AE,true) -- repeat visit menu; no story presentation required
  F.face("Up")
  if not F.check("the existing Eon Ticket adds Southern Island to that same board",
    B.await(ferryMenu,"A",1800) and F.r8(S.sMenu+S.Menu.maxCursorPos)==4) then return end
  if not F.check("original ferry sails to Southern Island with the authentic script",
    B.choose(2) and B.await(function()return arrived(26,9)end,"A",2200) and at(13,22)) then return end
  F.face("Down")
  B.tap("A")
  F.check("original sailor offers the return", B.await(yesNo,"A"))
  F.idle(8)
  F.check("event-island return still uses Lilycove's original berth",
    B.choose(0) and B.await(function() return arrived(port,harbor) end,"A",2200) and at(8,11))

  for _, ticket in ipairs({{729,0x9C8,0x1DB},{730,0x9BD,0x1AF},{731,0x9BE,0x1B0}}) do
    give(ticket[1])
    flag(ticket[2],true)
    flag(ticket[3],true)
  end
  F.face("Up")
  local scrolling = B.await(function() return F.taskLive(S.ScrollableMultichoice_ProcessInput) end,"A",1800)
  F.check("the full eight-row manifest scrolls in the original order with purchase before Exit",
    scrolling and bytes(S.sLilycoveSSTidalSelections,8) == string.char(0,1,2,3,4,5,7,6))
  F.check("the scrolling manifest cancels without boarding", B.await(B.unlocked,"B") and arrived(port,harbor))

  -- The reusable travel fixture can already own the chalet. Exercise the empty lot.
  flag(0xDD8,true)
  flag(0xDD9,false)
  F.face("Up")
  scrolling = B.await(function()return F.taskLive(S.ScrollableMultichoice_ProcessInput) end,"A",1800)
  F.check("all nine rows scroll with the two distinct residential actions before Exit",
    scrolling and bytes(S.sLilycoveSSTidalSelections,9)==string.char(0,1,2,3,4,5,7,8,6))
  F.check("the nine-row manifest still cancels safely", B.await(B.unlocked,"B") and arrived(port,harbor))

  flag(0x1AE,false)
  flag(0x1DB,false)
  F.face("Up")
  local presentation = B.await(ferryMenu,"A",1800)
  F.check("the original first-time ticket presentation offers only the two new destinations and Exit",
    presentation and F.r8(S.sMenu+S.Menu.maxCursorPos)==2
    and bytes(S.sLilycoveSSTidalSelections,3)==string.char(2,3,6))
  F.check("ticket presentation can still be cancelled", B.await(B.unlocked,"B",1800) and arrived(port,harbor))
end

-- Read the live collision grid to plan a walk. Every edge is driven by the D-pad.
local function travel(tx, ty)
  local layout = S.BackupMapLayout
  local width = F.r32(S.gBackupMapLayout + layout.width)
  local map = F.r32(S.gBackupMapLayout + layout.map)
  local function index(x,y) return (y + layout.mapOffset)*width + x + layout.mapOffset end
  local start = index(F.pos())
  local goal = index(tx,ty)
  local sailing = surf()
  local directions = {{-width,"Up"},{width,"Down"},{1,"Right"},{-1,"Left"}}
  local queue, previous, keys = {start}, {[start]=start}, {}
  local head = 1
  while head <= #queue and not previous[goal] do
    local current = queue[head]
    head = head + 1
    for _, step in ipairs(directions) do
      local nextCell = current + step[1]
      if not previous[nextCell] then
        local block = F.r16(map + nextCell*2)
        local tile = block & 1023
        local falls = tile == 0xB9 or tile == 0xB3 or tile == 0xBB or tile == 0xBC
        if block & 0xC00 == 0 and not falls and (block >> 12 == 1) == sailing
          and nextCell ~= index(45,69) then
          queue[#queue+1] = nextCell
          previous[nextCell], keys[nextCell] = current, step[2]
        end
      end
    end
  end
  if not previous[goal] then
    F.L(string.format("No path to (%d,%d) from (%d,%d)",tx,ty,F.pos()))
    return false
  end
  local path = {}
  while goal ~= start do
    path[#path+1] = keys[goal]
    goal = previous[goal]
  end
  for i = #path,1,-1 do
    if not waterStep(path[i]) or surf() ~= sailing then
      F.L(string.format("Blocked %s towards (%d,%d) at (%d,%d)",path[i],tx,ty,F.pos()))
      F.shot("route_stopped")
      return false
    end
  end
  F.idle(24)
  return at(tx,ty) and arrived(island,0)
end

local function launch(direction)
  F.face(direction)
  B.tap("A")
  return B.await(function()return surf() and B.unlocked()end,"A",1200)
    and follower.visibleCount()==0
end

local function ashore(direction, x, y)
  waterStep(direction)
  return B.await(function() return at(x,y) and not surf() and B.unlocked() end)
end

local function identities()
  local ids = {}
  for i=0,5 do ids[i+1] = bytes(S.gParties+i*S.Pokemon.size,8) end
  return table.concat(ids)
end

local function explore()
  if not F.check("the 6.2 save loads in Oldale with its real wallet and open bank", arrived(2,2)
    and B.amounts(5000,0) and F.r8(F.sb2()+S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION) then return end
  F.check("original follower is chosen in slot 5",F.r8(F.sb2()+S.SaveBlock2.followerSlot)==5)
  F.check("fixture has Lapras, Mach Bike and Old Rod", giveLapras() and give(707) and give(709))
  flag(0x956,true) -- Hoenn Waterfall
  flag(0x953,true)  -- Hoenn Surf permission in an otherwise local save.
  flag(0xDD6,false)
  flag(0xA4A,false)
  local function voyage() return F.sb1()+S.SaveBlock1.vars+0xFA*2 end
  F.w16(voyage(),2) -- A stale event voyage from Olivine must be ignored, not consumed.
  F.w8(F.sb2()+S.SaveBlock2.currentRegion,3)
  B.put(7123,543210987)
  clock(10)
  local originalIds = identities()
  local team
  local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
  local region=bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)
  local function protected()
    return bytes(S.gParties,6*S.Pokemon.size)==team and bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes
      and bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)==region
      and F.r8(F.sb2()+S.SaveBlock2.followerSlot)==5 and B.amounts(7123,543210987)
      and F.r8(S.gCurrentRegion)==3 and F.r8(F.sb2()+S.SaveBlock2.currentRegion)==3
      and F.r16(voyage())==2 and not flag(0xDD6) and not flag(0xA4A) and flag(0x953) and flag(0x956)
  end

  F.check("starts from the continental Hoenn harbor",B.warp(port,harbor,8,11))
  local heal=bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)
  if not F.check("instrumented arrival on the new Hoenn dock, layout 1045",B.warp(island,0,45,68)
    and at(45,68) and F.r16(S.gMapHeader+S.MapHeader.mapLayoutId)==1045
    and F.r16(S.gMapHeader+S.MapHeader.regionMapSectionId)==267 and F.r8(S.gCurrentRegion)==3) then return end
  F.shot("day_dock")
  reportResources("day dock")
  local firstWater = bytes(0x06000000+432*32,30*32)
  F.idle(17)
  F.check("original sea animations change the loaded BG tile data",
    bytes(0x06000000+432*32,30*32)~=firstWater)
  F.check("camera buffer fits the original map allocation",
    F.r32(S.gBackupMapLayout+S.BackupMapLayout.width)==107 and F.r32(S.gBackupMapLayout+S.BackupMapLayout.height)==94)
  if not F.check("walks to the south beach",travel(45,63)) then return end
  F.shot("south_beach")
  F.check("chosen companion follows on real movements",follower.visibleCount()==1 and follower.turnToFollower())
  local line, nick = follower.talk()
  F.check("A talks to the chosen Pikachu with controls restored",line and nick:upper()=="PIKACHU" and B.unlocked(),tostring(nick))
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,707)
  B.tap("Select",65)
  F.check("mounts the bicycle and hides the follower",F.r8(S.gPlayerAvatar)&6~=0 and follower.visibleCount()==0)
  F.check("the bike moves across the beach",waterStep("Up"))
  B.tap("Select",65)
  if not F.check("dismount and lower meadow",travel(47,56) and follower.visibleCount()==1) then return end
  F.shot("lower_meadow")
  if not F.check("walks alongside the two low outcrops",travel(40,57) and travel(55,57)) then return end
  F.shot("rock_south")
  if not F.check("ascends first stairs",travel(47,56) and travel(47,52)) then return end
  F.shot("steps_meadow")
  if not F.check("crosses the terrace",travel(40,45)) then return end
  F.shot("terrace")
  if not F.check("uses the central staircase to the upper meadow",travel(45,43) and travel(45,38)
    and follower.visibleCount()==1) then return end
  F.shot("upper_meadow")
  F.check("climbs to the chalet site",travel(48,31) and follower.visibleCount()==1)
  F.shot("site")
  if not F.check("the west foothill remains bounded by the woodland",travel(34,25)
    and not waterStep("Up") and at(34,25)) then return end
  F.shot("west_foothill")
  if not F.check("the east foothill remains bounded by the woodland",travel(62,25)
    and not waterStep("Up") and at(62,25)) then return end
  F.shot("east_foothill")
  F.check("forest blocks further ascent",travel(45,25) and not waterStep("Up") and at(45,25))
  F.shot("forest")
  reportResources("forest")
  local dayPalette=bytes(S.gPlttBufferFaded,192)
  clock(21); F.idle(360)
  F.check("night changes outdoor palette and preserves the map weather",
    F.r8(S.gTimeOfDay)==3 and bytes(S.gPlttBufferFaded,192)~=dayPalette and F.r8(F.sb1()+0x2E)==F.r8(S.gWeather+0x210))
  local nightPalette = bytes(S.gPlttBufferFaded,192)
  F.shot("night_forest")
  reportResources("night meadow")
  clock(30); F.idle(360)
  F.check("night returns to daylight",bytes(S.gPlttBufferFaded,192)~=nightPalette and F.r8(S.gTimeOfDay)==1)
  if not F.check("walks to the west outcrop beside the pool",travel(32,34)) then return end
  F.shot("rock_west")
  if not F.check("walks past the central outcrop",travel(51,35)) then return end
  F.shot("rock_center")
  if not F.check("walks along the eastern terrace outcrop",travel(65,33)) then return end
  F.shot("rock_east")

  if not F.check("descends east stairs to lake with one companion",
    travel(62,36) and travel(62,40) and follower.visibleCount()==1) then return end
  F.shot("lake")
  if not F.check("Surf crosses inland pond",travel(56,46) and launch("Right") and travel(65,45)) then return end
  F.shot("lake_surf")
  if not F.check("lands on the south bank",travel(68,47) and ashore("Down",68,48)) then return end
  F.shot("lake_shore")
  if not F.check("reaches the rocky bank east of the pond",travel(73,44)) then return end
  F.shot("rock_pond")
  if not F.check("takes east steps",travel(66,53) and follower.visibleCount()==1) then return end
  if not F.check("western steps lead up to the waterfall",travel(47,56) and travel(25,52) and travel(25,47)
    and travel(24,42)) then return end
  F.shot("falls_bank")
  if not F.check("navigates the stream to the falls",launch("Left") and travel(20,40)) then return end
  F.shot("falls")
  F.face("Up")
  B.tap("A")
  if not F.check("Waterfall climbs to upper basin", B.await(function()
    return surf() and at(20,35) and B.unlocked()
  end,"A",1500)) then return end
  F.shot("waterfall_top")
  F.check("upper pool blocks mountain access",travel(20,30) and not waterStep("Up") and surf())
  F.check("descends Waterfall",travel(20,35) and waterStep("Down")
    and B.await(function()return at(20,40) and surf() and B.unlocked()end,nil,600))
  if not F.check("leaves the stream on the eastern bank",travel(23,42) and ashore("Right",24,42)) then return end
  if not F.check("walks to western cove with the same follower",travel(25,53) and travel(36,65)
    and follower.visibleCount()==1) then return end
  F.shot("cove")
  F.face("Down")
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,709)
  B.tap("Select",20)
  F.check("original fishing starts on the beach",B.await(function()return F.taskLive(S.Task_Fishing)end))
  F.check("fishing clears without encounters",B.await(B.unlocked,"A",1800) and arrived(island,0))
  if not F.check("Surf out from the beach, companion hidden",launch("Down") and travel(32,69)) then return end
  reportResources("water")
  F.shot("south_surf")
  if not F.check("surfs to the west beach and its junction with the rocky shore",travel(8,51)) then return end
  F.shot("west_beach_foam")
  F.check("west coast to dark ocean",travel(5,38) and travel(2,38))
  F.check("outside ocean rejects Surf movement",not waterStep("Left") and at(2,38) and surf())
  F.shot("ocean_boundary")
  if not F.check("cannot land on the northwest ridge",travel(18,19) and not waterStep("Right")
    and at(18,19) and surf() and follower.visibleCount()==0) then return end
  F.shot("mountain_forest")
  if not F.check("follows the northwest turn of the outer ocean",travel(19,4) and surf()) then return end
  F.shot("ocean_turn")
  if not F.check("north shore blocks access from sea",travel(45,5) and not waterStep("Down") and surf()) then return end
  F.shot("summit_from_sea")
  if not F.check("surfs past the east transition from rock to sand",travel(84,49)) then return end
  F.shot("east_beach_foam")
  F.check("east coast to second cove",travel(84,55) and travel(54,67))
  if not F.check("lands away from the original embarkation",ashore("Up",54,66) and travel(47,65)
    and follower.visibleCount()==1) then return end
  if not F.check("walks back to the dock",travel(45,68)) then return end
  F.check("party identities survive walking and field moves",identities()==originalIds)
  -- Walking can legitimately increase friendship. Compare full records from here.
  team=bytes(S.gParties,6*S.Pokemon.size)
  F.check("instrumental arrival is saved and continues on the dock",B.saveContinue() and arrived(island,0) and at(45,68))
  F.check("Continue preserves team, bank, regional progress and original respawn",protected()
    and bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)==heal)
  F.face("Down")
  if not F.check("return sailor prompts before boarding",B.await(yesNo,"A")) then return end
  F.idle(8)
  B.tap("B")
  F.check("canceling the return does not consume any state",B.await(B.unlocked) and at(45,68) and protected())
  F.face("Down")
  local returning = B.await(yesNo,"A")
  F.idle(8)
  local boatX = islandFerryX()
  F.check("the original ferry animation moves the island boat",returning and boatX and B.choose(0)
    and B.await(function()
      local x = islandFerryX()
      return F.grp() == island and x and x > boatX
    end))
  F.check("the ferry docks in Lilycove",B.await(function() return arrived(port,harbor) end,nil,2200) and at(8,11))
  F.check("return is Hoenn local with bank, team, medals and voyage marker intact",protected()
    and bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)==heal)
  F.step("Down");F.idle(80)
  F.check("the same companion follows again at the continental port",follower.visibleCount()==1
    and F.r8(F.sb2()+S.SaveBlock2.followerSlot)==5 and B.unlocked())
  reportResources("continental port")
end

local function confirmPrompt()
  local visible = B.await(yesNo,"A")
  F.idle(8)
  return visible
end

local function terms(address, expected)
  for i = 1, #expected do
    if F.r8(address+i-1) ~= 0xA1+tonumber(expected:sub(i,i)) then return false end
  end
  return F.r8(address+#expected)==0xFF
end

local function grid(x,y)
  local layout = S.BackupMapLayout
  local width = F.r32(S.gBackupMapLayout+layout.width)
  local map = F.r32(S.gBackupMapLayout+layout.map)
  return map+2*((y+layout.mapOffset)*width+x+layout.mapOffset)
end

local function visitDock()
  F.face("Up")
  return B.await(ferryMenu,"A",1200) and B.choose(1) and confirmPrompt()
    and B.choose(0) and B.await(function()return arrived(island,0)end,"A",2200) and at(45,68)
end

local function visitHarbor()
  F.face("Down")
  return confirmPrompt() and B.choose(0)
    and B.await(function()return arrived(port,harbor)end,"A",2200) and at(8,11)
end

local function buyChalet()
  F.face("Up")
  return B.await(ferryMenu,"A",1200) and bytes(S.sLilycoveSSTidalSelections,4)==string.char(0,7,8,6)
    and B.choose(2)
end

local function chalet(mode)
  local price = 50000000
  local funds = mode=="chalet-exact" and price or 949999999
  local sb2 = S.SaveBlock2
  local function protected(balance, built)
    return flag(0xDD8) and flag(0xDD9)==built and flag(0xA4A) and not flag(0xDD6)
      and B.amounts(5000,balance) and F.r8(F.sb2()+sb2.saveVersion)==S.SAVE_FORMAT_VERSION and F.r8(F.sb2()+sb2.followerSlot)==5
  end
  if not F.check("the 6.4 slot loads with island ownership and without a built chalet",
    arrived(island,0) and protected(949999999,false) and F.r8(S.gCurrentRegion)==3) then return end
  F.check("the 6.4 lot is empty and walkable", F.r16(grid(48,33))==0x4001)
  if mode=="chalet-recovery" then
    F.check("Continue after invalidating the paid slot restores the previous generation at the empty lot",
      at(48,34) and F.r32(S.gSaveCounter)==8 and protected(funds,false))
    F.check("the door tile is still walkable after recovery", waterStep("Up") and at(48,33))
    F.shot("recovered-empty")
    return
  end

  local team = identities()
  flag(0x1D0,false)
  B.put(5000,funds)
  clock(10)
  if not F.check("walks to the empty lot from the real berth with the existing follower",travel(48,34)
    and follower.visibleCount()==1 and identities()==team) then return end
  F.face("Up")
  if not at(48,34) then travel(48,34) end
  F.shot("empty-lot-day")
  local empty = {}
  for y = 0,79 do empty[y] = bytes(grid(0,y),92*2) end
  local original = F.r32(S.gSaveCounter)
  if not F.check("Save/Continue before construction preserves the empty lot and funds",
    B.saveContinue() and arrived(island,0) and at(48,34)
    and F.r32(S.gSaveCounter)==original+1 and protected(funds,false)) then return end
  if not F.check("walks back to the sailor and takes the original ferry to Lilycove",
    travel(45,68) and visitHarbor()) then return end
  local bank = function()return F.sb2()+sb2.bankAccount end
  for _, rejection in ipairs({{0,"closed account"},{1,"invalid account"},{0x80000000 | (price-1),"one unit short"}}) do
    F.w32(bank(),rejection[1])
    F.check(rejection[2].." is refused by the clerk",
      buyChalet() and not yesNo() and B.await(B.unlocked,"A")
      and flag(0xDD8) and not flag(0xDD9) and F.money()==5000 and B.word()==rejection[1])
  end
  B.put(5000,funds)
  if not F.check("the harbor offers the chalet separately and the quote shows price and bank balance",
    buyChalet()) then return end
  F.idle(240)
  F.shot("price-and-balance")
  if not F.check("the confirmation uses the bank's full decimal values", confirmPrompt()
    and terms(S.gStringVar1,"50000000") and terms(S.gStringVar2,tostring(funds))) then return end
  F.shot("confirmation")
  B.tap("B")
  F.check("cancelling the purchase keeps the property and wallet intact", B.await(B.unlocked) and protected(funds,false))

  if not F.check("the quote may be opened again", buyChalet() and confirmPrompt()) then return end
  B.put(5000,price-1)
  F.check("the confirmation revalidates the bank before building", B.choose(0) and B.await(B.unlocked,"A")
    and protected(price-1,false))
  B.put(5000,funds)

  if not F.check("confirming the purchase charges the exact price and builds without boarding",
    buyChalet() and confirmPrompt() and B.choose(0) and B.await(B.unlocked,"A")
    and arrived(port,harbor) and at(8,11) and protected(funds-price,true)
    and F.r32(S.gSaveCounter)==original+1) then return end
  F.face("Up")
  F.check("the purchased chalet row disappears and the private ferry remains",
    B.await(ferryMenu,"A",1200) and bytes(S.sLilycoveSSTidalSelections,3)==string.char(0,7,6)
    and B.await(B.unlocked,"B") and protected(funds-price,true))
  if not F.check("the separate ferry trip still lands at the original dock",visitDock()) then return end

  local changes, inside = 0, true
  for y = 0,79 do
    for x = 0,91 do
      local old = string.unpack("<I2",empty[y],2*x+1)
      local new = F.r16(grid(x,y))
      if old ~= new then
        changes = changes+1
        local expectedCollision = (x==48 and y==33) and 0 or 0xC00
        inside = inside and x>=42 and x<=54 and y>=26 and y<=33
          and new & 0xC00==expectedCollision and old >> 12==new >> 12
      end
    end
  end
  F.check("map loads the colliding facade immediately and changes only the lot",inside and changes==54,tostring(changes))
  clock(10); F.idle(360)
  if not F.check("walks up the original stairs and path to the single front door",travel(48,34)
    and follower.visibleCount()==1 and identities()==team) then return end
  F.shot("chalet-day")
  F.check("only the front door tile is walkable across the facade",
    at(48,34) and F.r16(grid(48,33)) & 0xC00==0 and F.r16(grid(47,33)) & 0xC00==0xC00)
  local dayPalette = bytes(S.gPlttBufferFaded+6*32,32)
  clock(21); F.idle(360)
  F.check("the facade's palette darkens at night", F.r8(S.gTimeOfDay)==3 and bytes(S.gPlttBufferFaded+6*32,32)~=dayPalette)
  F.shot("chalet-night")
  F.check("Continue retains the facade, walkable doorway, both properties and balance",
    B.saveContinue() and at(48,34) and arrived(island,0) and identities()==team
    and F.r32(S.gSaveCounter)==original+2 and protected(funds-price,true)
    and F.r16(grid(48,33)) & 0xC00==0)
  F.check("the ferry still returns and boards for free after building", travel(45,68) and visitHarbor()
    and visitDock() and protected(funds-price,true) and identities()==team)
end

local function phase7Arrival()
  local function base()
    return bytes(F.sb1()+0x1E9C,160)..bytes(F.sb1()+0x2B1C,176)
  end
  local before = base()
  if not F.check("the 6.9 generation opens with both deeds, the decorated base and both balances",
    arrived(island,1) and at(2,8) and F.r32(S.gSaveCounter)==16
      and F.money()==5001 and B.word()==0x80000000|799999998
      and flag(0xDD8) and flag(0xDD9) and F.r8(F.sb1()+0x1E9C+18)==1) then return end
  if not F.check("the domestic bank initializes the legacy interest day without retroactive credit",
    B.openBank(false) and B.await(B.bank,"A") and B.word()==0x80000000|799999998
      and F.r32(F.sb2()+S.SaveBlock2.bankInterestDay)==F.r32(F.sb2()+0xA4)+1
      and B.leaveBank(false)) then return end
  if not F.check("the saved hideout draws its original solid desk and keeps its decoration inventory",
    B.warp(25,0,1,3) and base()==before
      and F.r16(grid(1,5))&0xFFF==0xE87) then
    F.L(string.format("Desk entry: %04x",F.r16(grid(1,5))))
    F.shot("base-entry-failed"); return
  end
  F.shot("decorated-secret-base")
  if not F.check("the normal ferry reaches the island and the original door admits the owner",
    B.warp(port,harbor,8,11) and visitDock() and travel(48,34)
      and (function() F.press("Up",18); return B.await(function()return arrived(island,1)end,nil,1200) end)()
      and base()==before) then return end
  if not F.route({{6,8},{2,8}},"legacy-PC") then return end
  -- Keep the subsequent interest and reward checks away from the bank cap.
  B.put(5001,1000)
  F.check("saves the upgraded own file with its base, deeds and test balance",
    B.saveContinue() and base()==before and B.amounts(5001,1000) and flag(0xDD8) and flag(0xDD9))
end

F.run(function()
  local mode = os.getenv("PW_ISLAND_CASE") or ""
  if F.check("boots the disposable own save through Continue",F.boot(nil,true)) then
    if mode=="phase7-arrival" then
      phase7Arrival()
    elseif mode=="phase6-residential" or mode=="phase6-recovery" then
      require("phase6_residential")(F,S,B,{
        arrived=arrived, bytes=bytes, flag=flag, terms=terms, confirmPrompt=confirmPrompt,
        travel=travel, visitDock=visitDock, visitHarbor=visitHarbor,
      },mode=="phase6-recovery")
    elseif mode=="secret-base-coexistence" then
      local function data()
        -- Original SecretBase slot, bedroom decorations and inventories. SavePatch verifies the ABI.
        return bytes(F.sb1()+0x1E9C,160)..bytes(F.sb1()+0x2B1C,176)
          ..bytes(F.r32(S.gPokemonStoragePtr),34144)
      end
      local function companion()
        local slot = F.r8(F.sb2()+S.SaveBlock2.followerSlot)
        return slot>0 and bytes(S.gParties+(slot-1)*S.Pokemon.size,8)
      end
      local starting, selected = data(), companion()
      local function retained()
        return flag(0xDD8) and flag(0xDD9) and B.amounts(5001,899999998)
          and data()==starting and companion()==selected
      end
      if F.check("a saved decorated red cave loads alongside the occupied chalet",arrived(25,0)
        and F.r8(F.sb1()+0x1E9C+18)==1 and retained())
        and F.check("takes the residential ferry with the secret base intact",
          B.warp(port,harbor,8,11) and visitDock() and retained())
        and F.check("walks to the chalet with the same follower",travel(48,34)
          and follower.visibleCount()==1 and retained()) then
        F.press("Up",18)
        if F.check("enters the chalet while keeping the secret base and furniture",
          B.await(function()return arrived(island,1)end,nil,1200) and at(6,9) and retained()) then
          F.shot("chalet_with_decorated_base")
          F.press("Down",18)
          F.check("leaves the chalet and returns by ferry without touching the secret base",
            B.await(function()return arrived(island,0)end,nil,1200) and at(48,34)
            and travel(45,68) and visitHarbor() and retained())
        end
      end
    elseif mode=="after-chalet-services" then
      local function partyRecords()
        local records = {}
        for i=0,5 do
          local mon = S.gParties+i*S.Pokemon.size
          local personality = F.r32(mon)
          local key = personality ~ F.r32(mon+4)
          local growth = F.r8(S.sSubstructOffsets+personality%24)*3
          local sum, record = 0, {bytes(mon,28),bytes(mon+30,2),bytes(mon+80,20)}
          for j=0,11 do
            local word = F.r32(mon+32+j*4) ~ key
            sum = (sum + (word & 65535) + (word >> 16)) & 65535
            -- Walking may increase friendship. Its checksum must still be valid.
            if j==growth+2 then word = word & 0xFFFF00FF end
            record[#record+1] = string.pack("<I4",word)
          end
          if sum~=F.r16(mon+28) then return nil end
          records[#records+1]=table.concat(record)
        end
        return table.concat(records)
      end
      local party = partyRecords()
      local function retained()
        return flag(0xDD8) and flag(0xDD9) and B.amounts(5001,899999998)
          and party~=nil and partyRecords()==party
      end
      if F.check("loads the chalet after using both domestic services",arrived(island,1) and at(2,8) and retained())
        and F.check("leaves through the original chalet door",F.leg(6,8)
          and (function() F.press("Down",35); return B.await(function()return arrived(island,0)end,nil,1200) end)()
          and at(48,34)) then
        if F.check("walks to the island dock after using the domestic services",travel(45,68))
          and F.check("returns to the mainland on the original ferry",visitHarbor()) then
          F.face("Up")
          if F.check("opens the harbor destinations on returning",B.await(ferryMenu,"A",1200)) then
            local privateRow
            for row=0,F.r8(S.sMenu+S.Menu.maxCursorPos) do
              if F.r8(S.sLilycoveSSTidalSelections+row)==7 then privateRow=row; break end
            end
            F.idle(25)
            F.shot("harbor-destinations")
            if F.check("selecting the private ferry opens a confirmation",
              privateRow~=nil and B.choose(privateRow) and confirmPrompt(), "row=" .. tostring(privateRow)) then
              F.check("boards again and reaches the free ferry landing",
                B.choose(0) and B.await(function()return arrived(island,0)end,"A",2200) and at(45,68),
                F.grp() .. "/" .. F.mapn())
              F.check("ferry round trip keeps party data, ownership and both balances",retained())
            end
          end
        end
      end
    elseif mode=="original-ferry" then
      originalFerry()
    elseif mode:match("^chalet") then
      chalet(mode)
    else
      explore()
    end
  end
  F.finish()
end)
