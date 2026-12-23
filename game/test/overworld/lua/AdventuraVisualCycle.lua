local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraVisualCycle")
local function clock(m,s)
 local b=F.sb2()
 F.w16(b+14,0);F.w8(b+16,m);F.w8(b+17,s);F.w8(b+18,0)
end
local function tod()return F.r8(S.gTimeOfDay)end
local function bg(base)
 local t={}
 for i=16,207 do
  local c=F.r16(base+i*2)
  t[#t+1]=string.char(c&255,c>>8)
 end
 return table.concat(t)
end
local function faded()return bg(S.gPlttBufferFaded)end
local function unfaded()return bg(S.gPlttBufferUnfaded)end
local function route37(tag)return F.warpTo(0,8,3,0,0,3,0,0,0,83,3,tag)end
F.run(function()
 F.check("own save boots",F.boot())
 F.check("Johto outdoor route reached",route37("visual_route37"))
 -- Hold clear weather through both TOD boundaries so the palette comparison
 -- isolates lighting rather than the independently changing 2.3 forecast.
 local ptr=S.gStringVar4+900
 local bytes={0xA4,0,0,0xA5,0x02}
 for i,v in ipairs(bytes) do F.w8(ptr+i-1,v) end
 F.w8(S.sGlobalScriptContext,0);F.w8(S.sGlobalScriptContext+1,1)
 F.w32(S.sGlobalScriptContext+4,0)
 F.w32(S.sGlobalScriptContext+S.ScriptCtx.scriptPtr,ptr)
 F.w8(S.sGlobalScriptContextStatus,0)
 F.idle(240)
 clock(10,0);F.idle(240)
 F.check("daytime on outdoor route",tod()==1,"tod="..tod())
 local day=faded()
 F.shot("johto_day")
 clock(19,58);F.idle(60)
 F.check("before minute 20 remains day",tod()==1)
 clock(19,59);F.idle(240)
 F.check("minute 20 changes to night in place",tod()==3,"tod="..tod())
 local night=faded()
 F.check("night tint changes outdoor palette",night~=day)
 F.shot("johto_night")
 clock(29,59);F.idle(240)
 F.check("minute 30 returns to day in place",tod()==1)
 F.check("the first minute has the dawn light",faded()~=day and faded()~=night)
 clock(1,0);F.idle(240)
 F.check("day palette restored",faded()==day)
 F.shot("johto_day_return")
 clock(20,30);F.idle(240)
 F.check("house reached at night",F.warpTo(0,0,1,0,0,0,0,0,0,1,0,"visual_house"))
 local insideNight=faded()
 F.shot("house_night")
 clock(10,0);F.idle(240)
 F.check("day clock advances inside",tod()==1)
 F.check("interior palette ignores day-night tint",faded()==insideNight)
 F.shot("house_day")
 clock(20,30);F.idle(240)
 F.check("cave reached at night",F.warpTo(0,2,4,0,0,7,0,0,0,24,7,"visual_cave"))
 local caveNight=faded()
 F.shot("cave_night")
 clock(10,0);F.idle(240)
 F.check("cave palette ignores day-night tint",faded()==caveNight)
 F.shot("cave_day")
 clock(20,30);F.idle(240)
 F.check("Johto return from special maps",route37("visual_johto_return"))
 F.check("Johto returns with night tint",tod()==3 and faded()~=unfaded())
 F.check("Kanto outdoor reached",F.warpTo(0,3,7,0,0,0,0,0,0,37,0,"visual_kanto"))
 F.check("Kanto keeps night state",tod()==3 and faded()~=unfaded())
 F.shot("kanto_night")
 F.check("Hoenn outdoor reached",F.warpTo(0,0,0,0,0,9,0,0,0,0,9,"visual_hoenn"))
 F.check("Hoenn keeps night state",tod()==3 and faded()~=unfaded())
 F.shot("hoenn_night")
 local hoennNight=faded()
 F.press("Start",2);F.idle(60)
 F.check("save icon selected at night",F.selectStartIcon(7))
 for _=1,8 do F.press("A",2);F.idle(90) end
 F.idle(300)
 client.reboot_core();F.idle(240)
 F.check("Continue returns to Hoenn outdoor",F.boot() and F.grp()==0 and F.mapn()==9)
 F.check("Continue restores night visual state",tod()==3 and faded()==hoennNight)
 F.shot("hoenn_night_continue")
 F.finish()
end)
