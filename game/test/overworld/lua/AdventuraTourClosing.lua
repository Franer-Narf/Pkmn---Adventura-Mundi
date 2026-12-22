local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraTourClosing")
local function bytes(addr,n)
 local t={}
 for i=0,n-1 do t[#t+1]=string.char(F.r8(addr+i)) end
 return table.concat(t)
end
-- Everything but the encrypted block, whose friendship and Egg cycles the walk itself changes.
local function partyIdentity()
 local t={}
 for i=0,5 do t[#t+1]=bytes(S.gParties+i*100,28)..bytes(S.gParties+i*100+80,20) end
 return table.concat(t)
end
local function setFlag(id)
 local a=F.sb1()+S.SaveBlock1.flags+id//8
 F.w8(a,F.r8(a)|(1<<(id%8)))
end
local function flag(id)
 local a=F.sb1()+S.SaveBlock1.flags+id//8
 return (F.r8(a)&(1<<(id%8)))~=0
end
local function menuLiveBothWays()
 if F.scriptMenu() then return true end
 local c0=F.mcur()
 F.press("Down",2);F.idle(10)
 if F.mcur()~=c0 then return true end
 F.press("Up",2);F.idle(10)
 return F.mcur() ~= c0 or F.scriptMenu()
end
local function answerYes()
 for _=1,30 do
  if menuLiveBothWays() then
   for _=1,8 do
    local c=F.mcur()
    if c==0 then F.press("A",2);F.idle(45);return true end
    F.press(c>0 and "Up" or "Down",2);F.idle(10)
   end
   return false
  end
  F.press("A",2);F.idle(35)
 end
 return false
end
F.run(function()
 F.check("own Hoenn new game",F.boot(25,true))
 F.idle(1100);setFlag(0xDCF)
 F.check("controlled arrival to hub",F.warpTo(1,0,0,0,0,0,0,0,0,100,0,"hub_tour"))
 F.check("control before tour",F.ensureFree())
 local party=partyIdentity()
 local count=F.r8(S.gPartiesCount)
 local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
 local name=bytes(F.sb2()+S.SaveBlock2.playerName,8)
 local gender=F.r8(F.sb2()+S.SaveBlock2.playerGender)
 local regional={0x80,0x81,0x2E}
 local region={}
 for i,v in ipairs(regional) do region[i]=F.r16(F.sb3()+S.SaveBlock3.regionVars+v*2) end
 F.check("route to curator",F.route({{22,4},{22,6}},"curator"))
 F.face("Down");F.press("A",2);F.idle(60)
 F.check("accept actual tour offer",answerYes())
 local stops={{21,3},{16,3},{11,3},{4,3},{2,2},{2,7},{13,12},{9,11},{4,13}}
 local idx=1
 for f=1,20000 do
  if f%24==0 then F.press("B",2) else joypad.set({});emu.frameadvance() end
  local x,y=F.pos()
  if idx<=#stops and x==stops[idx][1] and y==stops[idx][2] then
   F.L(string.format("tour stop %d at frame %d",idx,f));idx=idx+1
   if idx>#stops then break end
  end
 end
 F.check("tour reaches final stairs",idx==10)
 F.idle(90);F.shot("stairs_message")
 for i=1,16 do
  F.press("B",2);F.idle(130)
  F.shot("tour_page_"..i)
  if F.ensureFree() then break end
 end
 F.check("tour keeps party",partyIdentity()==party and F.r8(S.gPartiesCount)==count)
 F.check("tour keeps boxes",bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes)
 F.check("tour keeps identity",bytes(F.sb2()+S.SaveBlock2.playerName,8)==name and F.r8(F.sb2()+S.SaveBlock2.playerGender)==gender)
 local sameProgress=true
 for i,v in ipairs(regional) do if F.r16(F.sb3()+S.SaveBlock3.regionVars+v*2)~=region[i] then sameProgress=false end end
 F.check("tour keeps regional story progress",sameProgress)
 for _=1,100 do F.press("B",2);F.idle(20);if F.ensureFree() then break end end
 F.check("tour completion flag set",flag(0xDCF))
 F.check("player regains control",F.ensureFree())
 local x,y=F.pos()
 F.check("tour ends at safe stair tile",x==4 and y==13,string.format("%d,%d",x,y))
 F.finish()
end)
