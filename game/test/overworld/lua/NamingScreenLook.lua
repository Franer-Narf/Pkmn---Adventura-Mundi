-- The name keyboard of a new game must show the look the player has just chosen.
--
-- NamingScreen_CreatePlayerIcon asked for the rival's graphics, which know nothing about looks, so
-- the walking figure beside the name was always the Hoenn boy or girl.
--
-- PW_GENDER (0 male, 1 female) runs one gender and PW_LOOK (0 Hoenn, 1 Johto, 2 Kanto, 3 Night or
-- Summer, 4 Winter) one look; without them the nine looks run. Everything is real input: gender,
-- picker and name. After the keyboard, Birch's screen and the field must keep the same look.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "NamingScreenLook")
if emu.framelimit then emu.framelimit(900000) end

local ONLY_GENDER, ONLY_LOOK = tonumber(os.getenv("PW_GENDER") or ""), tonumber(os.getenv("PW_LOOK") or "")
local LOOKS = {
  [0] = {
    { "hoenn", S.gObjectEventGraphicsInfo_BrendanNormal, S.gObjectEventPal_Brendan, S.gTrainerPalette_Brendan },
    { "johto", S.gObjectEventGraphicsInfo_JohtoBrendanNormal, S.gObjectEventPal_JohtoBrendan, S.gTrainerPalette_JohtoBrendan },
    { "kanto", S.gObjectEventGraphicsInfo_KantoBrendanNormal, S.gObjectEventPal_PlayerFrlg, S.gTrainerPalette_Red },
    { "night", S.gObjectEventGraphicsInfo_FranerNormal, S.gObjectEventPal_Franer, S.gTrainerPalette_Franer },
  },
  [1] = {
    { "hoenn", S.gObjectEventGraphicsInfo_MayNormal, S.gObjectEventPal_May, S.gTrainerPalette_May },
    { "johto", S.gObjectEventGraphicsInfo_JohtoMayNormal, S.gObjectEventPal_JohtoMay, S.gTrainerPalette_JohtoMay },
    { "kanto", S.gObjectEventGraphicsInfo_KantoMayNormal, S.gObjectEventPal_PlayerFrlg, S.gTrainerPalette_Leaf },
    { "summer", S.gObjectEventGraphicsInfo_AriNormal, S.gObjectEventPal_May, S.gTrainerPalette_Ari },
    { "winter", S.gObjectEventGraphicsInfo_AriCoatNormal, S.gObjectEventPal_AriCoat, S.gTrainerPalette_AriCoat },
  },
}
local INFO_IMAGES, SPRITE_IMAGES = 0x1C, 0x0C
local OBJ_PALETTES = 0x05000200

local function pickerActive() return F.r8(S.gPlayerOutfitPicker + 2) ~= 0 end
local function samePalette(slot, rom)
  for c = 1, 15 do
    if memory.read_u16_le(OBJ_PALETTES + slot * 32 + c * 2, "System Bus") & 0x7FFF ~= F.r16(rom + c * 2) & 0x7FFF then return false end
  end
  return true
end
-- Visible sprites; `test` gets the sprite's address and its palette slot.
local function findSprite(test)
  for i = 0, S.Sprite.count - 1 do
    local a = S.gSprites + i * S.Sprite.stride
    if F.r16(a + S.Sprite.inUse) & 5 == 1 and test(a, F.r16(a + 4) >> 12) then return a end
  end
end

local function game(gender, look)
  local name, info, palette, trainerPalette = table.unpack(LOOKS[gender][look + 1])
  local tag = (gender == 0 and "boy_" or "girl_") .. name
  client.reboot_core()
  F.idle(300)
  local menu = false
  for _ = 1, 4000 do
    if F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then menu = true; break end
    F.press("A", 2); F.idle(13); F.press("Start", 2); F.idle(13)
  end
  if not F.check(tag .. ": the presentation asks for the gender", menu) then return end
  if gender == 1 then F.press("Down", 2); F.idle(200) end
  for _ = 1, 60 do
    if pickerActive() then break end
    F.press("A", 2); F.idle(30)
  end
  if not F.check(tag .. ": the picker opens", pickerActive()) then return end
  F.idle(30)
  for _ = 1, look do F.press("Down", 2); F.idle(20) end
  F.press("A", 2); F.idle(30)
  local naming = false
  for _ = 1, 100 do
    if F.cb2() == (S.CB2_NamingScreen & ~1) then naming = true; break end
    F.press("A", 2); F.idle(30)
  end
  if not F.check(tag .. ": the name keyboard opens", naming) then return end
  F.idle(120)
  F.shot(tag .. "_keyboard")
  local images = F.r32(info + INFO_IMAGES)
  local icon = findSprite(function(a) return F.r32(a + SPRITE_IMAGES) == images end)
  F.check(tag .. ": the keyboard shows the chosen look", icon ~= nil)
  F.check(tag .. ": with its colours", icon ~= nil and samePalette(F.r16(icon + 4) >> 12, palette))
  F.press("Start", 2); F.idle(20); F.press("A", 2)
  for _ = 1, 300 do
    F.idle(1)
    if F.cb2() ~= (S.CB2_NamingScreen & ~1) then break end
  end
  F.idle(90)
  F.shot(tag .. "_birch")
  F.check(tag .. ": Birch's screen keeps it", findSprite(function(_, slot) return samePalette(slot, trainerPalette) end) ~= nil)
  if not F.check(tag .. ": the new game starts", F.boot(25, true)) then return end
  F.idle(60)
  F.shot(tag .. "_field")
  local player = S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride
  local gfx = F.r16(player + S.ObjectEvent.graphicsId)
  F.check(tag .. ": and the field too", F.r32(S.gObjectEventGraphicsInfoPointers + gfx * 4) == info, "gfx=" .. gfx)
  F.check(tag .. ": no crash", not F.crashScreen())
end

F.run(function()
  for gender = 0, 1 do
    for look = 0, #LOOKS[gender] - 1 do
      if (not ONLY_GENDER or ONLY_GENDER == gender) and (not ONLY_LOOK or ONLY_LOOK == look) then game(gender, look) end
    end
  end
  F.finish()
end)
