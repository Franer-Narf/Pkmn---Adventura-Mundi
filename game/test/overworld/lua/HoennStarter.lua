local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HoennStarter")
-- PW_STARTER_EGG=1 plays the names that bring the special Egg. Any other name starts with no Pokémon.
local EGGS = os.getenv("PW_STARTER_EGG") == "1" and 1 or 0
local STARTER = S.gParties + EGGS * S.Pokemon.size
F.starterEgg = EGGS == 1
local function partyIsRight()
  return F.r8(S.gPartiesCount) == EGGS + 1 and (EGGS == 0 or F.r8(S.gParties + 19) & 4 ~= 0) and F.r8(STARTER + 19) & 4 == 0
end

F.run(function()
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
    if F.grp()==1 and F.mapn()==0 then break end
  end
  F.check("mother leads player to Brendan family home", F.grp()==1 and F.mapn()==0,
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
  F.check("player can approach upstairs after mother scene", F.leg(8,2))
  F.step("Up"); F.idle(200)
  F.check("original mother scene leads to upstairs clock", F.grp()==1 and F.mapn()==1,
    "map="..F.grp().."/"..F.mapn())
  F.check("clock can be approached", F.leg(5,2))
  F.face("Up"); F.press("A",2); F.idle(60)
  for _=1,60 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=6 then break end
    F.press("Up",2); F.idle(8); F.press("A",2); F.idle(30)
  end
  F.check("original wall clock advances Hoenn family story",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=6)
  for _=1,80 do if F.r8(S.sLockFieldControls)==0 then break end; F.press("A",2); F.idle(25) end
  F.L("upstairs lock="..F.r8(S.sLockFieldControls))
  F.check("player returns to stairs", F.leg(7,1))
  F.step("Up"); F.idle(150)
  F.check("player returns to family home downstairs", F.grp()==1 and F.mapn()==0,
    "map="..F.grp().."/"..F.mapn())
  for _=1,110 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=7 then break end
    F.press("A",2); F.idle(30)
  end
  F.check("original mother dialogue mentions Norman in Petalburg broadcast",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4092-0x4000)*2)>=7)
  for _=1,20 do F.press("A",2);F.idle(25) end
  F.check("leave original family home",F.leg(8,8))
  F.step("Down");F.idle(200)
  F.check("return to Littleroot after Norman broadcast",F.grp()==0 and F.mapn()==9,
    "map="..F.grp().."/"..F.mapn())
  local x,y=F.pos();F.L(string.format("town after home pos=(%d,%d)",x,y))
  F.check("walk to rival family home",F.route({{14,9}},"rival_home"))
  F.step("Up");F.idle(200)
  F.check("enter May family home",F.grp()==1 and F.mapn()==2,
    "map="..F.grp().."/"..F.mapn())
  local rx,ry=F.pos();F.L(string.format("rival home pos=(%d,%d)",rx,ry))
  for _=1,100 do
    if F.r8(S.sLockFieldControls)==0 then break end
    F.press("A",2);F.idle(25)
  end
  F.L("rival house lock="..F.r8(S.sLockFieldControls))
  F.check("climb rival family stairs",F.leg(2,2))
  F.step("Up");F.idle(180)
  F.check("rival upstairs reached",F.grp()==1 and F.mapn()==3,
    "map="..F.grp().."/"..F.mapn())
  F.check("approach rival Poke Ball",F.leg(5,3))
  F.face("Down");F.press("A",2);F.idle(90)
  for _=1,80 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x408D-0x4000)*2)>=3 then break end
    F.press("A",2);F.idle(25)
  end
  F.check("traditional rival meeting advances story",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x408D-0x4000)*2)>=3)
  for _=1,80 do
    if F.r8(S.sLockFieldControls)==0 then break end
    F.press("A",2);F.idle(25)
  end
  F.check("leave rival upstairs",F.leg(1,1))
  F.step("Up");F.idle(160)
  F.check("rival downstairs reached",F.grp()==1 and F.mapn()==2,
    "map="..F.grp().."/"..F.mapn())
  F.check("walk to rival front door",F.leg(2,8))
  F.step("Down");F.idle(180)
  F.check("return to Littleroot after rival meeting",F.grp()==0 and F.mapn()==9,
    "map="..F.grp().."/"..F.mapn())
  local x,y=F.pos();F.L(string.format("town before Route101 pos=(%d,%d)",x,y))
  F.check("approach north exit after rival meeting",F.route({{11,9},{11,1}},"route101"))
  for _=1,45 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x4050-0x4000)*2)>=2 then break end
    F.press("A",2);F.idle(25)
  end
  F.check("twin sends player to rescue Birch",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4050-0x4000)*2)>=2)
  F.step("Up");F.idle(150);F.step("Up");F.idle(150)
  F.check("first Hoenn route entered",F.grp()==0 and F.mapn()==16,
    "map="..F.grp().."/"..F.mapn())
  local qx,qy=F.pos();F.L(string.format("Route101 entry pos=(%d,%d)",qx,qy))
  for _=1,100 do
    if F.r16(F.sb1()+S.SaveBlock1.vars+(0x4060-0x4000)*2)>=2 then break end
    F.press("A",2);F.idle(25)
  end
  F.check("Birch rescue scene advances to starter bag",
    F.r16(F.sb1()+S.SaveBlock1.vars+(0x4060-0x4000)*2)>=2)
  for _=1,45 do
    if F.r8(S.sLockFieldControls)==0 then break end
    F.press("A",2);F.idle(25)
  end
  local bx,by=F.pos();F.L(string.format("Birch rescue pos=(%d,%d) lock=%d",bx,by,F.r8(S.sLockFieldControls)))
  F.check("approach Birch starter bag",F.leg(7,15))
  F.face("Up");F.press("A",2);F.idle(180)
  F.press("A",2);F.idle(120)
  F.shot("starter_confirmation")
  F.press("A",2);F.idle(500)
  F.L(string.format("after choosing starter cb2=%08X party=%d battlers=%d battleSpecies=%d",
    F.cb2(),F.r8(S.gPartiesCount),F.battlers(),F.r16(S.gBattleMons)))
  F.check("traditional starter is Torchic in first battle",
    F.r8(S.gPartiesCount)==EGGS+1 and F.r16(S.gBattleMons)==255)
  F.check("Birch rescue stays a wild tutorial with a level 2 Zigzagoon",
    F.battleFlags() & (1 << 4) ~= 0 and F.battleFlags() & (1 << 3) == 0
    and F.r8(S.gParties + 6 * S.Pokemon.size + S.Pokemon.level) == 2)
  for _=1,220 do
    if F.grp()==1 and F.mapn()==4 then break end
    F.press("A",2);F.idle(25)
  end
  F.L(string.format("battle finish map=%d/%d outcome=%d party=%d",
    F.grp(),F.mapn(),F.outcome(),F.r8(S.gPartiesCount)))
  F.check("first battle is won",F.outcome()==1)
  F.check("first rescue battle leads to Birch lab",F.grp()==1 and F.mapn()==4)
  F.check("the starter, and the egg if any, remain in global party",partyIsRight())
  local yesno=0
  for _=1,160 do
    local labState=F.r16(F.sb1()+S.SaveBlock1.vars+(0x4084-0x4000)*2)
    if labState>=3 and F.r8(S.sLockFieldControls)==0 then break end
    if F.taskLive(S.Task_HandleYesNoInput) or F.taskLive(S.Task_HandleMultichoiceInput)
       or F.taskLive(S.Task_CallYesOrNoCallback) then
      yesno=yesno+1
      if yesno==1 then F.press("Down",2);F.idle(12)
      else F.press("Up",2);F.idle(12) end
      F.press("A",2);F.idle(35)
    else
      F.press("A",2);F.idle(25)
    end
  end
  local labState=F.r16(F.sb1()+S.SaveBlock1.vars+(0x4084-0x4000)*2)
  F.L(string.format("lab state=%d yesno=%d lock=%d",labState,yesno,F.r8(S.sLockFieldControls)))
  F.check("Birch gives starter and directs first Hoenn campaign",labState>=3 and F.r8(S.sLockFieldControls)==0)
  F.check("the starter, and the egg if any, stay in party after delivery",partyIsRight())
  local before={}
  for i=0,199 do before[i]=F.r8(S.gParties+i) end
  F.press("Start",2);F.idle(60)
  local saveIcon=F.selectStartIcon(7)
  F.check("Save action available in Hoenn introduction",saveIcon)
  if saveIcon then
    for _=1,8 do F.press("A",2);F.idle(90) end
    F.idle(300)
    client.reboot_core();F.idle(240)
    F.check("Continue loads own Hoenn game",F.boot(1,true) and F.grp()==1 and F.mapn()==4)
    F.check("Continue retains Hoenn identity and format",
      F.r8(F.sb2()+S.SaveBlock2.currentRegion)==3
      and F.r8(F.sb2()+S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
      and F.r8(F.sb2()+0xF2C)==65 and F.r8(F.sb2()+0xF2D)==77
      and F.r8(F.sb2()+0xF2E)==78 and F.r8(F.sb2()+0xF2F)==68)
    local same=partyIsRight()
    for i=0,199 do if before[i]~=F.r8(S.gParties+i) then same=false;break end end
    F.check("Continue preserves the party byte-for-byte",same)
  end
  F.shot("starter_continue")
  F.finish()
end)
