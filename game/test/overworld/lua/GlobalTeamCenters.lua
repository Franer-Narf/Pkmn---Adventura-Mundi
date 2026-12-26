local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "GlobalTeamCenters")

local HUB = {100, 0}
local centers = {
  {name="Kanto", g=39, m=4, x=7, y=8, attendant=11, standardG=37, standardM=5},
  {name="Johto", g=77, m=0, x=7, y=8, attendant=16, standardG=84, standardM=23},
  {name="Hoenn", g=2, m=2, x=7, y=8, attendant=21, standardG=9, standardM=9},
}
local hubPass
local function where() local x,y=F.pos(); return string.format("%d/%d (%d,%d)",F.grp(),F.mapn(),x,y) end
local function mapIs(g,m) return F.grp()==g and F.mapn()==m end
local function travelBank() return F.sb3()+S.SaveBlock3.regionalTravel end
local function team(region) return travelBank()+4+(region-1)*52 end
local function centerAddress(region) return travelBank()+160+(region-1)*2 end
local function centerId(region) return F.r16(centerAddress(region)) end
local function active() return F.r8(F.sb2()+S.SaveBlock2.currentRegion) end
local function count() return F.r8(S.gPartiesCount) end
local function party(slot) return S.gParties+(slot or 0)*S.Pokemon.size end
local function hp(slot) return F.r16(party(slot)+S.Pokemon.hp) end
local function bytes(base,size)
  local result={}
  for i=0,size-1 do result[#result+1]=string.char(F.r8(base+i)) end
  return table.concat(result)
end
local function putBytes(base,value)
  for i=1,#value do F.w8(base+i-1,value:byte(i)) end
end
local function flag(id,value)
  local base,offset
  if id>=0x6000 and id<0x6400 then base=F.sb3()+S.SaveBlock3.johtoFlags;offset=id-0x6000
  else base=F.sb1()+S.SaveBlock1.flags;offset=id end
  local a=base+offset//8
  local bit=1<<(offset%8)
  F.w8(a,value and (F.r8(a)|bit) or (F.r8(a)&(~bit&255)))
end
local function var(id,value)
  local a
  if id>=0xA000 then a=F.sb3()+S.SaveBlock3.regionVars+(id-0xA000)*2
  else a=F.sb1()+S.SaveBlock1.vars+(id-0x4000)*2 end
  F.w16(a,value)
end
local function setActive(region)
  F.w8(F.sb2()+S.SaveBlock2.currentRegion,region)
  F.w32(S.gCurrentRegion,region)
end
local function monWords(address)
  local key=F.r32(address)~F.r32(address+4)
  local words={}
  for i=0,11 do words[i]=F.r32(address+32+i*4)~key end
  local p=F.r32(address)%24
  local offsets={}
  for i=0,3 do offsets[i]=F.r8(S.sSubstructOffsets+i*24+p)*3 end
  return words,offsets,key
end
local function identity(address)
  local w,o=monWords(address)
  local a,b,c=w[o[0]],w[o[0]+1],w[o[0]+2]
  local d,e=w[o[1]+1],w[o[3]+2]
  return ((a>>26)&63)|(((b>>29)&7)<<6)|(((c>>30)&3)<<9)
      |(((d>>11)&31)<<11)|(((d>>27)&7)<<16)|(((e>>28)&1)<<19)
end
local function clearIdentity(address)
  local w,o,key=monWords(address)
  w[o[0]]=w[o[0]]&0x03FFFFFF
  w[o[0]+1]=w[o[0]+1]&0x1FFFFFFF
  w[o[0]+2]=w[o[0]+2]&0x3FFFFFFF
  w[o[1]+1]=w[o[1]+1]&0xC7FF07FF
  w[o[3]+2]=w[o[3]+2]&0xEFFFFFFF
  local checksum=0
  for i=0,11 do
    checksum=(checksum+(w[i]&65535)+(w[i]>>16))&65535
    F.w32(address+32+i*4,w[i]~key)
  end
  F.w16(address+28,checksum)
end
local function snapshot()
  return {
    party=bytes(S.gParties,600), count=count(), hp=hp(), identity=identity(party()),
    storage=bytes(F.r32(S.gPokemonStoragePtr),34144),
    bank=bytes(travelBank(),168),
    region=active(), live=F.r32(S.gCurrentRegion),
    recovery=bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8),
    warp=bytes(S.sWarpDestination,8),
  }
end
local function sameSnapshot(a)
  local b=snapshot()
  for k,v in pairs(a) do if b[k]~=v then return false,k end end
  return true,"unchanged"
end
local function drain()
  for _=1,30 do
    F.press("B",2); F.idle(16)
    if F.ensureFree() then return true end
  end
  return false
end
local function scriptMenuActive()
  for i=0,S.Task.count-1 do
    local a=S.gTasks+i*S.Task.stride
    local fn=F.r32(a+S.Task.func)&0xFFFFFFFE
    if F.r8(a+S.Task.isActive)~=0 and (fn==S.Task_HandleYesNoInput or fn==S.Task_HandleMultichoiceInput or fn==S.Task_CallYesOrNoCallback) then return true end
  end
  return false
end
local function menu(want,tag,maxA)
  for _=1,(maxA or 65) do
    if F.reportCrash(tag) then return false end
    if scriptMenuActive() then
      F.idle(12)
      for _=1,10 do
        local c=F.mcur()
        if c==want then F.shot(tag);F.press("A",2);F.idle(45);return true end
        F.press(c>want and "Up" or "Down",2);F.idle(12)
      end
      return false
    end
    F.press("A",2);F.idle(25)
  end
  return false
end
local function awaitMap(g,m,tag)
  for _=1,220 do
    if mapIs(g,m) then F.idle(100);return true end
    if F.reportCrash(tag) then return false end
    F.press("A",2);F.idle(14)
  end
  F.shot(tag.."_failed")
  return false
end
local function debugWarp(g,m,tag)
  local function digits(n) return n//100,(n//10)%10,n%10 end
  local gh,gt,go=digits(g);local mh,mt,mo=digits(m)
  return F.warpTo(gh,gt,go,mh,mt,mo,0,0,0,g,m,tag)
end
local function setParty()
  F.dbg();F.idle(40);F.sel(2);F.idle(40)
  for _=1,9 do F.press("Down",3);F.idle(16) end
  F.press("A",3);F.idle(180)
  drain()
  return count()==1 and hp()>0
end
local function talkGate(region,tag)
  local x=centers[region].attendant
  if not F.route({{16,4},{x,4},{x,3}},tag.."_walk") then return false end
  F.face("Up");F.press("A",3);F.idle(60)
  return true
end
local function cross(region,teamChoice,arrivalChoice,tag)
  if not talkGate(region,tag) then return false end
  if not menu(arrivalChoice,tag.."_arrival",65) then return false end
  if not menu(0,tag.."_confirm",65) then return false end
  local c=centers[region]
  local g,m=c.standardG,c.standardM
  if arrivalChoice==0 and centerId(region)~=0 then g,m=c.g,c.m end
  return awaitMap(g,m,tag)
end
local function passToHub(tag,answer)
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,hubPass)
  F.press("Select",2);F.idle(90)
  if not menu(answer or 0,tag.."_confirm") then return false end
  if answer==1 then return drain() end
  return awaitMap(HUB[1],HUB[2],tag)
end
local function visitCenter(region)
  local c=centers[region]
  setActive(region)
  if not debugWarp(c.g,c.m,"seed_"..c.name) then return false end
  F.w16(centerAddress(region),0)
  local beforeHP=hp()
  if not F.leg(c.x,c.y-1) then return false end
  for _=1,10 do
    if not mapIs(c.g,c.m) then break end
    F.press("Down",16);F.idle(30)
  end
  F.idle(140)
  F.check(c.name.." exterior does not record a Center",not mapIs(c.g,c.m) and centerId(region)==0,where())
  F.press("Up",22);F.idle(140)
  local entered=mapIs(c.g,c.m)
  F.check(c.name.." entered Center through its door",entered,where())
  F.check(c.name.." entered Center is remembered without healing",centerId(region)~=0,"id="..centerId(region))
  F.check(c.name.." entry did not heal the party",hp()==beforeHP,"hp="..hp())
  F.shot(c.name.."_entered_center")
  return entered and centerId(region)~=0
end
local function saveReload(tag)
  local expected=snapshot()
  F.press("Start",2);F.idle(60)
  if not F.selectStartIcon(7) then F.check(tag.." Save action available",false);return false end
  for _=1,8 do F.press("A",2);F.idle(90) end
  F.idle(300);drain()
  client.reboot_core();F.idle(240)
  if not F.boot(nil,true) then F.check(tag.." Continue",false);return false end
  F.check(tag.." regional records survive real save and Continue",bytes(travelBank(),168)==expected.bank)
  F.check(tag.." current party identity and condition survive independently",count()==expected.count and hp()==expected.hp and identity(party())==expected.identity)
  F.check(tag.." storage survives real save and Continue",bytes(F.r32(S.gPokemonStoragePtr),34144)==expected.storage)
  F.check(tag.." active campaign survives",active()==expected.region)
  F.check(tag.." recovery survives",bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)==expected.recovery)
  return drain()
end
local function lossAfterResume(region)
  local c=centers[region]
  local preserved=bytes(party(),100)
  F.dbg();F.idle(50);F.sel(2);F.idle(50)
  for _=1,10 do F.press("Down",3);F.idle(16) end
  F.press("A",3);F.idle(180)
  for _=1,150 do if not F.ow() then break end F.idle(8) end
  local started=not F.ow()
  F.check("forced-loss battle started after resume",started)
  if not started then return false end
  F.check("debug battle replaces the fixture party",bytes(party(),100)~=preserved)
  putBytes(party(),preserved)
  F.check("original individual restored before loss",bytes(party(),100)==preserved)
  for _=1,2200 do
    F.w8(S.gBattleOutcome,2)
    for i=0,5 do F.w16(party(i)+S.Pokemon.hp,0) end
    for i=0,math.min(F.battlers(),4)-1 do F.w16(S.gBattleMons+i*S.BattlePokemon.size+S.BattlePokemon.hp,0) end
    F.press("A",2);F.idle(2)
    if F.ow() and mapIs(c.g,c.m) and hp()>0 then
      drain();F.shot("whiteout_after_resume")
      F.check("forced loss returns to resumed region's Center",true,where())
      return true
    end
  end
  F.check("forced loss returns to resumed region's Center",false,where())
  return false
end

F.run(function()
  if not F.boot(HUB[1]) then F.check("fresh own boot",false);F.finish();return end
  F.grantInternational() -- the gates and the Hub Pass open with the Hoenn League
  flag(0xDCF,true); flag(0x51,true); flag(0xA4B,true)
  flag(0x63F8,true); flag(0x63F9,true)
  F.w16(F.sb3()+S.SaveBlock3.regionVars+0x8C*2,7)
  flag(0x94F,true); flag(0x95F,true)
  F.w8(F.sb2()+S.SaveBlock2.introDoneBits, F.r8(F.sb2()+S.SaveBlock2.introDoneBits) | 7)
  F.check("one live Pokemon fixture",setParty())
  F.w16(party()+S.Pokemon.hp,7)
  local seen={}
  for _,id in ipairs(select(2,F.keyItemSlot(0xFFFF))) do seen[id]=true end
  F.check("first Hoenn travel",cross(3,1,1,"first_hoenn"))
  for _,id in ipairs(select(2,F.keyItemSlot(0xFFFF))) do if not seen[id] then hubPass=id end end
  F.check("Hub Pass obtained",hubPass~=nil)
  if not hubPass then F.finish();return end
  local id=identity(party())
  local recorded={}
  local expectedHP=7
  for region=1,3 do
    local c=centers[region]
    if not visitCenter(region) then F.check(c.name.." visit",false);F.finish();return end
    recorded[region]=centerId(region)
    F.check(c.name.." Center recorded",recorded[region]~=0)
    F.check(c.name.." departure reaches hub",passToHub("depart_"..region))
    if region==1 then id=identity(party()); F.check("first departure assigns stable identity",id~=0) end
    F.check(c.name.." Center remains recorded at hub",centerId(region)==recorded[region])
    F.check(c.name.." safe Center resume",cross(region,1,0,"resume_"..region),where())
    F.check(c.name.." resume keeps individual",count()==1 and identity(party())==id,"count="..count().." id="..identity(party()).." expected="..id)
    F.check(c.name.." resume does not heal",hp()==expectedHP,"hp="..hp().." expected="..expectedHP)
    if region==2 then
      F.check("Johto Center resume saves and reloads",saveReload("johto_center"))
      local storage=bytes(F.r32(S.gPokemonStoragePtr),34144)
      local preservedBeforeLoss=bytes(party(),8)
      F.check("real whiteout returns to Johto Center",lossAfterResume(2))
      F.check("whiteout keeps individual",count()==1 and identity(party())==id,"count="..count().." id="..identity(party()).." expected="..id)
      F.check("whiteout keeps personality and trainer ID",bytes(party(),8)==preservedBeforeLoss)
      F.check("whiteout keeps PC census",bytes(F.r32(S.gPokemonStoragePtr),34144)==storage)
      expectedHP=hp()
      F.check("whiteout heals at Center",expectedHP>7,"hp="..expectedHP)
    end
  end
  F.check("all three Center visits persist",centerId(1)==recorded[1] and centerId(2)==recorded[2] and centerId(3)==recorded[3])
  F.check("final Center state saves and reloads",saveReload("all_centers"))
  F.check("all Center visits persist after Continue",centerId(1)==recorded[1] and centerId(2)==recorded[2] and centerId(3)==recorded[3])
  F.finish()
end)
