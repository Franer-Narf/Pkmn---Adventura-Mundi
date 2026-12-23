local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraWeather")
local W_CURR,W_NEXT=0x210,0x211
local function clock(day,minute)
 local total=day*30+minute
 local b=F.sb2();F.w16(b+14,total//60);F.w8(b+16,total%60);F.w8(b+17,0);F.w8(b+18,0)
end
local function saved()return F.r8(F.sb1()+0x2E)end
local function current()return F.r8(S.gWeather+W_CURR)end
local function settled(w)
 for _=1,1500 do
  if saved()==w and current()==w then return true end
  F.idle(1)
 end
 return false
end
local function route37(tag)return F.warpTo(0,8,3,0,0,3,0,0,0,83,3,tag)end
F.run(function()
 F.check("own save boots",F.boot())
 clock(0,10)
 F.check("eligible Johto route reached",route37("dynamic_johto"))
 F.check("day 0 intense sun deterministic",settled(12),"saved="..saved().." curr="..current())
 F.shot("intense_sun_day")
 local before=F.r8(S.gWeather+W_NEXT)
 F.idle(600)
 F.check("same period stable without reinitialization",saved()==12 and current()==12 and F.r8(S.gWeather+W_NEXT)==before and F.r8(S.gWeather+0x213)==1)
 clock(0,19);F.idle(180)
 F.check("before minute 20 intense sun",saved()==12)
 clock(0,20);F.idle(300)
 F.check("night 0 normal deterministic",settled(0),"saved="..saved().." curr="..current())
 F.shot("normal_night")
 clock(1,0);F.idle(300)
 F.check("minute 30 day 1 normal",settled(0))
 F.check("same result does not force change",saved()==0 and current()==0)
 F.check("same-region second route",F.warpTo(0,8,5,0,0,1,0,0,0,85,1,"dynamic_route38"))
 F.check("same day and region survives map load",settled(0))
 F.check("return to Route37",route37("dynamic_route37_return"))
 F.check("weather reproducible on return",settled(0))
 F.check("indoor house reached",F.warpTo(0,0,1,0,0,0,0,0,0,1,0,"weather_house"))
 F.check("indoor header weather protected",settled(0))
 F.check("return outdoors from building",route37("weather_house_return"))
 F.check("same period weather after building",settled(0))
 clock(16,10);F.idle(400)
 F.check("rain seed selected",settled(3),"saved="..saved().." curr="..current())
 F.shot("rain_day")
 clock(18,10);F.idle(400)
 F.check("snow seed selected",settled(4),"saved="..saved().." curr="..current())
 F.shot("snow_day")
 clock(9,20);F.idle(400)
 F.check("night rain selected, no sunny",settled(3))
 clock(27,20);F.idle(400)
 F.check("night snow selected, no sunny",settled(4))
 F.check("Route123, with its own weather, reached",F.warpTo(0,0,0,0,3,8,0,0,0,0,38,"fixed_route123"))
 F.check("fixed weather remains sunny",settled(2))
 clock(28,20);F.idle(300)
 F.check("fixed weather ignores period",saved()==2)
 F.check("cave reached",F.warpTo(0,2,4,0,0,7,0,0,0,24,7,"weather_cave"))
 F.check("cave keeps header weather",settled(0))
 clock(29,20);F.idle(300)
 F.check("cave ignores period",saved()==0)
 clock(18,10)
 F.check("eligible route restored",route37("weather_before_save"))
 F.check("snow seed restored",settled(4))
 F.press("Start",2);F.idle(60)
 F.check("save icon selected",F.selectStartIcon(7))
 for _=1,8 do F.press("A",2);F.idle(90) end
 F.idle(300)
 client.reboot_core();F.idle(240)
 F.check("Continue returns to route",F.boot() and F.grp()==83 and F.mapn()==3)
 F.check("weather deterministic after Continue",settled(4))
 F.finish()
end)