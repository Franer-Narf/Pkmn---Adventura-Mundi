-- Arrange prerequisites on disposable saves; purchase, boarding and saving use actual input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateIslandPurchase")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)
local mode = os.getenv("PW_ISLAND_PURCHASE") or "funded"
local harbor, island = 10, 101
local champion, international, ownership = 0xA4A, 0xDD6, 0xDD8
local price, cash = 50000000, 5000

local function flag(id, enabled)
  local addr = F.sb1() + S.SaveBlock1.flags + id // 8
  local mask = 1 << (id % 8)
  if enabled ~= nil then
    F.w8(addr, enabled and (F.r8(addr) | mask) or (F.r8(addr) & ~mask))
  end
  return F.r8(addr) & mask ~= 0
end

local function account() return F.sb2() + S.SaveBlock2.bankAccount end
local function voyage() return F.sb1() + S.SaveBlock1.vars + 0xFA * 2 end
local function yesNo() return F.taskLive(S.Task_HandleYesNoInput) end
local function confirmPrompt()
  local visible = B.await(yesNo,"A")
  F.idle(8) -- The original Yes/No task ignores input for its first five frames.
  return visible
end
local function at(group,map,x,y)
  local px, py = F.pos()
  return B.unlocked() and F.grp()==group and F.mapn()==map and px==x and py==y
end
local function atHarbor() return at(13,harbor,8,11) end
local function atDock() return at(island,0,45,68) end
local function validSave()
  return F.r8(F.sb2()+S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION and F.r32(F.sb2()+0xF2C)==0x444E4D41
end
local function identity()
  local slot = F.r8(F.sb2()+S.SaveBlock2.followerSlot)
  local mon = S.gParties+(slot-1)*S.Pokemon.size
  return slot > 0 and string.pack("<I1I4I4",slot,F.r32(mon),F.r32(mon+4))
end

local function service()
  F.face("Up")
  return B.await(B.main,"A",1200)
    and F.r8(S.sMenu+S.Menu.maxCursorPos)==(flag(ownership) and 3 or 2)
    and F.r8(S.sLilycoveSSTidalSelections+1)==7
    and B.choose(1)
end

local function digits(addr)
  local output = {}
  for i = 0, 9 do
    local char = F.r8(addr+i)
    if char == 0xFF then return table.concat(output) end
    if char < 0xA1 or char > 0xAA then return nil end
    output[#output+1] = tostring(char-0xA1)
  end
end

local function sail()
  return service() and confirmPrompt() and B.choose(0)
    and B.await(atDock,"A",2200)
end

local function mainland()
  F.face("Down")
  return confirmPrompt() and B.choose(0) and B.await(atHarbor,"A",2200)
end

local function checkPurchase()
  if not F.check("own 6.2 save loads with an unowned island and AMND v16", validSave() and not flag(ownership)
    and B.amounts(cash,0)) then return end
  local companion = identity()
  flag(champion,false)
  flag(international,false)
  flag(0x1D0,false) -- Scott and tickets are not prerequisites for the private service.
  for _, id in ipairs({0x99B,0x9BD,0x9BE,0x9C8}) do flag(id,false) end
  flag(0x38C,false); flag(0x38D,true); flag(0x2EC,true); flag(0x35D,false)
  local funds = mode=="exact" and price or 999999999
  B.put(cash,funds)
  F.w16(voyage(),2) -- Sentinel for the unrelated event-island return route.
  if not F.check("arranges the initial state at the public harbor", B.warp(13,harbor,8,11)) then return end
  F.face("Up")
  B.tap("A",65)
  F.check("before the League there is no ferry menu or access", not B.unlocked() and not B.main()
    and B.await(atHarbor,"A") and B.amounts(cash,funds) and not flag(ownership))

  flag(champion,true)
  for _, rejection in ipairs({{0,"closed account"},{1,"invalid account"},{0x80000000 | (price-cash-1),"one unit short with the cash included"}}) do
    F.w32(account(),rejection[1])
    F.check(rejection[2].." is refused by the clerk",service() and not yesNo()
      and B.await(atHarbor,"A") and not flag(ownership) and F.money()==cash and B.word()==rejection[1])
  end
  B.put(cash,funds)
  if not F.check("without international permission or a ticket, quote shows exact price, cash and bank balance",
    not flag(international) and F.itemCount(727)==0 and service() and confirmPrompt()
    and digits(S.gStringVar1)==tostring(price) and digits(S.gStringVar2)==tostring(cash)
    and digits(S.gStringVar3)==tostring(funds)) then return end
  F.shot("bank_quote")
  B.tap("B")
  F.check("cancelling the quote preserves both balances and no ownership",
    B.await(atHarbor) and not flag(ownership) and B.amounts(cash,funds))
  if not F.check("confirmation rechecks the available balance",service() and confirmPrompt()) then return end
  B.put(cash,price-cash-1)
  F.check("a stale quote cannot buy the property",B.choose(0) and B.await(atHarbor,"A")
    and not flag(ownership) and B.amounts(cash,price-cash-1))
  B.put(cash,funds)

  local before = F.r32(S.gSaveCounter)
  if not F.check("Save/Continue before purchase keeps a coherent unowned account",B.saveContinue() and atHarbor()
    and validSave() and F.r32(S.gSaveCounter)==before+1 and not flag(ownership) and B.amounts(cash,funds)) then return end
  if not F.check("player explicitly buys from the clerk, without also boarding",service() and confirmPrompt()
    and B.choose(0) and B.await(atHarbor,"A") and flag(ownership) and B.amounts(0,funds-(price-cash))) then return end
  F.check("purchase does not save automatically or change the ticket return record",
    F.r32(S.gSaveCounter)==before+1 and F.r16(voyage())==2 and not flag(international))
  F.check("owned property is a travel option; cancelling it makes no new purchase",
    service() and confirmPrompt() and B.choose(1) and B.await(B.main,"A")
    and B.await(atHarbor,"B") and B.amounts(0,funds-(price-cash)) and flag(ownership))
  if not F.check("free ferry goes from the clerk to the private dock",sail() and F.r16(voyage())==2) then return end
  F.shot("arrival")
  F.check("walks to the beach with the same Pikachu following", F.leg(45,63) and follower.visibleCount()==1
    and companion and identity()==companion and F.r8(S.gCurrentRegion)==3)
  if not F.check("Save/Continue on the island retains the paid ownership and the same companion",
    F.leg(45,68) and B.saveContinue() and atDock() and validSave() and F.r32(S.gSaveCounter)==before+2
    and flag(ownership) and B.amounts(0,funds-(price-cash)) and identity()==companion) then return end
  F.check("original island sailor still returns to the fixed harbor berth",mainland() and F.r16(voyage())==2)
  F.check("repeat ferry is free and keeps ownership, Hoenn context and companion",sail() and flag(ownership)
    and B.amounts(0,funds-(price-cash)) and F.r16(voyage())==2 and identity()==companion
    and F.r8(S.gCurrentRegion)==3 and not flag(international))
end

local function purchaseWithInterest()
  flag(champion,true)
  flag(international,false)
  flag(0x1D0,false)
  flag(0x38C,false); flag(0x38D,true); flag(0x2EC,true); flag(0x35D,false)
  B.put(cash,49020000)
  if not F.check("arrives at the public harbor with an unowned island",
    not flag(ownership) and B.warp(13,harbor,8,11)) then return end
  F.check("the balance is initially rejected as insufficient",
    service() and B.await(atHarbor,"A") and not flag(ownership) and B.amounts(cash,49020000))
  -- Move played time forward without crossing a frame boundary. The quote
  -- itself must settle the outstanding day before checking available funds.
  local sb=F.sb2()
  F.w16(sb+14,F.r16(sb+14)+1)
  F.w8(sb+16,F.r8(sb+16)//30*30+10); F.w8(sb+17,0); F.w8(sb+18,0)
  if not F.check("the ferry quote settles pending interest before checking affordability",
    service() and confirmPrompt() and digits(S.gStringVar3)=="51000408" and B.amounts(cash,51000408)) then return end
  F.shot("quote")
  F.check("the confirmed purchase takes the cash and the rest from the credited balance",
    B.choose(0) and B.await(atHarbor,"A") and flag(ownership) and B.amounts(0,1005408))
end

F.run(function()
  if F.check("boots through the real new-game or Continue menu", F.boot(nil,true)) then
    if mode=="fresh" then
      F.check("new game begins with 3000 in cash, an empty account and no ownership",validSave() and B.amounts(3000,0) and not flag(ownership))
    elseif mode=="interest" then
      purchaseWithInterest()
    elseif mode=="recovery" then
      F.check("damaged latest slot restores the previous harbor save with unpaid ownership and full bank",
        atHarbor() and validSave() and not flag(ownership) and B.amounts(cash,999999999)
        and F.r16(voyage())==2 and identity())
      F.check("the restored account is offered the purchase again with the original funds",
        service() and confirmPrompt() and digits(S.gStringVar3)=="999999999")
      B.tap("B")
      F.check("cancelling the recovered quote keeps the previous generation intact",B.await(atHarbor)
        and not flag(ownership) and B.amounts(cash,999999999))
    else
      checkPurchase()
    end
  end
  F.finish()
end)
