local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HoennFrontierGate")
F.run(function()
  F.check("own new game starts in Hoenn",F.boot(25,true))
  F.idle(1100)
  -- Skip the Frontier reception's unrelated first-visit tour in this disposable fixture.
  F.w16(F.sb1()+S.SaveBlock1.vars+(0x40D0-0x4000)*2,1)
  local reached=F.warpTo(0,2,6,0,5,0,0,0,1,26,50,"frontier_reception")
  F.check("controlled fixture reaches Frontier reception",reached)
  for _=1,50 do
    if F.r8(S.sLockFieldControls)==0 then break end
    F.press("A",2);F.idle(25)
  end
  F.step("Up"); F.idle(100); F.step("Up"); F.idle(180)
  local x,y=F.pos();F.L(string.format("dock arrival=%d/%d (%d,%d)",F.grp(),F.mapn(),x,y))
  F.check("reception exit reaches Frontier dock",F.grp()==26 and F.mapn()==4)
  F.check("approach Frontier hub shuttle",F.leg(26,61))
  F.face("Left");F.press("A",2);F.idle(90)
  F.shot("locked_shuttle")
  for _=1,20 do F.press("A",2);F.idle(25) end
  F.check("Frontier shuttle cannot enter hub before authorization",F.grp()==26 and F.mapn()==4,
    "map="..F.grp().."/"..F.mapn())
  F.finish()
end)
