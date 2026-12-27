-- RF-06. Warps only position the test at original terrain; movement uses joypad inputs.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraBikes")
local baseline = os.getenv("PW_BIKE_CASE") == "baseline"
local case = os.getenv("PW_BIKE_CASE") or "all"
local buffer = S.gStringVar4 + 960
local bikeMask, onFoot = 6, 1

local function waitFor(test, key, limit)
  for i = 1, limit or 500 do
    if test() then return true end
    if key and i % 20 == 0 then F.press(key, 2) else F.idle(1) end
  end
  return test()
end

local function awake()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function lo(x) return x & 255 end
local function hi(x) return x >> 8 end

local function script(bytes)
  for i, byte in ipairs(bytes) do F.w8(buffer + i - 1, byte) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(20)
end

local function give(id)
  if F.itemCount(id) == 0 then script({0x44, lo(id), hi(id), 1, 0, 0x02}) end
end

local function warp(group, map, x, y)
  script({0x39, group, map, 255, lo(x), hi(x), lo(y), hi(y), 0x27, 0x02})
  local arrived = waitFor(function() return awake() and F.grp() == group and F.mapn() == map end, "B")
  F.idle(120)
  return arrived
end

local function frame(keys)
  joypad.set(keys)
  emu.frameadvance()
end

local function hold(keys, frames)
  for _ = 1, frames do frame(keys) end
end

local function rideTo(keys, x, y, limit, settle)
  for i = 1, limit or 100 do
    frame(keys)
    local a, b = F.pos()
    if a == x and b == y then
      if settle then F.idle(settle) end
      return i
    end
  end
end

local function avatar(offset) return F.r8(S.gPlayerAvatar + (offset or 0)) end
local function player() return S.gObjectEvents + avatar(5) * S.ObjectEvent.stride end
local function graphics() return F.r16(player() + S.ObjectEvent.graphicsId) end
local function facing() return F.r8(player() + S.ObjectEvent.facing) & 15 end
local function anim()
  return F.r8(S.gSprites + avatar(4) * S.Sprite.stride + S.Sprite.animNum)
end
local function mounted() return avatar() & bikeMask ~= 0 end
local function playingBikeMusic()
  local music = F.r32(S.gMPlayInfo_BGM)
  for _, song in ipairs({403, 494, 669}) do
    if music == F.r32(S.gSongTable + song * 8) then return true end
  end
  return false
end
local function selectBike()
  F.press("Select", 2); F.idle(85)
end

local function slot(i, id) F.w16(F.sb1() + S.SaveBlock1.registeredItem + i * 2, id) end
local function setVar(id, value) F.w16(F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2, value) end
local function charge() return F.r8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter) end

local function followerVisible()
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(o + S.ObjectEvent.localId) == 0xFE and F.r8(o) & 1 ~= 0 then
      return F.r8(o + S.ObjectEvent.flags1) & 32 == 0
    end
  end
  return false
end

local function popcount(value)
  local n = 0
  while value ~= 0 do n = n + (value & 1); value = value >> 1 end
  return n
end

local function resources(label)
  local sprites, tiles, palettes = 0, 0, 0
  for i = 0, S.Sprite.count - 1 do
    sprites = sprites + (F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1)
  end
  for i = 0, 127 do tiles = tiles + popcount(F.r8(S.sSpriteTileAllocBitmap + i)) end
  for i = 0, 15 do
    if F.r16(S.sSpritePaletteTags + 2 * i) ~= 0xFFFF then palettes = palettes + 1 end
  end
  F.L(string.format("RESOURCES %s sprites=%d tiles=%d palettes=%d", label, sprites, tiles, palettes))
  return sprites, tiles, palettes
end

local function straight(id)
  F.check(id .. ": flat original corridor", warp(0, 16, 7, 6))
  selectBike()
  if not F.check(id .. ": shortcut mounts with biking music", mounted() and waitFor(playingBikeMusic, nil, 250),
      string.format("avatar=%02x song=%08x options=%04x saved=%d", avatar(), F.r32(S.gMPlayInfo_BGM),
        F.r16(F.sb2() + S.SaveBlock2.ratesU16), F.r16(F.sb1() + 0x2C))) then return end
  local startCharge = charge()
  local originX, originY = F.pos()
  local lastY, lastFrame = originY, nil
  local timings = {}
  for i = 1, 110 do
    frame({Down = true})
    local x, y = F.pos()
    if x == originX and y == lastY + 1 then
      if lastFrame then timings[#timings + 1] = i - lastFrame end
      lastY, lastFrame = y, i
      if #timings == 4 then break end
    end
  end
  local reached = #timings == 4
  F.check(id .. ": Mach acceleration and top speed", reached and timings[1] == 16 and
    timings[2] == 8 and timings[3] == 4 and timings[4] == 4, table.concat(timings, ","))
  F.idle(55)
  local _, y = F.pos()
  F.check(id .. ": brakes to a stationary normal state", avatar(8) == 0 and avatar(10) == 0 and avatar(11) == 0)
  if not baseline then
    F.check(id .. ": one charge step per tile", charge() - startCharge == y - originY,
      string.format("charge %d->%d, position %d->%d", startCharge, charge(), originY, y))
    local stableCharge, originalGfx = charge(), graphics()
    local s, t, p = resources(id .. " after braking")
    hold({B = true}, 4)
    F.check(id .. ": stationary wheelie uses its animation", avatar(8) == 2 and anim() >= 20)
    hold({B = true}, 55)
    F.check(id .. ": sustained B starts bunny hops", avatar(8) == 3 and anim() >= 20)
    resources(id .. " on bunny hop")
    F.idle(65)
    local s2, t2, p2 = resources(id .. " after hopping")
    F.check(id .. ": returns to normal graphics with no additional resources",
      avatar(8) == 0 and anim() < 20 and graphics() == originalGfx and s2 <= s and t2 <= t and p2 <= p)
    F.check(id .. ": stationary tricks do not charge", charge() == stableCharge)
    F.check(id .. ": the follower is hidden while riding", not followerVisible())
  end
  if not baseline then
    F.check(id .. ": restarts on a flat tile", warp(0, 16, 7, 6))
    if not mounted() then selectBike() end
    hold({Down = true}, 19)
    local _, beforeWheelie = F.pos()
    local rolling = false
    for _ = 1, 35 do
      frame({B = true, Down = true})
      if avatar(8) == 4 and select(2, F.pos()) > beforeWheelie then rolling = true; break end
    end
    F.check(id .. ": translates in a moving wheelie after accelerating", rolling and anim() >= 20)
    F.idle(65)
    F.check(id .. ": release resets the trick and momentum", avatar(8) == 0 and avatar(11) == 0)
  end
  selectBike()
  F.check(id .. ": dismount restores normal music", avatar() & 31 == onFoot and waitFor(function() return not playingBikeMusic() end, nil, 250))
  if not baseline then
    rideTo({Up = true}, originX, y - 1, 60, 25)
    F.check(id .. ": follower returns after walking", followerVisible())
  end
end

local function terrain(id)
  F.check(id .. ": Route 119 muddy slope", warp(0, 34, 6, 60))
  selectBike()
  F.check(id .. ": rides up the Mach slope", rideTo({Up = true}, 6, 53, 130, 45) ~= nil)
  selectBike()
  F.check(id .. ": Route 119 rail approach", warp(0, 34, 5, 6))
  selectBike()
  F.check(id .. ": rides along the vertical rail", rideTo({Down = true}, 5, 10, 95, 55) ~= nil)
  selectBike()
  F.check(id .. ": rail refuses dismount", mounted() and not awake() and waitFor(awake, "B"))
  hold({Right = true}, 22); F.idle(30)
  local x, y = F.pos()
  F.check(id .. ": cannot simply steer across isolated rails", x == 5 and y == 10 and facing() == 1)
  local normalGfx = graphics()
  hold({Right = true}, 2)
  F.check(id .. ": direction then B side jumps onto the isolated rail",
    rideTo({B = true, Right = true}, 6, 10, 30) ~= nil and avatar(8) == 5)
  F.shot(id .. "_rail_side_jump")
  F.idle(65)
  F.check(id .. ": side jump retains facing and restores the normal graphic", facing() == 1 and graphics() == normalGfx
    and select(1, F.pos()) == 6 and select(2, F.pos()) == 10)
  F.check(id .. ": enters Safari Acro slope approach", warp(26, 1, 22, 24))
  if not mounted() then selectBike() end
  hold({Up = true}, 25); F.idle(45)
  x, y = F.pos()
  F.check(id .. ": touching the Acro slope normally cannot ascend", x == 22 and y == 24)
  hold({B = true}, 65)
  F.check(id .. ": hopping climbs the Acro slope to the top", rideTo({B = true, Up = true}, 22, 20, 130, 50) ~= nil)
  F.check(id .. ": settles after the slope", mounted() and avatar(8) == 0 and avatar(11) == 0)
  selectBike()
end

local function openBagBike(id)
  local index = F.keyItemSlot(id)
  if index < 0 then return false end
  F.w8(S.gBagPosition + 5, 4)
  F.w16(S.gBagPosition + 8 + 4 * 2, 0)
  F.w16(S.gBagPosition + 18 + 4 * 2, 0)
  F.press("Start", 2); F.idle(55)
  if not F.selectStartIcon(2) then return false end
  F.press("A", 2); F.idle(60)
  if not F.taskLive(S.Task_BagMenu_HandleInput) then return false end
  for _ = 1, index do F.press("Down", 2); F.idle(14) end
  F.press("A", 2); F.idle(35)
  if F.r16(S.gSpecialVar_ItemId) ~= id then return false end
  F.press("A", 2); F.idle(100)
  return awake() and mounted()
end

local function save()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  F.press("Start", 2); F.idle(55)
  if not F.selectStartIcon(7) then return false end
  return waitFor(function() return F.r16(S.gSaveAttemptStatus) == 1 end, "A", 1000)
end

local function regional()
  -- Base graphics IDs start at 429 for Kanto, 447 for Johto and 465 for Hoenn.
  local outfits = {
    {name = "Kanto", region = 1, genderBase = 429, group = 37, map = 5, x = 20, y = 16, id = 706, music = 494},
    {name = "Johto", region = 2, genderBase = 447, group = 83, map = 0, x = 44, y = 39, id = 707, music = 669},
    {name = "Hoenn", region = 3, genderBase = 465, group = 0, map = 16, x = 8, y = 10, id = 708, music = 403},
  }
  for _, outfit in ipairs(outfits) do give(outfit.id) end
  F.w16(F.sb3() + S.SaveBlock3.regionVars + (0xA083 - 0xA000) * 2, 1) -- Goldenrod introduction already seen.
  for _, outfit in ipairs(outfits) do
    slot(0, outfit.id)
    setVar(0x40FC, outfit.region * 6)
    for gender = 0, 1 do
      F.w8(F.sb2() + S.SaveBlock2.playerGender, gender)
      local tag = outfit.name .. " " .. gender
      local pose = outfit.genderBase + gender * 9
      F.check(tag .. ": reaches the regional field", warp(outfit.group, outfit.map, outfit.x, outfit.y))
      F.check(tag .. ": original outfit and gender on foot", graphics() == pose)
      if gender == 0 then
        selectBike()
      else
        F.check(tag .. ": uses the original bicycle from the bag", openBagBike(outfit.id))
      end
      F.check(tag .. ": rides the correct graphic with regional music", mounted() and
        graphics() == pose + (outfit.id == 707 and 1 or 2) and waitFor(function()
          return F.r32(S.gMPlayInfo_BGM) == F.r32(S.gSongTable + outfit.music * 8)
        end, nil, 250))
      hold({B = true}, 10)
      F.check(tag .. ": uses its own wheelie graphic", graphics() == pose + 2 and avatar(8) == 2)
      F.shot(outfit.name .. "_" .. gender .. "_wheelie")
      F.idle(50)
      selectBike()
      F.check(tag .. ": returns to the outfit on foot", graphics() == pose and not mounted())
    end
    if outfit.name == "Johto" then
      selectBike()
      for _ = 1, 50 do
        if F.grp() == 84 and F.mapn() == 0 then break end
        frame({Up = true})
      end
      F.check("Goldenrod shop door dismounts automatically", waitFor(function()
        return awake() and F.grp() == 84 and F.mapn() == 0
      end) and not mounted())
      F.idle(65)
      selectBike()
      F.check("the shop refuses mounting indoors", not mounted() and not awake() and waitFor(awake, "B"))
      for _ = 1, 50 do
        if F.grp() == 83 and F.mapn() == 0 then break end
        frame({Down = true})
      end
      F.check("original exit returns to Goldenrod on foot", waitFor(function()
        return awake() and F.grp() == 83 and F.mapn() == 0
      end) and not mounted())
    end
  end
  F.check("all three original items remain singly owned", F.itemCount(706) == 1 and
    F.itemCount(707) == 1 and F.itemCount(708) == 1)
  F.check("Hoenn cycling gate foyer", warp(29, 12, 6, 4))
  selectBike()
  F.check("Hoenn gate allows the mounted bicycle", rideTo({Right = true}, 7, 4, 70, 50) ~= nil
    and (F.r8(F.sb1() + S.SaveBlock1.flags + 0x973 // 8) & (1 << (0x973 % 8))) ~= 0)
  selectBike()
  F.check("Hoenn cycling gate prevents dismount", mounted() and not awake() and waitFor(awake, "B"))
  rideTo({Left = true}, 5, 4, 70, 50)
  selectBike()
  F.check("Hoenn cycling gate permits dismount after returning", not mounted())
  selectBike()
  rideTo({Right = true}, 7, 4, 70, 55)
  rideTo({Right = true}, 12, 4, 95, 55)
  if select(1, F.pos()) == 14 then rideTo({Left = true}, 13, 4, 70, 45) end
  for _ = 1, 85 do
    if F.grp() == 0 and F.mapn() == 25 then break end
    frame({Down = true})
  end
  F.check("Hoenn cycling exit preserves the mounted bicycle", waitFor(function()
    return awake() and F.grp() == 0 and F.mapn() == 25
  end) and mounted(), string.format("map %d/%d x=%d y=%d", F.grp(), F.mapn(), F.pos()))
  for _ = 1, 85 do
    if F.grp() == 29 and F.mapn() == 12 then break end
    frame({Up = true})
  end
  F.check("reenters the gate by the original door", waitFor(function()
    return awake() and F.grp() == 29 and F.mapn() == 12
  end), string.format("map %d/%d x=%d y=%d", F.grp(), F.mapn(), F.pos()))
  local x, y = F.pos()
  if y == 5 then rideTo({Up = true}, x, 4, 70, 45) end
  rideTo({Left = true}, 7, 4, 110, 50)
  rideTo({Left = true}, 5, 4, 70, 45)
  selectBike()
  F.check("return to Route 101 before saving", warp(0, 16, 8, 10))
  F.check("Save from the real menu", save())
  F.idle(90)
  client.reboot_core(); F.idle(240)
  F.check("Continue preserves v16/AMND, the party and the original items and shortcut", F.boot(nil, true)
    and F.grp() == 0 and F.mapn() == 16 and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
    and F.r32(F.sb2() + 0xF2C) == 0x444E4D41 and F.r8(S.gPartiesCount) == 1
    and F.r8(S.gParties + S.Pokemon.level) == 30
    and F.itemCount(706) == 1 and F.itemCount(707) == 1 and F.itemCount(708) == 1
    and F.r16(F.sb1() + S.SaveBlock1.registeredItem) == 708)
  if mounted() then selectBike() end
  selectBike()
  F.check("the saved shortcut can mount again", mounted(),
    string.format("avatar=%02x control=%s", avatar(), tostring(awake())))
end

local function setup()
  local config = F.sb2() + S.SaveBlock2.ratesU16
  F.w16(config, F.r16(config) & ~(1 << 10)) -- Use the riding themes.
  local fn = S.ScrCmd_createmon | 1
  script({0x23, lo(fn), lo(fn >> 8), lo(fn >> 16), fn >> 24, 0, 6, 131, 0, 30, 0, 0, 0, 0, 0, 0x02})
  F.w8(F.sb2() + S.SaveBlock2.followerSlot, 0)
  give(714)
  F.w8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter, 5)
  setVar(0x4021, 200)
end

F.run(function()
  if not F.check("Continue loads the own v16 fixture", F.boot(nil, true)) then F.finish(); return end
  if case == "legacy" then
    F.check("5.1 Continue retains the three original bike IDs and registered Mach",
      F.itemCount(706) == 1 and F.itemCount(707) == 1 and F.itemCount(708) == 1
      and F.r16(F.sb1() + S.SaveBlock1.registeredItem) == 707 and F.r8(S.gParties + S.Pokemon.level) == 30)
    selectBike()
    hold({B = true}, 12)
    F.check("old registered Mach rides and now performs a wheelie", mounted() and avatar(8) == 2)
    F.finish(); return
  end
  setup()
  if case == "legacy-write" then
    for id = 706, 708 do give(id) end
    slot(0, 707)
    F.check("5.1 prepares an outdoor save with the original bicycles", warp(0, 16, 8, 10)
      and F.itemCount(706) == 1 and F.itemCount(707) == 1 and F.itemCount(708) == 1)
    F.check("5.1 writes a save with the registered Mach", save())
    F.idle(130)
    F.finish(); return
  end
  if case == "regional" then regional(); F.finish(); return end
  local items = baseline and {707} or {707, 708, 706}
  for _, id in ipairs(items) do
    give(id)
    slot(0, id)
    if case ~= "terrain" then straight(id) end
    if not baseline and case ~= "straight" then terrain(id) end
  end
  F.finish()
end)
