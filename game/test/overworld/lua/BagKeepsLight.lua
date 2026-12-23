-- Opening the bag must not touch anything outside it. While it loaded, the bag's list moved a cursor
-- animation that did not exist yet and wrote past the end of gComfyAnims. The first byte there is
-- sSunset, so the map came back with the sunset light of companions.c, by day or by night, until the
-- next map load cleared it. Real input opens the bag with 1 and with 9 kinds of item (the second needs
-- the scroll thumb), then walks from Petalburg City to Route 102 and back.
local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"BagKeepsLight")
local COMFY_ANIMS_SIZE,COMFY_ANIM_SIZE=8*32,32
local ITEMS={28,29,30,31,32,33,34,35,36}
local USM_ICO_BAG,TIME_DAY,TIME_NIGHT=2,1,3
-- Clear by day and by night in Hoenn (see GetDynamicWeather).
local CLEAR_DAY=4
local REVERSE={Up="Down",Down="Up",Left="Right",Right="Left"}
-- Petalburg City, from the Mart door (25,13) to Route 102.
local TO_ROUTE={"Right","Right","Down","Down","Down","Right","Right","Right","Right","Right"}

local function past()
 local t={}
 for i=0,COMFY_ANIM_SIZE-1 do t[#t+1]=string.format("%02X",F.r8(S.gComfyAnims+COMFY_ANIMS_SIZE+i)) end
 return table.concat(t)
end
-- Background palettes 1-6, as drawn.
local function light()
 local t={}
 for i=16,111 do t[#t+1]=string.format("%04X",F.r16(S.gPlttBufferFaded+i*2)) end
 return table.concat(t)
end
local function giveItems(first,last)
 local b={}
 for i=first,last do for _,v in ipairs({0x44,ITEMS[i],0,1,0}) do b[#b+1]=v end end
 b[#b+1]=0x02
 local buf=S.gStringVar4+900
 for i,v in ipairs(b) do F.w8(buf+i-1,v) end
 F.w8(S.sGlobalScriptContext,0);F.w8(S.sGlobalScriptContext+1,1)
 F.w32(S.sGlobalScriptContext+4,0)
 F.w32(S.sGlobalScriptContext+S.ScriptCtx.scriptPtr,buf)
 F.w8(S.sGlobalScriptContextStatus,0)
 F.idle(60)
end
local function useBag(tag)
 F.press("Start",2);F.idle(60)
 F.check(tag..": bag icon",F.selectStartIcon(USM_ICO_BAG))
 F.press("A",2);F.idle(180)
 F.check(tag..": bag open",F.taskLive(S.Task_BagMenu_HandleInput))
 for _=1,8 do F.press("Down",2);F.idle(12) end
 F.shot(tag.."_bag")
 F.press("Right",2);F.idle(60)
 F.press("Left",2);F.idle(60)
 for _=1,8 do if F.ow() and F.r8(S.sLockFieldControls)==0 then break end; F.press("B",2);F.idle(90) end
 F.idle(120)
end
local function walk(path) for _,d in ipairs(path) do F.step(d) end end
local function back(path) for i=#path,1,-1 do F.step(REVERSE[path[i]]) end end

F.run(function()
 F.check("boot",F.boot())
 F.holdWildSpawns()
 for _,case in ipairs({{12,TIME_DAY,"day",1,1},{23,TIME_NIGHT,"night",2,#ITEMS}}) do
  local tag=case[3]
  F.setLocalTime(case[1],0,CLEAR_DAY)
  F.check(tag..": Petalburg",F.warpTo(0,0,0,0,0,0,0,0,5,0,0,tag))
  giveItems(case[4],case[5]);F.idle(200)
  F.check(tag..": hour",F.r8(S.gTimeOfDay)==case[2])
  local memory,before=past(),light()
  useBag(tag)
  F.check(tag..": nothing written past gComfyAnims",past()==memory,memory.." -> "..past())
  F.check(tag..": no sunset",F.r8(S.sSunset)==0)
  F.check(tag..": same light after the bag",light()==before)
  F.shot(tag.."_after_bag")
  walk(TO_ROUTE);F.idle(200)
  F.check(tag..": Route 102",F.grp()==0 and F.mapn()==17)
  F.check(tag..": same light on the route",light()==before)
  F.shot(tag.."_route102")
  back(TO_ROUTE);F.idle(200)
  F.check(tag..": back in Petalburg",F.mapn()==0)
  F.check(tag..": same light back in the city",light()==before)
 end
 F.finish()
end)
