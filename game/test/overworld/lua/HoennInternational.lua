local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HoennInternational")
local CHAMP, UNLOCK, AQUA, HIDE_BIRCH = 0xA4A, 0xDD6, 0x61, 0x2D1
local function flag(id)
  local a=F.sb1()+S.SaveBlock1.flags+id//8
  return (F.r8(a)&(1<<(id%8)))~=0
end
local function setflag(id, value)
  local a=F.sb1()+S.SaveBlock1.flags+id//8
  local m=1<<(id%8)
  F.w8(a,value and (F.r8(a)|m) or (F.r8(a)&(~m&0xFF)))
end
local function allCaught()
  for i=0,128 do F.w8(F.sb1()+S.SaveBlock1.dexCaught+i,0xFF) end
end
local function talkBirch()
  if not F.leg(6,5) then return false end
  F.face("Up"); F.press("A",2); F.idle(90)
  for _=1,20 do F.press("A",2); F.idle(25) end
  return true
end
F.run(function()
  F.check("own new game starts in Hoenn",F.boot(25,true))
  F.idle(1100)
  setflag(HIDE_BIRCH,false)
  F.check("debug fixture reaches Birch lab",F.warpTo(0,0,1,0,0,4,0,0,0,1,4,"birch_lab"))
  F.shot("birch_before")
  F.check("Birch interaction before requirements",talkBirch())
  F.check("Birch does not unlock early",not flag(UNLOCK))
  setflag(CHAMP,true)
  allCaught()
  F.check("Birch interaction after requirements",talkBirch())
  F.shot("birch_after")
  F.check("Birch grants persistent international authorization",flag(UNLOCK))
  setflag(AQUA,true)
  F.check("debug fixture reaches Slateport ferry",
    F.warpTo(0,0,9,0,0,9,0,0,0,9,9,"slateport_harbor"))
  F.shot("ferry_before")
  F.check("ferry attendant approached",F.leg(8,11))
  F.face("Up"); F.press("A",2); F.idle(90)
  F.check("ferry offers international hub",F.pick(0,"international_ferry",15))
  for _=1,30 do F.press("A",2);F.idle(25); if F.grp()==100 then break end end
  F.check("ferry reaches international hub",F.grp()==100,
    "map="..F.grp().."/"..F.mapn())
  F.finish()
end)
