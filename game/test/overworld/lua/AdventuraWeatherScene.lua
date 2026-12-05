local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraWeatherScene")
local function clock(day,minute)
 local total=day*30+minute
 local b=F.sb2();F.w16(b+14,total//60);F.w8(b+16,total%60);F.w8(b+17,0);F.w8(b+18,0)
end
local function weather()return F.r8(F.sb1()+0x2E)end
F.run(function()
 F.check("own save boots",F.boot())
 clock(18,10)
 F.check("Goldenrod first arrival reached",F.warpTo(0,8,3,0,0,0,0,0,0,83,0,"scene_goldenrod"))
 F.check("snow set before scene",weather()==4,"weather="..weather())
 local lock=F.r8(S.sLockFieldControls)
 F.L("scene lock="..lock.." scriptStatus="..F.r8(S.sGlobalScriptContextStatus))
 clock(16,10);F.idle(300)
 F.check("story scene still on map",F.grp()==83 and F.mapn()==0)
 F.check("weather deferred while story has control",weather()==4 and F.r8(S.sLockFieldControls)~=0,"weather="..weather().." lock="..F.r8(S.sLockFieldControls))
 local free=F.dismiss(35)
 F.check("story returns field control",free)
 F.idle(300)
 F.check("pending rain applied on field return",weather()==3,"weather="..weather())
 F.finish()
end)