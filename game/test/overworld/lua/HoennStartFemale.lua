local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HoennStartFemale")
-- PW_STARTER_EGG=1 plays the names that bring the special Egg. Any other name starts with no Pokémon.
local EGGS = os.getenv("PW_STARTER_EGG") == "1" and 1 or 0
F.starterEgg = EGGS == 1

F.run(function()
  client.speedmode(800)
  F.idle(300)
  local genderMenu=false
  for _=1,4000 do
    if F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then genderMenu=true;break end
    F.press("A",2);F.idle(13);F.press("Start",2);F.idle(13)
  end
  F.check("Birch presentation reaches gender selection",genderMenu)
  if not genderMenu then F.finish();return end
  F.press("Down",2);F.idle(200)
  F.check("female cursor selected",F.mcur()==1,"cursor="..F.mcur())
  F.press("A",2);F.idle(90)
  F.check("female gender stored",F.r8(F.sb2()+S.SaveBlock2.playerGender)==1)
  local reached = F.boot(25, true)
  F.check("new game starts in Hoenn truck, without region selector", reached and F.grp()==25 and F.mapn()==40,
    "map="..F.grp().."/"..F.mapn())
  if not reached then F.finish(); return end
  F.check("new game records Hoenn active region", F.r8(F.sb2()+S.SaveBlock2.currentRegion)==3)
  F.check("only the named player begins with the special egg", F.r8(S.gPartiesCount)==EGGS and (F.r8(S.gParties+19)&4)==4*EGGS)
  F.shot("hoenn_truck")
  F.idle(1100)
  F.check("truck introduction releases player", F.ensureFree())
  local x,y=F.pos()
  F.L(string.format("truck before exit pos=(%d,%d)",x,y))
  F.check("truck reaches introduction trigger", F.leg(3,2))
  F.idle(120)
  F.check("original Hoenn arrival state initialized", F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)~=0)
  F.check("truck exit reached", F.leg(4,2))
  F.idle(300)
  local ex,ey=F.pos(); F.L(string.format("after exit tile pos=(%d,%d) map=%d/%d",ex,ey,F.grp(),F.mapn()))
  F.step("Right"); F.idle(300)
  F.check("truck exits to Littleroot Town", F.grp()==0 and F.mapn()==9,
    "map="..F.grp().."/"..F.mapn())
  F.shot("littleroot_arrival")
  -- The mother's lines name the player. Since 9.4 adds the appearance picker, the boot pulses
  -- reach a preset name (EASTON) instead of "A", and the longer name needs ~36 pulses at MID
  -- text speed (34 on 9.2). The budget leaves room for any preset; the map test still decides.
  for _=1,60 do
    F.press("B",2); F.idle(35)
    if F.grp()==1 and F.mapn()==2 then break end
  end
  F.check("mother leads player to May family home", F.grp()==1 and F.mapn()==2,
    "map="..F.grp().."/"..F.mapn())
  F.check("Hoenn household introduction advanced",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=3)
  F.idle(240)
  for _=1,80 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=4 then break end
    F.press("A",2); F.idle(35)
  end
  local hx,hy=F.pos(); F.L(string.format("family home pos=(%d,%d) intro=%d",hx,hy,
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)))
  F.check("player can approach upstairs after mother scene", F.leg(2,2))
  F.step("Up"); F.idle(200)
  F.check("original mother scene leads to upstairs clock", F.grp()==1 and F.mapn()==3,
    "map="..F.grp().."/"..F.mapn())
  F.check("clock can be approached", F.leg(3,2))
  F.face("Up"); F.press("A",2); F.idle(60)
  for _=1,60 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=6 then break end
    F.press("Up",2); F.idle(8); F.press("A",2); F.idle(30)
  end
  F.check("original wall clock advances Hoenn family story",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=6)
  for _=1,80 do if F.r8(S.sLockFieldControls)==0 then break end; F.press("A",2); F.idle(25) end
  F.L("upstairs lock="..F.r8(S.sLockFieldControls))
  F.check("player returns to stairs", F.leg(1,1))
  F.step("Up"); F.idle(150)
  F.check("player returns to family home downstairs", F.grp()==1 and F.mapn()==2,
    "map="..F.grp().."/"..F.mapn())
  for _=1,110 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=7 then break end
    F.press("A",2); F.idle(30)
  end
  F.check("original mother dialogue mentions Norman in Petalburg broadcast",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=7)
  F.shot("norman_broadcast")
  F.finish()
end)
