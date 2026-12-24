-- Subtask 9.5: the protagonist appearances in the places 9.4 left unobserved.
--
-- Run with PW_APPEARANCE=<gender>:<look> (lib.lua forces the look at boot and samples the
-- player's graphics id on every 4th overworld frame) against the 9.5 chalet fixture made by
-- Phase9Fixtures.lua. Covered here:
--   * the loaded field palette and its tag match the look, indoors, outdoors by day, at night,
--     in rain and in snow (time offset and weather are instrumented, the walks are real)
--   * the trainer card front picture palette matches the look (real Start menu)
--   * the follower keeps its object, species and visibility across a wardrobe change and back
--     (real wardrobe controls), and the change applies the new palette at once
--   * map transitions: a real door into the chalet and back out keep the look
-- Instrumented: script warps, time offset, setweather/doweather.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "Phase9Appearance")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)

local GENDER, LOOK = (os.getenv("PW_APPEARANCE") or "0:0"):match("^(%d):(%d)$")
GENDER, LOOK = tonumber(GENDER), tonumber(LOOK)
local VAR_PLAYER_PALETTE = 0x40FC
local VALUES = { [0] = 18, [1] = 12, [2] = 6, [3] = 24, [4] = 30 }
local NAMES = { [0] = "hoenn", [1] = "johto", [2] = "kanto", [3] = GENDER == 0 and "franer" or "ari_white", [4] = "ari_black" }
local COUNT = GENDER == 0 and 4 or 5
local FIELD_PAL = {
  [0] = { [0] = S.gObjectEventPal_Brendan, [1] = S.gObjectEventPal_May },
  [1] = { [0] = S.gObjectEventPal_JohtoBrendan, [1] = S.gObjectEventPal_JohtoMay },
  [2] = { [0] = S.gObjectEventPal_PlayerFrlg, [1] = S.gObjectEventPal_PlayerFrlg },
  [3] = { [0] = S.gObjectEventPal_Franer, [1] = S.gObjectEventPal_May },
  [4] = { [1] = S.gObjectEventPal_AriCoat },
}
-- Hoenn keeps the original Brendan/May tags; 0x1174/0x1175 are the legacy Hoenn aliases.
local FIELD_TAGS = {
  [0] = { [0] = { [0x1100] = true, [0x1174] = true }, [1] = { [0x1110] = true, [0x1175] = true } },
  [1] = { [0] = { [0x1172] = true }, [1] = { [0x1173] = true } },
  [2] = { [0] = { [0x1170] = true }, [1] = { [0x1171] = true } },
  [3] = { [0] = { [0x1179] = true }, [1] = { [0x1110] = true } },
  [4] = { [1] = { [0x1178] = true } },
}
local CARD_PAL = {
  [0] = { [0] = S.gTrainerPalette_Brendan, [1] = S.gTrainerPalette_May },
  [1] = { [0] = S.gTrainerPalette_JohtoBrendan, [1] = S.gTrainerPalette_JohtoMay },
  [2] = { [0] = S.gTrainerPalette_Red, [1] = S.gTrainerPalette_Leaf },
  [3] = { [0] = S.gTrainerPalette_Franer, [1] = S.gTrainerPalette_Ari },
  [4] = { [1] = S.gTrainerPalette_AriCoat },
}
local WEATHER_RAIN, WEATHER_SNOW, WEATHER_NONE = 3, 4, 0
local USM_ICO_TRAINER = 5
local group, ground, upstairs, exterior = 101, 1, 2, 0

local function var() return F.r16(F.sb1() + S.SaveBlock1.vars + (VAR_PLAYER_PALETTE - 0x4000) * 2) end
local function lookIndex(value)
  for i = 0, 4 do if VALUES[i] == value then return i end end
  return -1
end
local function pickerActive() return F.r8(S.gPlayerOutfitPicker + 2) ~= 0 end
local function preview() return F.r16(S.gPlayerOutfitPicker) end
local function playerObj() return S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride end

local function same16(a, b, n)
  for i = 0, n - 1 do
    if F.r16(a + 2 * i) & 0x7FFF ~= F.r16(b + 2 * i) & 0x7FFF then return false, i end
  end
  return true
end
-- The player's OBJ palette slot, its tag and whether the unfaded copy is the look's ROM palette.
local function fieldPalette(look)
  local sprite = S.gSprites + F.r8(playerObj() + 0x23) * S.Sprite.stride
  local slot = F.r16(sprite + 4) >> 12
  local tag = F.r16(S.sSpritePaletteTags + 2 * slot)
  local ok, at = same16(S.gPlttBufferUnfaded + 0x200 + slot * 32, FIELD_PAL[look][GENDER], 16)
  return ok and FIELD_TAGS[look][GENDER][tag] == true, string.format("slot=%d tag=%04X colours=%s",
    slot, tag, ok and "match" or ("differ at " .. at))
end
local function expectPalette(tag, look)
  look = look or LOOK
  local ok, detail = fieldPalette(look)
  F.check(tag .. ": field palette is the " .. NAMES[look] .. " one", ok, detail)
  -- The faded copy is what the screen shows; it must exist (non-black) under any tint.
  local sprite = S.gSprites + F.r8(playerObj() + 0x23) * S.Sprite.stride
  local slot = F.r16(sprite + 4) >> 12
  local lit = 0
  for i = 1, 15 do if F.r16(S.gPlttBufferFaded + 0x200 + slot * 32 + 2 * i) & 0x7FFF ~= 0 then lit = lit + 1 end end
  F.check(tag .. ": the shown palette is drawn", lit >= 8, "non-black colours=" .. lit)
end

local function script(bytes)
  local buffer = S.gStringVar4 + 960
  for i, byte in ipairs(bytes) do F.w8(buffer + i - 1, byte) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(30)
end
local function warp(g, m, x, y, tag)
  F.L(string.format("  instrumented: script warp to %s (%d.%d)", tag, g, m))
  script({ 0x39, g, m, 255, x & 255, x >> 8, y & 255, y >> 8, 0x27, 0x02 })
  local ok = B.await(function() return B.unlocked() and F.grp() == g and F.mapn() == m end, nil, 1200)
  F.idle(90)
  return ok
end
local function weather(id, tag)
  F.L("  instrumented: setweather/doweather " .. tag)
  script({ 0xA4, id & 255, id >> 8, 0xA5, 0x02 })
  F.idle(240)
end
-- Adventura's day/night follows played time (SaveBlock2 +14 hours, +16 minutes, +17 seconds):
-- each 30-minute cycle is day until minute 20 and night from 20 to 29 (AdventuraVisualCycle).
local function setClock(night)
  F.L("  instrumented: played-time clock to " .. (night and "night (20:30)" or "day (10:00)"))
  local b = F.sb2()
  F.w16(b + 14, 0); F.w8(b + 16, night and 20 or 10); F.w8(b + 17, night and 30 or 0); F.w8(b + 18, 0)
  F.idle(240)
  local tod = F.r8(S.gTimeOfDay)
  F.L("  time of day " .. tod)
  return tod == (night and 3 or 1)
end
local function walk(dir, n)
  for _ = 1, n do F.press(dir, 16); F.idle(4) end
  return B.await(B.unlocked, nil, 200)
end

local function followerState()
  local obj = follower.displayed()
  if not obj then return nil end
  return { gfx = F.r16(obj + S.ObjectEvent.graphicsId), count = follower.visibleCount() }
end
local function sameFollower(a, b)
  return a ~= nil and b ~= nil and a.gfx == b.gfx and b.count == 1
end

local function openWardrobe(tag)
  for _ = 1, 30 do
    if pickerActive() then F.idle(20); return true end
    F.press("A", 2); F.idle(30)
  end
  F.shot(tag .. "_noopen")
  return false
end
local function choose(index)
  for _ = 1, COUNT do
    if lookIndex(preview()) == index then break end
    F.press("Down", 2); F.idle(30)
  end
  return lookIndex(preview()) == index
end
local function waitClosed()
  return B.await(function() return not pickerActive() and B.unlocked() end, nil, 600)
end
local function wardrobe(index, tag)
  F.face("Up"); F.idle(20)
  if not openWardrobe(tag) then return false end
  local picked = choose(index)
  F.idle(20)
  F.press("A", 2)
  return picked and waitClosed()
end

local function openCard()
  F.press("Start", 2); F.idle(40)
  if not F.selectStartIcon(USM_ICO_TRAINER) then F.shot("card_noicon"); return false end
  F.press("A", 2)
  for _ = 1, 400 do F.idle(1); if not F.ow() then break end end
  F.idle(150)
  return not F.ow()
end
local function closeCard()
  F.press("B", 2)
  for _ = 1, 300 do F.idle(1); if F.ow() then break end end
  F.idle(60)
  for _ = 1, 3 do F.press("B", 2); F.idle(20) end
  return B.await(B.unlocked, "B", 300)
end

F.run(function()
  if not F.check("chalet fixture boots through Continue", F.boot(nil, true)) then return F.finish() end
  F.idle(60)
  F.check("the forced look is saved", var() == VALUES[LOOK] and F.r8(F.sb2() + S.SaveBlock2.playerGender) == GENDER,
    "var=" .. var())
  -- 1. Indoors, follower out.
  F.check("starts on the chalet ground floor", F.grp() == group and F.mapn() == ground)
  expectPalette("chalet indoors")
  walk("Right", 1); walk("Left", 1)
  F.L("  instrumented: debug menu party (spawns the follower)")
  F.dbg(); F.idle(60)
  for _ = 1, 2 do F.press("Down", 3); F.idle(16) end
  F.press("A", 3); F.idle(60)
  for _ = 1, 9 do F.press("Down", 3); F.idle(16) end
  F.press("A", 3); F.idle(180)
  for _ = 1, 10 do if B.unlocked() then break end F.press("B", 3); F.idle(30) end
  F.L(string.format("  party=%d followerSlot=%d", F.r8(S.gPartiesCount), F.r8(F.sb2() + S.SaveBlock2.followerSlot)))
  local before = nil
  F.shot("indoors_" .. NAMES[LOOK])

  -- 2. Wardrobe: change to the next look and back, with the follower out.
  if F.check("reaches the bedroom wardrobe", warp(group, upstairs, 6, 2, "chalet bedroom")) then
    local other = (LOOK + 1) % COUNT
    walk("Down", 1); walk("Up", 1)
    local upstairsFollower = followerState()
    before = upstairsFollower
    F.check("a follower walks behind the player", before ~= nil,
      before and string.format("gfx=%04X", before.gfx) or "none")
    F.L("  appearance sampling paused while the wardrobe shows " .. NAMES[other])
    F.lookSampling(false)
    F.check("wardrobe applies the next look", wardrobe(other, "wardrobe1") and var() == VALUES[other], "var=" .. var())
    F.idle(40)
    expectPalette("after the wardrobe change", other)
    F.shot("wardrobe_" .. NAMES[other])
    walk("Down", 1); walk("Up", 1)
    local mid = followerState()
    F.check("the follower keeps its species and object after the change", sameFollower(upstairsFollower, mid),
      mid and string.format("gfx=%04X count=%d", mid.gfx, mid.count) or "none")
    F.check("wardrobe restores the original look", wardrobe(LOOK, "wardrobe2") and var() == VALUES[LOOK], "var=" .. var())
    F.lookSampling(true)
    F.idle(40)
    expectPalette("after changing back")
    walk("Down", 1); walk("Up", 1)
    F.check("the follower is still the same afterwards", sameFollower(upstairsFollower, followerState()))
  end

  -- 3. Trainer card.
  if F.check("trainer card opens from the Start menu", openCard()) then
    local ok, at = same16(S.gPlttBufferUnfaded + 8 * 32, CARD_PAL[LOOK][GENDER], 16)
    F.check("trainer card picture uses the " .. NAMES[LOOK] .. " trainer palette", ok,
      ok and "" or ("differs at colour " .. tostring(at)))
    F.shot("card_" .. NAMES[LOOK])
    F.check("trainer card closes to the field", closeCard())
  end

  -- 4. Real door out of the chalet; day, night, rain and snow on the island.
  if F.check("returns to the chalet ground floor", warp(group, ground, 8, 7, "chalet ground floor")) then
    walk("Down", 2)
    F.press("Down", 18)
    F.check("walks out through the chalet door", B.await(function()
      return B.unlocked() and F.grp() == group and F.mapn() == exterior end, nil, 900))
    F.idle(60)
    walk("Down", 2)
    F.check("day on the island", setClock(false))
    expectPalette("island by day")
    F.shot("day_" .. NAMES[LOOK])
    F.check("night on the island", setClock(true))
    expectPalette("island at night")
    F.shot("night_" .. NAMES[LOOK])
    F.check("night still has a follower", followerState() ~= nil)
    weather(WEATHER_RAIN, "rain")
    walk("Left", 1); walk("Right", 1)
    expectPalette("rain at night")
    F.shot("rain_" .. NAMES[LOOK])
    F.check("day again for snow", setClock(false))
    weather(WEATHER_SNOW, "snow")
    walk("Left", 1); walk("Right", 1)
    expectPalette("snow by day")
    F.shot("snow_" .. NAMES[LOOK])
    weather(WEATHER_NONE, "clear")
    walk("Up", 2)
    F.press("Up", 18)
    F.check("walks back in through the chalet door", B.await(function()
      return B.unlocked() and F.grp() == group and F.mapn() == ground end, nil, 900))
    F.idle(60)
    expectPalette("back indoors")
    walk("Up", 1); walk("Left", 1)
    F.check("the follower is the one from the start", sameFollower(before, followerState()))
  end
  F.finish()
end)
