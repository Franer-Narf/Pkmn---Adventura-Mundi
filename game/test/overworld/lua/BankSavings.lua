-- Toggle the shared account preference and recover two ordinary save generations.
-- For ROMs up to v1.3: v1.4 removed the preference and its menu row.
local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,os.getenv("PW_CASE_NAME") or "BankSavings")
local B=require("bank_pc_lib")(F,S)
local measure=require("follower_interaction_lib")(F,S,B.unlocked).resources
local on,off=0x80000000,0xC0000000
local function lastDay()
  local pointer=F.sb2()+S.SaveBlock2.bankInterestDay
  return (F.r32(pointer)+(F.r32(pointer+4)<<32))-1
end
local function atChalet()
  local x,y=F.pos()
  return F.grp()==101 and F.mapn()==1 and x==2 and y==8 and B.unlocked()
end
local function open()
  return B.openBank(false) and B.await(B.bank,"A",600)
end
local function expect(cash,balance,flags)
  return F.money()==cash and B.word()==(flags|balance)
end
local function transferOne(row)
  if not (B.choose(row) and B.await(B.selecting,"A",750)) then return false end
  B.tap("Up",5);B.tap("A")
  return B.await(B.confirming,"A",750) and B.choose(0) and B.await(B.bank,"A",750)
end
local function advance()
  local s=F.sb2()
  F.w8(s+16,F.r8(s+16)//30*30+29)
  F.w8(s+17,59)
  F.w8(s+18,0)
  F.idle(65)
end
local function lifecycle()
  if not F.check("7.6 save opens with its original bank and auto-save ON",atChalet()
    and expect(5002,1021,on) and lastDay()==8074 and open()) then return end
  F.shot("auto-save-on")
  measure("chalet savings option")
  F.check("toggle OFF changes only the preference and leaves the cursor on the option",
    B.choose(2) and B.await(B.bank) and F.mcur()==2 and expect(5002,1021,off) and lastDay()==8074)
  F.shot("auto-save-off")
  F.check("closing and reopening the PC keeps the opted-out preference",
    B.leaveBank(false) and open() and expect(5002,1021,off))
  F.check("toggle ON on the same account preserves the balances and resumes savings",
    B.choose(2) and B.await(B.bank) and F.mcur()==2 and expect(5002,1021,on))
  if not F.check("a deposit is not split a second time and saves with auto-save ON",
    transferOne(0) and expect(5001,1022,on) and B.leaveBank(false)
    and B.saveContinue() and atChalet() and expect(5001,1022,on) and lastDay()==8074) then return end
  if not F.check("another real session opts out and withdraws a unit without clearing the preference",
    open() and B.choose(2) and B.await(B.bank) and transferOne(1) and expect(5002,1021,off)) then return end
  advance()
  F.check("interest still credits the account with auto-save OFF and preserves its flag",
    expect(5002,1041,off) and lastDay()==8075 and B.bank())
  F.check("Save/Continue keeps the opt-out with both new balances and the paid day",
    B.leaveBank(false) and B.saveContinue() and atChalet() and expect(5002,1041,off) and lastDay()==8075
    and open() and expect(5002,1041,off))
end
local function recovered()
  F.check("the damaged recent slot restores the earlier wallet, bank and auto-save ON together",
    atChalet() and expect(5001,1022,on) and lastDay()==8074 and F.r32(S.gSaveCounter)==25)
  F.check("the bank offers normal access and keeps the recovered state",
    open() and expect(5001,1022,on) and B.choose(3) and B.leaveBank(false))
end
F.run(function()
  if F.check("boots through actual Continue", F.boot(nil,true)) then
    if os.getenv("PW_BANK_SAVINGS")=="recover" then recovered() else lifecycle() end
  end
  F.finish()
end)
