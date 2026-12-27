-- Real party-menu choices, reordering, PC transfers and Save/Continue on an own v16 fixture.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "FollowerPartyReorder")
local mode = os.getenv("PW_FOLLOW_CASE")

local FLAG_SYS_POKEMON_GET = 0x948
local FOLLOWER = 0xFE
local OBJ_EVENT_MON = 0x4000
local USM_ICO_PARTY = 1
local PC_MENU_ROWS, PC_DEPOSIT, PC_WITHDRAW = 5, 1, 2
local MON = S.Pokemon.size

local function count() return F.r8(S.gPartiesCount) end
local function sb1Flag(id)
  local a = F.sb1() + S.SaveBlock1.flags + (id // 8)
  F.w8(a, F.r8(a) | (1 << (id % 8)))
end
local function followerSlot() return F.r8(F.sb2() + S.SaveBlock2.followerSlot) end

local function species(i)
  local a = S.gParties + i * MON
  local pers = F.r32(a)
  local s0 = F.r8(S.sSubstructOffsets + pers % 24) * 3
  return (F.r32(a + 32 + s0 * 4) ~ pers ~ F.r32(a + 4)) & 0x7FF
end
local function partyList()
  local t = {}
  for i = 0, count() - 1 do t[#t + 1] = tostring(species(i)) end
  return table.concat(t, ",")
end

local function followerSpecies()
  for i = 0, 15 do
    local b = S.gObjectEvents + i * S.ObjectEvent.stride
    if (F.r8(b) & 1) == 1 and F.r8(b + S.ObjectEvent.localId) == FOLLOWER then
      local gfx = F.r16(b + S.ObjectEvent.graphicsId)
      if gfx & OBJ_EVENT_MON == 0 then return -1 end
      return gfx & 0x0FFF
    end
  end
  return -1
end

local function tapDown(n) for _ = 1, n do F.press("Down", 3); F.idle(16) end end
local function drain(tries)
  for i = 1, tries or 40 do
    F.press("B", 3); F.idle(20)
    if i % 5 == 0 and F.ensureFree() then return true end
  end
  return F.ensureFree()
end
local function tap(key, settle)
  F.press(key, 2); F.idle(settle or 14)
end
local function runScript(bytes)
  local buf = S.gStringVar4 + 960
  for i, byte in ipairs(bytes) do F.w8(buf + i - 1, byte) end
  local context = S.sGlobalScriptContext
  F.w8(context, 0)
  F.w8(context + 1, 1)
  F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buf)
  F.w8(S.sGlobalScriptContextStatus, 0)
end
local function halfword(t, n)
  t[#t + 1] = n & 255
  t[#t + 1] = (n >> 8) & 255
end
local function give(speciesId, level, shiny, move)
  local t = { 0x23 }
  halfword(t, S.ScrCmd_createmon | 1)
  halfword(t, S.ScrCmd_createmon >> 16)
  t[#t + 1], t[#t + 2] = 0, 6
  halfword(t, speciesId)
  halfword(t, level)
  halfword(t, 0)
  halfword(t, (shiny and 32 or 0) | (move and 2 or 0)) -- bits 21 and 17
  if move then halfword(t, move) end
  if shiny then halfword(t, 0) end
  t[#t + 1] = 2
  runScript(t); F.idle(25)
end
local function refresh(group, map, x, y)
  local t = { 0x39, group or 0, map or 16, 255 }
  halfword(t, x or 7); halfword(t, y or 6)
  t[#t + 1], t[#t + 2] = 0x27, 2
  runScript(t); F.idle(150)
  return F.grp() == (group or 0) and F.mapn() == (map or 16) and F.ow()
end

local function menuMax() return F.rs8(S.sMenu + S.Menu.maxCursorPos) end
local function clearMenu() F.w8(S.sMenu + 2, 0); F.w8(S.sMenu + S.Menu.maxCursorPos, 0) end
local function pcMenuLive() return F.ow() and menuMax() == PC_MENU_ROWS - 1 end
local function cursorTo(row)
  for _ = 1, 8 do
    if F.mcur() == row then return true end
    F.press(F.mcur() < row and "Down" or "Up", 2); F.idle(12)
  end
  return F.mcur() == row
end

local function openPC()
  clearMenu()
  F.dbg(); F.idle(60)
  tapDown(1); F.press("A", 3); F.idle(60)
  F.press("A", 3); F.idle(60)
  for _ = 1, 200 do
    if pcMenuLive() then F.idle(30); return true end
    F.press("A", 2); F.idle(18)
  end
  return false
end
local function closePC()
  for _ = 1, 6 do
    if F.ow() and not pcMenuLive() then break end
    F.press("B", 2); F.idle(60)
  end
  drain(20)
end
local function exitStorage()
  for _ = 1, 4 do
    F.press("B", 2); F.idle(60)
    if F.ow() then break end
  end
  F.idle(60)
end

-- Deposit the party Pokemon at `slot` into the current box.
local function deposit(slot, tag)
  if not openPC() then F.shot(tag .. "_nopc"); return false end
  cursorTo(PC_DEPOSIT); F.press("A", 2); F.idle(150)
  for _ = 1, slot do F.press("Down", 2); F.idle(16) end
  F.press("A", 2); F.idle(40)
  F.shot(tag .. "_menu")
  F.press("A", 2); F.idle(60)
  F.press("A", 2); F.idle(90)
  F.shot(tag .. "_done")
  exitStorage()
  closePC()
  return true
end

local function withdraw(slot, tag)
  if not openPC() then F.shot(tag .. "_nopc"); return false end
  cursorTo(PC_WITHDRAW); F.press("A", 2); F.idle(150)
  for _ = 1, slot do F.press("Right", 2); F.idle(16) end
  F.press("A", 2); F.idle(40)
  F.shot(tag .. "_menu")
  F.press("A", 2); F.idle(90)
  F.shot(tag .. "_done")
  exitStorage()
  closePC()
  return true
end

local function openParty()
  F.press("Start", 2); F.idle(60)
  if not F.selectStartIcon(USM_ICO_PARTY) then F.L("  party icon not found"); return false end
  F.press("A", 2); F.idle(90)
  if F.cb2() ~= (S.CB2_UpdatePartyMenu & ~1) then F.L("  party menu did not open"); return false end
  return true
end
local function closeParty()
  for _ = 1, 4 do
    F.press("B", 2); F.idle(60)
    if F.ow() then break end
  end
  drain(20)
end

local function moveCursor(slot)
  for _ = 1, 9 do
    local current = F.r8(S.gPartyMenu + 9)
    if current == slot then return true end
    tap(current > slot and "Up" or "Down")
  end
  return false
end

local function partyFollow(slot)
  if not openParty() or not moveCursor(slot) then return false end
  tap("A", 40)
  if not F.selectPartyAction(28) then return false end
  tap("A", 55); tap("A", 35)
  closeParty()
  return F.ow()
end

local function partySwitch(a, b)
  if not openParty() or not moveCursor(a) then return false end
  tap("A", 40)
  if not F.selectPartyAction(1) then return false end
  tap("A", 40)
  for _ = 1, math.abs(b - a) do tap(b > a and "Down" or "Up") end
  tap("A", 100)
  closeParty()
  return F.ow()
end

local function saveContinue()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  tap("Start", 55)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 65 do
    tap("A", 16)
    if F.r16(S.gSaveAttemptStatus) == 1 then
      F.idle(110); client.reboot_core(); F.idle(245)
      return F.boot(nil, true) and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
        and F.r32(F.sb2() + 0xF2C) == 0x444E4D41
    end
  end
  return false
end

local function follower()
  local address, count = nil, 0
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(obj) & 1 ~= 0 and F.r8(obj + S.ObjectEvent.localId) == FOLLOWER then
      address, count = obj, count + 1
    end
  end
  return address, count
end

local function visible()
  local obj = follower()
  return obj and F.r8(obj + S.ObjectEvent.flags1) & 32 == 0
end

local function displayed(speciesId, shiny)
  local obj, active = follower()
  return obj and active == 1 and visible() and followerSpecies() == speciesId
    and (F.r16(obj + S.ObjectEvent.graphicsId) & 0x2000 ~= 0) == shiny
end

local function resources(tag)
  local sprites, palettes, tiles, heap = 0, 0, 0, 0
  for i = 0, 63 do
    if F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1 ~= 0 then sprites = sprites + 1 end
  end
  for i = 0, 15 do if F.r16(S.sSpritePaletteTags + i * 2) ~= 0xFFFF then palettes = palettes + 1 end end
  for i = 0, 127 do
    local bits = F.r8(S.sSpriteTileAllocBitmap + i)
    for j = 0, 7 do tiles = tiles + ((bits >> j) & 1) end
  end
  local addr = S.gHeap
  for _ = 1, 512 do
    if addr < S.gHeap or addr >= S.gHeap + 0x1C500 or F.r16(addr + 2) ~= 0xA3A3 then break end
    if F.r16(addr) & 1 ~= 0 then heap = heap + (F.r32(addr + S.MemBlock.size) & S.MemBlock.sizeMask) end
    addr = F.r32(addr + S.MemBlock.next)
    if addr == S.gHeap then break end
  end
  local oam = F.r8(S.sOamDummyIndex)
  F.L(string.format("FOLLOWER_RESOURCES %s heap=%d sprites=%d oam=%d palettes=%d obj_tiles=%d",
      tag, heap, sprites, oam, palettes, tiles))
  -- OAM entries can change with animation and screen culling. Compare allocations.
  return string.format("%d/%d/%d/%d", heap, sprites, palettes, tiles)
end

local function mon(slot) return S.gParties + slot * MON end
local function pid(slot) return F.r32(mon(slot)) end
local function mark(slot) return F.r8(mon(slot) + 27) & 15 end
local function copyDuplicate(from, to)
  for i = 0, MON - 1 do F.w8(mon(to) + i, F.r8(mon(from) + i)) end
  F.w8(mon(to) + 27, (F.r8(mon(from) + 27) & 240) | 3)
end

F.run(function()
  if not F.check("loads own v16 fixture", F.boot()) then F.finish(); return end
  -- Without a fixture the game opens in the Hoenn truck with an Egg; the party must start empty.
  if F.grp() == 25 then F.truckToHub(); F.dismiss(40) end
  if mode == "verify-prior" then
    F.check("Continue keeps the selected non-lead Latias from 5.5", count() == 6 and followerSlot() == 3
      and species(2) == 380 and refresh() and F.step("Down") and displayed(380, false))
    F.finish()
    return
  end
  sb1Flag(FLAG_SYS_POKEMON_GET)
  if mode == "battle" then
    give(25, 30, false, 344) -- Volt Tackle
    give(1, 25)
    if not F.check("chooses Pikachu and enters the field with it", refresh() and partyFollow(0)
      and followerSlot() == 1 and refresh() and F.step("Down") and displayed(25, false)) then F.finish(); return end
    local originalPid = pid(0)
    F.w16(mon(0) + S.Pokemon.hp, 1)
    runScript({0xB6, 10, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0xB7, 2}) -- Caterpie
    local fought, returned = false, false
    for frame = 1, 8000 do
      fought = fought or F.cb2() == S.BattleMainCB2
      if fought and F.ow() and F.r8(S.sGlobalScriptContextStatus) ~= 0 then returned = true; break end
      if frame % 16 == 1 then F.press("A", 2) else F.idle(1) end
    end
    F.check("the chosen Pokémon faints from recoil in a real won battle",
      fought and returned and F.outcome() == 1 and F.r16(mon(0) + S.Pokemon.hp) == 0)
    F.check("after the battle the conscious ally appears and Pikachu stays selected",
      followerSlot() == 1 and pid(0) == originalPid and refresh() and F.step("Down") and displayed(1, false))
    F.finish()
    return
  end
  for _, sp in ipairs({1, 25, 380, 381, 37, 25}) do give(sp, 25, sp == 381) end
  if not F.check("six Pokémon in the active party", count() == 6, partyList()) then F.finish(); return end
  if mode == "save-prior" then
    local originalPid = pid(2)
    F.check("selects Latias from a non-lead slot on 5.5", refresh() and partyFollow(2) and followerSlot() == 3)
    F.check("writes a prior own save with Latias selected", saveContinue() and pid(2) == originalPid and followerSlot() == 3)
    F.finish()
    return
  end
  copyDuplicate(1, 5)
  F.check("two Pikachu share species, level, PID, OT and nickname", pid(1) == pid(5)
    and F.r32(mon(1) + 4) == F.r32(mon(5) + 4) and species(1) == species(5) and mark(5) == 3)
  local original = partyList()
  F.check("reaches an ordinary Hoenn route", refresh())
  for slot = 0, 5 do
    F.check("manually chooses party slot " .. (slot + 1), partyFollow(slot) and followerSlot() == slot + 1)
  end
  F.check("selecting a follower leaves the party order unchanged", partyList() == original)
  F.check("real Switch moves slot 6 to the lead and tracks the marked Pokémon",
    partySwitch(5, 0) and followerSlot() == 1 and mark(0) == 3 and species(0) == 25, partyList())
  F.check("same-PID members can switch without changing the choice",
    partySwitch(0, 1) and followerSlot() == 2 and mark(1) == 3 and mark(0) ~= 3, partyList())
  local twinsPid = pid(1)
  F.check("saving immediately and Continue recover the marked twin",
    saveContinue() and followerSlot() == 2 and pid(1) == twinsPid and mark(1) == 3, partyList())

  F.check("PC deposit of the other twin compacts the chosen slot",
    deposit(0, "deposit_other") and count() == 5 and followerSlot() == 1 and mark(0) == 3, partyList())
  F.check("PC deposit of the chosen Pokémon cancels its choice",
    deposit(0, "deposit_chosen") and count() == 4 and followerSlot() == 0, partyList())
  F.check("PC withdrawal returns a former follower without restoring its old choice",
    withdraw(1, "withdraw_chosen") and count() == 5 and followerSlot() == 0 and mark(4) == 3, partyList())

  local latiosPid = pid(1)
  F.check("selects Latios without changing its identity", species(1) == 381 and partyFollow(1)
    and followerSlot() == 2 and pid(1) == latiosPid)
  F.check("shiny Latios spawns after a map reload", refresh() and F.step("Down") and displayed(381, true))
  local obj = follower()
  local pos = obj and F.r32(obj + 0x10)
  tap("Down", 30); tap("Down", 30); tap("Right", 30)
  local nextObj, active = follower()
  F.check("one follower moves behind the player after walking and turning", nextObj and active == 1
    and F.r32(nextObj + 0x10) ~= pos and followerSpecies() == 381)
  resources("shiny Latios on Route 101")
  F.check("selects the same slot again to restore the automatic lead",
    partyFollow(1) and followerSlot() == 0 and refresh() and F.step("Down") and followerSpecies() == 380)
  resources("Latias on foot")
  F.check("a fainted Pokémon may be chosen while a conscious ally appears",
    (function()
      F.w16(mon(1) + 86, 0)
      return partyFollow(1) and followerSlot() == 2 and refresh() and F.step("Down") and followerSpecies() == 380
    end)())
  F.check("walks to the original Oldale nurse", refresh(2, 2, 7, 7) and F.leg(7, 4))
  F.face("Up")
  for _ = 1, 45 do
    tap("A", 18)
    if F.r16(mon(1) + 86) > 0 then break end
  end
  for _ = 1, 14 do tap("B", 25) end
  F.check("the Pokémon Center heals the chosen Pokémon", F.r16(mon(1) + 86) == F.r16(mon(1) + 88))
  F.check("after healing the original choice reappears", refresh(0, 10, 5, 8) and F.step("Down")
    and followerSlot() == 2 and pid(1) == latiosPid and displayed(381, true))
  local normal = resources("Latios in Oldale")
  F.check("the original Vulpix sprite follows", species(2) == 37 and partyFollow(2)
    and refresh(0, 10, 5, 8) and F.step("Down") and displayed(37, false))
  resources("Vulpix in Oldale")

  give(321, 25)
  F.check("selects Wailord and uses its large sprite", count() == 6 and species(5) == 321 and partyFollow(5)
    and refresh(0, 10, 5, 8) and F.step("Down") and displayed(321, false))
  resources("Wailord outdoors")
  F.check("a large follower hides in the Center without losing its choice", refresh(2, 2, 7, 7)
    and F.step("Up") and not visible() and followerSlot() == 6)
  resources("Center with Wailord hidden")
  F.check("walks back to the original Center door", F.leg(7, 7))
  F.press("Down", 40); F.idle(180)
  F.check("exits the Center into Oldale through the original door", F.grp() == 0 and F.mapn() == 10,
    string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), F.pos()))
  tap("Down", 45); tap("Down", 45); tap("Right", 45)
  F.check("Wailord reappears on the street", displayed(321, false), "graphics species=" .. followerSpecies())

  F.check("returns to the same companion and spot", partyFollow(1) and refresh(0, 10, 5, 8)
    and F.step("Down") and displayed(381, true))
  F.check("returning to the same spot restores the original graphics resources",
    resources("Latios after repeated changes in Oldale") == normal)
  for _, weather in ipairs({{3, "rain"}, {4, "snow"}}) do
    runScript({0xA4, weather[1], 0, 0xA5, 2})
    F.idle(200)
    F.check("one shiny companion remains in " .. weather[2],
      F.r8(S.gWeather + 0x210) == weather[1] and displayed(381, true))
    resources(weather[2])
  end
  runScript({0x44, 707 & 255, 707 >> 8, 1, 0, 2})
  F.idle(25)
  F.w16(F.sb1() + S.SaveBlock1.registeredItem, 707)
  tap("Select", 65)
  F.check("the Mach Bike shortcut hides the follower while mounted", F.r8(S.gPlayerAvatar) & 6 ~= 0
    and not visible() and followerSlot() == 2)
  tap("B", 25)
  resources("mounted")
  tap("Select", 65)
  tap("Down", 35); tap("Right", 45)
  F.check("dismounting restores the same visible follower", F.r8(S.gPlayerAvatar) & 6 == 0
    and followerSlot() == 2 and pid(1) == latiosPid and displayed(381, true))
  F.check("no crash", not F.crashScreen())
  F.finish()
end)
