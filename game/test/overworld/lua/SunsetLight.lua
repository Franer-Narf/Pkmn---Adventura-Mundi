-- The day ends with the sunset light, from 19:00 to 22:00 (3 min 45 s of play), and starts with the same
-- light, from 6:00 to 6:48 (1 min). Both must start and end in place, and the sunset must last through a
-- connected map, a house, the bag and Save/Continue. Only the light changes: gTimeOfDay stays TIME_DAY.
local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"SunsetLight")
local TIME_DAY,TIME_NIGHT=1,3
local USM_ICO_BAG,USM_ICO_SAVE=2,7
-- Clear by day and by night in Hoenn, like the day after it (see GetDynamicWeather).
local CLEAR_DAY=4
local TO_ROUTE={"Right","Right","Down","Down","Down","Right","Right","Right","Right","Right"}

-- Background palettes 1-6, as drawn.
local function light()
 local t={}
 for i=16,111 do t[#t+1]=string.format("%04X",F.r16(S.gPlttBufferFaded+i*2)) end
 return table.concat(t)
end
local function tod() return F.r8(S.gTimeOfDay) end
local function warp(warpId,group,map,tag)
 return F.warpTo(0,group//10,group%10,0,map//10,map%10,0,0,warpId,group,map,tag)
end

F.run(function()
 F.check("boot",F.boot())
 F.holdWildSpawns()
 F.setLocalTime(12,0,CLEAR_DAY)
 F.check("Petalburg",warp(5,0,0,"petalburg"));F.idle(200)
 local day=light()
 F.shot("day")
 F.setLocalTime(18,56,CLEAR_DAY);F.idle(60)
 F.check("day light before 19:00",light()==day)
 F.idle(600)
 local sunset=light()
 F.check("sunset light starts in place",sunset~=day)
 F.check("the rules still see day",tod()==TIME_DAY)
 F.shot("sunset")
 for _,d in ipairs(TO_ROUTE) do F.step(d) end
 F.idle(200)
 F.check("Route 102",F.mapn()==17)
 F.check("sunset lasts on the route",light()==sunset)
 F.shot("sunset_route102")
 F.press("Start",2);F.idle(60)
 F.check("bag icon",F.selectStartIcon(USM_ICO_BAG))
 F.press("A",2);F.idle(180)
 F.check("bag open",F.taskLive(S.Task_BagMenu_HandleInput))
 for _=1,8 do if F.ow() and F.r8(S.sLockFieldControls)==0 then break end; F.press("B",2);F.idle(90) end
 F.idle(120)
 F.check("sunset lasts after the bag",light()==sunset)
 F.check("a house",warp(0,1,0,"house"))
 F.check("Petalburg again",warp(5,0,0,"petalburg_again"));F.idle(200)
 F.check("sunset lasts after a house",light()==sunset and tod()==TIME_DAY)
 F.press("Start",2);F.idle(60)
 F.check("save icon",F.selectStartIcon(USM_ICO_SAVE))
 for _=1,8 do F.press("A",2);F.idle(90) end
 F.idle(300)
 client.reboot_core();F.idle(240)
 F.check("Continue",F.boot() and F.grp()==0 and F.mapn()==0)
 F.idle(200)
 F.check("sunset lasts after Continue",light()==sunset)
 F.setLocalTime(21,56,CLEAR_DAY);F.idle(60)
 F.check("sunset light before 22:00",light()==sunset)
 F.idle(600)
 local night=light()
 F.check("night starts in place",night~=sunset and night~=day and tod()==TIME_NIGHT)
 F.shot("night")
 F.setLocalTime(5,56,CLEAR_DAY);F.idle(60)
 F.check("night light before 6:00",light()==night)
 F.idle(600)
 F.check("the day starts with the sunset light, in place",light()==sunset and tod()==TIME_DAY)
 F.shot("dawn")
 for _,d in ipairs(TO_ROUTE) do F.step(d) end
 F.idle(200)
 F.check("dawn lasts on the route",F.mapn()==17 and light()==sunset)
 F.setLocalTime(6,44,CLEAR_DAY+1);F.idle(60)
 F.check("dawn light before 6:48",light()==sunset)
 F.idle(600)
 F.check("day light after the first minute, in place",light()==day and tod()==TIME_DAY)
 F.finish()
end)
