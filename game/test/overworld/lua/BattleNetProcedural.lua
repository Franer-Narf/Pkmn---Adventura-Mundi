-- Real ruleset-room menus and battles. RAM writes only prepare disposable parties
-- and shorten combat after the original engine has entered its first turn.
local here = (debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S,os.getenv("PW_CASE_NAME") or "BattleNetProcedural")
local B = require("bank_pc_lib")(F,S)
local mode = os.getenv("PW_BNET_ROOM") or "lv50"
local seed = tonumber(os.getenv("PW_BNET_SEED") or "4321")
local room = {lv50=1, lc=3}
local expectedLevel = {lv50=50, lc=5}

local function seedRng(value)
  -- The game seeds the four SFC32 words before use, not just the first word.
  local a,b,c,counter = 0,0,value,1
  for _=1,16 do
    local result = (a+b+counter)&0xFFFFFFFF
    a,b,c,counter = b~(b>>9),(c*9)&0xFFFFFFFF,
      (result+((c<<21)|(c>>11)))&0xFFFFFFFF,counter+1
  end
  for i,word in ipairs({a,b,c,counter}) do F.w32(S.gRngValue+4*(i-1),word) end
end

local function mon(side,slot)
  return S.gParties+(side*6+slot)*S.Pokemon.size
end
local function subword(addr,block,word)
  local pid = F.r32(addr)
  local offset = F.r8(S.sSubstructOffsets+24*block+pid%24)
  return F.r32(addr+32+12*offset+4*word) ~ pid ~ F.r32(addr+4)
end

local function setParty(species,level)
  for i=0,6*S.Pokemon.size-1 do F.w8(S.gParties+i,0) end
  F.w8(S.gPartiesCount,0)
  local call = string.pack("<BI4BBI2I2I4I2I2I2I2B",
    0x23,S.ScrCmd_createmon|1,0,6,species,level,0x1E0000,94,0,0,0,2)
  local ptr, ctx = S.gStringVar4+960, S.sGlobalScriptContext
  for i=1,#call do F.w8(ptr+i-1,call:byte(i)) end
  F.w8(ctx,0); F.w8(ctx+1,1); F.w32(ctx+4,0)
  F.w32(ctx+S.ScriptCtx.scriptPtr,ptr)
  F.w8(S.sGlobalScriptContextStatus,0)
  F.idle(40)
  return F.r8(S.gPartiesCount)==1
end

local function bp() return F.r16(F.sb2()+S.SaveBlock2.bp) end
local function onTurn()
  if F.cb2()~=(S.BattleMainCB2&~1) then return false end
  local controller = F.r32(S.gBattlerControllerFuncs)&~1
  for _,expected in ipairs(S.ActionInputFunctions) do
    if controller==(expected&~1) then return true end
  end
  return false
end

local function openMenu()
  return B.warp(100,1,5,5) and (function() F.face("Left"); return B.await(B.main,"A",1200) end)()
end

local function chooseRoom(key)
  seedRng(seed)
  if not B.choose(room[key]) then return false end
  return B.await(onTurn,"A",4700)
end

local function inspect(level)
  local profile=F.r32(S.sProceduralOpponent)
  local brain=F.r32(S.sProceduralOpponent+4)
  if profile<0x08000000 or profile>=0x0A000000 then return false end
  local source, stride, speciesOffset, itemOffset = brain,20,0,2
  if brain==0 then source, stride, speciesOffset, itemOffset=F.r32(profile+8),36,20,22 end
  local seen, report = {}, {}
  for slot=0,2 do
    local addr = mon(1,slot)
    local speciesItem = subword(addr,0,0)
    local species, item = speciesItem&0x7FF, speciesItem>>16
    local src=source+slot*stride
    local moves = subword(addr,1,0) | subword(addr,1,1)
    if species==0 or species>386 or seen[species] or moves==0
      or F.r8(addr+S.Pokemon.level)~=level or F.r16(addr+S.Pokemon.hp)==0
      or species~=F.r16(src+speciesOffset) or item~=F.r16(src+itemOffset) then return false end
    if brain~=0 and (subword(addr,1,0)~=F.r32(src+12) or subword(addr,1,1)~=F.r32(src+16)) then return false end
    seen[species]=true
    report[#report+1]=string.format("%d/%d/%08x/%08x",species,item,subword(addr,1,0),subword(addr,1,1))
  end
  if subword(mon(1,3),0,0)&0x7FF~=0 then return false end
  F.L(string.format("ROSTER seed=%d profile=%08x brain=%08x name=%08x %s",seed,profile,brain,
    F.r32(S.sProceduralName),table.concat(report,",")))
  return true
end

local function battleWon()
  -- The enemies still enter, faint and award EXP through the engine.
  for _=1,540 do
    if F.ow() then return true end
    if onTurn() then
      local maxHP = F.r16(mon(0,0)+S.Pokemon.maxHP)
      F.w16(mon(0,0)+S.Pokemon.hp,maxHP)
      F.w16(S.gBattleMons+S.BattlePokemon.hp,maxHP)
      local opposingSlot = F.r16(S.gBattlerPartyIndexes+2)
      if opposingSlot<6 then
        F.w16(mon(1,opposingSlot)+S.Pokemon.hp,1)
        F.w16(S.gBattleMons+S.BattlePokemon.size+S.BattlePokemon.hp,1)
      end
    end
    B.tap("A",12)
  end
  return false
end

local function battleLost()
  for _=1,480 do
    if F.ow() then return true end
    F.w16(mon(0,0)+S.Pokemon.hp,0)
    B.tap("A",12)
  end
  return false
end

local function openRoster(lower, upper, minSize, maxSize, type)
  local count, bounded = 0, true
  for slot=0,5 do
    local addr = mon(1,slot)
    local species = subword(addr,0,0)&0x7FF
    if species~=0 then
      local level = F.r8(addr+S.Pokemon.level)
      bounded=bounded and species<=386 and level>=lower and level<=upper
      if type~=nil and species<=386 then
        local info = S.gSpeciesInfo + species*S.SpeciesInfo.stride
        bounded=bounded and (F.r8(info+6)==type or F.r8(info+7)==type)
      end
      count=count+1
    end
  end
  return count>=minSize and count<=maxSize and bounded
end

local function openAt100()
  local oldMoney, oldBank, oldBP = F.money(), B.word(), bp()
  if not F.check("a level-100 team retrains through the original terminal",
    setParty(150,100) and B.warp(100,0,9,10) and (function() F.face("Up"); return B.await(B.main,"A",1200) end)()
      and B.choose(0) and B.await(B.main,"A",900) and B.choose(0) and B.await(onTurn,"A",4700)) then return end
  F.check("scaling offers two to four Normal opponents at levels 85–100",openRoster(85,100,2,4,1))
  F.shot("level-100")
  local experience = subword(mon(0,0),0,1)&0x1FFFFF
  F.check("level 100 earns the terminal's original one BP and stays at the experience cap",
    battleWon() and B.await(function()return bp()==oldBP+1 end,"A",1200)
      and F.r8(mon(0,0)+S.Pokemon.level)==100 and (subword(mon(0,0),0,1)&0x1FFFFF)==experience
      and F.money()==oldMoney and B.word()==oldBank)
end

local function openRoom()
  local money, account, points = F.money(), B.word(), bp()
  if mode=="monotype" then
    if not F.check("a Normal party enters the original Monotype room",
      setParty(143,50) and openMenu() and B.choose(2) and B.await(B.main,"A",900)
        and B.choose(0) and B.await(onTurn,"A",4700)) then return end
    F.check("Monotype retains three Normal opponents and open scaling",openRoster(43,57,3,3,1))
    local returned = battleLost() and B.await(B.main,"A",1100)
    if not F.check("a Monotype defeat returns to the attendant without a payout",
        returned and F.r8(S.gBattleOutcome)==2 and bp()==points and B.word()==account and F.money()==money
          and F.r16(mon(0,0)+S.Pokemon.hp)==F.r16(mon(0,0)+S.Pokemon.maxHP),
        string.format("return=%s BP=%d -> %d result=%d",tostring(returned),points,bp(),F.r8(S.gBattleOutcome))) then
      F.shot("monotype-result")
    end
  else
    if not F.check("the original attendant starts Tower Streak",
      setParty(150,100) and openMenu() and B.choose(0)
        and B.await(function()return F.taskLive(S.Task_HandleYesNoInput)end,"A")
        and B.choose(0) and B.await(onTurn,"A",4700)) then return end
    for round=1,7 do
      if not F.check("round "..round.." offers the original open format and advances after a win",
          openRoster(85,100,2,4) and battleWon()
            and (round==7 and B.await(B.main,"A",1700) or round~=7 and B.await(onTurn,"A",5900))) then return end
    end
    F.check("seven rounds grant seven BP and the five-BP clear bonus, with no money",
      bp()==points+12 and B.word()==account and F.money()==money)
  end
end

F.run(function()
  if not F.check("continues from an own v16 save",F.boot(nil,true)) then F.finish(); return end
  if mode=="scale100" then openAt100(); F.finish(); return end
  if mode=="monotype" or mode=="streak" then openRoom(); F.finish(); return end
  local oldMoney, oldBank, oldBP = F.money(), B.word(), bp()
  if os.getenv("PW_BNET_REJECT")=="1" then
    local species = mode=="lc" and 64 or 150
    local level = mode=="lc" and 5 or 51
    F.check("original room rules refuse an evolved Little Cup entrant or an over-level entrant",
      setParty(species,level) and openMenu() and B.choose(room[mode])
        and B.await(B.main,"A",1100) and F.ow() and F.r32(S.sProceduralOpponent)==0
        and F.money()==oldMoney and B.word()==oldBank and bp()==oldBP)
    F.finish(); return
  end
  local initialLevel = mode=="lc" and 5 or 45
  local species = mode=="lc" and 63 or 150
  if not F.check("a legal party uses the original Battle Net room attendant",
    setParty(species,initialLevel) and openMenu() and chooseRoom(mode)) then
    F.shot("entry-failed"); F.finish(); return
  end
  F.check("the three opponents match one source in order, keep held items, and use the exact fixed level",
    inspect(expectedLevel[mode]))
  F.shot("procedural-opponent")
  if os.getenv("PW_BNET_SAMPLE_ONLY")=="1" then F.finish(); return end
  local experience = subword(mon(0,0),0,1)&0x1FFFFF
  local defeat = os.getenv("PW_BNET_LOSE")=="1"
  local resolved
  if defeat then resolved=battleLost() else resolved=battleWon() end
  if not F.check("the normal battle result returns to the attendant",resolved and B.await(B.main,"A",1100)) then
    F.shot("result-failed"); F.finish(); return
  end
  F.check("victory grants EXP and two BP; defeat pays nothing",
    defeat and bp()==oldBP or not defeat and bp()==oldBP+2 and (subword(mon(0,0),0,1)&0x1FFFFF)>experience)
  F.check("the party is healed and money stays unchanged",
    F.r16(mon(0,0)+S.Pokemon.hp)==F.r16(mon(0,0)+S.Pokemon.maxHP)
      and F.money()==oldMoney and B.word()==oldBank and F.r32(S.sProceduralOpponent)==0)
  F.shot("room-result")
  if mode=="lv50" and not defeat then
    if not F.check("another match is immediately available without advancing the day",
      chooseRoom(mode) and inspect(50)) then F.finish(); return end
    F.check("two successive matches leave a normal field save with a single payout",
      battleLost() and B.await(B.main,"A",1100) and B.await(B.unlocked,"B",1100)
        and B.saveContinue() and F.grp()==100 and F.mapn()==1 and bp()==oldBP+2
        and F.money()==oldMoney and B.word()==oldBank)
  end
  F.finish()
end)
