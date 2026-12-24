-- Subtask 9.4: own v16/AMND saves written before 9.4 keep loading and show the appearance
-- that NormalizePlayerAppearance derives from their stored 9.2 style/color value.
--
-- Fixtures come from test/overworld/MakeAppearanceFixtures.py. PW_RAW is the stored value,
-- PW_EXPECT the expected look (0 Hoenn, 1 Johto, 2 Kanto, 3 Franer or Ari in white, 4 Ari in black). Loading must not rewrite the
-- stored value: the conversion is applied when it is read.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AppearanceLegacy")

local RAW = tonumber(os.getenv("PW_RAW") or "0")
local EXPECT = tonumber(os.getenv("PW_EXPECT") or "0")
local NAMES = { "hoenn", "johto", "kanto", "personal", "coat" }
local VAR_PLAYER_PALETTE = 0x40FC
local INFO = {
  [0] = { S.gObjectEventGraphicsInfo_BrendanNormal, S.gObjectEventGraphicsInfo_JohtoBrendanNormal, S.gObjectEventGraphicsInfo_KantoBrendanNormal, S.gObjectEventGraphicsInfo_FranerNormal },
  [1] = { S.gObjectEventGraphicsInfo_MayNormal, S.gObjectEventGraphicsInfo_JohtoMayNormal, S.gObjectEventGraphicsInfo_KantoMayNormal, S.gObjectEventGraphicsInfo_AriNormal, S.gObjectEventGraphicsInfo_AriCoatNormal },
}
local function var() return F.r16(F.sb1() + S.SaveBlock1.vars + (VAR_PLAYER_PALETTE - 0x4000) * 2) end
local function playerObj() return S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride end
local function playerInfo() return F.r32(S.gObjectEventGraphicsInfoPointers + F.r16(playerObj() + S.ObjectEvent.graphicsId) * 4) end

F.run(function()
  F.check("Continue reaches the field", F.boot())
  F.idle(120)
  local gender = F.r8(F.sb2() + S.SaveBlock2.playerGender)
  F.check("stored value is kept as written", var() == RAW, string.format("var=%d want=%d", var(), RAW))
  F.check("field sprite is the " .. NAMES[EXPECT + 1] .. " set", playerInfo() == INFO[gender][EXPECT + 1],
    string.format("gender=%d info=%08X want=%08X", gender, playerInfo(), INFO[gender][EXPECT + 1]))
  F.shot("legacy_" .. RAW .. "_" .. NAMES[EXPECT + 1])
  F.finish()
end)
