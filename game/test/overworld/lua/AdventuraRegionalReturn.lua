local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraRegionalReturn")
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
local function firstDiff(a,b)
  for i=1,math.min(#a,#b) do if a:byte(i)~=b:byte(i) then return string.format("byte %d: %d -> %d",i-1,a:byte(i),b:byte(i)) end end
  return "identical"
end
local function menuSelect(want)
  for _=1,75 do
    for i=0,S.Task.count-1 do
      local a=S.gTasks+i*S.Task.stride
      local fn=F.r32(a+S.Task.func)&0xFFFFFFFE
      if F.r8(a+S.Task.isActive)~=0 and
         (fn==S.Task_HandleYesNoInput or fn==S.Task_HandleMultichoiceInput or fn==S.Task_CallYesOrNoCallback) then
        for _=1,12 do
          local c=F.mcur()
          if c==want then F.press("A",2);F.idle(45);return true end
          F.press(c>want and "Up" or "Down",2);F.idle(12)
        end
        return false
      end
    end
    F.press("A",2);F.idle(25)
  end
  return false
end
local function hoennGate(arrival)
  if not F.route({{16,4},{21,4},{21,3}},"hoenn_gate") then return false end
  F.face("Up");F.press("A",3);F.idle(60)
  if not menuSelect(arrival) then return false end
  if arrival==2 then F.idle(100);drain();return F.grp()==100 and F.mapn()==0 end
  if not menuSelect(0) then return false end
  for _=1,120 do
    if F.grp()==9 and F.mapn()==9 then F.idle(100);return true end
    F.press("A",2);F.idle(25)
  end
  return false
end
local function passToHub(pass,tag)
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,pass)
  F.press("Select",2);F.idle(90)
  if not menuYes() then F.shot(tag.."_menu");return false end
  for _=1,130 do
    if F.grp()==100 and F.mapn()==0 then F.idle(100);return true end
    F.press("A",2);F.idle(25)
  end
  F.shot(tag.."_failed")
  return false
end
-- 6.1 runs this existing trip with a populated global bank word.
local checkBank = os.getenv("PW_REGIONAL_BANK") == "1"
local bankWord = 0x80000000 | 100000000
local function accountWord() return F.r32(F.sb2() + S.SaveBlock2.bankAccount) end
local function checkBalance(tag)
  if checkBank then F.check(tag .. " retains the global bank balance", accountWord() == bankWord) end
end

local playBank = os.getenv("PW_REGIONAL_BANK_UI") == "1"
local bankPC = playBank and require("bank_pc_lib")(F, S)
local initialCash
local function bankVisit(group, map, x, direction, expectedCash, expectedBank, open)
  local sourceGroup, sourceMap = F.grp(), F.mapn()
  local sx, sy = F.pos()
  local B = bankPC
  if not B.warp(group, map, x, 2) or not B.openBank(false) then return false end
  if open and not (B.await(B.opening) and B.choose(0)) then return false end
  if not (B.await(B.bank) and B.choose(direction) and B.await(B.selecting)) then return false end
  B.tap(open and "Select" or "Up")
  B.tap("A")
  return B.await(B.confirming) and B.choose(0) and B.await(B.bank) and B.amounts(expectedCash, expectedBank)
    and B.leaveBank(false) and B.warp(sourceGroup, sourceMap, sx, sy)
end

F.run(function()
  F.check("own new game starts in Hoenn",F.boot(25,true))
  F.idle(1100)
  if checkBank then
    F.check("a new game starts with the account closed and zero money in the bank", accountWord() == 0)
    F.w32(F.sb2() + S.SaveBlock2.bankAccount, bankWord)
  end
  if playBank then
    initialCash = F.money()
    if not F.check("Hoenn opens and deposits all cash at a real PC before League flags",
      initialCash > 0 and accountWord() == 0 and bankVisit(2, 2, 10, 0, 0, initialCash, true)) then F.finish(); return end
  end
  flag(0xDCF);flag(0xDD6);flag(0xDE3);flag(0xA4A);flag(0x94F);flag(0x95F);caught(107)
  F.check("controlled Hoenn party",givePartyMon())
  local party=bytes(S.gParties,100)
  local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
  local name=bytes(F.sb2()+S.SaveBlock2.playerName,8)
  local gender=F.r8(F.sb2()+S.SaveBlock2.playerGender)
  local _,oldItems=F.keyItemSlot(0xFFFF)
  local seen={}
  for _,id in ipairs(oldItems) do seen[id]=true end
  F.check("hub fixture prepared",F.warpTo(1,0,0,0,0,0,0,0,0,100,0,"hub_return"))
  F.check("first Johto gate",gate(16,"johto_first",75,0))
  checkBalance("Johto")
  local pass
  for _,id in ipairs(select(2,F.keyItemSlot(0xFFFF))) do if not seen[id] then pass=id end end
  F.check("Hub Pass granted by real gate",pass~=nil,"item="..tostring(pass))
  if not pass then F.finish();return end
  F.idle(200);drain()
  if playBank and not F.check("Johto uses the same account and withdraws a unit at its PC",
    bankVisit(77, 0, 11, 1, 1, initialCash - 1)) then F.finish(); return end
  party=bytes(S.gParties,100) -- first crossing may assign the persistent regional identity
  F.check("Johto introduction incomplete",F.r16(F.sb3()+S.SaveBlock3.regionVars+0x81*2)==0)
  F.check("approach Johto visitor home",F.route({{10,13},{20,13},{20,12}},"johto_home"))
  F.step("Up");F.idle(160);drain()
  F.check("Johto visitor home has no family introduction",
    F.grp()==76 and F.mapn()==3 and
    F.r16(F.sb3()+S.SaveBlock3.regionVars+0x80*2)==0 and
    F.r16(F.sb3()+S.SaveBlock3.regionVars+0x81*2)==0 and
    bytes(S.gParties,100)==party)
  F.check("Hub Pass returns from incomplete Johto",passToHub(pass,"johto_to_hub"))
  F.L("first departure assigned regional Pokemon identity: "..firstDiff(party,bytes(S.gParties,100)))
  party=bytes(S.gParties,100)
  F.check("Johto progress not fabricated",F.r16(F.sb3()+S.SaveBlock3.regionVars+0x81*2)==0)
  F.check("second Johto gate still reaches New Bark",gate(16,"johto_retry",75,0))
  F.idle(200);drain()
  F.L("party after Johto retry "..firstDiff(party,bytes(S.gParties,100)))
  F.check("second Johto entry retains identity, party and PC",
    bytes(S.gParties,100)==party and bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes and
    bytes(F.sb2()+S.SaveBlock2.playerName,8)==name and F.r8(F.sb2()+S.SaveBlock2.playerGender)==gender,
    "party="..tostring(bytes(S.gParties,100)==party).." PC="..tostring(bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes).." name="..tostring(bytes(F.sb2()+S.SaveBlock2.playerName,8)==name).." gender="..tostring(F.r8(F.sb2()+S.SaveBlock2.playerGender)==gender))
  F.L("party before second pass "..firstDiff(party,bytes(S.gParties,100)))
  F.check("Hub Pass returns again",passToHub(pass,"johto_to_hub_2"))
  F.L("party after second pass "..firstDiff(party,bytes(S.gParties,100)))
  F.check("first Kanto gate",gate(11,"kanto_first",37,0))
  checkBalance("Kanto")
  F.idle(200);drain()
  if playBank and not F.check("Kanto deposits that unit back into the same account at its PC",
    bankVisit(39, 4, 11, 0, 0, initialCash)) then F.finish(); return end
  F.check("Kanto introduction incomplete",F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==0)
  F.check("approach Kanto visitor home",F.leg(6,8))
  F.step("Up");F.idle(160);drain()
  F.check("Kanto visitor home has no family introduction",
    F.grp()==38 and F.mapn()==0 and
    F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==0 and
    bytes(S.gParties,100)==party)
  F.check("Hub Pass returns from incomplete Kanto",passToHub(pass,"kanto_to_hub"))
  F.check("second Kanto gate still reaches Pallet",gate(11,"kanto_retry",37,0))
  F.idle(200);drain()
  F.L("party after Kanto retry "..firstDiff(party,bytes(S.gParties,100)))
  F.check("second Kanto entry retains identity, party and PC",
    bytes(S.gParties,100)==party and bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes and
    bytes(F.sb2()+S.SaveBlock2.playerName,8)==name and F.r8(F.sb2()+S.SaveBlock2.playerGender)==gender,
    "party="..tostring(bytes(S.gParties,100)==party).." PC="..tostring(bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes).." name="..tostring(bytes(F.sb2()+S.SaveBlock2.playerName,8)==name).." gender="..tostring(F.r8(F.sb2()+S.SaveBlock2.playerGender)==gender))
  F.check("Oak route approach",F.leg(12,2))
  F.step("Up");F.idle(100)
  for _=1,130 do
    if F.grp()==38 and F.mapn()==3 then break end
    F.press("A",2);F.idle(35)
  end
  F.check("Oak escorts visitor",F.grp()==38 and F.mapn()==3)
  F.step("Up");F.idle(120)
  for _=1,300 do
    if F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==2 then break end
    F.press("B",2);F.idle(45)
  end
  F.check("Oak choice remains pending",F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==2)
  F.check("Hub Pass exits incomplete Oak choice",passToHub(pass,"oak_choice_exit"))
  F.check("Kanto gate returns directly to Oak lab",gate(11,"oak_choice_return",38,3))
  F.idle(150);drain()
  F.check("Oak choice survives return",F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==2 and bytes(S.gParties,100)==party)
  F.check("Hub Pass exits Oak lab safely",passToHub(pass,"oak_lab_to_hub"))
  local beforeCancel=bytes(S.gParties,100)
  F.check("cancel Hoenn gate stays in hub",hoennGate(2))
  F.check("cancel Hoenn gate leaves party unchanged",bytes(S.gParties,100)==beforeCancel)
  F.check("Hoenn return reaches Slateport",hoennGate(1))
  checkBalance("Hoenn")
  F.idle(150);drain()
  F.check("return keeps Johto and Kanto introductions independent",
    F.r16(F.sb3()+S.SaveBlock3.regionVars+0x81*2)==0 and
    F.r16(F.sb3()+S.SaveBlock3.regionVars+0x2E*2)==2)
  F.check("Hoenn return keeps party, PC and identity",
    bytes(S.gParties,100)==party and bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes and
    bytes(F.sb2()+S.SaveBlock2.playerName,8)==name and F.r8(F.sb2()+S.SaveBlock2.playerGender)==gender)
  local bank=bytes(F.sb3()+S.SaveBlock3.regionVars,512)
  local keepParty=bytes(S.gParties,100)
  F.press("Start",2);F.idle(60)
  F.check("regional return save available",F.selectStartIcon(7))
  for _=1,8 do F.press("A",2);F.idle(90) end
  F.idle(300)
  client.reboot_core();F.idle(240)
  F.check("regional return Continue at Slateport",F.boot(9,true) and F.grp()==9 and F.mapn()==9)
  F.check("regional progress and party persist after Continue",
    bytes(F.sb3()+S.SaveBlock3.regionVars,512)==bank and
    bytes(S.gParties,100)==keepParty and bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes)
  checkBalance("Continue after regional travel")
  if playBank then F.check("Continue after the trip retains the Hoenn wallet and shared balance", bankPC.amounts(0, initialCash)) end
  F.finish()
end)
