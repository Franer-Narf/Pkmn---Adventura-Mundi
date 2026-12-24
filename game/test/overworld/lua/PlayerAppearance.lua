-- Subtask 9.4: the protagonist appearances (Hoenn, Johto and Kanto for each gender, Franer for a boy and
-- the two of Ari for a girl).
--
-- PW_GENDER (0 male, 1 female) and PW_LOOK (0 Hoenn, 1 Johto, 2 Kanto, 3 Franer or Ari in white,
-- 4 Ari in black, only for a girl) choose the case.
--
-- Real controls: the Birch intro (gender menu and appearance picker), the wardrobes (chalet
-- bedroom, Littleroot bedroom and World Transit hub), the cancel path and the Save menu.
-- Instrumented: the debug menu gives a party, a script buffer starts one wild battle and the
-- warps to the chalet, the hub and Pallet Town, and the chalet ownership flags are written
-- directly. Each instrumented step is logged as such.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PlayerAppearance")

local GENDER = tonumber(os.getenv("PW_GENDER") or "0")
local LOOK = tonumber(os.getenv("PW_LOOK") or "0")
local VAR_PLAYER_PALETTE = 0x40FC
local APPEARANCES = { 18, 12, 6, 24, 30 } -- picker order (style * 6)
local NAMES = { "hoenn", "johto", "kanto", GENDER == 0 and "franer" or "ari_white", "ari_black" }
local COUNT = GENDER == 0 and 4 or 5
local INFO = {
  [0] = { S.gObjectEventGraphicsInfo_BrendanNormal, S.gObjectEventGraphicsInfo_JohtoBrendanNormal, S.gObjectEventGraphicsInfo_KantoBrendanNormal, S.gObjectEventGraphicsInfo_FranerNormal },
  [1] = { S.gObjectEventGraphicsInfo_MayNormal, S.gObjectEventGraphicsInfo_JohtoMayNormal, S.gObjectEventGraphicsInfo_KantoMayNormal, S.gObjectEventGraphicsInfo_AriNormal, S.gObjectEventGraphicsInfo_AriCoatNormal },
}
local FLAG_ISLAND_OWNED, FLAG_ISLAND_CHALET = 0xDD8, 0xDD9
local SPECIES_ZIGZAGOON = 263
local buffer = S.gStringVar4 + 960

local function var() return F.r16(F.sb1() + S.SaveBlock1.vars + (VAR_PLAYER_PALETTE - 0x4000) * 2) end
local function gender() return F.r8(F.sb2() + S.SaveBlock2.playerGender) end
local function pickerActive() return F.r8(S.gPlayerOutfitPicker + 2) ~= 0 end
local function preview() return F.r16(S.gPlayerOutfitPicker) end
local function playerObj() return S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride end
local function playerGfx() return F.r16(playerObj() + S.ObjectEvent.graphicsId) end
local function playerInfo() return F.r32(S.gObjectEventGraphicsInfoPointers + playerGfx() * 4) end
local function lookIndex(value)
  for i, v in ipairs(APPEARANCES) do if v == value then return i - 1 end end
  return -1
end
local function awake()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end
local function waitFor(test, key, limit)
  for i = 1, limit or 600 do
    if test() then return true end
    if key and i % 20 == 0 then F.press(key, 2) else F.idle(1) end
  end
  return test()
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
local function warp(group, map, x, y, tag)
  F.L(string.format("  instrumented: script warp to %s (%d.%d)", tag, group, map))
  script({ 0x39, group, map, 255, lo(x), hi(x), lo(y), hi(y), 0x27, 0x02 })
  local ok = waitFor(function() return awake() and F.grp() == group and F.mapn() == map end, "B", 1200)
  F.idle(120)
  return ok
end
local function setFlag(id)
  local a = F.sb1() + S.SaveBlock1.flags + (id >> 3)
  F.w8(a, F.r8(a) | (1 << (id & 7)))
end

local function expectLook(index, tag)
  F.check(tag .. ": saved appearance is " .. NAMES[index + 1], var() == APPEARANCES[index + 1],
    "var=" .. var())
  F.check(tag .. ": field sprite is the " .. NAMES[index + 1] .. " set", playerInfo() == INFO[GENDER][index + 1],
    string.format("gfx=%d info=%08X want=%08X", playerGfx(), playerInfo(), INFO[GENDER][index + 1]))
  F.check(tag .. ": gender is unchanged", gender() == GENDER, "gender=" .. gender())
end

-- Open a wardrobe the player faces; returns true once the picker shows.
local function openWardrobe(tag)
  for _ = 1, 30 do
    if pickerActive() then F.idle(20); return true end
    F.press("A", 2); F.idle(30)
  end
  F.shot(tag .. "_noopen")
  return false
end
local function waitClosed()
  return waitFor(function() return not pickerActive() and awake() end, nil, 600)
end
local function choose(index)
  for _ = 1, COUNT do
    if lookIndex(preview()) == index then break end
    F.press("Down", 2); F.idle(30)
  end
  return lookIndex(preview()) == index
end

local function save()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  F.press("Start", 2); F.idle(60)
  F.shot("start_menu")
  if not F.selectStartIcon(7) then
    local p = F.r32(S.sUsmState)
    F.L(string.format("  usm=%08X count=%d", p, p ~= 0 and F.r8(p + 23) or -1))
    return false
  end
  F.press("A", 2); F.idle(90)
  for _ = 1, 12 do
    F.press("A", 2); F.idle(45)
    if F.r16(S.gSaveAttemptStatus) == 1 then break end
  end
  F.idle(120)
  for _ = 1, 20 do
    if awake() and F.ensureFree() then break end
    F.press("B", 2); F.idle(30)
  end
  return F.r16(S.gSaveAttemptStatus) == 1
end

F.run(function()
  client.speedmode(800)
  F.idle(300)
  -- 1. Intro with real controls: gender, then the appearance picker.
  local genderDone, lookDone, f = false, false, 0
  while f < 80000 and not F.ow() do
    if not genderDone and F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then
      F.idle(30)
      if GENDER == 1 then F.press("Down", 2); F.idle(90) end
      F.press("A", 2); F.idle(30)
      genderDone = true
    elseif genderDone and not lookDone and pickerActive() then
      F.idle(40)
      F.check("intro picker opens on Hoenn", lookIndex(preview()) == 0, "preview=" .. preview())
      F.shot("intro_picker_hoenn")
      for _ = 1, COUNT do F.press("Down", 2); F.idle(20) end
      F.check("intro picker has " .. COUNT .. " looks", lookIndex(preview()) == 0, "preview=" .. preview())
      F.check("intro picker reaches the chosen look", choose(LOOK), "preview=" .. preview())
      F.idle(30)
      F.shot("intro_picker_" .. NAMES[LOOK + 1])
      F.press("A", 2); F.idle(60)
      lookDone = true
      F.shot("intro_after_picker")
    else
      local p = f % 30
      if p < 3 then joypad.set({ A = true }) elseif p >= 15 and p < 17 then joypad.set({ Start = true }) else joypad.set({}) end
      emu.frameadvance()
    end
    f = f + 1
  end
  F.check("intro gender menu reached", genderDone)
  F.check("intro appearance picker reached", lookDone)
  F.idle(200)
  for _ = 1, 40 do if F.ensureFree() then break end F.press("B", 3); F.idle(30) end
  expectLook(LOOK, "after intro")
  F.shot("field_start")

  -- 2. Party (instrumented, debug menu) and one wild battle (instrumented script).
  F.L("  instrumented: debug menu party")
  F.dbg(); F.idle(60)
  for _ = 1, 2 do F.press("Down", 3); F.idle(16) end
  F.press("A", 3); F.idle(60)
  for _ = 1, 9 do F.press("Down", 3); F.idle(16) end
  F.press("A", 3); F.idle(180)
  for _ = 1, 10 do if F.ensureFree() then break end F.press("B", 3); F.idle(30) end
  F.check("debug party present", F.r8(S.gPartiesCount) >= 1, "party=" .. F.r8(S.gPartiesCount))
  F.L("  instrumented: script wild battle")
  script({ 0xB6, lo(SPECIES_ZIGZAGOON), hi(SPECIES_ZIGZAGOON), 2, 0, 0, 0, 0, 0, 0, 0, 0xB7, 0x02 })
  local entered = waitFor(function() return not F.ow() end, nil, 600)
  F.check("wild battle starts", entered)
  F.idle(250); F.shot("battle_intro")
  F.idle(250); F.shot("battle_sendout")
  -- Leave with RUN (cursor 3): steer gActionSelectionCursor with the D-pad, then A.
  for i = 1, 6000 do
    if F.ow() then break end
    if i % 900 == 0 then F.shot("battle_exit_" .. i); F.L("  cursor=" .. F.r8(S.gActionSelectionCursor) .. " outcome=" .. F.r8(S.gBattleOutcome)) end
    if i % 30 == 0 then
      F.press("B", 2); F.idle(10)
      local c = F.r8(S.gActionSelectionCursor)
      if c == 3 then F.press("A", 2)
      elseif c == 0 then F.press("Right", 2)
      elseif c == 1 then F.press("Down", 2)
      elseif c == 2 then F.press("Right", 2)
      else F.press("B", 2) end
    else
      F.idle(1)
    end
  end
  waitFor(awake, "B", 900)
  F.check("battle returns to the field", F.ow())
  expectLook(LOOK, "after battle")

  -- 3. Chalet wardrobe (flags written directly, warp instrumented, wardrobe with controls).
  F.L("  instrumented: chalet ownership flags")
  setFlag(FLAG_ISLAND_OWNED); setFlag(FLAG_ISLAND_CHALET)
  F.check("warp to the chalet bedroom", warp(101, 2, 6, 2, "chalet"))
  F.face("Up"); F.idle(20)
  F.check("chalet wardrobe opens", openWardrobe("chalet"))
  F.check("chalet wardrobe opens on the current look", lookIndex(preview()) == LOOK, "preview=" .. preview())
  F.shot("chalet_picker_" .. NAMES[LOOK + 1])
  local other = (LOOK + 1) % COUNT
  choose(other); F.idle(20)
  F.shot("chalet_preview_" .. NAMES[other + 1])
  F.check("preview does not commit", var() == APPEARANCES[LOOK + 1], "var=" .. var())
  F.press("B", 2)
  F.check("B closes the chalet wardrobe", waitClosed())
  expectLook(LOOK, "chalet cancel")
  F.check("chalet wardrobe reopens", openWardrobe("chalet2"))
  choose(other); F.idle(20)
  F.press("A", 2)
  F.check("A closes the chalet wardrobe", waitClosed())
  F.idle(60)
  expectLook(other, "chalet apply")
  F.shot("chalet_applied_" .. NAMES[other + 1])

  -- The bedroom wardrobes in Littleroot: the player's own opens the picker, the rival's only shows text.
  local bedroom, rivalRoom = GENDER == 0 and { 1, 2 } or { 3, 6 }, GENDER == 0 and { 3, 6 } or { 1, 2 }
  F.check("warp to the player's bedroom", warp(1, bedroom[1], bedroom[2], 2, "bedroom"))
  F.face("Up"); F.idle(20)
  F.shot("bedroom")
  F.check("bedroom wardrobe opens", openWardrobe("bedroom"))
  F.check("bedroom wardrobe opens on the current look", lookIndex(preview()) == other, "preview=" .. preview())
  choose(LOOK); F.idle(20)
  F.press("A", 2)
  F.check("A closes the bedroom wardrobe", waitClosed())
  F.idle(60)
  expectLook(LOOK, "bedroom apply")
  F.check("bedroom wardrobe reopens", openWardrobe("bedroom2"))
  choose(other); F.idle(20)
  F.press("A", 2)
  F.check("A closes the bedroom wardrobe again", waitClosed())
  F.check("warp to the rival's bedroom", warp(1, rivalRoom[1], rivalRoom[2], 2, "rival bedroom"))
  F.face("Up"); F.idle(20)
  F.press("A", 2); F.idle(120)
  F.shot("rival_wardrobe")
  F.check("the rival's wardrobe shows its text", F.r8(S.sLockFieldControls) ~= 0 and not pickerActive())
  F.press("A", 2); F.idle(60)
  F.check("the rival's wardrobe does not open the picker", not pickerActive() and waitFor(awake, "B", 300))

  -- 4. Hub wardrobe back to the intro look.
  F.check("warp to the hub wardrobe", warp(100, 0, 7, 8, "hub"))
  F.face("Up"); F.idle(20)
  F.check("hub wardrobe opens", openWardrobe("hub"))
  F.check("hub wardrobe opens on the current look", lookIndex(preview()) == other, "preview=" .. preview())
  F.shot("hub_picker")
  choose(LOOK); F.idle(20)
  F.press("A", 2)
  F.check("A closes the hub wardrobe", waitClosed())
  F.idle(60)
  expectLook(LOOK, "hub apply")
  F.shot("hub_applied_" .. NAMES[LOOK + 1])

  -- 5. Regional travel and Continue.
  F.check("warp to Pallet Town", warp(37, 0, 8, 10, "pallet"))
  expectLook(LOOK, "after travel")
  F.shot("pallet_" .. NAMES[LOOK + 1])
  -- The first Kanto visit plays an arrival scene; page it with B until the field is free.
  for _ = 1, 120 do
    if F.ensureFree() and awake() then break end
    F.press("B", 2); F.idle(30)
  end
  F.idle(120)
  F.check("save completes", save())
  client.reboot_core()
  F.check("Continue reaches Pallet Town", F.boot(37, true))
  F.idle(120)
  expectLook(LOOK, "after Continue")
  F.shot("continue_" .. NAMES[LOOK + 1])
  F.finish()
end)
