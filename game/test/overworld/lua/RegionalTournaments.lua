-- Real league terminals and battle controllers. Fixture writes prepare parties,
-- account capacities, league flags and the virtual day. Every match is played.
local here = (debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,os.getenv("PW_CASE_NAME") or "RegionalTournaments")
local B=require("bank_pc_lib")(F,S)

local desks = {
  hoenn={id=0,g=16,m=10,x=7,y=2,catalog=S.sHoennTrainers,cap=13,league=0xA4A},
  johto={id=1,g=99,m=4,x=25,y=10,catalog=S.sJohtoTrainers,cap=13,league=0xA49},
  kanto={id=2,g=47,m=0,x=18,y=10,catalog=S.sKantoTrainers,cap=12,league=0xA48},
}
desks.sinnoh={id=4,g=108,m=7,x=7,y=2,catalog=S.sSinnohTrainers,cap=13}
desks.world={id=3,g=26,m=18,cap=37}
local name=os.getenv("PW_CUP") or "hoenn"
local worldMode=os.getenv("PW_WORLD_MODE") or "paid"
local desk=assert(desks[name])
local wallet, OPEN, MAX, PRIZE = 5061, 0x80000000, 999999999, 10000000

local function flag(id, enabled)
  local addr=F.sb1()+S.SaveBlock1.flags+id//8
  local mask=1<<(id%8)
  F.w8(addr,enabled and (F.r8(addr)|mask) or (F.r8(addr)&(~mask&255)))
end

local function state()
  local s=F.sb2()+S.SaveBlock2.competition
  return {day=F.r32(s), seed=F.r32(s+8), catalog=F.r16(s+12), count=F.r16(s+14),
          tried=F.r8(s+16),pending=F.r8(s+17),id=F.r8(s+18),wins=F.r8(s+19),status=F.r8(s+20)}
end

local function setResultClock()
  local s=F.sb2()
  F.w8(s+16,F.r8(s+16)//30*30+29)
  F.w8(s+17,59)
  F.w8(s+18,0)
  F.idle(90)
end

local function setBank(balance)
  F.w32(F.sb2()+S.SaveBlock2.bankAccount,balance==nil and 0 or (OPEN|balance))
end

local function disciplineMoney(balance)
  return F.money()==wallet and B.word()==(balance==nil and 0 or (OPEN|balance))
end

local function mon(side,slot)
  return S.gParties+(side*6+slot)*S.Pokemon.size
end

local function subword(addr,block,word)
  local pid=F.r32(addr)
  local offset=F.r8(S.sSubstructOffsets+24*block+pid%24)
  return F.r32(addr+32+12*offset+4*word) ~ pid ~ F.r32(addr+4)
end

local function setParty(level,move,count)
  for i=0,6*S.Pokemon.size-1 do F.w8(S.gParties+i,0) end
  F.w8(S.gPartiesCount,0)
  for i=1,count do
    local species = i==1 and 150 or 143
    local call=string.pack("<BI4BBI2I2I4I2I2I2I2B",
      0x23,S.ScrCmd_createmon|1,0,6,species,level,0x1E0000,move,0,0,0,2)
    local ptr,ctx=S.gStringVar4+960,S.sGlobalScriptContext
    for j=1,#call do F.w8(ptr+j-1,call:byte(j)) end
    F.w8(ctx,0);F.w8(ctx+1,1);F.w32(ctx+4,0)
    F.w32(ctx+S.ScriptCtx.scriptPtr,ptr)
    F.w8(S.sGlobalScriptContextStatus,0)
    F.idle(12)
  end
  return F.r8(S.gPartiesCount)==count
end

local function identity()
  local values={}
  for i=0,F.r8(S.gPartiesCount)-1 do
    local addr=mon(0,i)
    values[#values+1]=string.format("%08x:%08x:%03x",F.r32(addr),F.r32(addr+4),subword(addr,0,0)&0x7FF)
  end
  return table.concat(values,",")
end

local function onTurn()
  if F.cb2()~=(S.BattleMainCB2&~1) then return false end
  local controller=F.r32(S.gBattlerControllerFuncs)&~1
  for _,expected in ipairs(S.ActionInputFunctions) do
    if controller==(expected&~1) then return true end
  end
  return false
end

local function choose(row)
  F.idle(9)
  return B.choose(row)
end

local function openRegistrar()
  if F.grp()~=26 or F.mapn()~=18 then
    if not B.warp(26,18,11,16) then return false end
  end
  local function position()
    for i=0,15 do
      local obj=S.gObjectEvents+i*S.ObjectEvent.stride
      if F.r8(obj)&1~=0 and F.r8(obj+S.ObjectEvent.localId)==5 then
        return F.rs16(obj+S.ObjectEvent.x)-7,F.rs16(obj+S.ObjectEvent.y)-7
      end
    end
  end
  for _=1,20 do
    local x,y=position()
    if x and F.route({{11,12},{11,y},{x+1,y}},"registrar") then
      local nx,ny=position()
      if nx==x and ny==y then
        F.face("Left"); B.tap("A",8)
        if not B.unlocked() then return true end
      end
    end
    F.idle(25)
  end
  return false
end

local function deskMenu(d)
  if d.id==3 then return openRegistrar() end
  if F.grp()~=d.g or F.mapn()~=d.m then
    if not B.warp(d.g,d.m,d.x,d.y) then return false end
  end
  local x,y=F.pos()
  if x~=d.x or y~=d.y then return false end
  F.face("Up")
  return B.await(B.main,"A",600) and choose(1)
end

local function cupMenu() return B.await(B.main,"A",1000) end
local function exit() return B.await(B.unlocked,"B",1000) end
local function yesNo() return F.taskLive(S.Task_HandleYesNoInput) end
local function selectYes()
  F.idle(9)
  B.tap("A",20)
  return true
end
local function selectNo()
  F.idle(9)
  B.tap("B",20)
  return true
end

local function enter(confirm, ready)
  return choose(0) and B.await(yesNo,"A",800) and
    (not confirm and selectNo() and cupMenu() or confirm and selectYes() and
       B.await(yesNo,"A",800) and (ready and selectYes() or selectNo() and cupMenu()))
end

local function nextRound(ready)
  return choose(0) and B.await(yesNo,"A",800)
     and (ready and selectYes() or selectNo() and cupMenu())
end

local function readText(addr)
  local chars={}
  for i=0,31 do
    local ch=F.r8(addr+i)
    if ch==255 then break end
    chars[#chars+1]=string.char(ch)
  end
  return table.concat(chars)
end

local function tableView()
  if not (choose(1) and cupMenu() and choose(0)) then return false end
  F.idle(42)
  F.shot("quarterfinals")
  local pair={"",""}
  local changed={}
  for i=1,(name=="world" and 4300 or 1100) do
    local a,b=readText(S.gStringVar1),readText(S.gStringVar2)
    if a~="" and b~="" and (a~=pair[1] or b~=pair[2]) then
      pair={a,b}
      changed[a]=true;changed[b]=true
    end
    if B.main() then
      if i>20 then break end
    elseif i%35==1 then F.press("A",2) end
    F.idle(1)
  end
  local n=0
  for _ in pairs(changed) do n=n+1 end
  F.L("first-round distinct entrants: "..n)
  return n==(name=="world" and 32 or 8) and B.main() and choose(name=="world" and 5 or 3) and cupMenu()
end

local function hasGrownFrom(species,original)
  if species==original then return true end
  local evolution=F.r32(S.gSpeciesInfo+original*S.SpeciesInfo.stride+S.SpeciesInfo.evolutions)
  while evolution~=0 and F.r16(evolution)~=S.Evolution.endMethod do
    if hasGrownFrom(species,F.r16(evolution+S.Evolution.targetSpecies)) then return true end
    evolution=evolution+S.Evolution.stride
  end
  return false
end

local function verifyParty(reference)
  local id=F.r16(S.gTrainerBattleParameter+2)
  local found=false
  if name=="world" then
    for _,regional in pairs(desks) do
      if regional.catalog and regional.id < desks.world.id then
        for i=0,regional.cap-1 do
          if F.r16(regional.catalog+2*i)==id then found=true end
        end
      end
    end
    for i=0,1 do
      if F.r16(S.sWorldSpecialTrainers+2*i)==id then found=true end
    end
  else
    for i=0,desk.cap-1 do
      if F.r16(desk.catalog+2*i)==id then found=true;break end
    end
  end
  if not found or F.r32(S.gBattleTypeFlags)&~4~=8 or F.r8(S.gBattlersCount)~=2 then return false end
  local t=S.gTrainers+id*52
  local pointer=F.r32(t+8)
  local written=(F.r8(t+30)>>3)&7
  if written<1 or written>6 then return false end
  local count=0
  while count<6 and subword(mon(1,count),0,0)&0x7FF~=0 do count=count+1 end
  -- Ordinary Trainers' Pokemon evolve, and up to four others may join just before the last one.
  if count<written or count>math.min(6,written+4) then
    F.L(string.format("written=%d actual=%d",written,count))
    return false
  end
  for i=0,count-1 do
    local addr=mon(1,i)
    local speciesItem=subword(addr,0,0)
    local species=speciesItem&0x7FF
    local level=F.r8(addr+S.Pokemon.level)
    local slot=i==count-1 and written-1 or i<written-1 and i or nil
    local src=slot and pointer+slot*36
    local expected,item=src and F.r16(src+20) or 0,src and F.r16(src+22) or 0
    if (src and not hasGrownFrom(species,expected)) or speciesItem>>16~=item
      or level<(85*reference+99)//100 or level>math.min(100,(115*reference)//100)
      or F.r32(S.gSpeciesInfo+species*S.SpeciesInfo.stride+140)&0x200007~=0 then
      F.L(string.format("slot=%d src=%d/%d actual=%d/%d level=%d reference=%d",
        i,expected,item,species,speciesItem>>16,level,reference))
      return false
    end
  end
  F.L("trainer="..id.." party="..count.." written="..written.." reference="..reference)
  return true
end

local function win()
  for _=1,900 do
    if F.ow() then return cupMenu() end
    if onTurn() then
      local maxHP=F.r16(mon(0,0)+S.Pokemon.maxHP)
      F.w16(mon(0,0)+S.Pokemon.hp,maxHP)
      F.w16(S.gBattleMons+S.BattlePokemon.hp,maxHP)
      F.w16(S.gBattleMons+6,2000) -- speed at the controller, after scaling has been checked
      F.w16(S.gBattleMons+S.BattlePokemon.attack,2000)
      F.w32(S.gBattleMons+S.BattlePokemon.status1,0)
      if name=="world" then
        for i=0,3 do
          F.w16(S.gBattleMons+S.BattlePokemon.moves+2*i,332) -- Aerial Ace
          F.w8(S.gBattleMons+S.BattlePokemon.pp+i,40)
        end
      end
      local opponent=F.r16(S.gBattlerPartyIndexes+2)
      if opponent<6 then
        F.w16(mon(1,opponent)+S.Pokemon.hp,1)
        F.w16(S.gBattleMons+S.BattlePokemon.size+S.BattlePokemon.hp,1)
        F.w16(S.gBattleMons+S.BattlePokemon.size+S.BattlePokemon.attack,1)
        F.w16(S.gBattleMons+S.BattlePokemon.size+S.BattlePokemon.spAttack,1)
        if name=="johto" or name=="world" or name=="sinnoh" then
          -- Avoid Perish Song and reactive status effects in the pending-prize
          -- fixture. Its original roster was already checked at battle entry.
          local foe=S.gBattleMons+S.BattlePokemon.size
          for i=0,3 do
            F.w16(foe+S.BattlePokemon.moves+2*i,150) -- Splash
            F.w8(foe+S.BattlePokemon.pp+i,40)
          end
        end
      end
    end
    if F.cb2()==(S.CB2_UpdatePartyMenu&~1) then
      B.tap("B",12) -- Decline the optional switch between opponents.
    else
      B.tap("A",8)
    end
  end
  F.L(string.format("battle runner stalled: pc=%08x main=%08x field=%s outcome=%d",
    F.r32(S.gBattlescriptCurrInstr),F.cb2(),tostring(F.ow()),F.r8(S.gBattleOutcome)))
  return false
end

local function lose()
  for _=1,460 do
    if F.ow() then return cupMenu() end
    B.tap("A",8)
  end
  return false
end

local function advanceAndAnchorBank(balance)
  setResultClock()
  setBank(balance)
  -- A fixture credit starts with the existing interest service already settled.
  local s=F.sb2()
  local rolls=F.r32(s+152)
  local since=rolls*756+F.r16(s+14)*2+F.r8(s+16)//30
  F.w32(s+S.SaveBlock2.bankInterestDay,since+1)
  F.w32(s+S.SaveBlock2.bankInterestDay+4,0)
end

local function travel(target)
  local function travelMenu()
    return B.main() or yesNo() or F.taskLive(S.Task_CallYesOrNoCallback)
  end
  local function toHub()
    F.w16(F.sb1()+S.SaveBlock1.registeredItem,893) -- ITEM_HUB_RETURN
    B.tap("Select",65)
    return B.await(travelMenu,"A",1200) and choose(0)
      and B.await(function() return F.grp()==100 and F.mapn()==0 and B.unlocked() end,"A",2200)
  end
  local function cross(region,x)
    if not F.route({{16,4},{x,4},{x,3}},"cup-hub") then return false end
    F.face("Up")
    if not (B.await(travelMenu,"A",1200) and choose(1)
      and B.await(travelMenu,"A",1200) and choose(0)) then return false end
    return B.await(function()
      return F.grp()~=100 and F.r8(F.sb2()+S.SaveBlock2.currentRegion)==region and B.unlocked()
    end,"A",2600)
  end
  if target then
    local gates={[1]=11,[2]=16,[3]=21}
    return toHub() and cross(target,gates[target])
  end
  return toHub() and cross(2,16) and toHub() and cross(1,11)
    and toHub() and cross(3,21)
end

local function run()
  local sinnoh
  if name=="sinnoh" then
    sinnoh = require("sinnoh_story_lib")(F,S,B)
    F.w8(F.sb2()+S.SaveBlock2.currentRegion,4)
    F.w32(S.gCurrentRegion,4)
    sinnoh.setStory(40)
    sinnoh.setMark(0x4F7, false)
  end
  local base=state()
  local options=F.sb2()+S.SaveBlock2.optionsU16
  F.w16(options,F.r16(options)|0x600) -- SET battle style and short animations in the fixture.
  for _,d in pairs(desks) do
    if d.league then flag(d.league,d.id~=desk.id) end
  end
  -- Every account is open since v1.4, so a prize only stays pending when the bank is full.
  local startingBalance=name=="hoenn" and 0 or MAX-1
  advanceAndAnchorBank(startingBalance)

  if name=="hoenn" then
    if not F.check("the reused League terminal still opens the Battle Net menu",
      B.warp(desk.g,desk.m,desk.x,desk.y) and (function() F.face("Up");return B.await(B.main,"A",600) end)()
        and choose(0) and cupMenu() and F.r8(S.sMenu+S.Menu.maxCursorPos)==2
        and exit()) then F.shot("battle-net-desk"); return end
  end
  if not F.check("actual terminal is locked by this region's own League",
    deskMenu(desk) and B.await(B.unlocked,"A",800) and state().seed==base.seed) then return end
  for _,d in pairs(desks) do
    if d.league then flag(d.league,d.id==desk.id) end
  end
  if name=="hoenn" then
    -- An early v16 story fixture has neither the research clearance nor the pass
    -- of the older postgame fixture. Prepare only the prerequisites before travel.
    F.grantInternational()
    local intro=F.sb2()+S.SaveBlock2.introDoneBits
    F.w8(intro,F.r8(intro)|7)
    if F.keyItemSlot(893)<0 then
      F.runBytes({0x44,893&255,893>>8,1,0,2})
      F.idle(10)
    end
  end
  if name=="sinnoh" then sinnoh.setMark(0x4F7, true) end
  local count = name=="hoenn" and 6 or 1
  local level = name=="hoenn" and 100 or 70
  if not F.check("clearing just the local League opens the Cup",
    setParty(level,332,count) and deskMenu(desk) and cupMenu()) then return end
  local members=identity()
  local beforeExp=subword(mon(0,0),0,1)
  F.idle(8)
  F.shot("cup-menu")
  local declined=enter(false,false)
  local after=state()
  if not F.check("declining entry preserves the record and balances",
    declined and after.seed==base.seed and disciplineMoney(startingBalance),
    string.format("cancelled=%s day=%d tried=%d seed=%x old=%x bank=%x cash=%d",
      tostring(declined),after.day,after.tried,after.seed,base.seed,B.word(),F.money())) then
    F.shot("entry-diagnostic")
    return
  end
  if not F.check("confirming creates the regional eight-entrant draw",
    enter(true,false) and state().status==1 and state().wins==0 and state().id==desk.id
      and state().catalog==0x101+desk.id and state().count==desk.cap and tableView()) then return end
  local started=state()
  local launched=nextRound(true)
  local turned=launched and B.await(onTurn,"A",4700)
  local partyOK=turned and verifyParty(level)
  if not F.check("first actual singles round loads a complete eligible scaled team",partyOK,
    string.format("launch=%s turn=%s flags=%x trainer=%d callback=%08x battlers=%d",
      tostring(launched),tostring(turned),F.r32(S.gBattleTypeFlags),F.r16(S.gTrainerBattleParameter+2),
      F.cb2(),F.r8(S.gBattlersCount))) then
    F.shot("battle-diagnostic")
    return
  end
  F.shot("first-round")
  local returned=win()
  local current=state()
  local hp,maxHP=F.r16(mon(0,0)+S.Pokemon.hp),F.r16(mon(0,0)+S.Pokemon.maxHP)
  local earnedExp=subword(mon(0,0),0,1)
  if not F.check("real victory advances and heals without trainer money",
    returned and current.wins==1 and disciplineMoney(startingBalance) and identity()==members
      and hp==maxHP and (level==100 or earnedExp>beforeExp),
    string.format("return=%s outcome=%d wins=%d bank=%x cash=%d same=%s HP=%d/%d EXP=%d->%d",
      tostring(returned),F.r8(S.gBattleOutcome),current.wins,B.word(),F.money(),tostring(identity()==members),
      hp,maxHP,beforeExp,earnedExp)) then F.shot("result-diagnostic");return end
  if not F.check("ordinary Save/Continue keeps the active draw, account and party",
    exit() and B.saveContinue() and state().wins==1 and state().seed==started.seed
      and disciplineMoney(startingBalance) and identity()==members and deskMenu(desk) and cupMenu()) then return end
  if name=="hoenn" then
    if not F.check("real Hub Pass and all three gates preserve the team and active regional draw",
      exit() and travel() and identity()==members and state().wins==1 and state().seed==started.seed
        and disciplineMoney(startingBalance) and deskMenu(desk) and cupMenu()) then F.shot("gate-failure");return end
    setResultClock()
    F.check("changing virtual day preserves the tournament started yesterday",
      state().wins==1 and state().day==started.day and state().seed==started.seed)
  end
  for i=2,3 do
    if not F.check("round "..i.." uses the same catalog and advances by battle result",
      nextRound(true) and B.await(onTurn,"A",4700)
        and verifyParty(F.r8(mon(0,0)+S.Pokemon.level)) and win() and state().wins==i) then return end
  end
  F.idle(8)
  F.shot("final-result")
  if name=="hoenn" then
    F.check("regional final pays ten million once into the bank",
      state().status==3 and state().pending==0 and disciplineMoney(PRIZE)
      and choose(3) and cupMenu() and disciplineMoney(PRIZE))
  else
    F.check("the final preserves the full prize until the bank can receive it",
      state().status==3 and state().pending==(1<<desk.id) and disciplineMoney(startingBalance)
        and choose(3) and cupMenu() and disciplineMoney(startingBalance))
    F.check("pending prize forbids another registration without consuming it",
      choose(0) and cupMenu() and state().pending==(1<<desk.id) and state().seed==started.seed)
    if name=="johto" then
      if not F.check("Save/Continue keeps the pending Johto prize",
        exit() and B.saveContinue() and state().pending==(1<<desk.id) and state().status==3
          and state().seed==started.seed and disciplineMoney(startingBalance) and deskMenu(desk) and cupMenu()) then return end
      local other=desks.kanto
      flag(other.league,true)
      if not F.check("a pending Johto prize leaves the Kanto entry available",
        exit() and deskMenu(other) and cupMenu() and enter(false,false)
          and state().pending==(1<<desk.id) and exit() and deskMenu(desk) and cupMenu()) then return end
    end
    setBank(0)
    F.check("claiming from the actual terminal pays the whole prize once",
      choose(3) and cupMenu() and state().pending==0 and disciplineMoney(PRIZE)
        and choose(3) and cupMenu() and disciplineMoney(PRIZE))
  end

  if name=="hoenn" then
    if not F.check("latest day allows a fresh edition and confirmed withdrawal consumes the attempt",
      enter(true,false) and state().day>started.day and choose(2) and B.await(yesNo,"A",800)
        and selectNo() and cupMenu() and state().status==1 and choose(2) and B.await(yesNo,"A",800)
        and selectYes() and cupMenu() and state().status==2 and disciplineMoney(PRIZE)) then return end
    F.check("the same day refuses another entry after withdrawing", choose(0) and cupMenu() and state().status==2)
    if not (exit() and setParty(5,262,1)) then return end
    advanceAndAnchorBank(PRIZE)
    if not F.check("an actual defeat returns to its terminal, heals, and leaves both balances alone",
      deskMenu(desk) and cupMenu() and enter(true,true) and B.await(onTurn,"A",4700) and lose()
        and state().status==2 and state().wins==0 and disciplineMoney(PRIZE)
        and F.r16(mon(0,0)+S.Pokemon.hp)==F.r16(mon(0,0)+S.Pokemon.maxHP)) then return end
  end
  F.check("ordinary save persists the final bank credit and competition state",
    exit() and B.saveContinue() and disciplineMoney(PRIZE) and state().pending==0)
end

local function owedCaps()
  return F.r16(F.sb1()+S.SaveBlock1.vars+(0x40E5-0x4000)*2)
end

local function setOwedCaps(amount)
  F.w16(F.sb1()+S.SaveBlock1.vars+(0x40E5-0x4000)*2,amount)
end

local function itemPocket()
  return F.r32(S.gBagPockets), F.r16(S.gBagPockets+4)&0x3FF,
    F.r32(F.sb2()+S.SaveBlock2.encryptionKey)&0xFFFF
end

local function fillBag()
  local pointer,count,key=itemPocket()
  for i=0,count-1 do
    F.w16(pointer+4*i,28) -- Potion, no PP MAX stack to merge into.
    F.w16(pointer+4*i+2,1~key)
  end
end

local function bottleCaps()
  local pointer,count,key=itemPocket()
  local caps=0
  for i=0,count-1 do
    if F.r16(pointer+4*i)==72 then caps=caps+(F.r16(pointer+4*i+2)~key) end
  end
  return caps
end

local function worldClaim(choice)
  return choose(3) and cupMenu() and choose(choice) and cupMenu()
end

local function engineCall(name, ...)
  assert(B.unlocked(), "instrumental call requires free field controls")
  local args={S.gSpecialVar_0x8004,S.gSpecialVar_0x8005}
  for i,v in ipairs({...}) do F.w16(args[i],v) end
  local index=S["SPECIAL_Special_Competition"..name]
  local bytes=string.pack("<BI2I2B",0x26,0x800D,index,2)
  local ptr,ctx=S.gStringVar4+960,S.sGlobalScriptContext
  for i=1,#bytes do F.w8(ptr+i-1,bytes:byte(i)) end
  F.w8(ctx,0);F.w8(ctx+1,1);F.w32(ctx+4,0)
  F.w32(ctx+S.ScriptCtx.scriptPtr,ptr)
  F.w8(S.sGlobalScriptContextStatus,0)
  F.idle(2)
  return F.r16(S.gSpecialVar_Result)
end

local function playResults(count)
  for _=1,count do
    if engineCall("NextBattle")~=1 or engineCall("RecordResult",1)~=1
      or engineCall("RecordResult",1)~=0 then return false end
  end
  return true
end

local function firstPair()
  if engineCall("ReadMatch",0,0)~=1 then return nil end
  return string.format("%d/%d/%d",F.r16(S.gSpecialVar_0x8006),
    F.r16(S.gSpecialVar_0x8007),F.r16(S.gSpecialVar_0x8008))
end

local function runPhase8()
  local initial=state()
  local members=identity()
  local generation=F.r32(S.gSaveCounter)
  if not F.check("original 7.9 slot boots with the empty competition record and original balances",
    generation==23 and initial.status==0 and initial.tried==0 and initial.pending==0
      and disciplineMoney(12367) and F.r8(F.sb2()+S.SaveBlock2.currentRegion)==3) then return end
  for _,d in ipairs({desks.hoenn,desks.johto,desks.kanto}) do flag(d.league,true) end
  setBank(nil) -- Fixture setup to accumulate four unpaid rights.
  local sequence={desks.hoenn,desks.johto,desks.kanto,desks.world}
  local regions={1,2,3,1}
  local pending, day=0,nil
  for i,d in ipairs(sequence) do
    if not F.check("real Hub Pass travel preserves prior entries and prizes before Cup "..i,
      travel(regions[i]) and state().tried==pending and state().pending==pending
        and identity()==members and disciplineMoney(nil)) then return end
    local bit=1<<d.id
    if not F.check("actual registrar enters a separate same-day competition "..d.id,
      engineCall("CanEnter",d.id)==0 and deskMenu(d) and cupMenu() and enter(true,false) and exit()
        and state().status==1 and state().id==d.id and state().tried==(pending|bit)
        and state().pending==pending and (day==nil or state().day==day)) then return end
    day=state().day
    if i==4 then
      local seed,pair=state().seed,firstPair()
      if not F.check("active world draw and three prior rights survive Save/Continue",
        engineCall("CanEnter",0)==3 and playResults(2) and pair and B.saveContinue()
          and state().status==1 and state().wins==2 and state().seed==seed and state().tried==15
          and state().pending==7 and firstPair()==pair and identity()==members
          and disciplineMoney(0)) then return end
      F.shot("active-world-with-prizes")
      if not F.check("conventional Dome menu and cancel leave the World round intact",
        B.warp(26,18,5,11) and (function() F.face("Up");return cupMenu() end)()
          and exit() and state().wins==2 and state().pending==7 and firstPair()==pair) then return end
      local h=desks.hoenn
      if not F.check("Battle Net menu remains available during the World Championship",
        B.warp(h.g,h.m,h.x,h.y) and (function() F.face("Up");return cupMenu() end)()
          and choose(0) and cupMenu() and F.r8(S.sMenu+S.Menu.maxCursorPos)==2
          and exit() and state().wins==2 and state().pending==7 and firstPair()==pair) then return end
      if not F.check("returns to the World registrar and resumes the same round",
        openRegistrar() and cupMenu() and nextRound(false) and exit()
          and state().seed==seed and state().wins==2 and firstPair()==pair) then return end
    end
    pending=pending|bit
    if not F.check("isolated prize after the native result transition for Cup "..i,
      playResults(3) and state().status==3 and state().pending==pending and disciplineMoney(i==4 and 0 or nil)
        and engineCall("CanEnter",d.id)==4) then return end
  end
  if not F.check("one saved generation retains all four pending rights and attempts",
    B.saveContinue() and state().pending==15 and state().tried==15 and state().wins==5
      and disciplineMoney(0) and identity()==members) then return end

  if not F.check("ordinary PC shows the empty account",
    B.warp(2,2,10,2) and B.openBank(false) and B.await(B.bank) and disciplineMoney(0) and B.leaveBank(false)) then return end
  local balance=0
  for i,d in ipairs(sequence) do
    local function claim()
      if d.id==3 then return worldClaim(0) end
      return choose(3) and cupMenu()
    end
    local bit=1<<d.id
    pending=pending~bit
    balance=balance+(i==4 and 30000000 or 10000000)
    if not F.check("registrar pays the complete prize once for Cup "..i,
      deskMenu(d) and cupMenu() and claim() and disciplineMoney(balance) and state().pending==pending
        and claim() and disciplineMoney(balance) and exit() and state().day==day
        and engineCall("CanEnter",d.id)==5) then return end
  end
  setResultClock()
  for id=0,3 do
    if not F.check("new virtual day refreshes Cup "..id,engineCall("CanEnter",id)==0) then return end
  end
  if not F.check("one day of interest credits 1.2M and the bank cannot pay it twice",
    B.warp(2,2,10,2) and B.openBank(false) and B.await(B.bank) and disciplineMoney(61200000)
      and B.leaveBank(false) and B.openBank(false) and B.await(B.bank)
      and disciplineMoney(61200000) and B.leaveBank(false)) then return end
  F.check("latest generation keeps the 61.2M, cash, team, used attempts and zero pending rights",
    B.saveContinue() and disciplineMoney(61200000) and identity()==members and state().tried==15
      and state().pending==0 and state().status==3 and state().wins==5)
end

local function runNaturalRounds()
  -- The 7.9 fixture has already won Hoenn's League.
  if name=="world" then
    for _,id in ipairs({0xA48,0xA49,0xA4A}) do flag(id,true) end
  end
  local options=F.sb2()+S.SaveBlock2.optionsU16
  F.w16(options,F.r16(options)|0x600) -- SET and short animations, no combat data edits.
  local function levelReference()
    local level=0
    for i=0,F.r8(S.gPartiesCount)-1 do
      local addr=mon(0,i)
      if F.r8(addr+19)&6==2 then level=math.max(level,F.r8(addr+S.Pokemon.level)) end
    end
    return level
  end
  local reference=levelReference()
  if not F.check("uses the original saved party without editing it",reference>0,"level="..reference) then return end
  if name=="world" and state().status==1 and state().id==0 then
    if not F.check("the active Hoenn cup can be withdrawn before entering the World Championship",
      deskMenu(desks.hoenn) and cupMenu() and choose(2) and B.await(yesNo,"A",900)
        and selectYes() and cupMenu() and state().status==2 and exit()) then return end
  end
  F.idle(tonumber(os.getenv("PW_NATURAL_WAIT")) or 0)
  if not F.check("a loaded party can use the registrar",deskMenu(desk) and cupMenu()) then return end
  local rounds=tonumber(os.getenv("PW_NATURAL_ROUNDS")) or 1
  for round=1,rounds do
    reference=levelReference()
    local launched=round==1 and enter(true,true) or round>1 and nextRound(true)
    if not F.check("the loaded party enters tournament battle "..round,
      launched and B.await(onTurn,"A",4700) and verifyParty(reference)) then return end
    local partyKey=F.forcedSwitchKeys()
    F.shot("natural-match-"..round)
    for _=1,3800 do
      if F.ow() and (state().wins>=round or state().status==2) then break end
      if F.cb2()==(S.CB2_UpdatePartyMenu&~1) then B.tap(partyKey(),12)
      else B.tap("A",8) end
    end
    local returned=cupMenu()
    local result,outcome=state(),F.r8(S.gBattleOutcome)
    local won=outcome==1 and result.wins==round and (result.status==1 or result.status==3)
    if not F.check("unmodified battle outcome was reflected in the bracket", returned
      and (won or outcome==2 and result.wins==round-1 and result.status==2),
      string.format("menu=%s outcome=%d wins=%d status=%d",tostring(returned),
        outcome,result.wins,result.status)) then return end
    F.shot("without-battle-edits-"..round)
    if not won then return end
  end
end

local function finishPending(seed, amount)
  advanceAndAnchorBank(MAX-amount+1)
  if not F.check("one yen short of capacity rejects the whole payment",
    worldClaim(0) and state().pending==8 and disciplineMoney(MAX-amount+1)
      and choose(0) and cupMenu() and state().seed==seed) then return end
  advanceAndAnchorBank(MAX-amount)
  local pointer,_,key=itemPocket()
  F.w16(pointer,0);F.w16(pointer+2,key)
  if not F.check("exact capacity pays 30 million once and all three owed Caps can be claimed",
    worldClaim(0) and state().pending==0 and disciplineMoney(MAX)
      and worldClaim(0) and disciplineMoney(MAX)
      and worldClaim(1) and worldClaim(1) and worldClaim(1) and worldClaim(1)
      and owedCaps()==0 and bottleCaps()==3) then return end
  F.check("settled prizes persist together after saving",exit() and B.saveContinue()
    and state().pending==0 and owedCaps()==0 and bottleCaps()==3 and disciplineMoney(MAX))
end

local function runWorld()
  local pending=worldMode=="pending"
  local amount=30000000
  local original=state()
  require("sinnoh_story_lib")(F,S,B).setMark(0x4F7, false)
  local opts=F.sb2()+S.SaveBlock2.optionsU16
  F.w16(opts,F.r16(opts)|0x600)
  for _,id in ipairs({0xA48,0xA49,0xA4A}) do flag(id,true) end
  local gated=true
  for _,missing in ipairs({0xA48,0xA49,0xA4A}) do
    flag(missing,false)
    gated=gated and openRegistrar() and B.await(B.unlocked,"A",1200)
      and state().seed==original.seed
    flag(missing,true)
  end
  if not F.check("each of the three League titles is mandatory at the original registrar",gated) then return end
  advanceAndAnchorBank(0)
  if pending then setBank(MAX-1); fillBag(); setOwedCaps(2) end
  local startBalance=0
  if pending then startBalance=MAX-1 end
  local oldBP=F.r16(F.sb2()+S.SaveBlock2.bp)
  local oldCaps=bottleCaps()
  if not F.check("a six-member level 100 team with a legendary can use the registrar",
    setParty(100,332,6) and openRegistrar() and cupMenu()) then return end
  if not F.check("declining before entry leaves the old state and both balances intact",
    enter(false,false) and state().seed==original.seed and disciplineMoney(startBalance)) then return end
  if not F.check("signed draw shows 32 distinct entrant names and the five rounds",
    enter(true,false) and state().status==1 and state().id==3 and state().catalog==0x104
      and state().count==37 and tableView()) then return end
  local signed=state()
  local members=identity()
  for round=1,5 do
    if not F.check("actual scaled singles battle and win in world round "..round,
      nextRound(true) and B.await(onTurn,"A",4700) and verifyParty(100) and win()
        and state().wins==round and identity()==members
        and disciplineMoney(round==5 and not pending and amount or startBalance)) then
      F.shot("world-battle-diagnostic")
      return
    end
    if round==2 then
      if not F.check("Save/Continue resumes the exact world edition and its third round",
        exit() and B.saveContinue() and state().wins==2 and state().seed==signed.seed
          and identity()==members and openRegistrar() and cupMenu()) then return end
      advanceAndAnchorBank(startBalance) -- interest on a nearly full account is settled
      F.check("mid-championship day change keeps the selected edition",
        state().wins==2 and state().seed==signed.seed and state().day==signed.day)
    end
  end
  local title=F.sb1()+S.SaveBlock1.flags+0xD73//8
  if not F.check("fifth win sets the title and Battle Points and awards or preserves one Gold Cap",
    F.r8(title)&(1<<(0xD73%8))~=0 and F.r16(F.sb2()+S.SaveBlock2.bp)==oldBP+1
      and state().status==3 and (pending and owedCaps()==3 and bottleCaps()==0
        or not pending and owedCaps()==0 and bottleCaps()==oldCaps+1)) then return end
  F.shot("world-champion")

  if pending then
    if not F.check("full account and full bag keep the money and old plus new Gold Caps owed",
      state().pending==8 and worldClaim(0) and worldClaim(1)
        and owedCaps()==3 and disciplineMoney(startBalance) and state().pending==8) then return end
    if not F.check("Save/Continue preserves both kinds of pending prizes",
      exit() and B.saveContinue() and state().pending==8 and owedCaps()==3
        and disciplineMoney(startBalance) and openRegistrar() and cupMenu()) then return end
    F.shot("pending-prizes")
    finishPending(signed.seed, amount)
  else
    if not F.check("bank receives exactly 30 million without savings or double payment",
      state().pending==0 and disciplineMoney(amount) and worldClaim(0) and disciplineMoney(amount)
        and worldClaim(1) and bottleCaps()==oldCaps+1) then return end
    if not F.check("next day draws a new edition and confirmed withdrawal consumes the attempt",
      enter(true,false) and state().day>signed.day and state().seed~=signed.seed
        and choose(2) and B.await(yesNo,"A",900) and selectNo() and cupMenu() and state().status==1
        and choose(2) and B.await(yesNo,"A",900) and selectYes() and cupMenu() and state().status==2
        and choose(0) and cupMenu() and disciplineMoney(amount)) then return end
    if not (exit() and setParty(5,262,1)) then return end
    advanceAndAnchorBank(amount)
    if not F.check("a real defeat ends the edition, heals, and consumes that day's entry",
      openRegistrar() and cupMenu() and enter(true,true) and B.await(onTurn,"A",4700) and lose()
        and F.r8(S.gBattleOutcome)==2 and state().status==2 and state().wins==0 and disciplineMoney(amount)
        and F.r16(mon(0,0)+S.Pokemon.hp)==F.r16(mon(0,0)+S.Pokemon.maxHP)
        and choose(0) and cupMenu()) then return end
    F.check("ordinary save keeps the bank credit and the defeated edition",
      exit() and B.saveContinue() and state().status==2 and disciplineMoney(amount))
  end
end

F.run(function()
  if F.check("own v16 save boots through the Continue menu",F.boot(nil,true)) then
    wallet = F.money()
    if worldMode=="phase8" then runPhase8()
    elseif worldMode=="phase8-recovery" then
      F.check("recovers all four pending rights and their earlier bank balance together",
        state().status==3 and state().wins==5 and state().tried==15
          and state().pending==15 and disciplineMoney(nil) and F.r32(S.gSaveCounter)==25)
      for id=0,3 do
        F.check("recovered right blocks only its own Cup "..id,engineCall("CanEnter",id)==4)
      end
    elseif worldMode=="natural" then runNaturalRounds()
    elseif name~="world" then run()
    elseif worldMode=="pending-retry" then
      if F.check("own World save retains both pending prizes",
        state().status==3 and state().wins==5 and state().pending==8 and owedCaps()==3
          and disciplineMoney(nil) and openRegistrar() and cupMenu()) then
        finishPending(state().seed, 30000000)
      end
    elseif worldMode=="recovery" then
      F.check("recovered World final, empty account and all three owed caps from the same slot",
        state().id==3 and state().wins==5 and state().status==3 and state().pending==8
          and owedCaps()==3 and bottleCaps()==0 and disciplineMoney(nil))
      F.check("recovered prizes can be consulted at the registrar and remain owed",
        openRegistrar() and cupMenu() and worldClaim(0) and worldClaim(1)
          and state().pending==8 and owedCaps()==3 and disciplineMoney(nil))
    else runWorld() end
  end
  F.finish()
end)
