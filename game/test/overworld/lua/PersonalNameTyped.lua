-- The two player names that change the Hoenn rival (src/rival_variant.c), typed on the real keyboard of
-- a new game: Ari with the girl, Franer with the boy, and three games that must stay as usual, Ari with
-- the boy, and Nuria and Franer with the girl.
--
-- Presentation, gender, look and name are real input. Setup then warps to Route 103 with the party the
-- game starts with (the special Egg, or nothing) and the chosen starter; the first battle is won by writing its
-- outcome. The rival's name on the battle and message text, and both Eggs, decide.
--
-- `PW_NAME=Ari_f` runs one game.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "PersonalNameTyped")
if emu.framelimit then emu.framelimit(600000) end
local ONLY = os.getenv("PW_NAME") or ""

local KEYS = { "abcdef .", "ghijkl ,", "mnopqrs ", "tuvwxyz " }
local ROUTE103, RIVAL_X, RIVAL_Y = { 0, 18 }, 10, 3
local HIDE_ROUTE103_RIVAL, SPECIES_TORCHIC, SPECIES_EEVEE = 0x2D3, 255, 133
local GAMES = {
  { name = "Ari", female = true, rival = "FRANER", egg = true },
  { name = "Franer", female = false, rival = "ARI", egg = true },
  { name = "Ari", female = false, rival = "MAY", es = "AURA" },
  { name = "Nuria", female = true, rival = "BRENDAN", es = "BRUNO" },
  { name = "Franer", female = true, rival = "BRENDAN", es = "BRUNO" },
}

local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) == 2
end
local function text(addr, max)
  local t = {}
  for i = 0, max - 1 do
    local c = F.r8(addr + i)
    if c == 0xFF then break end
    if c >= 0xBB and c <= 0xD4 then t[#t + 1] = string.char(65 + c - 0xBB)
    elseif c >= 0xD5 and c <= 0xEE then t[#t + 1] = string.char(97 + c - 0xD5)
    else t[#t + 1] = " " end
  end
  return table.concat(t)
end
local function le16(t, v) t[#t + 1] = v & 0xFF; t[#t + 1] = (v >> 8) & 0xFF end
local function runScript(bytes)
  local at = S.gStringVar4 + 960
  for i, b in ipairs(bytes) do F.w8(at + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0); F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, at)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(40)
end

-- The keyboard opens on capitals and turns to small letters after the first one; the cursor stays.
local function typeName(name)
  local col, row = 1, 1
  local function move(to, from, more, less)
    for _ = 1, math.abs(to - from) do F.press(to > from and more or less, 2); F.idle(10) end
  end
  for i = 1, #name do
    local c = name:sub(i, i):lower()
    for r, keys in ipairs(KEYS) do
      local k = keys:find(c, 1, true)
      if k then
        move(r, row, "Down", "Up"); move(k, col, "Right", "Left")
        row, col = r, k
        break
      end
    end
    F.press("A", 2); F.idle(i == 1 and 90 or 20)
  end
end

local function species(slot)
  local a = S.gParties + slot * S.Pokemon.size
  local key, order = F.r32(a) ~ F.r32(a + 4), F.r8(S.sSubstructOffsets + F.r32(a) % 24) * 12
  return (F.r32(a + 32 + order) ~ key) & 0x7FF, F.r8(a + 19) & 4 ~= 0
end

local function game(g)
  local tag = g.name .. (g.female and "_f" or "_m")
  if ONLY ~= "" and ONLY ~= tag then return end
  F.L("== " .. tag .. " ==")
  client.reboot_core()
  F.idle(300)
  local menu = false
  for _ = 1, 4000 do
    if F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then menu = true; break end
    F.press("A", 2); F.idle(13); F.press("Start", 2); F.idle(13)
  end
  if not F.check(tag .. ": the presentation asks for the gender", menu) then return end
  if g.female then F.press("Down", 2); F.idle(200) end
  local naming = false
  for _ = 1, 200 do
    if F.cb2() == (S.CB2_NamingScreen & ~1) then naming = true; break end
    F.press("A", 2); F.idle(30)
  end
  if not F.check(tag .. ": the name keyboard opens", naming) then return end
  F.idle(120)
  typeName(g.name)
  F.shot(tag .. "_keyboard")
  F.press("Start", 2); F.idle(20); F.press("A", 2); F.idle(120)
  F.shot(tag .. "_confirm")
  if not F.check(tag .. ": the new game starts", F.boot(25, true)) then return end
  F.check(tag .. ": the typed name is the player's", text(F.sb2() + S.SaveBlock2.playerName, 8) == g.name,
    text(F.sb2() + S.SaveBlock2.playerName, 8))
  F.check(tag .. ": and the gender", F.r8(F.sb2() + S.SaveBlock2.playerGender) == (g.female and 1 or 0))
  for _ = 1, 300 do if hasControl() then break end F.press("B", 2); F.idle(12) end

  local count = F.r8(S.gPartiesCount)
  if g.egg then
    local first, isEgg = species(0)
    F.check(tag .. ": starts with the Latias or Latios Egg", count == 1 and isEgg and first == (g.female and 380 or 381),
      count .. "/" .. first)
  else
    F.check(tag .. ": starts with no Pokemon", count == 0, count)
  end
  local fn = S.ScrCmd_createmon | 1
  local b = { 0x23, fn & 255, (fn >> 8) & 255, (fn >> 16) & 255, fn >> 24, 0, 6 }
  le16(b, SPECIES_TORCHIC); le16(b, 5)
  for _ = 1, 4 do b[#b + 1] = 0 end
  b[#b + 1] = 0x02
  runScript(b)
  F.check(tag .. ": a starter joins", F.r8(S.gPartiesCount) == count + 1, F.r8(S.gPartiesCount))
  local hide = F.sb1() + S.SaveBlock1.flags + HIDE_ROUTE103_RIVAL // 8
  F.w8(hide, F.r8(hide) & ~(1 << HIDE_ROUTE103_RIVAL % 8))
  b = { 0x39, ROUTE103[1], ROUTE103[2], 0xFF }
  le16(b, RIVAL_X + 1); le16(b, RIVAL_Y); b[#b + 1] = 0x27; b[#b + 1] = 0x02
  runScript(b)
  for _ = 1, 300 do
    F.idle(4)
    if F.grp() == ROUTE103[1] and F.mapn() == ROUTE103[2] and hasControl() then break end
  end
  F.idle(30); F.face("Left"); F.press("A", 2)

  local named, battled, done, party = false, false, false, F.r8(S.gPartiesCount)
  -- With PW_TEXT_MAP the messages come back in English, but not a line completed with the class.
  -- The rival's sex is the opposite of the player's, and the Spanish class follows it.
  local class = F.lang("TRAINER ", g.female and "ENTRENADOR " or "ENTRENADORA ")
  local function hasRival(t) return t:upper():find(g.rival, 1, true) or g.es and t:upper():find(g.es, 1, true) end
  for _ = 1, 4000 do
    if hasControl() then done = true; break end
    named = named or hasRival(text(S.gStringVar4, 200)) ~= nil
    if F.cb2() == (S.BattleMainCB2 & ~1) then
      local t = text(S.gDisplayedStringBattle, 200)
      if not battled and hasRival(t) then battled = t; F.idle(40); F.shot(tag .. "_battle") end
      for _, action in ipairs(S.ActionInputFunctions) do
        if F.r32(S.gBattlerControllerFuncs) & ~1 == action & ~1 then F.w8(S.gBattleOutcome, 1) end
      end
    end
    if F.r8(S.gPartiesCount) > party then party = F.r8(S.gPartiesCount); F.idle(60); F.shot(tag .. "_egg") end
    F.press("A", 2); F.idle(6)
  end
  F.check(tag .. ": the scene ends", done)
  F.check(tag .. ": " .. g.rival .. " speaks", named)
  F.check(tag .. ": " .. g.rival .. " battles", battled ~= false)
  F.check(tag .. ": with the right class", battled and (battled:upper():find(class .. g.rival, 1, true)
    or g.es and battled:upper():find(class .. g.es, 1, true)) ~= nil, tostring(battled))
  local last, isEgg = species(party - 1)
  if g.egg then
    F.check(tag .. ": the rival gives an Eevee Egg", party == count + 2 and last == SPECIES_EEVEE and isEgg, party .. "/" .. last)
  else
    F.check(tag .. ": no Egg", party == count + 1, party)
  end
  F.check(tag .. ": no crash", not F.crashScreen())
end

F.run(function()
  for _, g in ipairs(GAMES) do game(g) end
  F.finish()
end)
