-- Use real PC dialogs, transfers, play-time boundaries, and Save/Continue.
local here = (debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "BankInterest")
local B = require("bank_pc_lib")(F,S)
local measure = require("follower_interaction_lib")(F,S,B.unlocked).resources
local mode = os.getenv("PW_BANK_INTEREST_CASE") or "cycle"
local cap = 999999999
local function clock()
  local s=F.sb2()
  local wraps=F.r32(s+0x98)+(F.r32(s+0x9C)<<32)
  return ((wraps*378+F.r16(s+14))*60+F.r8(s+16))*60+F.r8(s+17)
end
local function day() return clock()//1800 end
local function lastDay()
  local pointer=F.sb2()+S.SaveBlock2.bankInterestDay
  return (F.r32(pointer)+(F.r32(pointer+4)<<32))-1
end
local function prepareClock(d, second)
  local elapsed=d*1800+second
  local h=elapsed//3600
  local wraps=math.max(0,(h-620)//378)
  local s=F.sb2()
  F.w32(s+0x98,wraps&0xFFFFFFFF)
  F.w32(s+0x9C,wraps>>32)
  F.w16(s+14,h-wraps*378)
  F.w8(s+16,(elapsed//60)%60)
  F.w8(s+17,elapsed%60)
  F.w8(s+18,0)
end
local function atChalet()
  local x,y=F.pos()
  return F.grp()==101 and F.mapn()==1 and x==2 and y==8 and B.unlocked()
end
local function menuTask(fn)
  for i=0,15 do
    local task=S.gTasks+i*S.Task.stride
    if F.r8(task+S.Task.isActive)~=0 and F.r32(task+S.Task.func)&~1==fn then return task+S.Task.data end
  end
end
local function balanceShown()
  local data=menuTask(S.BankMenu_ProcessInput)
  return data and F.r32(data+28)
end
local function open()
  return B.openBank(false) and B.await(B.bank,"A",600)
end
local function transfer(action, amount)
  if not (B.choose(action) and B.await(B.selecting,"A",800)) then return false end
  if amount=="max" then B.tap("Select")
  else for _=1,amount do B.tap("Up",5) end end
  B.tap("A")
  return B.await(B.confirming,"A",700) and B.choose(0) and B.await(B.bank,"A",700)
end
local function cross()
  prepareClock(day(),1799)
  F.idle(65)
end

local function cycle()
  if not F.check("7.5 owner at the chalet PC anchors the old balance at the current day",
    atChalet() and B.amounts(5002,799999997) and lastDay()==day()) then return end
  local today=day()
  B.put(500,1001)
  prepareClock(today,1700)
  if not F.check("consulting displays the existing balance and does not change the interest day",
    open() and balanceShown()==1001 and lastDay()==today) then return end
  F.check("deposit before midnight is included in that day's compounding",
    transfer(0,2) and B.amounts(498,1003))
  F.check("withdrawal before midnight lowers the principal",
    transfer(1,1) and B.amounts(499,1002))
  prepareClock(today,1799)
  F.idle(59)
  F.check("the last frame before midnight still has the old balance",B.amounts(499,1002) and lastDay()==today)
  F.idle(1)
  F.check("the exact played-day boundary credits floor(1002/50) once",
    day()==today+1 and lastDay()==today+1 and B.amounts(499,1022))
  F.idle(5)
  F.check("the displayed bank balance refreshes with no reopened menu",
    balanceShown()==1022 and B.bank())
  F.shot("one-day-credit")
  measure("chalet bank after midnight")
  F.check("deposit after the boundary does not receive interest for the old day",
    transfer(0,1) and B.amounts(498,1023) and lastDay()==today+1)
  F.check("withdrawal after the boundary neither repeats nor removes the interest",
    transfer(1,1) and B.amounts(499,1022) and B.leaveBank(false))
  prepareClock(today+3,100)
  F.check("consultation compounds two pending days with flooring each day",
    open() and B.amounts(499,1062) and balanceShown()==1062 and lastDay()==today+3 and B.leaveBank(false))
  prepareClock(today+1,100)
  F.check("a rollback never lowers the recorded day or credits again",
    open() and B.amounts(499,1062) and lastDay()==today+3)
  prepareClock(today+2,1799)
  F.idle(65)
  F.check("re-crossing the last paid boundary does not replay interest",
    B.amounts(499,1062) and lastDay()==today+3)
  cross()
  F.check("the next unpaid boundary resumes normal compound growth",
    B.amounts(499,1083) and balanceShown()==1083 and lastDay()==today+4)
  F.check("a further visit the same day preserves the balance and timestamp",
    B.leaveBank(false) and open() and B.amounts(499,1083) and lastDay()==today+4)
end

local function closed()
  if not F.check("older closed account remains closed before visiting the conventional PC",
    B.word()==0 and lastDay()==-1 and B.warp(2,2,10,2)) then return end
  B.put(49)
  prepareClock(421,100)
  if not F.check("closed accounts do not accrue and opening is optional",
    B.openBank(false) and B.await(B.opening) and F.mcur()==1 and B.word()==0 and lastDay()==-1) then return end
  B.tap("B")
  if not F.check("cancelling opening leaves the reserved day uninitialized",
    B.await(B.personal) and B.word()==0 and lastDay()==-1 and B.leaveBank(false)) then return end
  if not F.check("creating an account anchors day 421 with zero balance",
    B.openBank(false) and B.await(B.opening) and B.choose(0)
    and B.await(B.bank,"A",700) and B.amounts(49,0) and lastDay()==421) then return end
  cross()
  F.check("the zero balance still advances its processed day",B.amounts(49,0) and lastDay()==422)
  if not F.check("deposit 49 through the original max selector",transfer(0,"max") and B.amounts(0,49)) then return end
  cross()
  F.check("49 earns zero and never carries a fractional remainder",B.amounts(0,49) and lastDay()==423)
  B.put(1)
  F.check("deposit a unit and leave the principal at 50",transfer(0,1) and B.amounts(0,50))
  cross()
  F.check("50 earns exactly one at the next boundary",B.amounts(0,51) and lastDay()==424)
end

local function long()
  if not F.check("legacy account has an initialized day at the chalet",atChalet() and lastDay()==day()) then return end
  B.put(500,50)
  local distant=(1<<34)+7
  prepareClock(distant,100)
  if not F.check("an advance beyond 32 bits saturates using the bounded compound loop",
    open() and B.amounts(500,cap) and balanceShown()==cap and lastDay()==distant) then return end
  cross()
  F.check("a full account still consumes the new day",B.amounts(500,cap) and lastDay()==distant+1)
  F.check("withdrawing below the cap earns no previously discarded interest",
    transfer(1,1) and B.amounts(501,cap-1) and B.leaveBank(false) and open() and B.amounts(501,cap-1))
  cross()
  F.check("interest saturates to the cap on the next day",B.amounts(501,cap) and lastDay()==distant+2)
  if not B.leaveBank(false) then return end
  F.w32(F.sb2()+S.SaveBlock2.bankAccount,0xFFFFFFFF)
  prepareClock(distant+3,1799); F.idle(65)
  F.check("invalid account receives no interest and keeps its timestamp unchanged",
    B.word()==0xFFFFFFFF and lastDay()==distant+2
    and B.openBank(false) and B.await(B.personal,"A",550) and B.word()==0xFFFFFFFF and lastDay()==distant+2)
end

local function savePair()
  if not F.check("the old file has both properties, a matured garden and open bank",
    atChalet() and B.amounts(5002,799999997) and lastDay()==day()) then return end
  local today=day()
  prepareClock(today,200)
  B.put(5002,1001)
  if not F.check("ordinary Save and Continue store the baseline together",
    B.saveContinue() and B.amounts(5002,1001) and lastDay()==today) then return end
  cross()
  if not F.check("the day crossing credits the bank while the PC is closed",
    B.amounts(5002,1021) and lastDay()==today+1) then return end
  F.check("Save and Continue keep the credited balance and its day",
    B.saveContinue() and B.amounts(5002,1021) and lastDay()==today+1)
  F.L("BANK_GENERATIONS day=" .. today)
end

local function persisted()
  local wasOld=mode=="recover"
  local expectDay=tonumber(os.getenv("PW_EXPECT_BANK_DAY"))
  local expectCounter=tonumber(os.getenv("PW_EXPECT_SAVE_COUNTER"))
  local balance=wasOld and 1001 or 1021
  if not F.check("Continue selects the expected slot, balance and paid day with the supplied RTC",
    atChalet() and B.amounts(5002,balance) and lastDay()==expectDay
    and day()==expectDay and F.r32(S.gSaveCounter)==expectCounter) then return end
  F.check("real bank consultation gives no interest for closed-game time",
    open() and B.amounts(5002,balance) and balanceShown()==balance and lastDay()==expectDay)
end

F.run(function()
  if F.check("boots through the actual game menu",F.boot(nil,true)) then
    if mode=="cycle" then cycle()
    elseif mode=="closed" then closed()
    elseif mode=="long" then long()
    elseif mode=="save" then savePair()
    elseif mode=="fresh" then
      F.check("a new game starts closed with no processed interest day",
        B.word()==0 and lastDay()==-1 and F.r8(F.sb2()+S.SaveBlock2.saveVersion)==16)
    else persisted() end
  end
  F.finish()
end)
