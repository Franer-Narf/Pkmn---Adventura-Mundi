local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "AdventuraKantoCapacity")
local caughtNational = {252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 862, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 281, 282, 475, 283, 284, 285, 286, 287, 288, 289, 63, 64, 65, 290, 291, 292, 293, 294, 295, 296, 297, 118, 119, 129, 130, 298, 183, 184, 74, 75, 76, 299, 476, 300, 301, 41, 42, 169, 72, 73, 302, 303, 304, 305, 306, 66, 67, 68, 307, 308, 309, 310, 311, 312, 81, 82, 462, 100, 101, 313, 314, 43, 44, 45, 182, 84, 85, 406, 315, 407, 316, 317, 318, 319, 320, 321, 322}
local function flag(id)
  local a=F.sb1()+S.SaveBlock1.flags+id//8
  F.w8(a,F.r8(a)|(1<<(id%8)))
end
local function caught(n)
  local base=F.sb1()+S.SaveBlock1.dexCaught
  local seen=F.sb1()+S.SaveBlock1.dexSeen
  for i=1,n do
    local bit=caughtNational[i]-1
    local byte=bit//8
    local mask=1<<(bit%8)
    F.w8(base+byte,F.r8(base+byte)|mask)
    F.w8(seen+byte,F.r8(seen+byte)|mask)
  end
end
local function bytes(addr,n)
  local t={}
  for i=0,n-1 do t[#t+1]=string.char(F.r8(addr+i)) end
  return table.concat(t)
end
local function rekey(addr,newPid)
  local oldPid=F.r32(addr)
  local ot=F.r32(addr+4)
  local oldKey=oldPid~ot
  local newKey=newPid~ot
  for i=0,11 do
    local plain=F.r32(addr+32+i*4)~oldKey
    F.w32(addr+32+i*4,plain~newKey)
  end
  F.w32(addr,newPid)
end
local function censusUnique()
  local seen,n={},0
  local function add(addr)
    if (F.r8(addr+19)&2)==0 then return true end
    local pid=F.r32(addr)
    if seen[pid] then return false end
    seen[pid]=true;n=n+1
    return true
  end
  for i=0,5 do if not add(S.gParties+i*100) then return false,n end end
  local storage=F.r32(S.gPokemonStoragePtr)
  for i=0,419 do if not add(storage+4+i*80) then return false,n end end
  return true,n
end
local function drain()
  for _=1,80 do
    F.press("B",2);F.idle(25)
    if F.ensureFree() then return true end
  end
  return false
end
local function menuYes()
  for _=1,65 do
    for i=0,S.Task.count-1 do
      local a=S.gTasks+i*S.Task.stride
      local fn=F.r32(a+S.Task.func)&0xFFFFFFFE
      if F.r8(a+S.Task.isActive)~=0 and
         (fn==S.Task_HandleYesNoInput or fn==S.Task_HandleMultichoiceInput or fn==S.Task_CallYesOrNoCallback) then
        for _=1,8 do
          if F.mcur()==0 then F.press("A",2);F.idle(45);return true end
          F.press("Up",2);F.idle(12)
        end
      end
    end
    F.press("A",2);F.idle(25)
  end
  return false
end
local function givePartyMon()
  F.dbg();F.idle(50);F.sel(2);F.idle(50)
  for _=1,9 do F.press("Down",3);F.idle(16) end
  F.press("A",3);F.idle(180)
  return drain() and F.r8(S.gPartiesCount)==1
end
local function gate(x,tag,eg,em)
  if not F.route({{16,4},{x,4},{x,3}},tag.."_gate") then return false end
  F.face("Up");F.press("A",3);F.idle(60)
  if not menuYes() then F.shot(tag.."_menu");return false end
  for _=1,90 do
    F.press("A",2);F.idle(24)
    if F.grp()==eg and F.mapn()==em then return true end
  end
  F.shot(tag.."_failed")
  return false
end
local function cancelChoice()
  for _=1,55 do F.press("B",2);F.idle(30) end
  return F.ensureFree()
end
local function oakScene()
  return F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)
end
F.run(function()
  F.check("own new game starts in Hoenn",F.boot(25,true))
  F.idle(1100)
  flag(0xDCF);flag(0xDD6);flag(0xA4A);caught(107)
  F.check("controlled Hoenn party",givePartyMon())
  local original=bytes(S.gParties,100)
  local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
  F.check("hub fixture prepared",F.warpTo(1,0,0,0,0,0,0,0,0,100,0,"hub_oak"))
  F.check("real gate reaches Pallet",gate(11,"kanto",37,0))
  F.idle(200);drain()
  local x,y=F.pos();F.L("Pallet pos="..x..","..y)
  F.check("approach Oak route trigger",F.leg(12,2))
  F.step("Up");F.idle(100)
  for _=1,130 do
    if F.grp()==38 and F.mapn()==3 then break end
    F.press("A",2);F.idle(35)
  end
  F.check("Oak escorts Hoenn visitor to lab",F.grp()==38 and F.mapn()==3,
    "map="..F.grp().."/"..F.mapn())
  local ox,oy=F.pos();F.L("Oak lab entry pos="..ox..","..oy.." lock="..F.r8(S.sLockFieldControls))
  F.step("Up");F.idle(120)
  for _=1,300 do
    if F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==2 then break end
    F.press("B",2);F.idle(45)
  end
  local ox2,oy2=F.pos();F.L("Oak scene end pos="..ox2..","..oy2.." lock="..F.r8(S.sLockFieldControls))
  for _,o in ipairs(F.objdump()) do F.L("OBJ "..o.i.." at "..o.x..","..o.y) end
  F.shot("oak_scene_end")
  F.check("Oak opens genuine Kanto starter choice",
    F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==2,
    "scene="..F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2))
  F.check("original Hoenn mon remains",bytes(S.gParties,100)==original)
  F.check("global PC remains unchanged",bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes)
  F.check("approach Bulbasaur ball",F.leg(7,4))
  F.face("Right");F.press("A",2);F.idle(80)
  F.L("before Oak cancel count="..F.r8(S.gPartiesCount).." cursor="..F.mcur())
  F.shot("before_cancel")
  F.check("cancel starter choice",cancelChoice())
  F.L("after Oak cancel count="..F.r8(S.gPartiesCount).." cursor="..F.mcur())
  F.shot("after_cancel")
  drain()
  F.check("cancellation keeps gift available",
    F.r8(S.gPartiesCount)==1 and oakScene()==2 and bytes(S.gParties,100)==original)
  local base=F.r32(S.gPokemonStoragePtr)
  local template=bytes(S.gParties,100)
  local seed=F.r32(S.gParties)%24
  for slot=1,5 do
    for i=0,99 do F.w8(S.gParties+slot*100+i,template:byte(i+1)) end
    rekey(S.gParties+slot*100,seed+(slot+100)*24)
  end
  F.w8(S.gPartiesCount,6)
  local boxTemplate=template:sub(1,80)
  for slot=0,419 do
    for i=0,79 do F.w8(base+4+slot*80+i,boxTemplate:byte(i+1)) end
    rekey(base+4+slot*80,seed+(slot+106)*24)
  end
  local fullParty=bytes(S.gParties,600)
  local fullBoxes=bytes(base,34144)
  local uniqueFull,countFull=censusUnique()
  F.check("fixture has six distinct party mons and full PC",F.r8(S.gPartiesCount)==6 and uniqueFull and countFull==426)
  F.face("Right");F.press("A",2);F.idle(80)
  F.check("confirm with party and PC full",menuYes())
  drain()
  F.check("full storage refuses gift without data loss",
    F.r8(S.gPartiesCount)==6 and bytes(S.gParties,600)==fullParty and
    bytes(base,34144)==fullBoxes and oakScene()==2)
  for i=0,79 do F.w8(base+4+419*80+i,0) end
  local oneSpace=bytes(base,34144)
  F.face("Right");F.press("A",2);F.idle(80)
  F.check("retry gift after one box opens",menuYes())
  for _=1,60 do
    if oakScene()==3 then break end
    F.press("B",2);F.idle(35)
  end
  for _=1,100 do
    if oakScene()==3 then break end
    F.press("B",2);F.idle(35)
  end
  F.check("Oak starter goes to PC, party unchanged",
    oakScene()==3 and F.r8(S.gPartiesCount)==6 and bytes(S.gParties,600)==fullParty and
    bytes(base+4+419*80,80)~=string.rep(string.char(0),80))
  local uniqueAfter,countAfter=censusUnique()
  F.check("gift adds exactly one distinct Pokemon",uniqueAfter and countAfter==426)
  F.check("one box only changed",
    bytes(base,4+419*80)==oneSpace:sub(1,4+419*80))
  local giftBoxes=bytes(base,34144)
  local pids={}
  for i=0,5 do pids[#pids+1]=F.r32(S.gParties+i*100) end
  drain()
  F.press("Start",2);F.idle(60)
  F.check("full-party gift save available",F.selectStartIcon(7))
  for _=1,8 do F.press("A",2);F.idle(90) end
  F.idle(300)
  client.reboot_core();F.idle(240)
  F.check("Continue returns to regional laboratory",F.boot(38,true) and F.grp()==38 and F.mapn()==3)
  local persisted=true
  for i=0,5 do persisted=persisted and F.r32(S.gParties+i*100)==pids[i+1] end
  local uniquePersisted,countPersisted=censusUnique()
  F.check("boxed gift and unique census persist",
    persisted and F.r8(S.gPartiesCount)==6 and uniquePersisted and countPersisted==426 and
    bytes(F.r32(S.gPokemonStoragePtr),34144)==giftBoxes and oakScene()==3)
  F.check("approach used gift location",F.leg(7,4))
  F.face("Right");F.press("A",2);F.idle(100);drain()
  local uniqueAgain,countAgain=censusUnique()
  F.check("used starter gift cannot duplicate",
    oakScene()==3 and uniqueAgain and countAgain==426 and
    bytes(F.r32(S.gPokemonStoragePtr),34144)==giftBoxes)
  F.finish()
end)
