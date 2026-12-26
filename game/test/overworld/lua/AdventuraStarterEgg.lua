local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "AdventuraStarterEgg")
F.starterEgg = true
local female = os.getenv("PW_EGG_FEMALE") == "1"
local SUB0 = {0,0,0,0,0,0,1,1,2,3,2,3,1,1,2,3,2,3,1,1,2,3,2,3}
local SUB1 = {1,1,2,3,2,3,0,0,0,0,0,0,2,3,1,1,3,2,2,3,1,1,3,2}
local SUB3 = {3,2,3,2,1,1,3,2,3,2,1,1,3,2,3,2,1,1,0,0,0,0,0,0}
local function mon() return S.gParties end
local function sub(n)
  local p=F.r32(mon()) % 24 + 1
  local index = n==0 and SUB0[p] or n==1 and SUB1[p] or n==3 and SUB3[p]
  if n==2 then
    for i=0,3 do if i~=SUB0[p] and i~=SUB1[p] and i~=SUB3[p] then index=i;break end end
  end
  return mon()+32+12*index
end
local function dec(a) return F.r32(a) ~ F.r32(mon()) ~ F.r32(mon()+4) end
local function species() return dec(sub(0)) & 0x7FF end
local function evs()
  local a,b=dec(sub(2)),dec(sub(2)+4)
  return {a&255,(a>>8)&255,(a>>16)&255,(a>>24)&255,b&255,(b>>8)&255}
end
local function ivs()
  local w=dec(sub(3)+4)
  return {w&31,(w>>5)&31,(w>>10)&31,(w>>15)&31,(w>>20)&31,(w>>25)&31}
end
local function checksum()
  local sum=0
  for i=0,44,4 do local w=dec(mon()+32+i);sum=sum+(w&65535)+(w>>16) end
  return (sum&65535)==F.r16(mon()+28)
end
F.run(function()
  if female then
    client.speedmode(800);F.idle(300)
    local found=false
    for _=1,4000 do
      if F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then found=true;break end
      F.press("A",2);F.idle(13);F.press("Start",2);F.idle(13)
    end
    F.check("gender choice reached",found)
    if not found then F.finish();return end
    F.press("Down",2);F.idle(100);F.press("A",2);F.idle(90)
  end
  local reached=F.boot(25,true)
  F.check("new game reaches Hoenn truck",reached and F.mapn()==40)
  if not reached then F.finish();return end
  F.check("selected gender persisted",F.r8(F.sb2()+S.SaveBlock2.playerGender)==(female and 1 or 0))
  F.check("egg is sole starting party member",F.r8(S.gPartiesCount)==1)
  F.check("egg species matches gender",species()==(female and 380 or 381),"species="..species())
  F.check("egg bit set",(F.r8(mon()+19)&4)~=0)
  F.check("Serious personality",F.r32(mon())%25==12,"nature="..(F.r32(mon())%25))
  local allIV=true
  for _,v in ipairs(ivs()) do if v~=31 then allIV=false end end
  F.check("all six IVs are 31",allIV,table.concat(ivs(),","))
  local allEV=true
  for _,v in ipairs(evs()) do if v~=85 then allEV=false end end
  F.check("all six EVs are 85",allEV,table.concat(evs(),","))
  F.check("encrypted data checksum valid",checksum())
  local first,second=dec(sub(1)),dec(sub(1)+4)
  F.check("natural first move exists",(first&0x7FF)~=0)
  local moves,breath={first&0x7FF,first>>16&0x7FF,second&0x7FF,second>>16&0x7FF},0
  for _,m in ipairs(moves) do if m==225 then breath=breath+1 end end
  F.check("knows Dragon Breath once",breath==1,table.concat(moves,","))
  F.finish()
end)
