-- What the personal rival brings (src/rival_variant.c, data/scripts/rival_variant.inc): the first gifts of a
-- girl named Ari, the meeting in the Oceanic Museum after the DYNAMO BADGE, for her and for a boy named Franer,
-- and the two Pokemon that each rival has in every team after Route 103.
--
--   mom      the TV scene gives Lapras and three TMs once; other names and the boy get nothing
--   momfull  with the party, the Boxes and the TM pocket full, each gift waits and comes later, once
--   rescue   the starter fights in the first battle, not Lapras, and the party keeps its order
--   birch    the Moon Stone comes with the Pokedex once; with a full Bag it waits; 15 Poke Balls, not 5
--   wattson  the call comes on the first step after the Leader's whole dialogue, and never again
--   call     an older save with the badge gets the call outdoors; other names, regions and rooms do not
--   museum   the rival waits, also after saving in both slots, gives the Pokemon and leaves for good
--   musfull  without room the rival stays, and a nickname can be given later
--   teams    the real teams of the 18 battles, from Route 103 to the meetings after the League
--
-- Setup writes names, story flags and items and warps; talks, steps and menus are real input.
-- `PW_GIFTS_ONLY=<text>` runs matching scenarios.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "RivalGifts")
local ONLY = os.getenv("PW_GIFTS_ONLY") or ""
if emu.framelimit then emu.framelimit(900000) end

local HUB, MALE, FEMALE = 100, 0, 1
local HOUSE, LAB, ROUTE101 = { 1, 2 }, { 1, 4 }, { 0, 16 }
local MAUVILLE, GYM, MUSEUM, PALLET, ROUTE1 = { 0, 2 }, { 10, 0 }, { 9, 7 }, { 37, 0 }, { 37, 19 }
local INTRO_STATE, LAB_STATE, ROUTE101_STATE = 0x4092, 0x4084, 0x4060
local MOM_GIFTS, GOT_LAPRAS, STONE_WAITING, CALLED, DONE = 0x38, 0x39, 0x3D, 0x3E, 0x3F
local HIDE_COMPANION, GRUNTS_GONE, NO_VISITORS, BIRCH_AWAY, RIVAL_AWAY = 0x2F, 0x373, 0x3C1, 0x2D1, 0x379
local BADGE03, HAS_POKENAV, HOENN_CHAMPION = 0x951, 0x94A, 0xA4A
local LAPRAS, LATIAS, LATIOS, RIOLU, TORCHIC, MEWTWO = 131, 380, 381, 447, 255, 150
local POKE_BALL, MOON_STONE, TMS, TM01 = 1, 217, { 607, 594, 632 }, 582
local ITEMS_POCKET, TM_POCKET = 0, 2
local PERFECT_IV, PERFECT_EV = "31,31,31,31,31,31", "85,85,85,85,85,85"
local GFX_FRANER, GFX_ARI_COAT = 495, 513
local USM_ICO_SAVE, SENTINEL = 7, 0xFFFF
local SCRIPT_BUF = S.gStringVar4 + 960

local function where() local x, y = F.pos(); return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y) end
local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) == 2
end
local function varAt(id) return F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2 end
local function flag(id) return (F.r8(F.sb1() + S.SaveBlock1.flags + id // 8) >> (id % 8)) & 1 == 1 end
local setFlag = F.setFlag
local function le16(t, v) t[#t + 1] = v & 0xFF; t[#t + 1] = (v >> 8) & 0xFF end
local function le32(t, v) le16(t, v & 0xFFFF); le16(t, (v >> 16) & 0xFFFF) end
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0); F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, 0)
end
local function createMon(species, level)
  local b = { 0x23 }; le32(b, S.ScrCmd_createmon | 1)
  b[#b + 1] = 0; b[#b + 1] = 6
  le16(b, species); le16(b, level); le32(b, 0); b[#b + 1] = 0x02
  runScript(b); F.idle(30)
end
local function clearParty()
  for off = 0, 6 * S.Pokemon.size - 4, 4 do F.w32(S.gParties + off, 0) end
  F.w8(S.gPartiesCount, 0)
end
-- `auto` = a scene starts on arrival, so control does not come back by itself.
local function warp(map, x, y, auto)
  runScript({ 0x39, map[1], map[2], 0xFF, x & 0xFF, x >> 8, y & 0xFF, y >> 8, 0x27, 0x02 })
  F.idle(40)
  for _ = 1, 600 do
    F.idle(4)
    local px, py = F.pos()
    if F.ow() and F.grp() == map[1] and F.mapn() == map[2] and px == x and py == y and (auto or hasControl()) then
      F.idle(20); return true
    end
  end
  return false
end
local function rename(gender, name)
  local at = F.sb2() + S.SaveBlock2.playerName
  for i = 0, 7 do F.w8(at + i, 0xFF) end
  for i = 1, #name do
    local c = name:byte(i)
    F.w8(at + i - 1, c >= 97 and c - 97 + 0xD5 or c - 65 + 0xBB)
  end
  F.w8(F.sb2() + S.SaveBlock2.playerGender, gender)
end
local function decodeMon(mon)
  local personality = F.r32(mon)
  local key = personality ~ F.r32(mon + 4)
  local function word(sub, at) return F.r32(mon + 32 + F.r8(S.sSubstructOffsets + sub * 24 + personality % 24) * 12 + at) ~ key end
  local ev, iv, ot = { word(2, 0), word(2, 4) }, word(3, 4), F.r32(mon + 4)
  local out = { species = word(0, 0) & 0x7FF, level = F.r8(mon + S.Pokemon.level), isEgg = (iv >> 30) & 1 == 1, iv = {}, ev = {}, moves = {} }
  for i = 0, 5 do
    out.iv[i + 1] = (iv >> (i * 5)) & 31
    out.ev[i + 1] = (ev[1 + i // 4] >> (i % 4 * 8)) & 255
  end
  for i = 0, 3 do out.moves[i + 1] = (word(1, i // 2 * 4) >> (i % 2 * 16)) & 0x7FF end
  out.iv, out.ev = table.concat(out.iv, ","), table.concat(out.ev, ",")
  out.perfect = out.iv == PERFECT_IV and out.ev == PERFECT_EV
  return out
end
local function partyMon(slot) return decodeMon(S.gParties + slot * S.Pokemon.size) end
-- Party slots with this species, and the first of them.
local function find(species)
  local n, first = 0, nil
  for slot = 0, F.r8(S.gPartiesCount) - 1 do
    local mon = partyMon(slot)
    if mon.species == species and not mon.isEgg then n = n + 1; first = first or mon end
  end
  return n, first
end
local function pocketAt(p) return F.r32(S.gBagPockets + p * S.BagPocket.stride) end
local function quantity(id)
  local n, key = 0, F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  for p = 0, 4 do
    for s = 0, F.pocketCap(p) - 1 do
      if F.r16(pocketAt(p) + s * 4) == id then n = n + (F.r16(pocketAt(p) + s * 4 + 2) ~ key) end
    end
  end
  return n
end
local function tmCounts() return quantity(TMS[1]) .. "," .. quantity(TMS[2]) .. "," .. quantity(TMS[3]) end
local function fillPocket(p, item, used)
  local key = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  for s = 0, F.pocketCap(p) - 1 do
    F.w16(pocketAt(p) + s * 4, s < used and item or 0)
    F.w16(pocketAt(p) + s * 4 + 2, (s < used and 999 or 0) ~ key)
  end
end
local BOXES, BOX_MON = 14 * 30, 80
local function boxAt(n) return F.r32(S.gPokemonStoragePtr) + 4 + n * BOX_MON end
local function fillBoxes(on)
  for n = 0, BOXES - 1 do
    for off = 0, BOX_MON - 4, 4 do F.w32(boxAt(n) + off, on and F.r32(S.gParties + off) or 0) end
  end
end
local function save()
  F.w16(S.gSaveAttemptStatus, SENTINEL)
  F.press("Start", 2); F.idle(60)
  if not F.selectStartIcon(USM_ICO_SAVE) then return false end
  for _ = 1, 200 do
    if F.r16(S.gSaveAttemptStatus) ~= SENTINEL then break end
    F.press("A", 2); F.idle(18)
  end
  F.idle(30)
  for _ = 1, 40 do if hasControl() then break end F.press("B", 2); F.idle(12) end
  return F.r16(S.gSaveAttemptStatus) == 1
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
-- Reads on with `key` (B says no to nicknames) until the player is free. Takes a picture of each new text.
local function talk(tag, key, limit)
  local seen, last = {}, nil
  for _ = 1, limit or 900 do
    if hasControl() then return true, seen end
    if F.cb2() == S.CB2_NamingScreen & ~1 then
      F.idle(60); F.press("A", 2); F.idle(20); F.press("Start", 2); F.idle(20); F.press("A", 2); F.idle(60)
    end
    local now = text(S.gStringVar4, 60)
    if now ~= last and F.ow() then
      last = now; seen[#seen + 1] = text(S.gStringVar4, 400); F.idle(50)
      if tag then F.shot(tag) end
    end
    F.press(key or "B", 2); F.idle(10)
  end
  return false, seen
end
-- Whether one of the texts has these words, in English or in the Spanish ROM.
local function said(seen, english, spanish)
  for _, t in ipairs(seen) do
    if t:find(english, 1, true) or spanish and t:find(spanish, 1, true) then return true end
  end
  return false
end
local function objectAt(x, y)
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(o) & 1 == 1 and F.r8(o + S.ObjectEvent.localId) < 0xF0
      and F.rs16(o + S.ObjectEvent.x) - 7 == x and F.rs16(o + S.ObjectEvent.y) - 7 == y then return o end
  end
end
-- The palette tells the variant's look: the object keeps the usual graphics ID.
local function wears(o, gfx)
  local info = F.r32(S.gObjectEventGraphicsInfoPointers + gfx * 4)
  local slot = F.r8(S.gSprites + F.r8(o + 0x23) * S.Sprite.stride + 5) >> 4
  return F.r16(S.sSpritePaletteTags + slot * 2) == F.r16(info + 2)
end
local function battleReady()
  if F.cb2() ~= (S.BattleMainCB2 & ~1) then return false end
  for _, action in ipairs(S.ActionInputFunctions) do
    if F.r32(S.gBattlerControllerFuncs) & ~1 == action & ~1 then return true end
  end
  return false
end
-- Ends a battle as won and reads on until the player is free.
local function win()
  F.w8(S.gBattleOutcome, 1)
  for _ = 1, 400 do if F.ow() then break end F.press("A", 2); F.idle(8) end
end
local function reset(gender, name)
  for id = 0x38, 0x3F do setFlag(id, false) end
  setFlag(HOENN_CHAMPION, false); setFlag(BADGE03, false)
  fillPocket(ITEMS_POCKET, 0, 0); fillPocket(TM_POCKET, 0, 0)
  fillBoxes(false); clearParty()
  rename(gender, name)
end
local function perfectGift(label, species, extra)
  local n, mon = find(species)
  F.check(label, n == 1 and mon.level == 5 and mon.perfect, mon and string.format("%d of them, level %d, IVs %s, EVs %s", n, mon.level, mon.iv, mon.ev) or "none")
  return mon
end

local SCENARIOS = {}
local function scenario(tag, fn) SCENARIOS[#SCENARIOS + 1] = { tag = tag, fn = fn } end

local function tvScene(tag, shots)
  F.w16(varAt(INTRO_STATE), 6)
  runScript({ 0x39, HOUSE[1], HOUSE[2], 0xFF, 2, 0, 3, 0, 0x27, 0x02 })
  for _ = 1, 600 do F.idle(4); if F.ow() and F.mapn() == HOUSE[2] and F.grp() == HOUSE[1] and not hasControl() then break end end
  F.idle(60)
  local free, seen = talk(shots and tag or nil)
  F.check(tag .. ": and ends", free and F.r16(varAt(INTRO_STATE)) == 7, F.r16(varAt(INTRO_STATE)))
  return seen
end
local function talkToMom(tag)
  -- A new visit: on the day of the scene Mom is already in her seat.
  warp(HOUSE, 8, 7); F.face("Up"); F.press("A", 2); F.idle(20)
  return talk(tag)
end

scenario("mom", function(tag)
  for _, name in ipairs({ "Ari", "ARI", "ari" }) do
    local t = tag .. "_" .. name
    reset(FEMALE, name)
    local seen = tvScene(t, name == "Ari")
    perfectGift(t .. ": one Lapras at level 5 with every IV at 31 and every EV at 85", LAPRAS)
    F.check(t .. ": one of each TM", tmCounts() == "1,1,1", tmCounts())
    F.check(t .. ": says the line as it was asked", said(seen, "your ol  ma has bought you", "la ieja te ha comprado un"), #seen)
  end
  talkToMom(tag .. "_again")
  F.check(tag .. ": Mom gives nothing twice", select(1, find(LAPRAS)) == 1 and tmCounts() == "1,1,1", tmCounts())
  F.check(tag .. ": the starter is still to come", not flag(0x948), "FLAG_SYS_POKEMON_GET")
  for _, other in ipairs({ { FEMALE, "Nuria" }, { FEMALE, "Aria" }, { FEMALE, "Franer" } }) do
    local t = tag .. "_" .. other[2]
    reset(other[1], other[2])
    tvScene(t)
    F.check(t .. ": gets nothing", F.r8(S.gPartiesCount) == 0 and tmCounts() == "0,0,0" and not flag(MOM_GIFTS), tmCounts())
    talkToMom()
    F.check(t .. ": nor later", F.r8(S.gPartiesCount) == 0 and tmCounts() == "0,0,0")
  end
  -- A save that had already seen the scene stays without the gifts.
  reset(FEMALE, "Ari")
  F.w16(varAt(INTRO_STATE), 7)
  talkToMom()
  F.check(tag .. ": an older game gets nothing from Mom", F.r8(S.gPartiesCount) == 0 and tmCounts() == "0,0,0")
end)

scenario("momfull", function(tag)
  reset(FEMALE, "Ari")
  for _ = 1, 6 do createMon(MEWTWO, 5) end
  fillBoxes(true); fillPocket(TM_POCKET, TM01, 63)
  tvScene(tag, true)
  F.check(tag .. ": without room Lapras waits", find(LAPRAS) == 0 and not flag(GOT_LAPRAS))
  F.check(tag .. ": only the TM that fits is given", tmCounts() == "1,0,0", tmCounts())
  talkToMom()
  F.check(tag .. ": still waiting while there is no room", find(LAPRAS) == 0 and tmCounts() == "1,0,0", tmCounts())
  F.check(tag .. ": saved with gifts waiting", save())
  client.reboot_core(); F.idle(60)
  F.check(tag .. ": continued", F.boot(HOUSE[1], true) and F.mapn() == HOUSE[2], where())
  fillPocket(TM_POCKET, TM01, 40)
  F.check(tag .. ": the TM pocket was emptied too", tmCounts() == "0,0,0")
  for off = 0, BOX_MON - 4, 4 do F.w32(boxAt(35) + off, 0) end -- one free place, in the second Box
  talkToMom(tag .. "_later")
  local boxed = decodeMon(boxAt(35)).species
  F.check(tag .. ": Lapras goes to the free place of the Boxes", boxed == LAPRAS and find(LAPRAS) == 0, boxed)
  F.check(tag .. ": the two TMs that were missing arrive, and the first one is not repeated", tmCounts() == "0,1,1", tmCounts())
  talkToMom()
  F.check(tag .. ": and then nothing more", tmCounts() == "0,1,1", tmCounts())
  fillBoxes(false)
end)

scenario("rescue", function(tag)
  reset(FEMALE, "Ari")
  tvScene(tag)
  setFlag(0x2BC, false); F.w16(varAt(ROUTE101_STATE), 2)
  F.check(tag .. ": Route 101", warp(ROUTE101, 7, 15), where())
  F.face("Up"); F.press("A", 2); F.idle(180); F.press("A", 2); F.idle(120); F.press("A", 2)
  for _ = 1, 200 do if battleReady() then break end F.idle(10) end
  local fighter = F.r16(S.gBattleMons)
  F.check(tag .. ": the starter fights the first battle", fighter == TORCHIC, fighter)
  F.shot(tag .. "_battle")
  F.w8(S.gBattleOutcome, 1)
  for _ = 1, 400 do if F.grp() == LAB[1] and F.mapn() == LAB[2] and F.ow() then break end F.press("A", 2); F.idle(12) end
  F.check(tag .. ": it leads to the lab", F.mapn() == LAB[2], where())
  local a, b = partyMon(0), partyMon(1)
  F.check(tag .. ": the party keeps its order", F.r8(S.gPartiesCount) == 2 and a.species == LAPRAS and b.species == TORCHIC,
    a.species .. "/" .. b.species)
  F.check(tag .. ": Lapras is as strong as before", a.perfect and a.level == 5)
end)

scenario("birch", function(tag)
  local function pokedex(t, shots, ballsGiven)
    -- From outside, as in the game: in the lab, the scene would start where the player stands.
    if F.mapn() == LAB[2] and F.grp() == LAB[1] then F.w16(varAt(LAB_STATE), 5); warp(HOUSE, 8, 7) end
    setFlag(BIRCH_AWAY, false); setFlag(RIVAL_AWAY, false)
    F.w16(varAt(LAB_STATE), 4)
    local balls = quantity(POKE_BALL)
    warp(LAB, 6, 12, true)
    local free, seen = talk(shots and t or nil)
    F.check(t .. ": the Pokedex scene ends", free and F.r16(varAt(LAB_STATE)) == 5, F.r16(varAt(LAB_STATE)))
    balls = quantity(POKE_BALL) - balls
    F.check(t .. ": Poke Balls from the rival", balls == (ballsGiven or 5), balls)
    return seen
  end
  reset(FEMALE, "Ari"); createMon(TORCHIC, 5)
  local seen = pokedex(tag, true, 15)
  F.check(tag .. ": one Moon Stone", quantity(MOON_STONE) == 1 and not flag(STONE_WAITING), quantity(MOON_STONE))
  F.check(tag .. ": with the line as it was asked", said(seen, "And take this  my girl", "Y toma hija  seguro que te es"), #seen)
  warp(LAB, 6, 5); F.face("Up"); F.press("A", 2); F.idle(20); talk()
  F.check(tag .. ": only once", quantity(MOON_STONE) == 1, quantity(MOON_STONE))

  reset(FEMALE, "ari"); createMon(TORCHIC, 5)
  fillPocket(ITEMS_POCKET, 1, F.pocketCap(ITEMS_POCKET)) -- not a Moon Stone
  pokedex(tag .. "_full", true, 15)
  F.check(tag .. "_full: with a full Bag it waits", quantity(MOON_STONE) == 0 and flag(STONE_WAITING))
  warp(LAB, 6, 5); F.face("Up"); F.press("A", 2); F.idle(20); talk()
    F.check(tag .. "_full: still waiting", quantity(MOON_STONE) == 0 and flag(STONE_WAITING))
  fillPocket(ITEMS_POCKET, 0, 0)
  F.face("Up"); F.press("A", 2); F.idle(20); talk()
  F.check(tag .. "_full: Birch gives it later", quantity(MOON_STONE) == 1 and not flag(STONE_WAITING), quantity(MOON_STONE))

  for _, other in ipairs({ { FEMALE, "Nuria" }, { MALE, "Ari" }, { MALE, "Franer" } }) do
    reset(other[1], other[2]); createMon(TORCHIC, 5)
    pokedex(tag .. "_" .. other[2] .. other[1])
    F.check(tag .. "_" .. other[2] .. other[1] .. ": gets no Moon Stone", quantity(MOON_STONE) == 0 and not flag(STONE_WAITING))
  end
end)

local function readyForCall()
  setFlag(BADGE03); setFlag(HAS_POKENAV); setFlag(GRUNTS_GONE)
end
-- One step and whatever it starts.
local function stepAndTalk(tag, dir)
  F.step(dir); F.idle(30)
  local rang = not hasControl()
  local free, seen = talk(tag)
  return rang, free, seen
end

scenario("wattson", function(tag)
  reset(FEMALE, "Ari"); createMon(MEWTWO, 80)
  setFlag(HAS_POKENAV); setFlag(GRUNTS_GONE)
  F.setFlag(0x500 + 267, false) -- TRAINER_WATTSON_1
  warp(GYM, 5, 3); F.step("Left"); F.step("Right"); F.idle(20)
  F.check(tag .. ": no call before the badge", not flag(CALLED) and hasControl())
  F.face("Up"); F.press("A", 2); F.idle(20)
  for _ = 1, 600 do if battleReady() then break end F.press("A", 2); F.idle(12) end
  F.check(tag .. ": the Gym battle starts", battleReady())
  win()
  local free, seen = talk(nil, "B", 1500)
    F.check(tag .. ": the badge scene ends without a call in the middle", free and flag(BADGE03) and not flag(CALLED), where())
  local rang, ended, call = stepAndTalk(tag, "Down")
  F.check(tag .. ": the call comes on the next step", rang and ended and flag(CALLED))
  F.check(tag .. ": from Franer, about the museum", said(call, "FRANER") and said(call, "museum", "museo"), call[1])
  for _ = 1, 3 do rang = stepAndTalk(nil, "Down") end
  F.check(tag .. ": and never again", not rang and hasControl())
end)

scenario("call", function(tag)
  reset(MALE, "Franer"); createMon(MEWTWO, 50); readyForCall()
  warp(HOUSE, 5, 7); F.step("Right"); F.idle(20)
  F.check(tag .. ": not inside another building", not flag(CALLED) and hasControl())
  warp(ROUTE1, 16, 23); F.step("Left"); F.idle(20)
  F.check(tag .. ": not in another region", not flag(CALLED) and hasControl(), where())
  setFlag(GRUNTS_GONE, false)
  warp(MAUVILLE, 22, 7); F.step("Right"); F.idle(20)
  F.check(tag .. ": not while the museum is taken", not flag(CALLED) and hasControl())
  setFlag(GRUNTS_GONE)
  local rang, ended, call = stepAndTalk(tag, "Left")
  F.check(tag .. ": an older save gets it outdoors", rang and ended and flag(CALLED), where())
  F.check(tag .. ": from Ari", said(call, "ARI  "), call[1])
  rang = stepAndTalk(nil, "Right")
  F.check(tag .. ": once", not rang)
  for _, other in ipairs({ { FEMALE, "Nuria" }, { FEMALE, "Franer" }, { MALE, "Ari" } }) do
    reset(other[1], other[2]); createMon(MEWTWO, 50); readyForCall()
    F.step("Left"); F.step("Right"); F.idle(20)
    F.check(tag .. "_" .. other[2] .. other[1] .. ": gets no call", not flag(CALLED) and hasControl())
    setFlag(CALLED)
    warp(MUSEUM, 13, 4)
    F.check(tag .. "_" .. other[2] .. other[1] .. ": and nobody waits in the museum", objectAt(13, 2) == nil)
    warp(MAUVILLE, 22, 7)
  end
end)

local COUPLES = {
  { gender = FEMALE, name = "Ari", gfx = GFX_FRANER, gift = RIOLU, neverShiny = true, speaker = "FRANER" },
  { gender = MALE, name = "Franer", gfx = GFX_ARI_COAT, gift = LATIAS, speaker = "ARI" },
}
local function isShiny(slot)
  local mon = S.gParties + slot * S.Pokemon.size
  local pid, ot = F.r32(mon), F.r32(mon + 4)
  local byChance = ((pid >> 16) ~ (pid & 0xFFFF) ~ (ot >> 16) ~ (ot & 0xFFFF)) < 512 -- SHINY_ODDS
  return byChance ~= ((F.r16(mon + 30) >> 14) & 1 == 1) -- BoxPokemon.shinyModifier
end

scenario("museum", function(tag)
  for _, c in ipairs(COUPLES) do
    local t = tag .. "_" .. c.name
    reset(c.gender, c.name); createMon(MEWTWO, 50); readyForCall()
    setFlag(NO_VISITORS, false)
    warp(MUSEUM, 13, 4)
    F.check(t .. ": nobody before the call", objectAt(13, 2) == nil)
    setFlag(CALLED)
    warp(PALLET, 12, 12); warp(MUSEUM, 13, 4)
    local o = objectAt(13, 2)
    F.check(t .. ": the rival waits by the exhibit", o ~= nil and wears(o, c.gfx))
    F.shot(t .. "_waits")
    F.check(t .. ": saved in one slot", save())
    F.check(t .. ": and in the other", save())
    client.reboot_core(); F.idle(60)
    F.check(t .. ": continued", F.boot(MUSEUM[1], true) and F.mapn() == MUSEUM[2], where())
    F.check(t .. ": still there", objectAt(13, 2) ~= nil and flag(CALLED) and not flag(DONE))
    warp(MUSEUM, 13, 3)
    F.face("Up"); F.press("A", 2); F.idle(20)
    local free, seen = talk(t)
    F.check(t .. ": the talk ends", free, where())
    F.check(t .. ": the rival is the one who talks", said(seen, c.speaker .. "  "), seen[1])
    perfectGift(t .. ": the gift at level 5 with every IV at 31 and every EV at 85", c.gift)
    local shiny = isShiny(1)
    if c.neverShiny then F.check(t .. ": it is not shiny", not shiny) else F.L("  shiny by chance: " .. tostring(shiny)) end
    F.check(t .. ": there is no battle", F.r8(S.gPartiesCount) == 2 and flag(DONE))
    F.check(t .. ": the rival leaves", objectAt(13, 2) == nil)
    F.shot(t .. "_after")
    warp(PALLET, 12, 12); warp(MUSEUM, 13, 4)
    F.check(t .. ": and does not come back", objectAt(13, 2) == nil and flag(HIDE_COMPANION))
    setFlag(HOENN_CHAMPION); warp(PALLET, 12, 12); warp(MUSEUM, 13, 4)
    F.check(t .. ": nor after the League", objectAt(13, 2) == nil)
  end
end)

scenario("musfull", function(tag)
  for _, c in ipairs(COUPLES) do
    local t = tag .. "_" .. c.name
    reset(c.gender, c.name); readyForCall(); setFlag(CALLED)
    for _ = 1, 6 do createMon(MEWTWO, 5) end
    fillBoxes(true)
    warp(MUSEUM, 13, 3); F.face("Up"); F.press("A", 2); F.idle(20)
    local free = talk(t)
    F.check(t .. ": without room the rival keeps it and stays", free and not flag(DONE) and objectAt(13, 2) ~= nil)
    F.face("Up"); F.press("A", 2); F.idle(20)
    local _, again = talk()
    F.check(t .. ": and does not repeat the whole talk", not said(again, "museum", "museo") and not said(again, "God", "Dios"), #again)
    warp(PALLET, 12, 12); warp(MUSEUM, 13, 3)
    F.check(t .. ": still there on another visit", objectAt(13, 2) ~= nil)
    F.w8(S.gPartiesCount, 5)
    for off = 0, S.Pokemon.size - 4, 4 do F.w32(S.gParties + 5 * S.Pokemon.size + off, 0) end
    F.face("Up"); F.press("A", 2); F.idle(20)
    free = talk(t .. "_named", "A") -- yes to the nickname
    perfectGift(t .. ": with a free place the gift comes, once", c.gift)
    F.check(t .. ": and after the nickname the rival leaves", free and flag(DONE) and objectAt(13, 2) == nil, where())
    fillBoxes(false)
  end
end)

local TEAMS = {
  [FEMALE] = { name = "Ari", first = { 520, 523, 526 }, gifts = { LATIOS, LATIAS },
    later = { 592, 599, 593, 524, 527, 521, 525, 528, 522, 662, 663, 661, 1799, 1800, 1801 } },
  [MALE] = { name = "Franer", first = { 529, 532, 535 }, gifts = { LATIAS, LAPRAS },
    later = { 768, 769, 600, 533, 536, 530, 534, 537, 531, 665, 666, 664, 1796, 1797, 1798 } },
}
local STARTERS = { [254] = true, [257] = true, [260] = true } -- Sceptile, Blaziken and Swampert
local function battleTeam(id)
  local bytes, emptyText = { 0x5C, 0xF4, 0 }, SCRIPT_BUF + 60
  le16(bytes, id); le32(bytes, 0); le32(bytes, emptyText); le32(bytes, 0); bytes[#bytes + 1] = 0
  le16(bytes, 0); le32(bytes, 0); le32(bytes, emptyText); le32(bytes, 0); le32(bytes, 0); le32(bytes, 0)
  bytes[#bytes + 1] = 0; bytes[#bytes + 1] = 0x02
  F.w8(emptyText, 0xFF); runScript(bytes)
  for _ = 1, 900 do if battleReady() then break end F.press("A", 2); F.idle(6) end
  if not battleReady() then return nil end
  local team = {}
  for slot = 0, 5 do -- gPartiesCount is from before the extra Pokemon joined
    local mon = decodeMon(S.gParties + (6 + slot) * S.Pokemon.size)
    if mon.species == 0 then break end
    team[slot + 1] = mon
  end
  win()
  for _ = 1, 900 do if hasControl() then break end F.press("B", 2); F.idle(6) end
  return hasControl() and team or nil
end
local function describe(team)
  local out = {}
  for i, m in ipairs(team or {}) do out[i] = m.species .. "@" .. m.level .. (m.perfect and "*" or "") end
  return table.concat(out, " ")
end
for gender = 0, 1 do
  local g = TEAMS[gender]
  scenario("teams_" .. g.name, function(tag)
    reset(gender, g.name); createMon(MEWTWO, 40); createMon(MEWTWO, 38)
    warp(MAUVILLE, 22, 7)
    for _, id in ipairs(g.first) do
      local team = battleTeam(id)
      F.check(tag .. " " .. id .. ": the first battle is still the starter alone", team ~= nil and #team == 1 and not team[1].perfect, describe(team))
    end
    for k, id in ipairs(g.later) do
      local team = battleTeam(id)
      local ok, n, first, low, high = team ~= nil and #team <= 6, 0, nil, 100, 0
      for i, m in ipairs(team or {}) do
        local isGift = m.species == g.gifts[1] or m.species == g.gifts[2]
        if isGift then n = n + 1; first = first or i end
        ok = ok and isGift == m.perfect and m.moves[1] ~= 0
        low, high = math.min(low, m.level), math.max(high, m.level)
      end
      -- The usual scaling gives the whole team levels close to the player's.
      ok = ok and n == 2 and team[first].species == g.gifts[1] and team[first + 1].species == g.gifts[2] and first + 1 < #team
        and STARTERS[team[#team].species] and low >= 34 and high <= 46 and (id >= 1796 or team[#team].level == high)
      F.check(tag .. " " .. id .. ": one of each signature Pokemon, the starter last, and nobody else perfect", ok, describe(team))
      if k == 13 then F.check(tag .. " " .. id .. ": a full team of six", team ~= nil and #team == 6, describe(team)) end
    end
    rename(gender, "Nuria")
    for _, id in ipairs({ g.later[4], g.later[13] }) do
      local team = battleTeam(id)
      local ok = team ~= nil
      for _, m in ipairs(team or {}) do ok = ok and not m.perfect and m.species ~= LATIOS and m.species ~= LATIAS and m.species ~= LAPRAS end
      F.check(tag .. " " .. id .. ": another player's rival has the usual team", ok, describe(team))
    end
  end)
end

F.run(function()
  if not F.boot(HUB) then F.check("boot", false); F.finish(); return end
  F.noWildPokemon()
  -- Every scenario starts from the same new game.
  local start = F.out .. "start.ss"
  client.savestate(start)
  local exact = false
  for _, s in ipairs(SCENARIOS) do exact = exact or s.tag == ONLY end
  for _, s in ipairs(SCENARIOS) do
    if ONLY == "" or s.tag == ONLY or not exact and s.tag:find(ONLY, 1, true) then
      F.L("-- " .. s.tag)
      client.loadstate(start); F.idle(10)
      s.fn(s.tag)
    end
  end
  F.finish()
end)
