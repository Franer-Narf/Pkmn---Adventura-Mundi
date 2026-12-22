-- Focused 1.2 regression: first regional entry keeps the current global party.
-- Starter scenes remain under 1.3/1.4; this case stops before choosing one.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "GlobalTeamOpenings")
local attendants = {11, 16, 21}
local function party() return S.gParties end
local function count() return F.r8(S.gPartiesCount) end
local function bytes(addr, n)
  local t={}
  for i=0,n-1 do t[#t+1]=string.char(F.r8(addr+i)) end
  return table.concat(t)
end
local function flag(id)
  local addr=F.sb1()+S.SaveBlock1.flags+id//8
  F.w8(addr,F.r8(addr)|(1<<(id%8)))
end
local function drain()
  for _=1,70 do
    F.press("B",2);F.idle(20)
    if F.ensureFree() then return true end
  end
  return false
end
local function setupParty()
  F.dbg();F.idle(50);F.sel(2);F.idle(50)
  for _=1,9 do F.press("Down",3);F.idle(16) end
  F.press("A",3);F.idle(180)
  return drain() and count()==1
end
local function menuYes()
  for _=1,65 do
    for i=0,S.Task.count-1 do
      local a=S.gTasks+i*S.Task.stride
      local fn=F.r32(a+S.Task.func)&0xFFFFFFFE
      if F.r8(a+S.Task.isActive)~=0 and
         (fn==S.Task_HandleYesNoInput or fn==S.Task_HandleMultichoiceInput or fn==S.Task_CallYesOrNoCallback) then
        for _=1,8 do
          if F.mcur()==0 then F.press("A",2);F.idle(45);return true end
          F.press("Up",2);F.idle(12)
        end
      end
    end
    F.press("A",2);F.idle(25)
  end
  return false
end
local function travel(region)
  local x=attendants[region]
  if not F.route({{16,4},{x,4},{x,3}},"opening_gate_"..region) then return false end
  F.face("Up");F.press("A",3);F.idle(50)
  if not menuYes() then F.shot("opening_menu_stuck_"..region);return false end
  for _=1,65 do
    F.press("A",2);F.idle(24)
    if F.grp()~=100 then return true end
  end
  F.shot("opening_gate_stuck_"..region)
  return false
end
F.run(function()
  if not F.boot(100) then F.check("own new game boots",false);F.finish();return end
  F.grantInternational() -- the gates and the Hub Pass open with the Hoenn League
  flag(0xDCF);flag(0x51);flag(0xA4B)
  F.check("one Pokemon setup",setupParty())
  for region=1,3 do
    if F.grp()~=100 then
      F.check("return to hub fixture",F.warpTo(1,0,0,0,0,0,0,0,0,100,0,"opening_hub_"..region))
    end
    local before=bytes(party(),600)
    local box=bytes(F.r32(S.gPokemonStoragePtr),34144)
    local n=count()
    local entered=travel(region)
    F.check("original opening "..region.." accepts regional gate",entered)
    if not entered then break end
    F.idle(180)
    F.check("original opening "..region.." keeps global party",count()==n and bytes(party(),600)==before,
      "count="..count().." map="..F.grp().."/"..F.mapn())
    F.check("original opening "..region.." keeps PC boxes",bytes(F.r32(S.gPokemonStoragePtr),34144)==box)
  end
  F.finish()
end)
