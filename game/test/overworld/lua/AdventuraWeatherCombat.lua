local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraWeatherCombat")
local C={normal={1,0,0},sun={3,12,8},rain={16,3,1},hail={18,4,64},trainer={16,3,1},script={0,5,1}}
local name=os.getenv("WEATHER_CASE") or "normal"
local c=C[name]
if not c then error("unknown case "..name) end
local function clock(day,minute)
 local total=day*30+minute
 local b=F.sb2();F.w16(b+14,total//60);F.w8(b+16,total%60);F.w8(b+17,0);F.w8(b+18,0)
end
local function d(n)return (n//100)%10,(n//10)%10,n%10 end
local function inBattle() return F.cb2()==(S.BattleMainCB2&~1) end
local function isAction()
 local p=F.r32(S.gBattlerControllerFuncs)&~1
 for _,v in ipairs(S.ActionInputFunctions) do if p==(v&~1) then return true end end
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
 return false
end
local function warp(grp,map,x,y)
 for _=1,4 do
  F.dbg();F.sel(0);F.sel(1);F.idle(20);F.spin(d(grp));F.spin(d(map));F.press("A",2)
  for _=1,400 do
   F.w8(S.sWarpDestination+2,0xFF);F.w16(S.sWarpDestination+4,x);F.w16(S.sWarpDestination+6,y);F.idle(1)
   local px,py=F.pos()
   if F.ow() and F.grp()==grp and F.mapn()==map and px==x and py==y then F.idle(90);return true end
  end
  F.bOut(5)
 end
 return false
end
local function setScriptWeather()
 local ptr=S.gStringVar4+900
 local bytes={0xA4,5,0,0xA5,0x02}
 for i,v in ipairs(bytes) do F.w8(ptr+i-1,v) end
 F.w8(S.sGlobalScriptContext,0);F.w8(S.sGlobalScriptContext+1,1)
 F.w32(S.sGlobalScriptContext+4,0)
 F.w32(S.sGlobalScriptContext+S.ScriptCtx.scriptPtr,ptr)
 F.w8(S.sGlobalScriptContextStatus,0)
 F.idle(240)
end
F.run(function()
 F.check("own save boots",F.boot())
 F.dbg();F.sel(3);F.sel(1);F.idle(20);F.spin(0,0,1);F.idle(20);F.spin(0,5,0);F.idle(60);F.bOut(4)
 F.check("party seeded",F.r8(S.gPartiesCount)>0)
 clock(c[1],10)
 local x,y=name=="trainer" and 29 or 15,name=="trainer" and 27 or 30
 F.check("Route37 reached",warp(83,3,x,y));F.idle(600)
 if name=="script" then setScriptWeather() end
 local field=F.r8(F.sb1()+0x2E)
 F.check(name.." environmental weather",field==c[2],"field="..field)
 local started=false
 if name=="trainer" then
  F.face("Left");F.press("A",2)
  for i=1,4000 do
   if inBattle() then started=true;break end
   if i%20==0 then F.press("A",2) else F.idle(1) end
  end
 else
  for i=1,1000 do if inBattle() then started=true;break end;F.step((i%2)==0 and "Up" or "Down") end
 end
 F.check(name..(name=="trainer" and " trainer battle starts" or " wild battle starts"),started)
 local ready=false
 for i=1,3000 do if isAction() then ready=true;break end;F.idle(1);if i>300 and i%30==0 then F.press("B",2) end end
 F.check(name.." action ready",inBattle() and ready)
 local weather=F.r16(S.gBattleWeather)
 F.L(string.format("WEATHER %s field=%d battle=0x%X",name,field,weather))
 F.check(name.." initial battle weather",weather==c[3],string.format("actual=0x%X expected=0x%X",weather,c[3]))
 local sprites,tiles,heap=0,0,0
 for i=0,S.Sprite.count-1 do if F.r8(S.gSprites+i*S.Sprite.stride+S.Sprite.inUse)&1~=0 then sprites=sprites+1 end end
 for i=0,127 do
  local v=F.r8(S.sSpriteTileAllocBitmap+i)
  while v>0 do tiles=tiles+(v&1);v=v>>1 end
 end
 local p=S.gHeap
 for _=1,1024 do
  if F.r16(p)&1~=0 then heap=heap+(F.r32(p+4)&0x3FFFF) end
  p=F.r32(p+12);if p==S.gHeap then break end
 end
 local oam=F.r8(S.sOamDummyIndex)
 F.L(string.format("BATTLE_RESOURCE %s sprites=%d/64 oam=%d/128 obj_tiles=%d/1024 heap_payload=%d/115968",name,sprites,oam,tiles,heap))
 F.check("battle resources within sampled pools",sprites<64 and oam<128 and tiles<=1024 and heap<115968)
 F.shot(name.."_battle")
 if name=="trainer" then F.finish();return end
 if name=="sun" then
  clock(3,19);F.idle(180);clock(3,20);F.idle(180)
  F.check("period changes inside battle",inBattle() and F.r8(F.sb2()+16)%30>=20)
  F.check("battle sun not overwritten",F.r16(S.gBattleWeather)==c[3])
 end
 for _=1,8 do
  if not inBattle() then break end
  if isAction() then F.w16(S.gBattleMons+32,50);if steer(3) then F.press("A",2) end end
  for i=1,400 do F.idle(1);if not inBattle() or (i>60 and isAction()) then break end;if i%30==0 then F.press("B",2) end end
 end
 local back=false
 for i=1,3000 do F.idle(1);if F.ow() and F.r8(S.sLockFieldControls)==0 then back=true;break end;if i%30==0 then F.press("B",2) end end
 F.check("returns to field",back);F.idle(300)
 local expected=name=="sun" and 0 or c[2]
 F.check("field weather not polluted by battle",F.r8(F.sb1()+0x2E)==expected and F.r8(S.gWeather+0x210)==expected,
  string.format("saved=%d current=%d expected=%d",F.r8(F.sb1()+0x2E),F.r8(S.gWeather+0x210),expected))
 F.finish()
end)
