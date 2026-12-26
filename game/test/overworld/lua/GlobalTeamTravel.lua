-- Gate team recall under storage pressure. Every Pokemon carries a distinct personality, and the
-- whole party plus all PC boxes are counted before and after each gate, refusal and Continue.
-- Debug and memory setup stand in for hub PC edits only; every crossing uses the real gate.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "GlobalTeamTravel")

local HUB = {100, 0}
local SLOTS = 14 * 30
local gates = {
  {attendant=11, standardG=37, standardM=5},
  {attendant=16, standardG=84, standardM=23},
  {attendant=21, standardG=9, standardM=9},
}
local hubPass
local function where() local x,y=F.pos(); return string.format("%d/%d (%d,%d)",F.grp(),F.mapn(),x,y) end
local function mapIs(g,m) return F.grp()==g and F.mapn()==m end
local function travelBank() return F.sb3()+S.SaveBlock3.regionalTravel end
local function team(region) return travelBank()+4+(region-1)*52 end
local function teamCount(region) return F.r8(team(region)+48) end
local function active() return F.r8(F.sb2()+S.SaveBlock2.currentRegion) end
local function count() return F.r8(S.gPartiesCount) end
local function party(slot) return S.gParties+(slot or 0)*S.Pokemon.size end
local function box(slot) return F.r32(S.gPokemonStoragePtr)+4+slot*80 end
local function present(address) return (F.r8(address+19)&2)~=0 end
local function pid(address) return F.r32(address) end
local function bytes(base,size)
  local result={}
  for i=0,size-1 do result[#result+1]=string.char(F.r8(base+i)) end
  return table.concat(result)
end
local function putBytes(base,value)
  for i=1,#value do F.w8(base+i-1,value:byte(i)) end
end
local function zero(address,size) for i=0,size-1 do F.w8(address+i,0) end end
local function flag(id,value)
  local base,offset
  if id>=0x6000 and id<0x6400 then base=F.sb3()+S.SaveBlock3.johtoFlags;offset=id-0x6000
  else base=F.sb1()+S.SaveBlock1.flags;offset=id end
  local a=base+offset//8
  local bit=1<<(offset%8)
  F.w8(a,value and (F.r8(a)|bit) or (F.r8(a)&(~bit&255)))
end
local function money() return F.money() end
local function setMoney(v) F.w32(F.sb1()+S.SaveBlock1.money,v~F.r32(F.sb2()+S.SaveBlock2.encryptionKey)) end

local function order(p)
  local o={}
  for i=0,3 do o[i]=F.r8(S.sSubstructOffsets+i*24+p%24)*3 end
  return o
end
local function decode(address)
  local key=F.r32(address)~F.r32(address+4)
  local w={}
  for i=0,11 do w[i]=F.r32(address+32+i*4)~key end
  local o=order(F.r32(address))
  local sub={}
  for i=0,3 do sub[i]={w[o[i]],w[o[i]+1],w[o[i]+2]} end
  return sub
end
local function encode(address,sub)
  local key=F.r32(address)~F.r32(address+4)
  local o=order(F.r32(address))
  local w={}
  for i=0,3 do for k=0,2 do w[o[i]+k]=sub[i][k+1] end end
  local checksum=0
  for i=0,11 do
    checksum=(checksum+(w[i]&65535)+(w[i]>>16))&65535
    F.w32(address+32+i*4,w[i]~key)
  end
  F.w16(address+28,checksum)
end
local function identity(address)
  local s=decode(address)
  local a,b,c=s[0][1],s[0][2],s[0][3]
  local d,e=s[1][2],s[3][3]
  return ((a>>26)&63)|(((b>>29)&7)<<6)|(((c>>30)&3)<<9)
      |(((d>>11)&31)<<11)|(((d>>27)&7)<<16)|(((e>>28)&1)<<19)
end
-- A copy of the template with its own personality, no regional identity, optional egg bit.
local function makeMon(dst,src,personality,size,egg)
  putBytes(dst,src:sub(1,size))
  local sub=decode(dst)
  F.w32(dst,personality)
  sub[0][1]=sub[0][1]&0x03FFFFFF
  sub[0][2]=sub[0][2]&0x1FFFFFFF
  sub[0][3]=sub[0][3]&0x3FFFFFFF
  sub[1][2]=sub[1][2]&0xC7FF07FF
  sub[3][3]=sub[3][3]&0xEFFFFFFF
  if egg then
    sub[3][2]=sub[3][2]|0x40000000
    F.w8(dst+19,F.r8(dst+19)|4)
  end
  encode(dst,sub)
end

local template
local function partyMon(slot,personality,egg) makeMon(party(slot),template,personality,100,egg) end
local function boxMon(slot,personality,egg) makeMon(box(slot),template,personality,80,egg) end
local function partyPids()
  local r={}
  for i=0,count()-1 do r[#r+1]=pid(party(i)) end
  return r
end
local function setParty(pids)
  for i=0,5 do zero(party(i),100) end
  for i,p in ipairs(pids) do partyMon(i-1,p) end
  F.w8(S.gPartiesCount,#pids)
end
local function census()
  local seen,dupes,n={},{},0
  local function add(address,where_)
    if not present(address) then return end
    local p=pid(address)
    n=n+1
    if seen[p] then dupes[#dupes+1]=string.format("%08X@%s",p,where_) end
    seen[p]=where_
  end
  for i=0,5 do add(party(i),"party"..i) end
  for i=0,SLOTS-1 do add(box(i),"box"..i) end
  return {seen=seen,dupes=dupes,n=n}
end
local function sameCensus(a,b,expectGone)
  expectGone=expectGone or {}
  local gone={}
  for _,p in ipairs(expectGone) do gone[p]=true end
  if #b.dupes>0 then return false,"cloned "..table.concat(b.dupes,",") end
  for p,w in pairs(a.seen) do
    if not gone[p] and not b.seen[p] then return false,string.format("lost %08X (was %s)",p,w) end
  end
  for p,w in pairs(b.seen) do
    if not a.seen[p] then return false,string.format("new %08X at %s",p,w) end
  end
  return true,string.format("%d mons",b.n)
end
local function partyIs(pids,tag)
  local got=partyPids()
  local ok=#got==#pids
  for i=1,#pids do ok=ok and got[i]==pids[i] end
  local s={}
  for _,p in ipairs(got) do s[#s+1]=string.format("%X",p) end
  F.check(tag,ok,"party="..table.concat(s,","))
  return ok
end
local function seq(base,n) local r={} for i=0,n-1 do r[#r+1]=base+i end return r end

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
        if c==want then
          F.shot(tag)
          for _=1,4 do
            F.press("A",2)
            for _=1,30 do
              if not scriptMenuActive() then F.idle(30);return true end
              F.idle(1)
            end
          end
          F.L("  menu "..tag..": A never closed the menu")
          return false
        end
        F.press(c>want and "Up" or "Down",2);F.idle(12)
      end
      return false
    end
    F.press("A",2);F.idle(25)
  end
  F.shot(tag.."_nomenu")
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
local function debugParty()
  F.dbg();F.idle(40);F.sel(2);F.idle(40)
  for _=1,9 do F.press("Down",3);F.idle(16) end
  F.press("A",3);F.idle(180)
  drain()
  return count()==1
end
local function talkGate(region,tag)
  local x=gates[region].attendant
  if not F.route({{16,4},{x,4},{x,3}},tag.."_walk") then return false end
  F.face("Up");F.press("A",3);F.idle(60)
  return true
end
-- Standard arrival only (choice 1), so the destination map is known.
local function cross(region,teamChoice,tag)
  if not talkGate(region,tag) then return false end
  if not menu(1,tag.."_arrival") then return false end
  if not menu(0,tag.."_confirm") then return false end
  return awaitMap(gates[region].standardG,gates[region].standardM,tag)
end

-- Walk the gate up to the final confirmation and expect a refusal that leaves the player in the hub.
local function refusedCross(region,teamChoice,tag)
  if not talkGate(region,tag) then return false end
  if not menu(teamChoice,tag.."_team") then return false end
  for _=1,40 do
    if scriptMenuActive() then F.shot(tag.."_offered");return false end
    F.press("B",2);F.idle(20)
  end
  drain()
  return mapIs(HUB[1],HUB[2])
end
local function passToHub(tag)
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,hubPass)
  F.press("Select",2);F.idle(90)
  if not menu(0,tag.."_confirm") then return false end
  return awaitMap(HUB[1],HUB[2],tag)
end
local function saveReload(tag)
  local before=census()
  local bank=bytes(travelBank(),168)
  local pp=partyPids()
  F.press("Start",2);F.idle(60)
  if not F.selectStartIcon(7) then F.check(tag.." save action available",false);return false end
  for _=1,8 do F.press("A",2);F.idle(90) end
  F.idle(300);drain()
  client.reboot_core();F.idle(240)
  if not F.boot(nil,true) then F.check(tag.." Continue",false);return false end
  drain()
  local ok,detail=sameCensus(before,census())
  F.check(tag.." census survives save and Continue",ok,detail)
  F.check(tag.." regional progress survives save and Continue",bytes(travelBank(),168)==bank)
  partyIs(pp,tag.." party order survives save and Continue")
  return ok
end

local function setup()
  if not F.boot(HUB[1]) then return false end
  F.grantInternational() -- the gates and the Hub Pass open with the Hoenn League
  flag(0xDCF,true)
  flag(0x51,true)
  flag(0xA4B,true)
  flag(0x63F8,true)
  flag(0x63F9,true) -- the Hive Badge: the Cut gift counts as past Ilex only with it
  F.w16(F.sb3()+S.SaveBlock3.regionVars+0x8C*2,7) -- VAR_AZALEA_TOWN_STATE: past Ilex, so Johto arrives at Goldenrod
  flag(0x94F,true)
  flag(0x95F,true) -- visited Slateport, so the standard Hoenn arrival is its harbor
  local intro=F.sb2()+S.SaveBlock2.introDoneBits
  F.w8(intro,F.r8(intro)|7)
  if not debugParty() then return false end
  template=bytes(party(),100)
  local seen={}
  for _,id in ipairs(select(2,F.keyItemSlot(0xFFFF))) do seen[id]=true end
  setParty(seq(0xA0,6))
  if not cross(3,1,"first_keep") then return false end
  for _,id in ipairs(select(2,F.keyItemSlot(0xFFFF))) do if not seen[id] then hubPass=id end end
  return hubPass~=nil
end

local function firstDiff(a,b)
  for i=1,math.max(#a,#b) do
    if a:byte(i)~=b:byte(i) then
      return string.format("offset=%d before=%s after=%s",i-1,tostring(a:byte(i)),tostring(b:byte(i)))
    end
  end
  return "identical"
end

local function letter(seed,item)
  local w={}
  for i=0,8 do w[#w+1]=string.char((seed+i)&255,(seed>>8)&255) end
  return table.concat(w).."PLAYER\255\255\0\0\0\0"..string.char(25,0,item&255,item>>8,0,0)
end
F.run(function()
  local ok=setup()
  F.check("setup reaches Hoenn with six distinct Pokemon and Hub Pass",ok,where())
  if not ok then F.finish(); return end
  local A=seq(0xA0,6)
  local base=census()
  F.check("Hoenn party departs intact",passToHub("depart_hoenn"))
  -- Fixture-only changes after first departure assigned persistent identities.
  F.w16(party(2)+S.Pokemon.hp,0) -- fainted member remains in the party
  local egg=decode(party(3))
  egg[3][2]=egg[3][2]|0x40000000
  encode(party(3),egg)
  F.w8(party(3)+19,F.r8(party(3)+19)|4)
  local held=decode(party(1))
  held[0][1]=(held[0][1]&~(0x3FF<<16))|(199<<16)
  encode(party(1),held)
  F.w8(party(1)+85,0)
  local function mailAddr() return F.sb1()+S.SaveBlock1.mail end
  putBytes(mailAddr(),letter(0x1100,199))
  F.w8(F.sb2()+S.SaveBlock2.followerSlot,2)
  local enrichedParty=bytes(party(),600)
  local enrichedMail=bytes(mailAddr(),36)
  F.check("mail fixture populated",F.r16(mailAddr()+32)==199 and F.r8(party(1)+85)==0)
  local canceledParty=bytes(party(),600)
  local canceledCensus=census()
  local canceled=talkGate(2,"cancel_johto") and menu(1,"cancel_johto_arrival") and menu(1,"cancel_johto_confirm")
  drain()
  F.check("canceled Johto travel stays in hub",canceled and mapIs(HUB[1],HUB[2]))
  F.check("canceled travel preserves exact party",bytes(party(),600)==canceledParty)
  F.check("canceled travel preserves census",select(1,sameCensus(canceledCensus,census())))
  F.check("Johto arrival with same party",cross(2,1,"johto"))
  partyIs(A,"Johto keeps team order")
  F.check("Johto census unchanged",select(1,sameCensus(base,census())))
  F.check("mail after Johto",bytes(mailAddr(),36)==enrichedMail,firstDiff(enrichedMail,bytes(mailAddr(),36)))
  F.check("Johto party departs intact",passToHub("depart_johto"))
  F.check("Kanto arrival with same party",cross(1,1,"kanto"))
  partyIs(A,"Kanto keeps team order")
  F.check("Kanto census unchanged",select(1,sameCensus(base,census())))
  F.check("mail after Kanto",bytes(mailAddr(),36)==enrichedMail,firstDiff(enrichedMail,bytes(mailAddr(),36)))
  F.check("Kanto party departs intact",passToHub("depart_kanto"))
  F.check("Hoenn return with same party",cross(3,1,"hoenn_return"))
  partyIs(A,"Hoenn return keeps team order")
  F.check("Hoenn return census unchanged",select(1,sameCensus(base,census())))
  F.check("mail after Hoenn",bytes(mailAddr(),36)==enrichedMail,firstDiff(enrichedMail,bytes(mailAddr(),36)))
  F.check("egg, fainted, mail and follower party bytes survive travel",bytes(party(),600)==enrichedParty and F.r8(F.sb2()+S.SaveBlock2.followerSlot)==2)
  F.check("mail record survives travel",bytes(mailAddr(),36)==enrichedMail,firstDiff(enrichedMail,bytes(mailAddr(),36)))
  saveReload("global_team")
  local loadedParty=bytes(party(),600)
  local expectedParty=enrichedParty:sub(1,230)..loadedParty:sub(231,232)..enrichedParty:sub(233)
  local faintHp=F.r16(party(2)+S.Pokemon.hp)
  local faintMax=F.r16(party(2)+S.Pokemon.maxHP)
  local hpLost=F.r16(party(2)+30)&0xFFF
  F.check("enriched party survives Continue except recalculated hpLost",loadedParty==expectedParty and faintHp==0 and hpLost==faintMax-faintHp,
    firstDiff(expectedParty,loadedParty)..string.format(" hp=%d max=%d hpLost=%d",faintHp,faintMax,hpLost))
  F.check("mail record survives Continue",bytes(mailAddr(),36)==enrichedMail,firstDiff(enrichedMail,bytes(mailAddr(),36)))
  local committedParty=bytes(party(),600)
  local committedCensus=census()
  F.check("unsaved travel reaches hub",passToHub("cut_depart"))
  F.check("unsaved travel reaches Kanto",cross(1,1,"cut_kanto"))
  client.reboot_core(); F.idle(240)
  F.check("restart after unsaved travel loads committed slot",F.boot(nil,true))
  drain()
  F.check("restart after unsaved travel preserves committed party",bytes(party(),600)==committedParty)
  F.check("restart after unsaved travel preserves committed census",select(1,sameCensus(committedCensus,census())))
  F.check("full-PC setup returns to hub",passToHub("full_pc_depart"))
  for i=0,SLOTS-1 do boxMon(i,0x10000+i) end
  local full=census()
  F.check("all PC boxes full with unique Pokemon",full.n==6+SLOTS and #full.dupes==0,"n="..full.n)
  F.check("full PC permits Johto travel",cross(2,1,"full_pc_johto"))
  partyIs(A,"full PC keeps team order")
  F.check("full PC census unchanged",select(1,sameCensus(full,census())))
  F.check("full-PC Johto departure",passToHub("one_depart_johto"))
  local one=seq(0xB0,1)
  setParty(one) -- deliberate fixture edit in the hub, not a travel effect
  local oneBase=census()
  F.check("one-mon full-PC fixture unique",oneBase.n==1+SLOTS and #oneBase.dupes==0,"n="..oneBase.n)
  F.check("one-mon full-PC Kanto crossing",cross(1,1,"one_kanto"))
  partyIs(one,"one-mon Kanto order")
  F.check("one-mon Kanto census",select(1,sameCensus(oneBase,census())))
  F.check("one-mon Kanto departure",passToHub("one_depart_kanto"))
  F.check("one-mon Hoenn crossing",cross(3,1,"one_hoenn"))
  partyIs(one,"one-mon Hoenn order")
  F.check("one-mon Hoenn census",select(1,sameCensus(oneBase,census())))
  saveReload("one_global")
  F.check("one-mon Hoenn departure",passToHub("one_depart_hoenn"))
  F.check("one-mon Johto crossing",cross(2,1,"one_johto"))
  partyIs(one,"one-mon Johto order")
  F.check("one-mon Johto census",select(1,sameCensus(oneBase,census())))
  F.check("one-mon Johto departure again",passToHub("one_depart_johto2"))
  F.check("one-mon Kanto return",cross(1,1,"one_kanto_return"))
  partyIs(one,"one-mon Kanto return order")
  F.check("one-mon final census",select(1,sameCensus(oneBase,census())))
  F.check("one-mon Kanto departure again",passToHub("one_depart_kanto2"))
  F.check("one-mon Kanto to Johto",cross(2,1,"one_kanto_to_johto"))
  partyIs(one,"one-mon Kanto to Johto order")
  F.check("one-mon Kanto to Johto census",select(1,sameCensus(oneBase,census())))
  F.check("one-mon Johto departure final",passToHub("one_depart_johto3"))
  F.check("one-mon Johto to Hoenn",cross(3,1,"one_johto_to_hoenn"))
  partyIs(one,"one-mon Johto to Hoenn order")
  F.check("one-mon Johto to Hoenn census",select(1,sameCensus(oneBase,census())))
  F.finish()
end)
