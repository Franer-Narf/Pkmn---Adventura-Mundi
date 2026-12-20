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
local name=os.getenv("PW_CUP") or "hoenn"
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

local function deskMenu(d)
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
  for i=1,1100 do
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
  F.L("quarterfinal distinct entrants: "..n)
  return n==8 and B.main() and choose(3) and cupMenu()
end

local function verifyParty(reference)
  local id=F.r16(S.gTrainerBattleParameter+2)
  local found=false
  for i=0,desk.cap-1 do
    if F.r16(desk.catalog+2*i)==id then found=true;break end
  end
  if not found or F.r32(S.gBattleTypeFlags)&~4~=8 or F.r8(S.gBattlersCount)~=2 then return false end
  local t=S.gTrainers+id*52
  local pointer=F.r32(t+8)
  local count=(F.r8(t+30)>>3)&7
  if count<1 or count>6 then return false end
  for i=0,5 do
    local addr=mon(1,i)
    local speciesItem=subword(addr,0,0)
    local species=speciesItem&0x7FF
    if i>=count then
      if species~=0 then return false end
    else
      local level=F.r8(addr+S.Pokemon.level)
      local src=pointer+i*36
      if species~=F.r16(src+20) or speciesItem>>16~=F.r16(src+22)
        or level<(85*reference+99)//100 or level>math.min(100,(115*reference)//100)
        or F.r32(S.gSpeciesInfo+species*S.SpeciesInfo.stride+140)&0x200007~=0 then
        F.L(string.format("slot=%d src=%d/%d actual=%d/%d level=%d reference=%d",
          i,F.r16(src+20),F.r16(src+22),species,speciesItem>>16,level,reference))
        return false
      end
    end
  end
  F.L("trainer="..id.." party="..count.." reference="..reference)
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
      local opponent=F.r16(S.gBattlerPartyIndexes+2)
      if opponent<6 then
        F.w16(mon(1,opponent)+S.Pokemon.hp,1)
        F.w16(S.gBattleMons+S.BattlePokemon.size+S.BattlePokemon.hp,1)
        F.w16(S.gBattleMons+S.BattlePokemon.size+S.BattlePokemon.attack,1)
        F.w16(S.gBattleMons+S.BattlePokemon.size+S.BattlePokemon.spAttack,1)
        if name=="johto" then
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

local function travel()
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
  return toHub() and cross(2,16) and toHub() and cross(1,11)
    and toHub() and cross(3,21)
end

local function run()
  local base=state()
  local options=F.sb2()+S.SaveBlock2.optionsU16
  F.w16(options,F.r16(options)|0x600) -- SET battle style and short animations in the fixture.
  for _,d in pairs(desks) do flag(d.league,d.id~=desk.id) end
  advanceAndAnchorBank(name=="kanto" and MAX-1 or 0)
  if name=="johto" then setBank(nil) end
  local startingBalance=name=="kanto" and MAX-1 or 0
  if name=="johto" then startingBalance=nil end

  if name=="hoenn" then
    if not F.check("the reused League terminal still opens the Battle Net menu",
      B.warp(desk.g,desk.m,desk.x,desk.y) and (function() F.face("Up");return B.await(B.main,"A",600) end)()
        and choose(0) and cupMenu() and F.r8(S.sMenu+S.Menu.maxCursorPos)==2
        and exit()) then F.shot("battle-net-desk"); return end
  end
  if not F.check("actual terminal is locked by this region's own League",
    deskMenu(desk) and B.await(B.unlocked,"A",800) and state().seed==base.seed) then return end
  for _,d in pairs(desks) do flag(d.league,d.id==desk.id) end
  local count = name=="hoenn" and 6 or 1
  local level = name=="hoenn" and 100 or 70
  if not F.check("clearing just the local League opens the Cup",
    setParty(level,332,count) and deskMenu(desk) and cupMenu()) then return end
  local members=identity()
  local beforeExp=subword(mon(0,0),0,1)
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
        and disciplineMoney(startingBalance) and deskMenu(desk) and cupMenu()) then return end
    setResultClock()
    F.check("changing virtual day preserves the tournament started yesterday",
      state().wins==1 and state().day==started.day and state().seed==started.seed)
  end
  for i=2,3 do
    if not F.check("round "..i.." uses the same catalog and advances by battle result",
      nextRound(true) and B.await(onTurn,"A",4700)
        and verifyParty(F.r8(mon(0,0)+S.Pokemon.level)) and win() and state().wins==i) then return end
  end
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
      if not F.check("Save/Continue keeps the pending Johto prize and the closed account",
        exit() and B.saveContinue() and state().pending==(1<<desk.id) and state().status==3
          and state().seed==started.seed and disciplineMoney(nil) and deskMenu(desk) and cupMenu()) then return end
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

F.run(function()
  if F.check("8.2 save boots through the Continue menu",F.boot(nil,true)) then run() end
  F.finish()
end)
