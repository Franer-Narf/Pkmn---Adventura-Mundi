-- RF-06. The legacy fixture is written by the previous ROM using the real save menu.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraNoFreeFlight")
F.starterEgg = true
local mode = os.getenv("PW_FLIGHT_CASE") or "fresh"
local charm, mach, acro, seeker = 891, 707, 708, 714
local onFoot, machBike, acroBike, dash = 1, 2, 4, 128
local buffer = S.gStringVar4 + 960

local function waitFor(test, key, limit)
  for i = 1, limit or 1000 do
    if test() then return true end
    if key and i % 20 == 0 then F.press(key, 2) else F.idle(1) end
  end
  return test()
end

local function awake()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function word(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = value >> 8
end

local function script(bytes)
  for i, value in ipairs(bytes) do F.w8(buffer + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(20)
end

local function give(id)
  local bytes = {0x44}
  word(bytes, id); word(bytes, 1)
  bytes[#bytes + 1] = 0x02
  script(bytes)
end

local function setFlag(flag)
  local bytes = {0x29}
  word(bytes, flag)
  bytes[#bytes + 1] = 0x02
  script(bytes)
end

local function warp(group, map, x, y)
  local bytes = {0x39, group, map, 255}
  word(bytes, x); word(bytes, y)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0x27, 0x02
  script(bytes)
  return waitFor(function() return awake() and F.grp() == group and F.mapn() == map end, "B")
end

local function slot(i, value)
  local address = F.sb1() + S.SaveBlock1.registeredItem + i * 2
  if value ~= nil then F.w16(address, value) end
  return F.r16(address)
end

local function avatar() return F.r8(S.gPlayerAvatar) end

local function onGround()
  return avatar() & 31 == onFoot
end

local function travelToHub()
  setFlag(0xDCF) -- The independent original tour has already ended in this scenario.
  return warp(100, 0, 10, 6)
end

local function greetGuide()
  F.face("Down"); F.press("A", 2); F.idle(30)
  return not awake() and waitFor(awake, "A", 2000)
end

local function save()
  F.press("Start", 2); F.idle(55)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 8 do F.press("A", 2); F.idle(100) end
  F.idle(300)
  return awake()
end

local function startBagOnFirstKeyItem()
  local _, keys = F.keyItemSlot(charm)
  if keys[1] ~= charm then return false end
  F.w8(S.gBagPosition + 5, 4)
  F.w16(S.gBagPosition + 8 + 4 * 2, 0)
  F.w16(S.gBagPosition + 18 + 4 * 2, 0)
  F.press("Start", 2); F.idle(55)
  if not F.selectStartIcon(2) then return false end
  F.press("A", 2); F.idle(55)
  return F.cb2() == (S.CB2_BagMenuRun & ~1) and F.taskLive(S.Task_BagMenu_HandleInput)
end

local function samples(label)
  local sprites = 0
  for i = 0, S.Sprite.count - 1 do
    if F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1 ~= 0 then sprites = sprites + 1 end
  end
  F.L(string.format("RESOURCES %s sprites=%d", label, sprites))
  return sprites
end

local function createLegacyLead()
  local bytes = {0x23}
  local fn = S.ScrCmd_createmon | 1
  word(bytes, fn & 65535); word(bytes, fn >> 16)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0, 6
  word(bytes, 131); word(bytes, 30)
  word(bytes, 0); word(bytes, 0)
  bytes[#bytes + 1] = 0x02
  script(bytes)
end

local function writeLegacy()
  createLegacyLead()
  give(charm); give(mach); give(seeker)
  slot(0, charm); slot(1, mach); slot(2, seeker)
  setFlag(0x954) -- Hoenn's Fly badge. Free-flight was available outdoors on the old version.
  F.check("selectable legacy Sky Charm and two unrelated registered items", F.itemCount(charm) == 1
    and slot(0) == charm and slot(1) == mach and slot(2) == seeker)
  if not F.check("travel outdoors with a valid lead", F.r8(S.gPartiesCount) == 1 and warp(0, 16, 8, 10)) then return end
  F.idle(150) -- Let the warp fade finish before using Select.
  slot(1, 0); slot(2, 0)
  local before = samples("previous ROM on foot")
  F.press("Select", 2); F.idle(70)
  F.check("previous ROM activates free flight", F.r8(S.sFlightActive) == 1)
  F.L("RESOURCES previous ROM extra sprites=" .. (samples("previous ROM flying") - before))
  F.press("Select", 2); F.idle(100)
  F.check("previous ROM can land before saving", F.r8(S.sFlightActive) == 0)
  slot(1, mach); slot(2, seeker)
  F.check("save with the legacy registration outdoors", save())
end

local function legacy()
  F.check("Continue loads the outdoor legacy v16/AMND save", F.grp() == 0 and F.mapn() == 16
    and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION and F.r32(F.sb2() + 0xF2C) == 0x444E4D41)
  F.check("bag keeps the charm and unrelated items", F.itemCount(charm) == 1 and F.itemCount(mach) == 1
    and F.itemCount(seeker) == 1)
  F.check("only the retired registration is cleared", slot(0) == 0 and slot(1) == mach and slot(2) == seeker)
  F.check("normal avatar and same party on Continue", onGround() and F.r8(S.gPartiesCount) == 1
    and F.r8(S.gParties + S.Pokemon.level) == 30)
  if F.check("open the legacy charm in the bag", startBagOnFirstKeyItem()) then
    F.press("A", 2); F.idle(35)
    local context = F.r16(S.gSpecialVar_ItemId) == charm and not F.taskLive(S.Task_BagMenu_HandleInput)
    F.press("A", 2); F.idle(35)
    F.check("its only bag action closes the context menu", context and F.taskLive(S.Task_BagMenu_HandleInput))
    F.press("B", 2)
    F.check("bag returns to normal field without activation", waitFor(awake, "B") and onGround())
    F.idle(80)
  end
  -- Simulate a stale shortcut reaching the shared item callback after Continue.
  slot(0, charm); slot(1, 0); slot(2, 0)
  local before = samples("before rejected shortcut")
  F.press("Select", 2); F.idle(50)
  F.check("legacy shortcut refuses use under open sky", not awake() and onGround() and waitFor(awake, "B"))
  F.idle(80)
  F.check("refusal leaves no extra field sprites", samples("after rejected shortcut") <= before)
  slot(0, 0); slot(1, mach); slot(2, seeker)
  F.check("can walk after the refusal", F.step("Down") and onGround())
  F.check("old badge and normal item still present", F.itemCount(mach) == 1
    and F.r8(F.sb1() + S.SaveBlock1.flags + 0x954 // 8) & (1 << (0x954 % 8)) ~= 0)
  F.check("save the retained charm and registrations", save())
  client.reboot_core(); F.idle(240)
  F.check("Continue preserves inventory and only current shortcuts", F.boot(nil, true) and F.itemCount(charm) == 1
    and F.itemCount(seeker) == 1 and slot(0) == 0 and slot(1) == mach and slot(2) == seeker and onGround())
end

local function bike(item, expected)
  give(item)
  slot(0, item)
  F.press("Select", 2); F.idle(75)
  F.check("original bike mounts via Select " .. item, awake() and avatar() & 6 == expected)
  F.check("original bike moves " .. item, F.step("Down") and avatar() & 6 == expected)
  F.idle(40)
  F.press("Select", 2); F.idle(75)
  F.check("original bike dismounts " .. item, awake() and onGround())
end

local function fresh()
  F.check("new game has the original special egg and no Sky Charm", F.r8(S.gPartiesCount) == 1
    and F.r8(S.gParties + 19) & 4 ~= 0 and F.itemCount(charm) == 0)
  if not F.check("reach the former giver's position", travelToHub()) then return end
  give(683); setFlag(0x954)
  F.check("the original NPC talks without offering Sky Charm", greetGuide() and F.itemCount(charm) == 0)
  if not F.check("return to Route 101", warp(0, 16, 8, 10)) then return end
  F.check("normal walking advances one tile", F.step("Down") and onGround())
  setFlag(0x9A8) -- Running Shoes
  local options = F.sb2() + S.SaveBlock2.optionsU16
  F.w16(options, F.r16(options) & ~(1 << 12))
  local ran = false
  for _ = 1, 30 do
    joypad.set({Up = true, B = true}); emu.frameadvance()
    ran = ran or avatar() & dash ~= 0
    if ran then break end
  end
  F.idle(24)
  F.check("normal running uses the existing dash state", ran and onGround())
  bike(mach, machBike)
  if F.check("return to the same flat tile for the Acro Bike", warp(0, 16, 8, 10)) then bike(acro, acroBike) end
end

F.run(function()
  if F.check("boot to exploration", F.boot(mode == "fresh" and 25 or nil, true)) then
    if mode == "legacy-write" then writeLegacy()
    elseif mode == "legacy" then legacy()
    else fresh() end
  end
  F.finish()
end)
