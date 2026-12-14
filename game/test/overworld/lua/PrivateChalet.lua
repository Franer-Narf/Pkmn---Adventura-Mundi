-- Start from the player's actual 6.5 saves. Test doors with field input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateChalet")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)
local mode = os.getenv("PW_CHALET_CASE") or "tour"
local outside, ground, upstairs = 0,1,2

local function bytes(addr,n)
  local out = {}
  for i = 0,n-1 do out[#out+1] = string.char(F.r8(addr+i)) end
  return table.concat(out)
end

local function at(map,x,y)
  local px,py = F.pos()
  return B.unlocked() and F.grp()==101 and F.mapn()==map and px==x and py==y
end

local function face()
  local player = S.gObjectEvents + F.r8(S.gPlayerAvatar+5) * S.ObjectEvent.stride
  return F.r8(player+S.ObjectEvent.facing) & 15
end

local function flag(id)
  return F.r8(F.sb1()+S.SaveBlock1.flags+id//8) & (1 << id%8) ~= 0
end

local function identity()
  local data={}
  for i=0,5 do data[#data+1]=bytes(S.gParties+i*S.Pokemon.size,8) end
  return table.concat(data)
end

local function followers()
  local n = 0
  for i=0,15 do
    local obj = S.gObjectEvents + i*S.ObjectEvent.stride
    if F.r8(obj) & 1 ~= 0 and F.r8(obj+S.ObjectEvent.localId)==0xFE then n=n+1 end
  end
  return n
end

local function waypoint(points)
  for _, point in ipairs(points) do
    if not F.leg(point[1],point[2]) then return false end
  end
  return true
end

local function useDoor(dir,map,x,y,orientation)
  F.press(dir,18)
  return B.await(function()return at(map,x,y)end,nil,1200) and face()==orientation
end

local function useAnimatedDoor(from,to,label)
  F.shot(label.."-closed")
  local openingFrames, closingFrames = 0, 0
  for i=1,1200 do
    joypad.set({Up = i <= 18})
    emu.frameadvance()
    if F.grp()==101 and F.taskLive(S.Task_AnimateDoor) then
      if F.mapn()==from then
        openingFrames = openingFrames+1
        if openingFrames==10 then F.shot(label.."-opening") end
      elseif F.mapn()==to then
        closingFrames = closingFrames+1
        if closingFrames==4 then F.shot(label.."-closing") end
      end
    end
    if i>18 and at(to,10,2) then
      return face()==1 and openingFrames>=10 and closingFrames>=4
    end
  end
  return false
end

local function roomMatchesLayout()
  local layout = F.r32(S.gMapHeader+S.MapHeader.mapLayout)
  local base = F.r32(layout+S.MapLayout.map)
  local grid = F.r32(S.gBackupMapLayout+S.BackupMapLayout.map)
  local stride = F.r32(S.gBackupMapLayout+S.BackupMapLayout.width)
  for y=0,9 do
    local start = grid+2*((y+7)*stride+7)
    if bytes(start,26)~=bytes(base+26*y,26) then return false end
  end
  return true
end

local function clock()
  local t=S.gLocalTime
  return F.r16(t)*86400+F.r8(t+2)*3600+F.r8(t+3)*60+F.r8(t+4)
end

local function protected()
  local block = F.sb2()
  return B.amounts(5000,899999999) and flag(0xDD8) and flag(0xDD9) and not flag(0xDD6)
    and F.r8(block+S.SaveBlock2.saveVersion)==16 and F.r32(block+0xF2C)==0x444E4D41
    and F.r8(block+S.SaveBlock2.followerSlot)==5 and F.r8(S.gCurrentRegion)==3
end

local function tour()
  if not F.check("the acquired chalet's original 6.5 save loads at the exterior approach",
      at(outside,48,34) and protected() and F.r32(S.gSaveCounter)==9) then return end
  F.shot("exterior-approach")
  local party = identity()
  local storage = bytes(F.r32(S.gPokemonStoragePtr),34144)
  local heal = bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)
  local teams = bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)
  local function recordsIntact()
    return protected() and identity()==party and bytes(F.r32(S.gPokemonStoragePtr),34144)==storage
      and bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)==heal
      and bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)==teams
  end

  if not F.check("walking into the owned exterior door lands one tile wide on 1F, north-facing",
    useDoor("Up",ground,6,9,2)) then F.shot("entrance-failed"); return end
  F.shot("south-threshold")
  F.check("the clock keeps advancing in the interior", clock() < (function()F.idle(240); return clock()end)())
  if not F.check("the entire PC aisle can be walked with the selected follower",
    waypoint({{6,8},{1,8},{1,6},{1,8},{2,8}})
    and followers()==1 and follower.visibleCount()==1 and recordsIntact()) then return end
  F.face("Up")
  F.shot("pc-approach")
  F.press("Up",16);F.idle(12)
  F.check("the PC desk is solid and touching or pressing A does not activate a service",
    at(ground,2,8) and (function()B.tap("A"); return at(ground,2,8)end)())
  if not F.check("the central corridor is open to the rear door",
    waypoint({{6,8},{6,5}})) then return end
  follower.resources("chalet ground floor")
  F.shot("ground-room")
  if not F.check("the rear door is reachable and stays closed",
    F.leg(6,2)) then return end
  F.press("Up",18);F.idle(20)
  F.check("walking into the rear door cannot leave the room",at(ground,6,2) and face()==2)
  F.shot("closed-garden-door")
  if not F.check("Save/Continue on 1F preserves position, ownership, wallet, bank and global data",
    B.saveContinue() and at(ground,6,2) and F.r32(S.gSaveCounter)==10 and recordsIntact()) then return end
  if not F.check("the northeast door opens and closes, linking 1F to the safe 2F landing facing south",
    F.leg(10,2) and useAnimatedDoor(ground,upstairs,"upstairs-door")) then F.shot("stairs-failed"); return end
  F.shot("upstairs-landing")
  if not F.check("walks to the center of the furnished bedroom with exactly one companion",
    waypoint({{9,3},{6,3},{6,5}}) and followers()==1 and follower.visibleCount()==1) then return end
  follower.resources("chalet upstairs")
  F.shot("upstairs-room")
  if not F.check("walking to the console, bed and wardrobe positions is possible",
    waypoint({{10,5},{6,5},{6,6},{3,6},{1,6},{1,2}})) then return end
  F.press("Up",18);F.idle(16)
  F.check("the wardrobe has solid collision",at(upstairs,1,2))
  if not F.check("Save/Continue on 2F preserves position and all residential and regional data",
    B.saveContinue() and at(upstairs,1,2) and recordsIntact() and F.r32(S.gSaveCounter)==11) then return end
  if not F.check("the upstairs door opens and closes on the return to 1F, facing south",
    F.leg(10,2) and useAnimatedDoor(upstairs,ground,"downstairs-door")) then return end
  F.shot("ground-landing")
  if not F.check("the original south path leads back to the field and the same outdoor approach",
    waypoint({{6,2},{6,8},{6,9}}) and useDoor("Down",outside,48,34,1)) then return end
  F.shot("outside-return")
  F.check("another visit preserves the same follower without doubling sprites",useDoor("Up",ground,6,9,2)
    and waypoint({{6,7},{6,6}}) and followers()==1 and follower.visibleCount()==1 and recordsIntact())
end

F.run(function()
  if F.check("Continue loads the disposable AMND save",F.boot(nil,true)) then
    if mode=="denied" then
      F.check("the legacy island-only save loads without a chalet",at(outside,48,34) and flag(0xDD8) and not flag(0xDD9))
      F.check("stepping onto the empty lot cannot enter the ground floor",
        F.leg(48,33) and at(outside,48,33) and not flag(0xDD9))
    elseif mode=="restore" then
      F.check("Continue skips the damaged 2F slot and restores 1F, both properties and both balances",
        at(ground,6,2) and F.r32(S.gSaveCounter)==10 and protected())
      F.check("the restored 1F player can still enter 2F",
        F.leg(10,2) and useDoor("Up",upstairs,10,2,1))
    elseif mode=="art-legacy" then
      F.check("a saved room from the previous WIP loads the revised graphics with position, funds and ownership intact",
        at(upstairs,1,2) and F.r32(S.gSaveCounter)==11 and protected() and roomMatchesLayout())
      F.check("the revised animated door works on a save transferred from the prior WIP",
        F.leg(10,2) and useAnimatedDoor(upstairs,ground,"legacy-door") and roomMatchesLayout())
    else
      tour()
    end
  end
  F.finish()
end)
