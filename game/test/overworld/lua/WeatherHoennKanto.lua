-- Rain, snow and intense sun must also reach Hoenn and Kanto. Their outdoor maps declare the default
-- WEATHER_SUNNY, which used to count as a weather of their own, so it never changed there. The areas
-- with real weather of their own (desert, ash, rain cycles, Sootopolis) must keep it. On the busiest
-- maps the rain fills the sprite pool: opening the Start menu must take slots from the rain, instead of
-- losing icons or stopping the game with "Out of sprite slots".
local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"WeatherHoennKanto")
local SUNNY,RAIN,SNOW,INTENSE_SUN=2,3,4,12
local MORNING_MINUTE=8
local USM_ICO_BAG=2
-- Days with that forecast by day (see GetDynamicWeather). The first day is always clear.
local HOENN={{0,SUNNY},{2,RAIN},{1,SNOW},{3,SUNNY},{12,INTENSE_SUN}}
local KANTO={{13,RAIN},{3,SNOW},{0,SUNNY},{2,INTENSE_SUN}}

local function saved() return F.r8(F.sb1()+0x2E) end
local function setDay(day)
 local minutes=day*30+MORNING_MINUTE
 local b=F.sb2()
 F.w16(b+14,minutes//60);F.w8(b+16,minutes%60);F.w8(b+17,0);F.w8(b+18,0)
end
local function warp(group,map,x,y)
 local buf=S.gStringVar4+900
 for i,v in ipairs({0x39,group,map,0xFF,x,0,y,0,0x27,0x02}) do F.w8(buf+i-1,v) end
 F.w8(S.sGlobalScriptContext,0);F.w8(S.sGlobalScriptContext+1,1)
 F.w32(S.sGlobalScriptContext+4,0)
 F.w32(S.sGlobalScriptContext+S.ScriptCtx.scriptPtr,buf)
 F.w8(S.sGlobalScriptContextStatus,0)
 F.idle(240)
 return F.grp()==group and F.mapn()==map
end
local function sprites()
 local n=0
 for i=0,S.Sprite.count-1 do
  if F.r8(S.gSprites+i*S.Sprite.stride+S.Sprite.inUse)&1~=0 then n=n+1 end
 end
 return n
end
-- struct Usm_Memory: how many icons the Start menu shows, and the sprite of each one.
local USM_VISIBLE_COUNT,USM_SPRITE_IDS=38,40
local function missingIcons()
 local menu,missing=F.r32(S.sUsmState),0
 for i=0,F.r8(menu+USM_VISIBLE_COUNT)-1 do
  if F.r8(menu+USM_SPRITE_IDS+i)>=S.Sprite.count then missing=missing+1 end
 end
 return missing
end
local function forecast(tag,days,group,map,x,y)
 for _,day in ipairs(days) do
  setDay(day[1])
  F.check(tag..": day "..day[1],warp(group,map,x,y) and saved()==day[2],"weather="..saved())
 end
end
local function busyMenu(tag,day,group,map,x,y)
 setDay(day)
 F.check(tag..": reached",warp(group,map,x,y))
 F.idle(1000)
 local before,top=sprites(),0
 F.press("Start",2)
 for _=1,60 do F.idle(1);top=math.max(top,sprites()) end
 F.check(tag..": every menu icon is there",missingIcons()==0,"missing="..missingIcons())
 F.check(tag..": bag icon",F.selectStartIcon(USM_ICO_BAG))
 F.shot(tag)
 F.press("B",2);F.idle(90)
 F.check(tag..": back on the map",F.ow() and F.r8(S.sLockFieldControls)==0,"sprites="..before.." menu="..top)
end

F.run(function()
 F.check("boot",F.boot())
 F.holdWildSpawns()
 forecast("Route 101",HOENN,0,16,10,10)
 forecast("Pallet Town",KANTO,37,0,10,10)
 setDay(5)
 F.check("Route 101 on a rainy day",warp(0,16,10,10) and saved()==RAIN)
 F.setLocalTime(21,58,6);F.idle(500)
 F.check("clear night after it, in place",saved()==SUNNY,"weather="..saved())
 setDay(2)
 F.check("Route 123 keeps its weather",warp(0,38,20,10) and saved()==SUNNY,"weather="..saved())
 F.check("Sootopolis keeps its weather",warp(0,7,30,30) and saved()==SUNNY,"weather="..saved())
 busyMenu("route116_rain",2,0,31,26,7)
 busyMenu("slateport_rain",2,0,1,26,30)
 busyMenu("slateport_snow",1,0,1,26,30)
 F.finish()
end)
