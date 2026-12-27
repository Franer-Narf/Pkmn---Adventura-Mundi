-- A registered bike must come off the SELECT wheel from the Bag, on foot and while riding it.
--
-- The Bag offers Deselect on a registered key item (ItemMenu_Register, src/swsh_item_menu.c). A
-- bike could stay on the wheel after it: Rydel's switch renames the slot of the bike he takes, so
-- a wheel that already held the other bike in another direction ended up with the same bike twice,
-- and Deselect cleared only the first of the two.
--
-- Setup warps to Petalburg City and adds the bikes with the additem script command. The Bag, the
-- menu and the wheel run with real input; the doubled wheel is written the way the switch left it.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/BikeRegister.lua <rom>
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "BikeRegister")

local HUB_GROUP = 100
local PETALBURG = { 0, 0 }
local BICYCLE, MACH, ACRO, OLD_ROD, BLACK = 706, 707, 708, 709, 895
local AVATAR_BIKE = 1 << 1 | 1 << 2
local POCKET_KEY_ITEMS = 4
local USM_ICO_BAG = 2

local function slotAddr(i) return F.sb1() + S.SaveBlock1.registeredItem + i * 2 end
local function slots() local t = {}; for i = 0, 3 do t[#t + 1] = F.r16(slotAddr(i)) end; return table.concat(t, ",") end
local function setSlots(items) for i = 0, 3 do F.w16(slotAddr(i), items[i + 1] or 0) end end
local function onBike() return (F.r8(S.gPlayerAvatar) & AVATAR_BIKE) ~= 0 end

local SCRIPT_BUF = S.gStringVar4 + 960
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(20)
end
local function addItem(id) runScript({ 0x44, id & 0xFF, id >> 8, 1, 0, 0x02 }) end

local function bagSlot(id)
  local base = F.r32(S.gBagPockets + POCKET_KEY_ITEMS * S.BagPocket.stride)
  for i = 0, F.pocketCap(POCKET_KEY_ITEMS) - 1 do if F.r16(base + i * 4) == id then return i end end
end
local function inBag() return F.cb2() == (S.CB2_BagMenuRun & ~1) end
local function openBagOn(id)
  F.w8(S.gBagPosition + 5, POCKET_KEY_ITEMS)
  F.w16(S.gBagPosition + 8 + POCKET_KEY_ITEMS * 2, bagSlot(id))
  F.w16(S.gBagPosition + 18 + POCKET_KEY_ITEMS * 2, 0)
  F.press("Start", 2); F.idle(60)
  if not F.selectStartIcon(USM_ICO_BAG) then return false end
  F.press("A", 2)
  for _ = 1, 150 do
    if inBag() then F.idle(60); return true end
    F.idle(2)
  end
  return false
end
local function closeBag()
  for _ = 1, 40 do
    if F.ow() and F.r8(S.sLockFieldControls) == 0 then break end
    F.press("B", 2); F.idle(30)
  end
  F.idle(30)
end
-- The second action of the key item menu: Register, or Deselect once the item is on the wheel.
local function secondAction(id, dir, tag)
  if not openBagOn(id) then F.check(tag .. ": Bag opened", false); return end
  F.press("A", 2); F.idle(30)
  F.shot(tag .. "_menu")
  F.press("Right", 2); F.idle(12)
  F.press("A", 2); F.idle(40)
  if dir then F.press(dir, 2); F.idle(40) end
  F.shot(tag .. "_done")
  closeBag()
end
local function registered(id)
  for i = 0, 3 do if F.r16(slotAddr(i)) == id then return true end end
  return false
end
local function ride(id)
  setSlots({ id })
  F.press("Select", 2)
  for _ = 1, 150 do F.idle(1); if onBike() then break end end
  F.idle(60)
  return onBike()
end

F.run(function()
  if not F.boot(HUB_GROUP) then F.check("boot to the hub", false); F.finish(); return end
  if not F.warpTo(0, 0, 0, 0, 0, 0, 0, 0, 0, PETALBURG[1], PETALBURG[2], "petalburg") then
    F.check("warp to Petalburg City", false); F.finish(); return
  end
  F.idle(60)
  for _, id in ipairs({ BICYCLE, MACH, ACRO, BLACK, OLD_ROD }) do addItem(id) end

  for _, id in ipairs({ BICYCLE, MACH, ACRO, BLACK }) do
    setSlots({})
    secondAction(id, nil, "alone_" .. id)
    F.check(id .. " alone: registered", F.r16(slotAddr(0)) == id, slots())
    secondAction(id, nil, "alone_off_" .. id)
    F.check(id .. " alone: deselected", slots() == "0,0,0,0", slots())

    setSlots({ OLD_ROD })
    secondAction(id, "Left", "wheel_" .. id)
    F.check(id .. " with a rod: registered to the left", F.r16(slotAddr(3)) == id, slots())
    secondAction(id, nil, "wheel_off_" .. id)
    F.check(id .. " with a rod: deselected", slots() == OLD_ROD .. ",0,0,0", slots())

    F.check(id .. " riding: SELECT mounts it", ride(id), slots())
    secondAction(id, nil, "riding_off_" .. id)
    F.check(id .. " riding: deselected", slots() == "0,0,0,0", slots())
    F.check(id .. " riding: SELECT dismounts it again", ride(id) == false)

    setSlots({ id, OLD_ROD, id })
    secondAction(id, nil, "twice_off_" .. id)
    F.check(id .. " twice on the wheel: deselected", not registered(id), slots())
  end
  F.finish()
end)
