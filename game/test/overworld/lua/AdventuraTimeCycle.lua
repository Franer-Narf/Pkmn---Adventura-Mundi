local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraTimeCycle")
local function sb2() return F.sb2() end
local function setClock(h,m,s,v)
 F.w16(sb2()+14,h);F.w8(sb2()+16,m);F.w8(sb2()+17,s);F.w8(sb2()+18,v)
end
local function tod() return F.r8(S.gTimeOfDay) end
local function bytes(addr,n)
 local t={}
 for i=0,n-1 do t[#t+1]=string.char(F.r8(addr+i)) end
 return table.concat(t)
end
local function elapsed()
 local b=sb2()
 return ((F.r32(b+0x98)*378+F.r16(b+14))*60+F.r8(b+16))*60+F.r8(b+17)
end
F.run(function()
 F.check("own save boots",F.boot())
 setClock(0,19,30,0);F.idle(300)
 F.check("minute 19 remains day",tod()==1,"tod="..tod())
 setClock(0,20,0,0);F.idle(300)
 F.check("minute 20 begins night",tod()==3,"tod="..tod())
 setClock(0,29,30,0);F.idle(300)
 F.check("minute 29 remains night",tod()==3,"tod="..tod())
 setClock(0,30,0,0);F.idle(300)
 F.check("minute 30 begins next day",tod()==1,"tod="..tod())
 setClock(997,59,59,59);F.idle(120)
 local wraps=F.r32(sb2()+0x98)
 local hours=F.r16(sb2()+14)
 F.check("wrap persists in RAM",wraps==1 and hours==620,"wraps="..wraps.." hours="..hours)
 local party=bytes(S.gParties,600)
 local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
 local identity=bytes(sb2(),14)
 local storyVars={0x80,0x81,0x2E}
 local region={}
 for i,v in ipairs(storyVars) do region[i]=F.r16(F.sb3()+S.SaveBlock3.regionVars+v*2) end
 F.press("Start",2);F.idle(60)
 F.check("save menu opens",F.selectStartIcon(7))
 for _=1,8 do F.press("A",2);F.idle(90) end
 F.idle(300)
 local beforeReboot=elapsed()
 client.reboot_core();F.idle(240)
 F.check("Continue loads own save",F.boot())
 F.check("no offline time jump",elapsed()>=beforeReboot and elapsed()-beforeReboot<30,
  string.format("elapsed delta=%d",elapsed()-beforeReboot))
 F.check("party survives",bytes(S.gParties,600)==party)
 F.check("boxes survive",bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes)
 F.check("identity survives",bytes(sb2(),14)==identity)
 local sameStory=true
 for i,v in ipairs(storyVars) do
  if F.r16(F.sb3()+S.SaveBlock3.regionVars+v*2)~=region[i] then sameStory=false end
 end
 F.check("regional story progress survives",sameStory)

 F.check("wrap survives save and reboot",F.r32(sb2()+0x98)==1 and F.r16(sb2()+14)>=620,
  "wraps="..F.r32(sb2()+0x98).." hours="..F.r16(sb2()+14))
 F.finish()
end)
