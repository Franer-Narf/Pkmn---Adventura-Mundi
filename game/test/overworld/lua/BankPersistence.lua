-- Seed only the internal account word. Save and Continue are driven through the actual menus.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "BankPersistence")
local openBit = 0x80000000
local function account() return F.sb2() + S.SaveBlock2.bankAccount end

local function bytes(addr, count)
  local out = {}
  for i = 0, count - 1 do out[#out + 1] = string.char(F.r8(addr + i)) end
  return table.concat(out)
end

local function inventory()
  local key = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  local out = {}
  for pocket = 0, 4 do
    local items = F.r32(S.gBagPockets + pocket * S.BagPocket.stride)
    for i = 0, F.pocketCap(pocket) - 1 do
      local item, quantity = F.r16(items + i * 4), F.r16(items + i * 4 + 2)
      if item ~= 0 then out[#out + 1] = string.pack("<I2I2", item, quantity ~ key) end
    end
  end
  return table.concat(out)
end

local function saveContinue()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  F.press("Start", 2); F.idle(55)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 70 do
    F.press("A", 2); F.idle(17)
    if F.r16(S.gSaveAttemptStatus) == 1 then
      F.idle(130)
      client.reboot_core(); F.idle(245)
      return F.boot(nil, true)
    end
  end
  return false
end

F.run(function()
  if not F.check("Continue loads the disposable own save", F.boot(nil, true)) then F.finish(); return end
  if os.getenv("PW_BANK_RECOVERY") == "1" then
    F.check("Continue falls back to the prior slot after the newest bank word fails its checksum",
      F.r32(S.gSaveCounter) == 4 and F.r32(account()) == (openBit | 50000000))
    F.check("recovery keeps the existing cash and chosen companion",
      F.money() == 3000 and F.r8(F.sb2() + S.SaveBlock2.followerSlot) == 5)
    F.finish()
    return
  end
  F.check("AMND v16 loads a closed account with no balance", F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
    and F.r32(F.sb2() + 0xF2C) == 0x444E4D41 and F.r32(account()) == 0)
  local cash, bag = F.money(), inventory()
  local party = bytes(S.gParties, 6 * S.Pokemon.size)
  local boxes = bytes(F.r32(S.gPokemonStoragePtr), 34144)
  local progress = bytes(F.sb1() + S.SaveBlock1.flags, 0xA60 // 8)
  local johto = bytes(F.sb3() + S.SaveBlock3.johtoFlags, 128)
  local travel = bytes(F.sb3() + S.SaveBlock3.regionalTravel, 168)
  local clock = bytes(F.sb2() + S.SaveBlock2.localTimeOffset, 8)
  local follower = F.r8(F.sb2() + S.SaveBlock2.followerSlot)
  local region = F.r8(F.sb2() + S.SaveBlock2.currentRegion)
  local counter = F.r32(S.gSaveCounter)

  F.check("fixture has a selected companion and cash independent of the bank", follower > 0 and cash > 0)
  for _, balance in ipairs({0, 50000000, 999999999}) do
    local word = openBit | balance
    F.w32(account(), word)
    if not F.check("Save/Continue persists the exact open account word for " .. balance, saveContinue()
      and F.r32(account()) == word) then F.finish(); return end
    counter = counter + 1
    F.check("save advances to the alternate slot", F.r32(S.gSaveCounter) == counter)
    F.check("bank state leaves cash, bag, party, PC and follower intact", F.money() == cash and inventory() == bag
      and bytes(S.gParties, 6 * S.Pokemon.size) == party and bytes(F.r32(S.gPokemonStoragePtr), 34144) == boxes
      and F.r8(F.sb2() + S.SaveBlock2.followerSlot) == follower)
    F.check("badges, region, travel teams and clock rollover stay intact", bytes(F.sb1() + S.SaveBlock1.flags, 0xA60 // 8) == progress
      and bytes(F.sb3() + S.SaveBlock3.johtoFlags, 128) == johto
      and bytes(F.sb3() + S.SaveBlock3.regionalTravel, 168) == travel
      and bytes(F.sb2() + S.SaveBlock2.localTimeOffset, 8) == clock
      and F.r8(F.sb2() + S.SaveBlock2.currentRegion) == region)
  end
  F.finish()
end)
