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
  if not F.check("post-League regular board has only Slateport, Frontier and Exit",
    menu and F.r8(S.sMenu+S.Menu.maxCursorPos)==2,
    string.format("menu=%s last row=%d result=%d pos=(%d,%d)",tostring(menu),
      F.r8(S.sMenu+S.Menu.maxCursorPos),F.r16(S.gSpecialVar_Result),F.pos())) then return end
  B.tap("B")
  F.check("cancel closes the unchanged board", B.await(B.unlocked,"A") and arrived(port,harbor))

  F.check("prepares the existing Eon Ticket",give(728))
  flag(0x99B,true) -- FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
  flag(0x1AE,true) -- repeat visit menu; no story presentation required
  F.face("Up")
  if not F.check("the existing Eon Ticket adds Southern Island to that same board",
    B.await(ferryMenu,"A",1800) and F.r8(S.sMenu+S.Menu.maxCursorPos)==3) then return end
  if not F.check("original ferry sails to Southern Island with the authentic script",
    B.choose(2) and B.await(function()return arrived(26,9)end,"A",2200) and at(13,22)) then return end
  F.face("Down")
  B.tap("A")
  F.check("original sailor offers the return", B.await(yesNo,"A"))
  F.idle(8)
  F.check("event-island return still uses Lilycove's original berth",
    B.choose(0) and B.await(function() return arrived(port,harbor) end,"A",2200) and at(8,11))
end

local function explore()
  if not F.check("the 6.2 save loads in Oldale with its real wallet and open bank", arrived(2,2)
    and B.amounts(5000,0) and F.r8(F.sb2()+S.SaveBlock2.saveVersion)==16) then return end
  F.check("original follower is chosen in slot 5",F.r8(F.sb2()+S.SaveBlock2.followerSlot)==5)
  F.check("fixture has Lapras, Mach Bike and Old Rod", giveLapras() and give(707) and give(709))
  flag(0x953,true)  -- Hoenn Surf permission in an otherwise local save.
  flag(0xDD6,false)
  flag(0xA4A,false)
  local function voyage() return F.sb1()+S.SaveBlock1.vars+0xFA*2 end
  F.w16(voyage(),2) -- A stale event voyage from Olivine must be ignored, not consumed.
  F.w8(F.sb2()+S.SaveBlock2.currentRegion,3)
  B.put(7123,543210987)
  clock(10)
  local team=bytes(S.gParties,6*S.Pokemon.size)
  local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
  local region=bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)
  local function protected()
    return bytes(S.gParties,6*S.Pokemon.size)==team and bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes
      and bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)==region
      and F.r8(F.sb2()+S.SaveBlock2.followerSlot)==5 and B.amounts(7123,543210987)
      and F.r8(S.gCurrentRegion)==3 and F.r8(F.sb2()+S.SaveBlock2.currentRegion)==3
      and F.r16(voyage())==2 and not flag(0xDD6) and not flag(0xA4A) and flag(0x953)
  end

  F.check("starts from the continental Hoenn harbor",B.warp(port,harbor,8,11))
  local heal=bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)
  if not F.check("instrumented arrival on the new Hoenn dock, layout 1045",B.warp(island,0,19,26)
    and at(19,26) and F.r16(S.gMapHeader+S.MapHeader.mapLayoutId)==1045
    and F.r16(S.gMapHeader+S.MapHeader.regionMapSectionId)==267 and F.r8(S.gCurrentRegion)==3) then return end
  F.shot("day_dock")
  reportResources("day dock")
  local firstWater = bytes(0x06000000+432*32,30*32)
  F.idle(17)
  F.check("original sea animations change the loaded BG tile data",
    bytes(0x06000000+432*32,30*32)~=firstWater)
  F.check("walks to beach and grass from the dock",F.route({{19,23},{19,17},{20,16},{20,13}},"meadow"))
  F.check("chosen companion follows on real movements",follower.visibleCount()==1 and follower.turnToFollower())
  local line, nick = follower.talk()
  F.check("A talks to the chosen Pikachu with controls restored",line and nick:upper()=="PIKACHU" and B.unlocked(),tostring(nick))
  F.check("walks into the clear northern residential site",F.route({{20,9}},"site"))
  F.shot("day_meadow")
  local dayPalette=bytes(S.gPlttBufferFaded,192)
  clock(21); F.idle(360)
  F.check("night changes outdoor palette and preserves the map weather",
    F.r8(S.gTimeOfDay)==3 and bytes(S.gPlttBufferFaded,192)~=dayPalette and F.r8(F.sb1()+0x2E)==F.r8(S.gWeather+0x210))
  local nightPalette = bytes(S.gPlttBufferFaded,192)
  F.shot("night_meadow")
  reportResources("night meadow")
  clock(30);F.idle(360)
  F.check("night returns to natural daylight",bytes(S.gPlttBufferFaded,192)~=nightPalette and F.r8(S.gTimeOfDay)==1)
  F.check("west rock garden is reachable",F.route({{20,16},{11,16},{11,13}},"rocks"))
  F.face("Left"); B.tap("Left",45)
  F.check("a rock blocks the adjacent boulder tile",at(11,13))
  F.shot("rock_garden")

  F.check("mounts the original bicycle and hides the follower", (function()
    F.w16(F.sb1()+S.SaveBlock1.registeredItem,707)
    B.tap("Select",65)
    return F.r8(S.gPlayerAvatar)&6~=0 and follower.visibleCount()==0
  end)())
  F.check("the bicycle actually crosses the rock garden path",waterStep("Down"))
  B.tap("Select",65)
  F.step("Down"); F.idle(40)
  F.check("dismount restores the same visible choice",follower.visibleCount()==1 and F.r8(F.sb2()+S.SaveBlock2.followerSlot)==5)

  if not F.check("reaches the east beach with its sandy shoreline",
    F.route({{11,21},{18,21},{18,23},{32,23}},"east_beach")) then return end
  F.shot("day_beach")
  F.face("Right")
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,709)
  B.tap("Select",20)
  F.check("original fishing starts on the beach",B.await(function()return F.taskLive(S.Task_Fishing)end))
  F.check("fishing clears without encounters",B.await(B.unlocked,"A",1800) and arrived(island,0))
  F.face("Right")
  B.tap("A")
  if not F.check("Surf mounts across the beach edge with Lapras",B.await(function()return surf() and B.unlocked()end,"A",1000)) then return end
  F.check("surfing hides the selected land companion", follower.visibleCount()==0)
  reportResources("water")
  F.shot("day_surf")
  F.check("takes the open channel around the beach rock",waterStep("Right") and waterStep("Up"))
  for _ = 1, 12 do if not waterStep("Right") then break end end
  F.check("water collar blocks the player inside the map",at(38,22) and arrived(island,0) and surf(),
    string.format("at (%d,%d)",F.pos()))
  for _ = 1, 12 do if not surf() or not waterStep("Left") then break end end
  F.check("returns to sand with an ordinary Surf dismount",not surf() and at(33,22))
  F.step("Left");F.idle(50)
  F.check("Surf dismount restores one companion",follower.visibleCount()==1)

  if not F.check("walks back to the dock without an automatic warp",F.route({{32,23},{19,23},{19,26}},"dock_return")) then return end
  F.check("instrumental arrival is saved and continues on the dock",B.saveContinue() and arrived(island,0) and at(19,26))
  F.check("Continue preserves team, bank, regional progress and original respawn",protected()
    and bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)==heal)
  F.face("Down")
  if not F.check("return sailor prompts before boarding",B.await(yesNo,"A")) then return end
  F.idle(8)
  B.tap("B")
  F.check("canceling the return does not consume any state",B.await(B.unlocked) and at(19,26) and protected())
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

F.run(function()
  if F.check("boots the disposable real 6.2 save",F.boot(nil,true)) then
    if os.getenv("PW_ISLAND_CASE")=="original-ferry" then originalFerry() else explore() end
  end
  F.finish()
end)
