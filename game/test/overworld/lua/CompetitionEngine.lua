-- Exercise the engine's real script bridge. The catalog is only test indices;
-- eventual NPC, roster and battle integration is outside this suite.
local here = (debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "CompetitionEngine")
local B = require("bank_pc_lib")(F,S)
local MONEY_MASK, OPEN = 0x3FFFFFFF, 0x80000000
local PLAYER, UNDECIDED = 0xFFFF, 0xFFFE
local OK, LOCKED, ACTIVE, PENDING, USED = 0, 2, 3, 4, 5
local CREDITED, NO_ACCOUNT, NO_ROOM, NO_RIGHT = 0, 1, 2, 3
local WORLD_CHAMPION_FLAG = 0xD73
local wallet, hoenn, johto, kanto, world = 5061, 0, 1, 2, 3
local inputs = {S.gSpecialVar_0x8004,S.gSpecialVar_0x8005,S.gSpecialVar_0x8006,
                S.gSpecialVar_0x8007,S.gSpecialVar_0x8008}

local function fieldScript(bytes)
  local ptr, ctx = S.gStringVar4+960, S.sGlobalScriptContext
  for i=1,#bytes do F.w8(ptr+i-1,bytes:byte(i)) end
  F.w8(ctx,0); F.w8(ctx+1,1); F.w32(ctx+4,0)
  F.w32(ctx+S.ScriptCtx.scriptPtr,ptr)
  F.w8(S.sGlobalScriptContextStatus,0)
  F.idle(2)
  assert(B.unlocked(), "instrumental field script did not finish")
end

local function call(name, ...)
  for i,v in ipairs({...}) do F.w16(inputs[i],v) end
  local index = S["SPECIAL_Special_Competition"..name]
  fieldScript(string.pack("<BI2I2B",0x26,0x800D,index,2))
  return F.r16(S.gSpecialVar_Result)
end

local function start(id, catalog, count, seed)
  return call("Start",id,catalog,count,seed & 0xFFFF,seed >> 16)
end

local function record()
  local addr = F.sb2()+S.SaveBlock2.competition
  return {day=F.r32(addr), seed=F.r32(addr+8), attempted=F.r8(addr+16),
          pending=F.r8(addr+17), id=F.r8(addr+18), wins=F.r8(addr+19), status=F.r8(addr+20)}
end

local function readRound(round, count)
  local ordered, used, player = {}, {}, 0
  for i=0,count-1 do
    if call("ReadMatch",round,i) ~= 1 then return nil end
    local left,right,winner = F.r16(inputs[3]),F.r16(inputs[4]),F.r16(inputs[5])
    if left == right or used[left] or used[right] then return nil end
    used[left],used[right] = true,true
    if left == PLAYER or right == PLAYER then
      if winner ~= UNDECIDED then return nil end
      player=player+1
    elseif winner ~= left and winner ~= right then return nil end
    ordered[#ordered+1] = string.format("%d/%d/%d",left,right,winner)
  end
  if player ~= 1 or call("ReadMatch",round,count) ~= 0 then return nil end
  return table.concat(ordered,",")
end

local function nextMatch(catalog, id, round, max)
  if call("NextBattle") ~= 1 then return nil end
  local opponent = F.r16(inputs[3])
  if F.r16(inputs[2]) ~= catalog or F.r16(inputs[4]) ~= round or
     F.r16(inputs[5]) ~= id or opponent >= max then return nil end
  return opponent
end

local function win(catalog,id,round,max)
  return nextMatch(catalog,id,round,max) ~= nil and call("RecordResult",1) == 1
     and call("RecordResult",1) == 0
end

local function commonPrior()
  local state = record()
  return state.day==128 and state.id==world and state.wins==2 and state.status==1
    and state.seed==0x89011234 and state.attempted==9 and state.pending==1
    and F.money()==wallet and B.word()==0
end

local function run()
  local bp = F.r16(F.sb2()+S.SaveBlock2.bp)
  local initial = record()
  if not F.check("8.1 own save has an empty tournament record and intact bank",
    initial.status==0 and initial.attempted==0 and initial.pending==0 and B.word()==(OPEN|12367)
      and F.money()==wallet) then return end
  F.check("only Hoenn's League is cleared in the antecedent save",
    call("CanEnter",hoenn)==OK and call("CanEnter",johto)==LOCKED and call("CanEnter",world)==LOCKED)
  -- Complete the League prerequisites and simulate a player with no account.
  fieldScript(string.pack("<BI2BI2B",0x29,0xA48,0x29,0xA49,2))
  F.w32(F.sb2()+S.SaveBlock2.bankAccount,0)
  F.check("declining before entry leaves the day and attempts unchanged",
    call("CanEnter",world)==OK and record().attempted==0 and record().status==0)
  if not F.check("closed bank does not prevent entry to an eight-entrant bracket",
    start(hoenn,201,23,98765)==OK and readRound(0,4)~=nil and call("CanEnter",johto)==ACTIVE) then return end
  F.check("three wins eliminate the field, exactly once per ticket",
    win(201,hoenn,0,23) and win(201,hoenn,1,23) and win(201,hoenn,2,23) and call("NextBattle")==0)
  F.check("regional prize waits for an account and only blocks that competition",
    call("ClaimPrize",hoenn)==NO_ACCOUNT and call("CanEnter",hoenn)==PENDING and
      call("CanEnter",johto)==OK and call("CanEnter",world)==OK and B.word()==0 and F.money()==wallet)
  if not F.check("the world draw is a reproducible 32-entrant bracket",
    start(world,301,136,0x89011234)==OK and readRound(0,16)~=nil and win(301,world,0,136)
      and win(301,world,1,136)) then return end
  local opponent = nextMatch(301,world,2,136)
  local round = readRound(2,4)
  F.L("WORLD round 3: "..tostring(round))
  if not F.check("real Save/Continue preserves a partial bracket, pending right and wallet",
    opponent~=nil and round~=nil and B.saveContinue() and commonPrior()
      and nextMatch(301,world,2,136)==opponent and readRound(2,4)==round) then return end

  -- Advance the existing virtual clock without using RTC time or waiting half an hour.
  local s = F.sb2()
  F.w8(s+16,29); F.w8(s+17,59); F.w8(s+18,0); F.idle(85)
  F.check("virtual midnight never restarts an active bracket",
    record().wins==2 and record().day==128 and call("CanEnter",kanto)==ACTIVE
      and nextMatch(301,world,2,136)==opponent)
  B.put(wallet,979999999)
  F.w32(s+S.SaveBlock2.bankInterestDay,130)
  F.w32(s+S.SaveBlock2.bankInterestDay+4,0)
  if not F.check("world title and Battle Points survive failed monetary payment",
    win(301,world,2,136) and win(301,world,3,136) and win(301,world,4,136)
      and record().pending==9 and record().status==3 and F.r16(F.sb2()+S.SaveBlock2.bp)==bp+1
      and F.r8(F.sb1()+S.SaveBlock1.flags+WORLD_CHAMPION_FLAG//8) &
          (1 << (WORLD_CHAMPION_FLAG%8)) ~= 0) then return end
  F.check("insufficient capacity produces no partial world credit and no second right",
    call("ClaimPrize",world)==NO_ROOM and call("CanEnter",world)==PENDING
      and B.word() & MONEY_MASK==979999999 and F.money()==wallet)
  B.put(wallet,0)
  F.check("each right settles once, in full, exclusively at the bank",
    call("ClaimPrize",hoenn)==CREDITED and call("ClaimPrize",world)==CREDITED
      and B.word()==(OPEN|40000000) and call("ClaimPrize",world)==NO_RIGHT
      and call("ClaimPrize",hoenn)==NO_RIGHT and F.money()==wallet)
  F.check("today's edition can follow an edition that started yesterday",
    call("CanEnter",world)==OK and call("CanEnter",hoenn)==OK and call("CanEnter",kanto)==OK)
  F.check("a loss records defeat without a prize; another competition is still available",
    start(johto,204,7,5)==OK and nextMatch(204,johto,0,7)~=nil
      and call("RecordResult",0)==1 and call("RecordResult",1)==0 and call("CanEnter",johto)==USED
      and record().status==2 and record().pending==0 and call("CanEnter",kanto)==OK)
  F.check("second real Save/Continue stores the resolved balance and independent attempt",
    B.saveContinue() and record().day==129 and record().attempted==2 and record().id==johto
      and record().status==2 and record().pending==0 and B.word()==(OPEN|40000000)
      and F.money()==wallet and call("ClaimPrize",world)==NO_RIGHT)
end

F.run(function()
  if F.check("boots through actual Continue", F.boot(nil,true)) then
    if os.getenv("PW_COMPETITION")=="recovery" then
      F.check("damaged newer slot recovers the earlier bank, attempt and bracket together",
        commonPrior() and F.r32(S.gSaveCounter)==25 and nextMatch(301,world,2,136)~=nil
          and call("CanEnter",kanto)==ACTIVE and call("ClaimPrize",hoenn)==NO_ACCOUNT)
    else
      run()
    end
  end
  F.finish()
end)
