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
  return B.choose(row) and B.await(B.selecting)
end
local function confirm()
  B.tap("A")
  return B.await(B.confirming)
end
local function yes()
  return B.choose(0) and atMenu()
end
local function maximum(row)
  if not begin(row) then return false end
  B.tap("Select")
  return confirm() and yes()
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
  if mode == "write-6.1" then
    F.check("6.1 writes a closed account through the original Save and Continue flow",
      B.word() == 0 and B.saveContinue() and B.word() == 0)
    F.finish(); return
  end
  if mode == "recovery" then
    F.check("damaged latest slot restores both previous balances", B.amounts(0, 5000))
    F.check("same previous save generation is used for wallet and bank", F.r32(S.gSaveCounter) == tonumber(os.getenv("PW_BANK_COUNTER")))
    F.finish(); return
  end
  if not F.check("reaches the ordinary Oldale Center PC", B.warp(2, 2, 10, 2)) then F.finish(); return end
  if mode == "services" then
    local maxCursor = S.sMenu + S.Menu.maxCursorPos
    F.face("Up")
    F.check("pre-League PC keeps the three original main rows", B.await(B.main, "A") and F.r8(maxCursor) == 2)
    F.check("main PC row 0 still starts Pokémon Storage", B.choose(0)
      and B.await(function() return F.taskLive(S.Task_PCMainMenu) end, "A"))
    F.check("Pokémon Storage returns to main PC", B.await(B.main, "B"))
    F.check("personal row 0 still starts Item Storage", B.choose(1) and B.await(B.personal, "A")
      and B.choose(0) and B.await(function() return F.taskLive(S.ItemStorageMenuProcessInput) end))
    F.check("Item Storage returns to personal PC", B.await(B.personal, "B"))
    if F.check("personal row 1 still starts Mailbox", B.choose(1)
      and B.await(function() return F.taskLive(S.Task_ContinueTaskAfterMessagePrints) end)) then
      -- Mailbox is empty in this fixture; the original message waits for acknowledgement.
      F.check("Mailbox returns to personal PC", B.await(B.personal, "B"))
    end
    F.check("PC shuts down and releases field controls", B.leaveBank(false))
    local id = 0x94C
    local flag = F.sb1() + S.SaveBlock1.flags + id // 8
    F.w8(flag, F.r8(flag) | (1 << (id % 8)))
    F.face("Up")
    F.check("post-League PC retains Hall of Fame and the four main rows", B.await(B.main, "A") and F.r8(maxCursor) == 3)
    F.check("post-League row 1 still reaches the bank", B.choose(1) and B.await(B.personal, "A")
      and B.choose(2) and B.await(B.opening))
    B.tap("B")
    F.check("back from personal into the four-row PC", B.await(B.personal) and B.await(B.main, "B") and F.r8(maxCursor) == 3)
    F.check("post-League row 2 still calls the Hall of Fame viewer", B.choose(2)
      and B.await(function() return F.cb2() == (S.CB2_DoHallOfFamePC & ~1) end))
    F.finish(); return
  end
  local oldMoney = F.money()
  F.check("older own save starts with a closed account", B.word() == 0)
  if not F.check("the actual PC exposes the bank and asks for explicit opening",
    B.openBank(false) and B.await(B.opening) and F.mcur() == 1) then F.finish(); return end
  sample("opening confirmation")
  if mode == "legacy" or mode == "closed61" then
    F.check("the older file can open an empty free account", yes() and B.amounts(oldMoney, 0))
    F.check("returns to the field", B.leaveBank(false))
    F.finish(); return
  end
  B.tap("B")
  F.check("cancel opening preserves both balances and returns to the personal menu",
    B.await(B.personal) and B.word() == 0 and F.money() == oldMoney)
  if not F.check("explicit Yes opens a free zero-balance account",
    B.choose(2) and B.await(B.opening) and yes() and B.amounts(oldMoney, 0)) then F.finish(); return end
  local steady = sample("bank menu")
  F.check("no funds in an empty account", B.choose(1) and atMenu() and B.amounts(oldMoney, 0))

  if mode == "persist" then
    local retained = retainedData()
    B.put(5000)
    F.check("save after opening then Continue", B.leaveBank(false) and B.saveContinue() and B.amounts(5000, 0))
    F.check("re-enter after opening with no second prompt", B.openBank(false) and atMenu())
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
  F.check("zero amount cancels cleanly", begin(0) and (function() B.tap("A"); return atMenu() end)()
    and B.amounts(250000, 75000000))
  F.check("quantity selection opens", begin(0))
  sample("amount selector")
  F.shot("amount_selector")
  B.tap("Select"); B.tap("B")
  F.check("B in amount selector preserves both balances", atMenu() and B.amounts(250000, 75000000))
  F.check("a six-digit deposit can be selected by place", begin(0))
  for _ = 1, 5 do B.tap("Left") end
  B.tap("Up")
  F.check("transfer prompts with default No", confirm() and F.mcur() == 1)
  sample("transfer confirmation")
  F.idle(8)
  F.shot("transfer_confirmation")
  B.tap("B")
  F.check("B during confirmation returns to same selection", B.await(B.selecting) and B.amounts(250000, 75000000))
  F.check("six-digit transfer debits 100000 exactly", confirm() and yes() and B.amounts(150000, 75100000))
  sample("deposit completed")
  F.check("the withdrawal selector opens", begin(1))
  for _ = 1, 5 do B.tap("Left") end
  B.tap("Up"); B.tap("Up")
  F.check("withdraws 200000 exactly", confirm() and yes() and B.amounts(350000, 74900000))
  sample("withdrawal completed")
  F.check("maximum deposit works", maximum(0) and B.amounts(0, 75250000))
  F.check("empty wallet cannot deposit", B.choose(0) and atMenu() and B.amounts(0, 75250000))
  F.check("wallet-clamped maximum withdrawal works", maximum(1) and B.amounts(999999, 74250001))
  F.check("full wallet refuses withdrawal", B.choose(1) and atMenu() and B.amounts(999999, 74250001))

  B.put(90, 999999998)
  F.check("one unit of bank capacity clamps the selector", begin(0))
  B.tap("Up"); B.tap("Up")
  F.check("deposit of one reaches the nine-digit maximum", confirm() and yes() and B.amounts(89, 999999999))
  F.check("full bank rejects a further deposit", B.choose(0) and atMenu() and B.amounts(89, 999999999))
  F.shot("max_balance")
  F.check("withdraws exactly one unit", begin(1) and (function() B.tap("Up"); return confirm() and yes() end)()
    and B.amounts(90, 999999998))

  B.put(100, 0)
  F.check("can stage a transfer before its available cash changes", begin(0))
  B.tap("Select")
  F.check("stale transfer is awaiting confirmation", confirm())
  B.put(99)
  F.check("confirmation revalidates the amount without partial transfer", yes() and B.amounts(99, 0))
  F.check("current resources return to bank baseline", sample("after transfers and cancellations") == steady)
  F.check("Back, personal PC and main PC return control", B.choose(3) and B.leaveBank(false))
  local baseline = sample("field after bank")

  for _ = 1, 3 do
    if not F.check("bank reopens without resetting the balance and closes cleanly",
      B.openBank(false) and atMenu() and B.amounts(99, 0) and B.leaveBank(false)) then break end
  end
  F.check("repeated bank visits release the same windows and heap", sample("after repeated visits") == baseline)
  F.w32(F.sb2() + S.SaveBlock2.bankAccount, 0xFFFFFFFF)
  F.check("invalid account reports failure and returns to the PC", B.openBank(false) and B.await(B.personal)
    and B.word() == 0xFFFFFFFF and F.money() == 99 and B.leaveBank(false))
  F.finish()
end)
