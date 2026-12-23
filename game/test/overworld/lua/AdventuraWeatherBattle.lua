local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraWeatherBattle")
local function bg()
 local t={}
 for i=16,207 do local c=F.r16(S.gPlttBufferFaded+i*2);t[#t+1]=string.char(c&255,c>>8) end
 return table.concat(t)
end
-- Day 3: intense sun by day and a clear night in Johto (see GetDynamicWeather).
local function clock(m,s)
 local b=F.sb2();F.w16(b+14,1);F.w8(b+16,30+m);F.w8(b+17,s);F.w8(b+18,0)
end
local function inBattle() return F.cb2()==(S.BattleMainCB2&~1) end
local function ctrl()return F.r32(S.gBattlerControllerFuncs)&~1 end
local function isAction()
 for _,p in ipairs(S.ActionInputFunctions) do if ctrl()==(p&~1) then return true end end
 return false
end
local function steer(want)
 for _=1,8 do
  local cur=F.r8(S.gActionSelectionCursor)
  if cur==want then return true end
  local key
  if (cur&1)~=(want&1) then key=(cur&1)<(want&1) and "Right" or "Left"
  else key=(cur&2)<(want&2) and "Down" or "Up" end
  F.press(key,2);F.idle(10)
 end
 return F.r8(S.gActionSelectionCursor)==want
end
local function d(n)return (n//100)%10,(n//10)%10,n%10 end
local function warpToCoords(grp,map,x,y)
 for _=1,4 do
  F.dbg();F.sel(0);F.sel(1);F.idle(20)
  F.spin(d(grp));F.spin(d(map));F.press("A",2)
  for _=1,400 do
   F.w8(S.sWarpDestination+2,0xFF)
   F.w16(S.sWarpDestination+4,x);F.w16(S.sWarpDestination+6,y)
   F.idle(1)
   local px,py=F.pos()
   if F.ow() and F.grp()==grp and F.mapn()==map and px==x and py==y then F.idle(90);return true end
  end
  F.bOut(5)
 end
 return false
end
F.run(function()
 F.check("own save boots",F.boot())
 F.dbg();F.sel(3);F.sel(1);F.idle(20)
 F.spin(0,0,1);F.idle(20);F.spin(0,5,0);F.idle(60);F.bOut(4)
 F.check("party seeded",F.r8(S.gPartiesCount)>0,"count="..F.r8(S.gPartiesCount))
 F.check("Route37 tall grass reached",warpToCoords(83,3,15,30))
 clock(10,0);F.idle(240)
 F.check("daytime intense sun on eligible map",F.r8(S.gTimeOfDay)==1 and F.r8(F.sb1()+0x2E)==12)
 local day=bg()
 local started=false
 for i=1,800 do
  if inBattle() then started=true;break end
  F.step((i%2)==0 and "Up" or "Down")
 end
 F.check("wild battle starts",started)
 for i=1,3000 do
  if isAction() then break end
  F.idle(1);if i>300 and i%30==0 then F.press("B",2) end
 end
 F.check("wild battle action ready",inBattle() and isAction())
 clock(19,59);F.idle(180)
 F.check("battle crosses minute 20",inBattle() and F.r8(F.sb2()+16)%30>=20)
 F.check("battle remains uninterrupted with prior weather",inBattle() and F.r8(F.sb1()+0x2E)==12)
 local back=false
 for _=1,4 do
  if not inBattle() then break end
  if isAction() then F.w16(S.gBattleMons+32,50);if steer(3) then F.press("A",2) end end
  for i=1,400 do F.idle(1);if not inBattle() or (i>60 and isAction()) then break end;if i%30==0 then F.press("B",2) end end
 end
 for i=1,3000 do F.idle(1);if F.ow() and F.r8(S.sLockFieldControls)==0 then back=true;break end;if i%30==0 then F.press("B",2) end end
 F.check("returns to field",back)
 F.idle(240)
 F.check("night active on return",F.r8(S.gTimeOfDay)==3)
 F.check("night forecast applied after battle",F.r8(F.sb1()+0x2E)==0 and F.r8(S.gWeather+0x210)==0)
 F.check("outdoor palette changes after battle",bg()~=day)
 F.shot("weather_night_after_battle")
 F.finish()
end)
