-- RF-33 on an Adventura v16 fixture. Read quantities and moves from the running game.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraReusableTms")

local tm, hm, potion = 590, 682, 28
local bulletSeed, cut = 331, 15
local scriptBuffer = S.gStringVar4 + 960
local mode = os.getenv("PW_TM_CASE") or "teach"

local function le16(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = (value >> 8) & 255
end

local function le32(bytes, value)
  le16(bytes, value)
  le16(bytes, value >> 16)
end

local function startScript(address)
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, address)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function script(bytes)
  for i, value in ipairs(bytes) do F.w8(scriptBuffer + i - 1, value) end
  startScript(scriptBuffer)
end

local function grant(item, count, opcode)
  local bytes = {opcode or 0x44}
  le16(bytes, item)
  le16(bytes, count or 1)
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(25)
end

local function freeField()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function untilTrue(predicate, key, limit)
  for i = 1, limit or 140 do
    if predicate() then return true end
    if key and i % 8 == 1 then F.press(key, 2) else F.idle(1) end
  end
  return predicate()
end

local function warp(group, map, x, y)
  local bytes = {0x39, group, map, 0xFF}
  le16(bytes, x)
  le16(bytes, y)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0x27, 0x02
  script(bytes)
  return untilTrue(function()
    local px, py = F.pos()
    return freeField() and F.grp() == group and F.mapn() == map and px == x and py == y
  end, "B", 900)
end

local function num(item)
  local count = 0
  local key = F.r32(F.sb2() + S.SaveBlock2.encryptionKey) & 0xFFFF
  for pocket = 0, 4 do
    local slots = F.r32(S.gBagPockets + pocket * S.BagPocket.stride)
    for i = 0, F.pocketCap(pocket) - 1 do
      if F.r16(slots + i * 4) == item then
        count = count + (F.r16(slots + i * 4 + 2) ~ key)
      end
    end
  end
  return count
end

local function createMon(species, moves)
  local bytes = {0x23}
  le32(bytes, S.ScrCmd_createmon | 1)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0, 6
  le16(bytes, species)
  le16(bytes, 15)
  le32(bytes, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for i = 1, 4 do le16(bytes, moves[i] or 0) end
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(25)
end

local function mon(slot)
  return S.gParties + slot * S.Pokemon.size
end

local function knows(slot, move)
  local address = mon(slot)
  local personality = F.r32(address)
  local attacks = F.r8(S.sSubstructOffsets + 24 + personality % 24)
  local key = personality ~ F.r32(address + 4)
  for offset = 0, 6, 2 do
    local encrypted = F.r16(address + 32 + attacks * 12 + offset)
    local halfKey = offset % 4 == 0 and key or key >> 16
    if ((encrypted ~ halfKey) & 2047) == move then return true end
  end
  return false
end

local function tap(key, frames)
  F.press(key, 2)
  F.idle(frames or 36)
end

local function inBag()
  return F.cb2() == (S.CB2_BagMenuRun & ~1)
end

local function bagInput()
  return inBag() and F.taskLive(S.Task_BagMenu_HandleInput)
end

local function openBag(pocket)
  F.w8(S.gBagPosition + 5, pocket)
  for i = 0, 4 do
    F.w16(S.gBagPosition + 8 + i * 2, 0)
    F.w16(S.gBagPosition + 18 + i * 2, 0)
  end
  tap("Start", 55)
  if not F.selectStartIcon(2) then return false end
  tap("A", 55)
  return untilTrue(bagInput)
end

local function taskAddress(fn)
  for i = 0, S.Task.count - 1 do
    local task = S.gTasks + i * S.Task.stride
    if F.r8(task + S.Task.isActive) ~= 0 and (F.r32(task + S.Task.func) & ~1) == (fn & ~1) then
      return task
    end
  end
end

local function partyInput()
  return inBag() and taskAddress(S.Task_BagMenu_PartyInput)
end

local function selectRecipient(slot)
  for _ = 1, 6 do
    local task = partyInput()
    if not task then return false end
    if F.r16(task + S.Task.data + 8) == slot then return true end
    tap("Down")
  end
  return false
end

local function chooseItem(item)
  local pocket = F.r8(S.gBagPosition + 5)
  local slots = F.r32(S.gBagPockets + pocket * S.BagPocket.stride)
  for _ = 1, F.pocketCap(pocket) + 1 do
    local cursor = F.r16(S.gBagPosition + 8 + pocket * 2)
    local scroll = F.r16(S.gBagPosition + 18 + pocket * 2)
    if F.r16(slots + (cursor + scroll) * 4) == item then return true end
    tap("Down", 10)
  end
  return false
end

local function beginTeach(item)
  if not chooseItem(item) then return false end
  tap("A", 55)
  if not untilTrue(partyInput, "A", 480) then return false end
  F.idle(30)
  return true
end

local function returnToField()
  return untilTrue(freeField, "B", 300)
end

local function acquire()
  if not F.check("warp to Route 104's original TM giver", warp(0, 19, 4, 26)) then return false end
  startScript(S.Route104_EventScript_Boy2)
  untilTrue(function() return num(tm) >= 1 end, "A", 600)
  if not F.check("Route 104 gives exactly one Bullet Seed TM", num(tm) == 1, num(tm)) then return false end
  if not F.check("Route 104 gift finishes", untilTrue(freeField, "B", 900)) then return false end
  startScript(S.AzaleaTown_Gym_EventScript_GiveTM)
  local completed = untilTrue(freeField, "B", 900)
  F.check("Bugsy's separate reward cannot add a second copy", completed and num(tm) == 1, "quantity=" .. num(tm))

  return completed
end

local function saveContinue()
  tap("Start", 55)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 8 do tap("A", 100) end
  F.idle(300)
  client.reboot_core()
  F.idle(240)
  return F.boot()
end

local function teaching()
  if not F.check("open TM pocket", openBag(2)) then return end
  if not F.check("start teaching Bullet Seed", beginTeach(tm)) then return end
  F.check("cancel preserves the TM and all moves",
    untilTrue(bagInput, "B", 180) and num(tm) == 1 and not knows(0, bulletSeed) and not knows(1, bulletSeed))

  if not beginTeach(tm) then F.check("reopen teaching", false); return end
  if selectRecipient(2) then tap("A") end
  local rejected = not partyInput() and untilTrue(partyInput, "A", 480)
  F.check("incompatible Magikarp cannot learn Bullet Seed", rejected and not knows(2, bulletSeed) and num(tm) == 1)

  if selectRecipient(0) then tap("A") end
  F.check("Treecko learns Bullet Seed and keeps the TM", untilTrue(partyInput, "A", 480) and knows(0, bulletSeed) and num(tm) == 1)
  if selectRecipient(1) then tap("A") end
  F.check("Bulbasaur learns Bullet Seed with the same copy", untilTrue(partyInput, "A", 480) and knows(1, bulletSeed) and num(tm) == 1)

  -- The event command models forgetting from a fixture, leaving teaching to the actual bag UI.
  if not F.check("return to field", returnToField()) then return end
  local bytes = {0x7B, 0, 1}
  le16(bytes, 0)
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(25)
  if not F.check("Treecko has forgotten Bullet Seed", not knows(0, bulletSeed)) then return end
  if not openBag(2) then F.check("reopen the TM pocket", false); return end
  if beginTeach(tm) and selectRecipient(0) then tap("A") end
  F.check("the same TM teaches the forgotten move again", untilTrue(partyInput, "A", 480) and knows(0, bulletSeed) and num(tm) == 1)
  if not returnToField() then F.check("exit TM pocket", false); return end

  grant(hm)
  if not openBag(2) then F.check("open HM pocket", false); return end
  if beginTeach(hm) and selectRecipient(0) then tap("A") end
  F.check("Cut HM teaches normally and remains in the bag", untilTrue(partyInput, "A", 480) and knows(0, cut) and num(hm) == 1)
  if not returnToField() then F.check("exit HM pocket", false); return end

  grant(potion, 2)
  local hp = mon(0) + S.Pokemon.hp
  F.w16(hp, 1)
  if not openBag(0) or not chooseItem(potion) then F.check("select a Potion", false); return end
  tap("A"); tap("A"); tap("A")
  F.check("Potion heals and consumes one copy", untilTrue(partyInput, "A", 480) and F.r16(hp) > 1 and num(potion) == 1)
  if not returnToField() then F.check("exit item pocket", false); return end

  F.check("Save and Continue complete", saveContinue())
  F.check("Continue keeps both learned moves and the two machines",
    num(tm) == 1 and num(hm) == 1 and knows(0, bulletSeed) and knows(1, bulletSeed) and knows(0, cut))
end

local function choosePocket(wanted)
  for _ = 1, 5 do
    if F.r8(S.gBagPosition + 5) == wanted then return true end
    tap("Right", 50)
  end
  return false
end

local function shop()
  local sold = 619 -- Fire Blast, first on the original Lilycove counter list.
  if not F.check("warp to Lilycove's TM counter", warp(13, 19, 10, 4)) then return end
  F.w32(F.sb1() + S.SaveBlock1.money, 20000 ~ F.r32(F.sb2() + S.SaveBlock2.encryptionKey))
  startScript(S.LilycoveCity_DepartmentStore_4F_EventScript_ClerkRight)
  if not F.check("original TM mart opens", untilTrue(function() return taskAddress(S.Task_ShopMenu) end, "A", 480)) then return end
  tap("A", 90)
  local function buyInput() return F.cb2() == (S.CB2_BuyMenu & ~1) and taskAddress(S.Task_BuyMenu) end
  if not F.check("original stock opens for purchase", untilTrue(buyInput)) then return end
  tap("A")
  F.check("first purchase charges once and gives one TM",
    untilTrue(buyInput, "A", 540) and F.money() == 14500 and num(sold) == 1, F.money())
  tap("A")
  F.check("repeat request is sold out without charging",
    untilTrue(buyInput, "A", 540) and F.money() == 14500 and num(sold) == 1, F.money())

  tap("B", 90)
  if not F.check("return to mart menu", untilTrue(function() return taskAddress(S.Task_ShopMenu) end)) then return end
  if F.mcur() ~= 1 then tap("Down") end
  tap("A", 90)
  if not F.check("open mart Sell and select the purchased TM", untilTrue(bagInput) and choosePocket(2) and chooseItem(sold)) then return end
  for attempt = 1, 2 do
    F.idle(35)
    local selected = chooseItem(sold)
    if selected then F.press("A", 2) end
    local rejected = selected and F.r16(S.gSpecialVar_ItemId) == sold and not bagInput() and untilTrue(bagInput, "A", 480)
    F.check("sale " .. attempt .. " rejected without changing wallet or TM count",
      rejected and F.money() == 14500 and num(sold) == 1, F.money())
  end
end

local function pcCount(item)
  for i = 0, 149 do
    local entry = F.sb1() + 0x4A0 + i * 4 -- SaveBlock1.pcItems
    if F.r16(entry) == item then return F.r16(entry + 2), i end
  end
  return 0
end

local function itemStorage()
  return taskAddress(S.ItemStorageMenuProcessInput)
end

local function storage()
  grant(tm)
  local oldTm = 619
  grant(oldTm, 1, 0x49)
  if not F.check("fixture has a legacy PC copy and a different bag TM",
      pcCount(oldTm) == 1 and num(oldTm) == 0 and num(tm) == 1) then return end

  if not F.check("warp to the Littleroot bedroom PC", warp(1, 1, 4, 3)) then return end
  local bytes = {0x23}
  le32(bytes, S.BedroomPC | 1)
  bytes[#bytes + 1] = 0x02
  script(bytes)
  if not F.check("bedroom PC opens", untilTrue(function() return taskAddress(S.PlayerPCProcessMenuInput) end, "A", 300)) then return end
  F.idle(20)
  if not F.check("open Item Storage", untilTrue(itemStorage, "A", 420), F.mcur()) then return end
  tap("Down"); tap("A", 100)
  if not F.check("select a TM in Deposit", untilTrue(bagInput) and choosePocket(2) and chooseItem(tm)) then return end
  tap("A")
  local refused = taskAddress(S.WaitDepositErrorMessage) ~= nil
  F.check("the PC refuses to deposit the important TM", refused and num(tm) == 1 and pcCount(tm) == 0)
  untilTrue(bagInput, "A", 180)
  if not F.check("return to item storage", untilTrue(itemStorage, "B", 500)) then return end
  if F.mcur() ~= 0 then tap("Up") end
  tap("A", 80)
  if not F.check("open Withdraw list", untilTrue(function() return taskAddress(S.ItemStorage_ProcessInput) end, "A", 240)) then return end
  local _, index = pcCount(oldTm)
  for _ = 1, index do tap("Down", 10) end
  tap("A")
  F.check("legacy TM transfers from PC to the bag intact",
    untilTrue(function() return num(oldTm) == 1 and pcCount(oldTm) == 0 end, "A", 480) and num(tm) == 1)
end

F.run(function()
  if not F.check("previous own save accepts Continue as v16/AMND", F.boot()
      and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION and F.r32(F.sb2() + 0xF2C) == 0x444E4D41) then
    F.finish(); return
  end
  if mode == "grants" then
    acquire()
  elseif mode == "shop" then
    shop()
  elseif mode == "storage" then
    storage()
  else
    for i = 0, 6 * S.Pokemon.size - 1 do F.w8(S.gParties + i, 0) end
    F.w8(S.gPartiesCount, 0)
    createMon(252, {1})
    createMon(1, {33})
    createMon(129, {150})
    if acquire() then teaching() end
  end
  F.finish()
end)
