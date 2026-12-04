local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "AdventuraJohtoStarter")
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
F.run(function()
  F.check("own new game starts in Hoenn",F.boot(25,true))
  F.idle(1100)
  flag(0xDCF);flag(0xDD6);flag(0xA4A);caught(107)
  F.check("controlled Hoenn party",givePartyMon())
  local original=bytes(S.gParties,100)
  local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
  F.check("hub fixture prepared",F.warpTo(1,0,0,0,0,0,0,0,0,100,0,"hub_elm"))
  F.check("real gate reaches New Bark",gate(16,"johto",75,0))
  F.idle(200);drain()
  local x,y=F.pos();F.L("New Bark pos="..x..","..y)
  F.check("approach Elm lab",F.leg(10,10))
  F.step("Up");F.idle(180)
  F.check("entered Elm lab",F.grp()==76 and F.mapn()==0,"map="..F.grp().."/"..F.mapn())
  local lx,ly=F.pos();F.L("Elm lab pos="..lx..","..ly)
  F.check("walk to Elm trigger",F.leg(6,8))
  F.step("Up");F.idle(90)
  F.check("Elm offers regional research errand",menuYes())
  for _=1,130 do
    if F.r16(F.sb3()+S.SaveBlock3.regionVars+0x81*2)==1 then break end
    F.press("A",2);F.idle(30)
  end
  F.check("Elm opens genuine starter choice",
    F.r16(F.sb3()+S.SaveBlock3.regionVars+0x81*2)==1,
    "labstate="..F.r16(F.sb3()+S.SaveBlock3.regionVars+0x81*2))
  F.check("original Hoenn mon remains",bytes(S.gParties,100)==original)
  F.check("global PC remains unchanged",bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes)
  F.check("approach Chikorita ball",F.leg(7,4))
  F.face("Right");F.press("A",2);F.idle(80)
  F.check("Chikorita choice confirmed in Elm lab",menuYes())
  for _=1,50 do
    if F.r8(S.gPartiesCount)==2 then break end
    F.press("A",2);F.idle(35)
  end
  F.check("Elm adds starter without replacing Hoenn mon",
    F.r8(S.gPartiesCount)==2 and bytes(S.gParties,100)==original,
    "count="..F.r8(S.gPartiesCount))
  F.finish()
end)
