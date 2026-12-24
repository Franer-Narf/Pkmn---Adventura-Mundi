local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "BankPC")
local B = require("bank_pc_lib")(F, S)
local resources = require("follower_interaction_lib")(F, S, B.unlocked).resources

local function sample(label)
  local windows, tiles = 0, 0
  for i = 0, 31 do
    local window = S.gWindows + i * S.Window.stride
    if F.r32(window + S.Window.tileData) ~= 0 and F.r8(window + S.Window.bg) ~= 255 then
      windows = windows + 1
      tiles = tiles + F.r8(window + S.Window.width) * F.r8(window + S.Window.height)
    end
  end
  F.L(string.format("BANK_WINDOWS %s windows=%d bg_tiles=%d", label, windows, tiles))
  return resources(label) .. "/" .. windows .. "/" .. tiles
end

local function atMenu()
  return B.await(B.bank)
end

local function begin(row)
  return B.openAmounts(row) and B.choose(2) and B.await(B.selecting)
end
local function accept()
  B.tap("A")
  return atMenu()
end
local function maximum(row)
  return B.openAmounts(row) and B.choose(0) and atMenu()
end

local function retainedData()
  local data = {}
  local function append(addr, size)
    for i = 0, size - 1 do data[#data + 1] = string.char(F.r8(addr + i)) end
  end
  append(S.gParties, 6 * S.Pokemon.size)
  append(F.r32(S.gPokemonStoragePtr), 34144)
  append(F.sb1() + S.SaveBlock1.flags, 0xA60 // 8)
  append(F.sb3() + S.SaveBlock3.johtoFlags, 128)
  append(F.sb3() + S.SaveBlock3.regionalTravel, 168)
  append(F.sb2() + S.SaveBlock2.localTimeOffset, 8)
  append(F.sb2() + S.SaveBlock2.followerSlot, 1)
  local mask = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  for pocket = 0, 4 do
    local items = F.r32(S.gBagPockets + pocket * S.BagPocket.stride)
    for i = 0, F.pocketCap(pocket) - 1 do
      local item, quantity = F.r16(items + i * 4), F.r16(items + i * 4 + 2)
      if item ~= 0 then data[#data + 1] = string.pack("<I2I2", item, quantity ~ mask) end
    end
  end
  return table.concat(data)
end

F.run(function()
  if not F.check("boots into a disposable game", F.boot(nil, true)) then F.finish(); return end
  local mode = os.getenv("PW_BANK_PC") or "full"
  if mode == "recovery" then
    F.check("damaged latest slot restores both previous balances", B.amounts(0, 5000))
    F.check("same previous save generation is used for wallet and bank", F.r32(S.gSaveCounter) == tonumber(os.getenv("PW_BANK_COUNTER")))
    F.finish(); return
  end
  if not F.check("reaches the ordinary Oldale Center PC", B.warp(2, 2, 10, 2)) then F.finish(); return end
  if mode == "services" then
    local maxCursor = S.sMenu + S.Menu.maxCursorPos
    F.face("Up")
    F.check("pre-League PC lists the bank with the three original main rows", B.await(B.main, "A") and F.r8(maxCursor) == 3)
    F.check("main PC row 0 still starts Pokémon Storage", B.choose(0)
      and B.await(function() return F.taskLive(S.Task_PCMainMenu) end, "A"))
    F.check("Pokémon Storage returns to main PC", B.await(B.main, "B"))
    F.check("personal row 0 still starts Item Storage", B.choose(1) and B.await(B.personal, "A") and F.r8(maxCursor) == 2
      and B.choose(0) and B.await(function() return F.taskLive(S.ItemStorageMenuProcessInput) end))
    F.check("Item Storage returns to personal PC", B.await(B.personal, "B"))
    if F.check("personal row 1 still starts Mailbox", B.choose(1)
      and B.await(function() return F.taskLive(S.Task_ContinueTaskAfterMessagePrints) end)) then
      -- Mailbox is empty in this fixture; the original message waits for acknowledgement.
      F.check("Mailbox returns to personal PC", B.await(B.personal, "B"))
    end
    F.check("back from personal into the main PC", B.await(B.main, "B") and F.r8(maxCursor) == 3)
    F.check("main row 2 opens the bank with nothing in between", B.choose(2) and B.await(B.bank, nil, 60))
    B.tap("B")
    F.check("back from the bank into the main PC", B.await(B.main) and F.r8(maxCursor) == 3)
    F.check("the last main row logs off", B.choose(3) and B.await(B.unlocked))
    local id = 0x94C
    local flag = F.sb1() + S.SaveBlock1.flags + id // 8
    F.w8(flag, F.r8(flag) | (1 << (id % 8)))
    F.face("Up")
    F.check("post-League PC adds the Hall of Fame", B.await(B.main, "A") and F.r8(maxCursor) == 4)
    F.idle(8); F.shot("pc_main_champion")
    F.check("post-League row 2 opens the bank", B.choose(2) and B.await(B.bank, nil, 60))
    B.tap("B")
    F.check("back from the bank into the five-row PC", B.await(B.main) and F.r8(maxCursor) == 4)
    F.check("the last post-League row logs off", B.choose(4) and B.await(B.unlocked))
    F.face("Up")
    F.check("post-League row 3 calls the Hall of Fame viewer", B.await(B.main, "A") and B.choose(3)
      and B.await(function() return F.cb2() == (S.CB2_DoHallOfFamePC & ~1) end))
    F.finish(); return
  end
  if mode == "legacy" then
    F.check("the older file continues with an open account and its own cash", B.word() & 0x80000000 ~= 0)
    F.finish(); return
  end
  F.check("a new game starts with 3000 in cash and an empty account", B.amounts(3000, 0),
    string.format("cash=%d word=%08X", F.money(), B.word()))
  -- A file from before v1.4 that never visited the bank: a zero word and its cash in the wallet.
  B.put(5000)
  F.w32(F.sb2() + S.SaveBlock2.bankAccount, 0)
  if not F.check("Continue opens the account of an older file and leaves its cash alone",
    B.saveContinue() and B.amounts(5000, 0)) then F.finish(); return end
  if not F.check("the actual PC opens the bank without a prompt",
    B.openBank(false) and atMenu() and F.mcur() == 0 and F.r8(S.sMenu + S.Menu.maxCursorPos) == 2) then F.finish(); return end
  F.shot("bank_menu")
  local oldMoney = 5000
  local steady = sample("bank menu")
  F.check("no funds in an empty account", B.choose(1) and atMenu() and B.amounts(oldMoney, 0))

  if mode == "persist" then
    local retained = retainedData()
    B.put(5000)
    F.check("save after a visit then Continue", B.leaveBank(false) and B.saveContinue() and B.amounts(5000, 0))
    F.check("re-enter after Continue", B.openBank(false) and atMenu())
    F.check("deposit entire wallet with the real selector", maximum(0) and B.amounts(0, 5000))
    F.check("save after deposit and Continue", B.leaveBank(false) and B.saveContinue() and B.amounts(0, 5000))
    -- Leave deposit and withdrawal in adjacent generations for the separate fault test.
    F.check("re-enter after deposit and withdraw all funds", B.openBank(false) and atMenu() and maximum(1) and B.amounts(5000, 0))
    F.check("save after withdrawal and Continue without replay", B.leaveBank(false) and B.saveContinue() and B.amounts(5000, 0))
    F.check("team, PC, bag, badges, clock, follower and teams[3] survive the playable transfers",
      retainedData() == retained)
    F.finish(); return
  end

  B.put(250000, 75000000)
  F.check("the amounts open with everything selected", B.openAmounts(0) and F.mcur() == 0 and F.r8(S.sMenu + S.Menu.maxCursorPos) == 3)
  sample("amounts")
  F.idle(8)
  F.shot("deposit_amounts")
  F.check("Back and B in the amounts preserve both balances", B.choose(3) and atMenu() and B.openAmounts(0)
    and B.await(B.bank, "B") and B.amounts(250000, 75000000))
  F.check("accepting zero returns to the amounts", begin(0) and (function() B.tap("A"); return B.await(B.choosing) end)()
    and F.mcur() == 2 and B.amounts(250000, 75000000) and B.await(B.bank, "B"))
  F.check("the digit selector opens", begin(0))
  sample("amount selector")
  F.idle(8)
  F.shot("amount_selector")
  B.tap("Up"); B.tap("B")
  F.check("B in the selector returns to the amounts and preserves both balances", B.await(B.choosing) and F.mcur() == 2
    and B.amounts(250000, 75000000) and B.await(B.bank, "B"))
  F.check("the selector starts on the highest digit", begin(0) and (function() B.tap("Up"); return accept() end)()
    and B.amounts(150000, 75100000))
  F.idle(8)
  F.shot("deposit_done")
  sample("deposit completed")
  F.check("the cursor stays on the last operation", begin(1) and (function() B.tap("Up"); B.tap("Up"); return accept() end)()
    and B.amounts(350000, 74900000) and F.mcur() == 1)
  F.shot("withdrawal_done")
  sample("withdrawal completed")
  F.check("a middle digit can be edited", begin(1) and (function()
    B.tap("Right"); B.tap("Up"); B.tap("Right"); B.tap("Up"); B.tap("Up"); B.tap("Left"); B.tap("Down"); return accept() end)()
    and B.amounts(352000, 74898000))
  B.put(250001, 74900000)
  F.check("half rounds up", B.openAmounts(0) and B.choose(1) and atMenu() and B.amounts(125000, 75025001))
  F.check("half of a withdrawal is half of what fits in the wallet", B.openAmounts(1) and (function() F.idle(8); F.shot("withdraw_amounts"); return B.choose(1) end)()
    and atMenu() and B.amounts(562500, 74587501))
  B.put(350000, 74900000)
  F.check("maximum deposit works", maximum(0) and B.amounts(0, 75250000))
  F.check("empty wallet cannot deposit", B.choose(0) and atMenu() and B.amounts(0, 75250000))
  F.check("wallet-clamped maximum withdrawal works", maximum(1) and B.amounts(999999, 74250001))
  F.check("full wallet refuses withdrawal", B.choose(1) and atMenu() and B.amounts(999999, 74250001))

  B.put(90, 999999998)
  F.check("one unit of bank capacity clamps the selector", begin(0))
  B.tap("Up"); B.tap("Up"); B.tap("Left")
  F.check("deposit of one reaches the nine-digit maximum", accept() and B.amounts(89, 999999999))
  F.check("full bank rejects a further deposit", B.choose(0) and atMenu() and B.amounts(89, 999999999))
  F.shot("max_balance")
  F.check("withdraws exactly one unit", B.openUnits(1) and (function() B.tap("Up"); return accept() end)()
    and B.amounts(90, 999999998))

  B.put(100, 0)
  F.check("can stage a transfer before its available cash changes", begin(0))
  B.tap("Select")
  B.put(99)
  F.check("accepting revalidates the amount without partial transfer", accept() and B.amounts(99, 0))
  B.put(1, 0)
  F.check("half of one unit is one unit", B.openAmounts(0) and B.choose(1) and atMenu() and B.amounts(0, 1))
  B.put(99, 0)
  -- A 30-minute game day ends while a screen is open: the amounts must include the new interest.
  local function crossDay()
    local sb = F.sb2()
    F.w16(sb + 14, F.r16(sb + 14) + 1)
    F.w8(sb + 16, 29); F.w8(sb + 17, 59); F.w8(sb + 18, 0)
    F.idle(130)
  end
  B.put(0, 1000)
  F.w32(F.sb2() + S.SaveBlock2.bankInterestDay, 0); F.w32(F.sb2() + S.SaveBlock2.bankInterestDay + 4, 0)
  crossDay()
  local before = B.word() & 0x3FFFFFFF
  F.check("the amounts open before the day ends", B.openAmounts(1) and B.choosing())
  crossDay()
  local after = B.word() & 0x3FFFFFFF
  F.check("everything includes the interest earned with the amounts open", after > before and B.choosing()
    and B.choose(0) and atMenu() and B.amounts(after, 0), string.format("%d -> %d, cash=%d", before, after, F.money()))
  B.put(0, 1000)
  F.check("the digit selector opens before the day ends", begin(1))
  crossDay()
  after = B.word() & 0x3FFFFFFF
  B.tap("Select")
  F.check("the maximum includes the interest earned with the selector open", after > 1000 and accept()
    and B.amounts(after, 0), string.format("bank=%d cash=%d", after, F.money()))
  B.put(99, 0)
  F.check("current resources return to bank baseline", sample("after transfers and cancellations") == steady)
  F.check("Back and the main PC return control", B.choose(2) and B.leaveBank(false))
  local baseline = sample("field after bank")

  for _ = 1, 3 do
    if not F.check("bank reopens without resetting the balance and closes cleanly",
      B.openBank(false) and atMenu() and B.amounts(99, 0) and B.leaveBank(false)) then break end
  end
  F.check("repeated bank visits release the same windows and heap", sample("after repeated visits") == baseline)
  F.w32(F.sb2() + S.SaveBlock2.bankAccount, 0xFFFFFFFF)
  F.check("invalid account reports failure and returns to the PC", B.openBank(false) and B.await(B.main)
    and B.word() == 0xFFFFFFFF and F.money() == 99 and B.leaveBank(false))
  F.finish()
end)
