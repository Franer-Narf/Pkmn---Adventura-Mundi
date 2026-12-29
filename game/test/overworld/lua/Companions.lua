-- The young assistants of Birch, Oak and Elm (src/companions.c, data/scripts/companions.inc), for a
-- male and a female player:
--
--   gate      nobody shows up before the Hoenn League
--   met       Dawn or Lucas come only after the meeting in Rowan's lab, and then all four do
--   lake      nobody waits at Lake Verity while Team Rocket is there
--   places    each of the 27 places: the companion stands there with its own palette, talks, the next
--             meeting is booked 1 to 3 game days ahead, a second talk changes nothing, and leaving
--             and coming back finds nobody
--   actions   meetings on many days give all three actions: chat, gift and battle. A gift that does
--             not fit waits; a lost battle heals the party and leaves the player where they were
--   sinnoh    Dawn or Lucas, written in as the partner: their battle, won and lost, and their roster
--   pallet    the Kanto arrival scene: one Luxury Ball, both leave
--   newbark   the Johto arrival scene, only for a Kanto champion: Soothe Bell and Twin Bracelet
--   nobody    without the bracelet given, three won Leagues bring no sunset
--   bracelet  the bracelet, the sunset in Littleroot or on the island, and the days on the island:
--             outdoors only without the chalet, and also inside it once it is bought
--   wedding   each of the four partners, and the personal names with the Hoenn partner and with
--             another: after their last talk as a couple they meet on the summit, a no can be thought
--             over, a yes leads to the church, where both wear their own wedding clothes, the save
--             and the house, and the talks of the married couple start
--   rounds    twelve talks as friends, fifteen with the bracelet, fifteen as a couple, twenty-four at home and
--             twelve away: none repeats before the rest, and the five steps before the sunset and before the
--             proposal keep their order and number. Also the days between meetings in each stage, and the lines
--             for rain, night and coming back
--   oldsave   a save made on a map before it had its companion gets it repaired on Continue
--
-- Setup writes story flags, vars and play time and warps; every trigger is real input.
-- `PW_COMP_ONLY=<text>` runs matching scenarios, `PW_COMP_GENDER=0|1` one player,
-- `PW_COMP_NAME=Ari` a player with that name, `PW_COMP_WEDDING=1..6` one of the weddings.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "Companions")
local ONLY, GENDER = os.getenv("PW_COMP_ONLY") or "", tonumber(os.getenv("PW_COMP_GENDER") or "")
local NAME, WEDDING = os.getenv("PW_COMP_NAME"), tonumber(os.getenv("PW_COMP_WEDDING") or "")
if emu.framelimit then emu.framelimit(1100000) end -- the longer Spanish dialogue needs more than the default

local HUB = 100
local CONTEXT_RUNNING, CONTEXT_SHUTDOWN = 0, 2
local VAR_NEXT_DAY, VAR_STATE, VAR_TALKS, VAR_ISLAND_DAY = 0x4091, 0x409B, 0x409D, 0x40A1
local VAR_EXTRA = 0x40B8 -- struct CompanionExtra
local VAR_STARTER_MON, ACTIVITY_BATTLE = 0x4023, 2
local MET_KANTO, KANTO_DONE, MET_JOHTO, JOHTO_GIFT, JOHTO_DONE, GIFT_WAITING = 0x31, 0x32, 0x33, 0x34, 0x35, 0x36
local KANTO_CHAMPION, JOHTO_CHAMPION, HOENN_CHAMPION = 0xA48, 0xA49, 0xA4A
local HIDE_ROUTE103_RIVAL, SPECIES_EEVEE = 0x2D3, 133
local SPECIES_LAPRAS, SPECIES_LATIAS, SPECIES_LATIOS = 131, 380, 381
local RIVAL_EGG_STEPS, OLD_EGG_CYCLES = 1000, 35
local HIDE_COMPANION, ISLAND_OWNED, ISLAND_CHALET = 0x2F, 0xDD8, 0xDD9
local ITEM_LUXURY_BALL, ITEM_SOOTHE_BELL, ITEM_TWIN_BRACELET = 14, 463, 894
local GIFTS = { 3, 10, 152, 71, 102, 144 } -- sGifts in src/companions.c
local TEMPLATES, TEMPLATE_SIZE = 3988, 24  -- SaveBlock1.objectEventTemplates
local CURR_WEATHER, WEATHER_RAIN = 0x210, 3 -- struct Weather
local USM_ICO_SAVE, SENTINEL = 7, 0xFFFF
-- OBJ_EVENT_GFX_* of Hoenn, Kanto and Johto, for a male and a female player.
local GFX_FRANER, GFX_ARI_COAT = 495, 513
-- Those of Dawn and Lucas come after a list that still grows, so they are found by their info.
local function gfxOf(info) for id = 0, 2000 do if F.r32(S.gObjectEventGraphicsInfoPointers + id * 4) == info then return id end end end
local GFX_DAWN, GFX_LUCAS = gfxOf(S.gObjectEventGraphicsInfo_SinnohDawn), gfxOf(S.gObjectEventGraphicsInfo_SinnohLucas)
local GFX = { [0] = { 105, 251, 456, GFX_DAWN }, { 100, 243, 447, GFX_LUCAS } }
local PLACES = {
  { "Route104", 0, 19, 18, 61 }, { "Verdanturf", 0, 14, 14, 10 }, { "Dewford", 0, 11, 15, 12 },
  { "Mossdeep", 0, 6, 22, 27 }, { "Route1", 37, 19, 16, 22 }, { "Route25", 37, 44, 58, 8, "Right" },
  { "Cinnabar", 37, 8, 14, 13 }, { "TreasureBeach", 37, 46, 11, 23 }, { "Route30", 75, 3, 26, 42 },
  { "NationalPark", 83, 4, 27, 20 }, { "Azalea", 80, 0, 30, 21 }, { "Route39", 85, 2, 18, 22 },
  { "Fallarbor", 0, 13, 4, 13 }, { "Pacifidlog", 0, 15, 4, 23, "Right" }, { "Fortree", 0, 4, 9, 8 },
  { "Lavender", 37, 4, 4, 9 }, { "Cerulean", 37, 3, 22, 9 }, { "Route12", 37, 30, 19, 49 },
  { "Ecruteak", 85, 0, 44, 30 }, { "Olivine", 87, 0, 18, 52 }, { "Cianwood", 89, 0, 18, 32 },
  { "Floaroma", 102, 6, 10, 19 }, { "LakeVerity", 103, 0, 34, 37 },
  { "Hearthome", 102, 19, 25, 13 }, { "Solaceon", 102, 20, 15, 20 },
  { "Snowpoint", 102, 38, 13, 37 }, { "Sunyshore", 102, 32, 56, 46 },
}
local PALLET, NEW_BARK = { "Pallet", 37, 0, 12, 8 }, { "NewBark", 75, 0, 10, 11 }
local LITTLEROOT, ISLAND = { "Littleroot", 0, 9, 10, 11 }, { "Island", 101, 0, 47, 63 }

local function where() local x, y = F.pos(); return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y) end
local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) == CONTEXT_SHUTDOWN
end
local function varAt(id) return F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2 end
local function var(id) return F.r16(varAt(id)) end
local function setVar(id, v) F.w16(varAt(id), v) end
local function flag(id) return (F.r8(F.sb1() + S.SaveBlock1.flags + id // 8) >> (id % 8)) & 1 == 1 end
local function setFlag(id, on)
  local at = F.sb1() + S.SaveBlock1.flags + id // 8
  F.w8(at, on == false and F.r8(at) & ~(1 << id % 8) or F.r8(at) | (1 << id % 8))
end
local function today() return (F.r16(F.sb2() + 14) * 2 + F.r8(F.sb2() + 16) // 30) + 1 end
local function setDay(day) F.setLocalTime(12, 0, day) end
local function state()
  local v, high = var(VAR_STATE), var(VAR_EXTRA)
  return { partner = v & 3 | (high & 1) << 2, companion = (v >> 2) & 3 | (high >> 1 & 1) << 2, place = (v >> 4) & 15 | (high >> 2 & 1) << 4, special = (v >> 8) & 7, together = (v >> 14) & 1 }
end

local SCRIPT_BUF = S.gStringVar4 + 960
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, CONTEXT_RUNNING)
end
local function le16(t, v) t[#t + 1] = v & 0xFF; t[#t + 1] = (v >> 8) & 0xFF end
local function le32(t, v) le16(t, v & 0xFFFF); le16(t, (v >> 16) & 0xFFFF) end
local function createMon(species, level)
  local b = { 0x23 }; le32(b, S.ScrCmd_createmon | 1)
  b[#b + 1] = 0; b[#b + 1] = 6
  le16(b, species); le16(b, level)
  le32(b, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for _, m in ipairs({ 150, 0, 0, 0 }) do le16(b, m) end
  b[#b + 1] = 0x02
  runScript(b); F.idle(30)
end
-- 40 presses do not reach the end of the longest talks.
local function free(n)
  for _ = 1, n or 80 do
    if hasControl() then return true end
    F.press("B", 2); F.idle(12)
  end
  return hasControl()
end
-- `auto` = a scene is expected on arrival, so control does not come back by itself.
local function warp(p, x, y, auto)
  free()
  runScript({ 0x39, p[2], p[3], 0xFF, x & 0xFF, x >> 8, y & 0xFF, y >> 8, 0x27, 0x02 })
  F.idle(40)
  for _ = 1, 600 do
    F.idle(4)
    local px, py = F.pos()
    if F.ow() and F.grp() == p[2] and F.mapn() == p[3] and px == x and py == y and (auto or hasControl()) then F.idle(20); return true end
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
local function quantity(id)
  local n, key = 0, F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  for p = 0, 4 do
    local bag, cap = F.r32(S.gBagPockets + p * S.BagPocket.stride), F.pocketCap(p)
    for s = 0, cap - 1 do if F.r16(bag + s * 4) == id then n = n + (F.r16(bag + s * 4 + 2) ~ key) end end
  end
  return n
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
  return F.r16(S.gSaveAttemptStatus) == 1 and free()
end
local function player() return F.r8(F.sb2() + 8) end
local function isCompanion(o, who) return o and F.r16(o + S.ObjectEvent.graphicsId) == GFX[player()][who] end
-- A girl named Ari meets Franer and a boy named Franer meets Ari, with their own looks. The object keeps its own
-- graphics ID.
local function shownGfx(who)
  local name = (NAME or ""):lower()
  if who == 1 and player() == 1 and name == "ari" then return GFX_FRANER end
  if who == 1 and player() == 0 and name == "franer" then return GFX_ARI_COAT end
  return GFX[player()][who]
end
local function paletteUse(o)
  local sprite = S.gSprites + F.r8(o + 0x23) * S.Sprite.stride
  local slot = F.r8(sprite + 5) >> 4
  local used = 0
  for i = 0, 15 do if F.r16(S.sSpritePaletteTags + i * 2) ~= 0xFFFF then used = used + 1 end end
  return slot, F.r16(S.sSpritePaletteTags + slot * 2), used
end

local function battleStarted()
  if F.cb2() ~= (S.BattleMainCB2 & ~1) then return false end
  for _, action in ipairs(S.ActionInputFunctions) do
    if F.r32(S.gBattlerControllerFuncs) & ~1 == action & ~1 then return true end
  end
end
-- Beside the companion of a place: below, or on the left where water is below.
local function visit(p)
  local ok = p[6] and warp(p, p[4] - 1, p[5]) or not p[6] and warp(p, p[4], p[5] + 1)
  if ok then F.face(p[6] or "Up") end
  return ok
end
-- Answers with `key` (A = yes, B = no) until the field is back. `onBattle` runs once, when the battle
-- waits for a move. Returns what it saw.
local function play(tag, key, lose, onBattle)
  local seen = { battle = false }
  F.press("A", 2)
  F.idle(8)
  for i = 1, 4000 do
    if i % 40 == 0 and F.reportCrash(tag) then seen.crash = true; break end
    if hasControl() then break end
    if not F.ow() then
      -- A win is written in; a loss is played: Splash at 1 HP.
      if not seen.battle and battleStarted() then
        if onBattle then onBattle() end
        if not lose then F.w8(S.gBattleOutcome, 1) end
        seen.battle = true; F.shot(tag .. "_battle")
      end
    end
    F.press(key or "A", 2); F.idle(6)
  end
  seen.back = hasControl()
  F.idle(10)
  return seen
end
-- The name that turns src/rival_variant.c on, as the game writes it.
local function setName(name)
  for i = 1, 8 do
    local c = name:byte(i)
    F.w8(F.sb2() + S.SaveBlock2.playerName + i - 1, c and (c >= 97 and 0xD5 + c - 97 or 0xBB + c - 65) or 0xFF)
  end
end
local function reset(gender)
  free()
  F.w8(F.sb2() + 8, gender)
  if NAME then setName(NAME) end
  for _, v in ipairs({ VAR_NEXT_DAY, VAR_STATE, VAR_TALKS, VAR_ISLAND_DAY, VAR_EXTRA }) do setVar(v, 0) end
  for id = 0x31, 0x36 do setFlag(id, false) end
  for _, id in ipairs({ HOENN_CHAMPION, KANTO_CHAMPION }) do setFlag(id) end
  setFlag(JOHTO_CHAMPION, false)
  runScript({ 0x2A, 0x37, 0x6B, 0x02 }); F.idle(10) -- clearflag FLAG_SINNOH_MET_ASSISTANTS
  setDay(50)
  if quantity(ITEM_TWIN_BRACELET) > 0 then
    runScript({ 0x45, ITEM_TWIN_BRACELET & 0xFF, ITEM_TWIN_BRACELET >> 8, 1, 0, 0x02 }); F.idle(10) -- removeitem
  end
end

-- The flags of Sinnoh live outside SaveBlock1.flags, so the game itself writes this one.
local MET_SINNOH = 0x6780 + 0x3B7
local function meetSinnoh(on) runScript({ on == false and 0x2A or 0x29, MET_SINNOH & 0xFF, MET_SINNOH >> 8, 0x02 }); F.idle(10) end

local SCENARIOS = {}
local function scenario(tag, fn) SCENARIOS[#SCENARIOS + 1] = { tag = tag, fn = fn } end

scenario("gate", function(tag, gender)
  setFlag(HOENN_CHAMPION, false)
  local p = PLACES[1]
  visit(p)
  F.check(tag .. ": nobody before the League", not objectAt(p[4], p[5]))
  F.check(tag .. ": no meeting is booked", var(VAR_NEXT_DAY) == 0)
  setFlag(HOENN_CHAMPION)
  warp(LITTLEROOT, 10, 13)
  F.check(tag .. ": the first meeting is booked two days after the League", var(VAR_NEXT_DAY) == today() + 2, var(VAR_NEXT_DAY))
  visit(p)
  F.check(tag .. ": nobody until then", not objectAt(p[4], p[5]))
end)

-- Dawn and Lucas join the meetings once the player has been to Rowan's lab, and not before.
scenario("met", function(tag, gender)
  setFlag(MET_KANTO); setFlag(MET_JOHTO)
  local function sweep()
    local seen = {}
    for d = 1, 24 do
      local p = PLACES[1 + d % 2]
      setVar(VAR_NEXT_DAY, d); visit(p)
      local o = objectAt(p[4], p[5])
      for who = 1, 4 do if isCompanion(o, who) then seen[who] = seen[who] or { d, p } end end
    end
    return seen
  end
  local before = sweep()
  F.check(tag .. ": the other three come before the meeting", before[1] and before[2] and before[3])
  F.check(tag .. ": the one from Sinnoh does not", not before[4])
  meetSinnoh()
  local after = sweep()
  F.check(tag .. ": all four come after it", after[1] and after[2] and after[3] and after[4])
  if after[4] then
    setVar(VAR_NEXT_DAY, after[4][1]); visit(after[4][2])
    F.shot(tag)
    F.check(tag .. ": their first talk ends", play(tag, "B").back, where())
    F.check(tag .. ": and is recorded", state().companion == 4 and state().partner == 0, state().companion)
  end
end)

-- The Sinnoh story takes the lake for itself while Team Rocket is there: nobody, not even with a gift waiting.
scenario("lake", function(tag, gender)
  local p, index
  for i, q in ipairs(PLACES) do if q[1] == "LakeVerity" then p, index = q, i end end
  local function story(value, done)
    runScript({ 0x16, 0x80, 0xA1, value, 0, done and 0x29 or 0x2A, 0x4B, 0x6B, 0x02 }); F.idle(10) -- VAR_SINNOH_STORY, FLAG_SINNOH_LAKE_VERITY_DONE
  end
  local function there() setVar(VAR_NEXT_DAY, 20); visit(p); return objectAt(p[4], p[5]) ~= nil end
  story(30)
  F.check(tag .. ": someone comes before the occupation", there())
  story(31)
  F.check(tag .. ": nobody during it", not there())
  F.shot(tag)
  setVar(VAR_STATE, (index & 15) << 4 | 1 << 2); setVar(VAR_EXTRA, (index >> 4) << 2); setFlag(GIFT_WAITING)
  F.check(tag .. ": not even with a gift", not there())
  story(31, true)
  F.check(tag .. ": the gift is there afterward", there())
  setFlag(GIFT_WAITING, false); setVar(VAR_STATE, 0); setVar(VAR_EXTRA, 0)
  F.check(tag .. ": and so are the meetings", there())
  story(0)
end)

scenario("places", function(tag, gender)
  setFlag(MET_KANTO); setFlag(MET_JOHTO); meetSinnoh()
  for i, p in ipairs(PLACES) do
    local t = tag .. "_" .. p[1]
    setVar(VAR_NEXT_DAY, 20 + i)
    if F.check(t .. ": arrive", visit(p), where()) then
      local o = objectAt(p[4], p[5])
      local who = o and ((isCompanion(o, 1) and 1) or (isCompanion(o, 2) and 2) or (isCompanion(o, 3) and 3) or (isCompanion(o, 4) and 4))
      F.shot(t)
      if F.check(t .. ": a companion is there", who, o and F.r16(o + S.ObjectEvent.graphicsId)) then
        local slot, ptag, used = paletteUse(o)
        F.check(t .. ": its own palette", ptag == F.r16(F.r32(S.gObjectEventGraphicsInfoPointers + shownGfx(who) * 4) + 2), string.format("slot %d tag %04X, %d of 16 in use", slot, ptag, used))
        F.L(string.format("  %s: palettes in use %d/16", t, used))
        F.check(t .. ": the talk ends", play(t, "B").back, where())
        local s, days = state(), var(VAR_NEXT_DAY) - today()
        F.check(t .. ": the meeting is recorded", s.companion == who and s.place == i, string.format("%d at %d", s.companion, s.place))
        F.check(t .. ": the next one is 1 to 3 days away", days >= 1 and days <= 3, days)
        local talks, st, nextDay = var(VAR_TALKS), var(VAR_STATE), var(VAR_NEXT_DAY)
        F.check(t .. ": the second talk ends", play(t, "B").back, where())
        F.check(t .. ": the second talk changes nothing", talks == var(VAR_TALKS) and st == var(VAR_STATE) and nextDay == var(VAR_NEXT_DAY))
        visit(p)
        F.check(t .. ": gone after leaving", not objectAt(p[4], p[5]))
      end
    end
  end
end)

scenario("actions", function(tag, gender)
  local seen, days, lost = {}, {}, false
  if F.r8(S.gPartiesCount) == 0 then createMon(150, 60) end
  setVar(VAR_STARTER_MON, gender) -- Treecko or Torchic
  for i = 1, 40 do
    local p = PLACES[1 + i % 2]
    setVar(VAR_NEXT_DAY, i); setVar(VAR_TALKS, 0)
    visit(p)
    F.w16(S.gParties + 0x56, 1)
    local x, y = F.pos()
    local gifts = {}
    for _, id in ipairs(GIFTS) do gifts[id] = quantity(id) end
    local r = play(tag .. "_" .. i, "A", seen.won)
    local got = 0
    for _, id in ipairs(GIFTS) do got = got + quantity(id) - gifts[id] end
    local what = r.battle and (seen.won and "lost" or "won") or got > 0 and "gift" or "chat"
    if not seen[what] then
      local hp, max = F.r16(S.gParties + 0x56), F.r16(S.gParties + 0x58)
      local nx, ny = F.pos()
      F.check(tag .. ": " .. what .. " ends in place", r.back and nx == x and ny == y and F.grp() == p[2] and F.mapn() == p[3], where())
      if what == "lost" then F.check(tag .. ": the party is healed after losing", F.outcome() == 2 and hp == max, string.format("outcome %d, %d/%d", F.outcome(), hp, max)) end
    end
    seen[what] = true
    days[var(VAR_NEXT_DAY) - today()] = true
    if seen.gift and seen.won and seen.lost and seen.chat and i >= 12 then break end
  end
  F.check(tag .. ": chat, gift and battle all happen", seen.chat and seen.gift and seen.won and seen.lost)
  local n = 0; for d in pairs(days) do n = n + 1; F.check(tag .. ": booked within 1 to 3 days", d >= 1 and d <= 3, d) end
  F.check(tag .. ": the wait changes", n >= 3, n)

  -- A gift that did not fit: whoever has it stays there until it is taken.
  local p = PLACES[2]
  setVar(VAR_NEXT_DAY, today() + 5)
  setVar(VAR_STATE, (var(VAR_STATE) & ~(0xF0 | 0xC)) | (2 << 4) | (1 << 2))
  setFlag(GIFT_WAITING)
  visit(p)
  F.check(tag .. ": the waiting gift keeps its companion", isCompanion(objectAt(p[4], p[5]), 1))
  F.face("Up")
  F.check(tag .. ": the gift is taken", play(tag .. "_waiting").back and not flag(GIFT_WAITING))
  visit(p)
  F.check(tag .. ": then they leave", not objectAt(p[4], p[5]))
end)

scenario("pallet", function(tag, gender)
  local balls = quantity(ITEM_LUXURY_BALL)
  warp(PALLET, 12, 12)
  F.check(tag .. ": both wait elsewhere on the map", isCompanion(objectAt(11, 10), 2) and isCompanion(objectAt(12, 10), 1))
  F.idle(60); free() -- the first visit opens with its narration
  F.check(tag .. ": no scene away from the arrival tile", hasControl() and not flag(MET_KANTO), string.format("control %s, lock %d, script %d, met %s", tostring(hasControl()), F.r8(S.sLockFieldControls), F.r8(S.sGlobalScriptContextStatus), tostring(flag(MET_KANTO))))
  warp(PALLET, 12, 8, true)
  for _ = 1, 60 do if flag(MET_KANTO) then break end F.press("A", 2); F.idle(10) end
  F.idle(60); F.shot(tag)
  local o = objectAt(12, 9)
  if o then local slot, ptag, used = paletteUse(o); F.L(string.format("  %s: palettes in use %d/16", tag, used)) end
  F.check(tag .. ": the scene ends", play(tag).back, where())
  F.check(tag .. ": one Luxury Ball", quantity(ITEM_LUXURY_BALL) == balls + 1)
  F.check(tag .. ": both leave", flag(KANTO_DONE) and not objectAt(12, 9) and not objectAt(11, 9))
  F.shot(tag .. "_after")
  warp(PALLET, 12, 8)
  F.check(tag .. ": they do not come back", hasControl() and not objectAt(12, 10) and not objectAt(11, 10))
end)

scenario("newbark", function(tag, gender)
  setFlag(KANTO_CHAMPION, false)
  warp(NEW_BARK, 10, 11, true)
  F.idle(60); free() -- the first visit opens with its narration
  F.check(tag .. ": nobody before the Kanto League", not objectAt(10, 13) and hasControl())
  setFlag(KANTO_CHAMPION)
  local bells, rings = quantity(ITEM_SOOTHE_BELL), quantity(ITEM_TWIN_BRACELET)
  warp(NEW_BARK, 10, 11, true)
  for _ = 1, 60 do if flag(MET_JOHTO) then break end F.press("A", 2); F.idle(10) end
  F.idle(60); F.shot(tag)
  F.check(tag .. ": the scene ends", play(tag).back, where())
  F.check(tag .. ": the Soothe Bell and the bracelet", quantity(ITEM_SOOTHE_BELL) == bells + 1 and quantity(ITEM_TWIN_BRACELET) == rings + 1)
  F.check(tag .. ": they leave", flag(JOHTO_DONE) and not objectAt(10, 12))
  warp(NEW_BARK, 10, 11)
  F.check(tag .. ": they do not come back", hasControl() and not objectAt(10, 13))
end)

scenario("nobody", function(tag, gender)
  for _, id in ipairs({ MET_KANTO, MET_JOHTO, KANTO_DONE, JOHTO_DONE, JOHTO_CHAMPION }) do setFlag(id) end
  setVar(VAR_NEXT_DAY, 1)
  warp(LITTLEROOT, 10, 13)
  F.check(tag .. ": no sunset in Littleroot", not objectAt(10, 11))
  for d = 1, 4 do
    setDay(60 + d)
    warp(ISLAND, 47, 64)
    F.check(tag .. ": no visit on the island", not objectAt(47, 63) and not objectAt(55, 47) and not objectAt(46, 35))
  end
end)

-- sIslandSpots in src/companions.c: map number in group 101, local id of its companion, position; and where
-- to talk to them from, when it is not the south.
local SPOTS = { { 0, 5, 47, 63 }, { 0, 5, 55, 47 }, { 0, 5, 46, 35 }, { 1, 1, 4, 2, 5, 2, "Left" }, { 1, 1, 16, 4 }, { 2, 1, 16, 4 },
  { 0, 5, 56, 64 }, { 0, 5, 47, 8 }, { 3, 1, 21, 11 }, { 1, 1, 6, 8 }, { 1, 1, 13, 7 }, { 2, 1, 8, 3 } }
local MARRIED_SPOTS = { 8, 9, 11, 12 } -- the summit, the garden, the couch and the bedroom
local function approach(spot) -- from the south, or from where the furniture lets
  warp({ "Spot", 101, spot[1] }, spot[5] or spot[3], spot[6] or spot[4] + 1)
  F.face(spot[7] or "Up")
end
local ISLAND_ROOMS = { ISLAND, { "Chalet1F", 101, 1, 10, 9 }, { "Chalet2F", 101, 2, 8, 8 }, { "Garden", 101, 3, 14, 5 } }
-- The spots where the partner is today, from the companion's flag and template in each of the maps.
local function islandSpots()
  local found = {}
  for _, room in ipairs(ISLAND_ROOMS) do
    warp(room, room[4], room[3] == 0 and 65 or room[5])
    for s, q in ipairs(SPOTS) do
      local template = F.sb1() + TEMPLATES + (q[2] - 1) * TEMPLATE_SIZE
      if q[1] == room[3] and not flag(HIDE_COMPANION) and F.r8(template) == q[2]
        and F.r16(template + 4) == q[3] and F.r16(template + 6) == q[4] then found[#found + 1] = s end
    end
  end
  return found
end
scenario("bracelet", function(tag, gender)
  for _, id in ipairs({ MET_KANTO, MET_JOHTO, KANTO_DONE, JOHTO_DONE }) do setFlag(id) end
  for who = 1, 4 do
    local t = tag .. who
    if who == 4 then meetSinnoh() end
    for _, v in ipairs({ VAR_NEXT_DAY, VAR_STATE, VAR_TALKS, VAR_ISLAND_DAY, VAR_EXTRA }) do setVar(v, 0) end
    setFlag(JOHTO_CHAMPION, false); setFlag(GIFT_WAITING, false)
    if quantity(ITEM_TWIN_BRACELET) == 0 then
      runScript({ 0x44, ITEM_TWIN_BRACELET & 0xFF, ITEM_TWIN_BRACELET >> 8, 1, 0, 0x02 }); F.idle(10)
    end
    -- Look for a day when this companion is the one.
    local p, n, o = nil, 0, nil
    repeat
      n = n + 1; p = PLACES[1 + n % 2]
      setVar(VAR_NEXT_DAY, n)
      visit(p)
      o = objectAt(p[4], p[5])
    until isCompanion(o, who) or n > 30
    if F.check(t .. ": meets them", n <= 30) then
      F.face("Up")
      play(t .. "_no", "B")
      F.check(t .. ": saying no keeps the bracelet", state().partner == 0 and quantity(ITEM_TWIN_BRACELET) == 1)
      setVar(VAR_NEXT_DAY, n); setVar(VAR_STATE, 0)
      visit(p)
      F.check(t .. ": the bracelet talk ends", play(t .. "_yes").back, where())
      F.check(t .. ": the bracelet is theirs", state().partner == who and quantity(ITEM_TWIN_BRACELET) == 0)
      setFlag(JOHTO_CHAMPION)
      warp(LITTLEROOT, 10, 13)
      F.check(t .. ": no sunset before three talks", not objectAt(10, 11))
      local partnerDays = 0
      for k = 1, 12 do
        setFlag(JOHTO_CHAMPION, false)
        p = PLACES[1 + k % 2]
        setVar(VAR_NEXT_DAY, 30 + k)
        visit(p)
        if isCompanion(objectAt(p[4], p[5]), who) then partnerDays = partnerDays + 1 end
        play(t .. "_talk" .. k, "B")
      end
      F.L(string.format("  %s: %d of 12 meetings were with them", t, partnerDays))
      F.check(t .. ": most meetings are with them", partnerDays >= 5 and partnerDays <= 11, partnerDays)
      F.check(t .. ": the five special talks were used up in order", state().special == math.min(5, partnerDays), state().special)
      setFlag(JOHTO_CHAMPION)
      local spot = who == 2 and ISLAND or LITTLEROOT
      warp(who == 2 and LITTLEROOT or ISLAND, who == 2 and 10 or 47, who == 2 and 13 or 64)
      F.check(t .. ": also waits at the other place", isCompanion(objectAt(who == 2 and 10 or 47, who == 2 and 11 or 63), who))
      warp(spot, spot[4], spot[5] + 1); F.face("Up")
      F.check(t .. ": waits for the sunset", isCompanion(objectAt(spot[4], spot[5]), who))
      play(t .. "_later", "B")
      F.check(t .. ": the sunset can wait", state().together == 0 and isCompanion(objectAt(spot[4], spot[5]), who))
      F.press("A", 2)
      local shots = 0
      for i = 1, 3000 do
        if hasControl() then break end
        F.press("A", 2); F.idle(6)
        if F.r8(S.sSunset) == 1 and (shots == 0 or i % 16 == 0) and shots < 6 then shots = shots + 1; F.shot(t .. "_sunset" .. shots) end
      end
      F.check(t .. ": the sunset ends and they are a couple", hasControl() and state().together == 1 and F.r8(S.sSunset) == 0, where())
      F.idle(200)
      F.shot(t .. "_after")
      F.check(t .. ": they go home", not objectAt(spot[4], spot[5]))
      warp(LITTLEROOT, 10, 13)
      F.check(t .. ": the sunset happens once", not objectAt(10, 11))
      local visits, places, single = 0, {}, true
      local function islandDay(d)
        setDay(80 + d); setVar(VAR_NEXT_DAY, 200)
        local found = islandSpots()
        single = single and #found <= 1
        local s = found[1]
        if not s then return end
        visits = visits + 1
        if places[s] then return end
        places[s] = true
        local q = SPOTS[s]
        approach(q)
        F.check(t .. ": stands at spot " .. s, isCompanion(objectAt(q[3], q[4]), who))
        F.shot(t .. "_island" .. s)
        -- They leave for the summit after their fifth talk; the wedding scenario covers that.
        setVar(VAR_STATE, var(VAR_STATE) & ~(7 << 11))
        F.check(t .. ": a talk at spot " .. s .. " ends", play(t .. "_isla" .. s, "B").back and var(VAR_ISLAND_DAY) == today(), where())
        F.check(t .. ": the island does not book the meetings", var(VAR_NEXT_DAY) == 200)
      end
      setFlag(ISLAND_OWNED); setFlag(ISLAND_CHALET, false)
      for d = 1, 15 do islandDay(d) end
      F.L(string.format("  %s: on the island %d of 15 days", t, visits))
      F.check(t .. ": on the island on most days, not all", visits >= 7 and visits <= 14, visits)
      F.check(t .. ": in the four spots outdoors", places[1] and places[2] and places[3] and places[7])
      F.check(t .. ": not in the house before it is bought", not (places[4] or places[5] or places[6] or places[10]))
      setFlag(ISLAND_CHALET)
      local days = 0
      while days < 60 and not (places[4] and places[5] and places[6] and places[10]) do days = days + 1; islandDay(15 + days) end
      F.L(string.format("  %s: seen in every room of the house after %d days", t, days))
      F.check(t .. ": in the four spots of the house", places[4] and places[5] and places[6] and places[10], days)
      for _, s in ipairs(MARRIED_SPOTS) do F.check(t .. ": not at spot " .. s .. " before the wedding", not places[s]) end
      F.check(t .. ": never in two spots on the same day", single)
      setFlag(ISLAND_OWNED, false); setFlag(ISLAND_CHALET, false)
    end
  end
end)

-- Which side of gRivalFranerTexts or gRivalAriTexts the message box shows: 1 the usual line, 2 the variant's.
-- Compared with the ROM's own bytes, so read past the Spanish build's English view, which is byte reads only.
local function own8(a) local w = F.r16(a & ~1); return a & 1 == 1 and w >> 8 or w & 0xFF end
local function sideShown(texts)
  local function shows(text)
    local n, at = 0, S.gStringVar4
    for i = 0, 60 do
      local c = F.r8(text + i)
      if c == 0xFF then break end
      if c == 0xFD then
        if F.r8(text + i + 1) ~= 1 then break end -- only {PLAYER} is followed
        for k = 0, 7 do
          local own = F.r8(F.sb2() + S.SaveBlock2.playerName + k)
          if own == 0xFF then break end
          if own8(at) ~= own then return false end
          at = at + 1
        end
        text = text + 1
      elseif own8(at) ~= c then return false
      else at, n = at + 1, n + 1 end
    end
    return n >= 8
  end
  for i = 0, 400 do
    local pair = texts + i * 8
    if F.r32(pair) == 0 then return nil end
    for side = 1, 2 do if shows(F.r32(pair + (side - 1) * 4)) then return side end end
  end
end
-- Whether the battle's message has that name, in capitals.
local function bytes(name) local b = {}; for i = 1, #name do b[i] = 0xBB + name:byte(i) - 65 end; return b end
local function lineHas(name)
  local b = bytes(name)
  for i = 0, 120 do
    local all = true
    for k, c in ipairs(b) do if own8(S.gDisplayedStringBattle + i + k - 1) ~= c then all = false; break end end
    if all then return true end
  end
  return false
end

local function decodeMon(mon)
  local personality = F.r32(mon)
  local key = personality ~ F.r32(mon + 4)
  local function word(sub, at) return F.r32(mon + 32 + F.r8(S.sSubstructOffsets + sub * 24 + personality % 24) * 12 + at) ~ key end
  local ev, iv = { word(2, 0), word(2, 4) }, word(3, 4)
  local out = { species = word(0, 0) & 0x7FF, count = (word(0, 8) >> 8) & 255, isEgg = (iv >> 30) & 1 == 1, nature = personality % 25, iv = {}, ev = {} }
  for i = 0, 5 do
    out.iv[i + 1] = (iv >> (i * 5)) & 31
    out.ev[i + 1] = (ev[1 + i // 4] >> (i % 4 * 8)) & 255
  end
  out.moves = {}
  for i = 0, 3 do out.moves[i + 1] = (word(1, i // 2 * 4) >> (i % 2 * 16)) & 0x7FF end
  out.iv, out.ev = table.concat(out.iv, ","), table.concat(out.ev, ",")
  return out
end

scenario("variant", function(tag, gender)
  setFlag(MET_KANTO); setFlag(MET_JOHTO)
  if F.r8(S.gPartiesCount) == 0 then createMon(150, 60) end
  setVar(VAR_STARTER_MON, 0)
  local usual = {}
  for i = 0, 7 do usual[i] = F.r8(F.sb2() + S.SaveBlock2.playerName + i) end
  local looks = { [100] = GFX_FRANER } -- Brendan's normal graphics
  local texts, newName, names = S.gRivalFranerTexts, "FRANER", { "BRENDAN", "BRUNO" }
  local cases = { { "Ari", true }, { "ARI", true }, { "ari", true }, { "Aria", false }, { "Ar", false }, { "Franer", false } }
  if gender == 0 then
    looks, texts, newName, names = { [105] = GFX_ARI_COAT }, S.gRivalAriTexts, "ARI", { "MAY", "AURA" }
    cases = { { "Franer", true }, { "FRANER", true }, { "franer", true }, { "Franerx", false }, { "Frane", false }, { "Ari", false } }
  end
  for _, c in ipairs(cases) do
    local t, active = tag .. "_" .. c[1], c[2]
    setName(c[1])
    for who = 1, 3, 2 do
      local p, o, n = nil, nil, 0
      repeat
        n = n + 1; p = PLACES[1 + n % 2]
        setVar(VAR_NEXT_DAY, n); setVar(VAR_STATE, 0)
        visit(p); o = objectAt(p[4], p[5])
      until isCompanion(o, who) or n > 30
      if F.check(t .. who .. ": meets them", n <= 30) then
        local gfx = GFX[gender][who]
        local info = F.r32(S.gObjectEventGraphicsInfoPointers + (active and looks[gfx] or gfx) * 4)
        local _, ptag = paletteUse(o)
        F.check(t .. who .. ": the right look", ptag == F.r16(info + 2), string.format("%04X", ptag))
        F.press("A", 2); F.idle(90); F.shot(t .. who)
        local side = sideShown(texts)
        if who == 1 then F.w8(S.sActivity, ACTIVITY_BATTLE) end -- today's meeting ends in a battle
        if who == 1 then F.check(t .. who .. ": the right words", side == (active and 2 or 1), side)
        else F.check(t .. who .. ": the usual words", side == nil, side) end
        local named, ended, fought = nil, false, false
        for i = 0, 119 do F.w8(S.gDisplayedStringBattle + i, 0xFF) end -- not the name of the battle before
        for _ = 1, 1500 do
          if hasControl() then ended = true; break end
          if not F.ow() and named == nil and who == 1 then
            if lineHas(newName) then named = newName elseif lineHas(names[1]) or lineHas(names[2]) then named = "usual" end
            if named then F.idle(20); F.shot(t .. "_battle") end
          end
          if battleStarted() then
            if not fought and who == 1 then
              local first = S.gParties + 6 * S.Pokemon.size -- the first opponent's party
              -- Franer brings Latios and Latias, and Ari brings Latias and Lapras, before the starter.
              local size, team = F.r8(S.gPartiesCount + 1), {}
              for k = 1, size do team[k] = decodeMon(first + (k - 1) * S.Pokemon.size).species end
              local pair = gender == 1 and { SPECIES_LATIOS, SPECIES_LATIAS } or { SPECIES_LATIAS, SPECIES_LAPRAS }
              local own = team[size - 2] == pair[1] and team[size - 1] == pair[2]
              F.check(t .. ": the signature Pokemon only come with the personal rival", size == (active and 6 or 5) and own == active,
                table.concat(team, ","))
            end
            fought = true; F.w8(S.gBattleOutcome, 1)
          end
          F.press("A", 2); F.idle(6)
        end
        F.check(t .. who .. ": the meeting ends", ended, where())
        if who == 1 then
          F.check(t .. ": there is a battle", fought)
          F.check(t .. ": the right name in battle", named == (active and newName or "usual"), named)
        end
      end
    end
  end
  for i = 0, 7 do F.w8(F.sb2() + S.SaveBlock2.playerName + i, usual[i]) end
end)

-- The state says that Dawn or Lucas is the partner. Their battle and roster.
scenario("sinnoh", function(tag, gender)
  local gfx = gender == 0 and GFX_DAWN or GFX_LUCAS
  local roster = gender == 0 and { 428, 417, 407, 426, 395 } or { 398, 405, 419, 437, 389 }
  if F.r8(S.gPartiesCount) == 0 then createMon(150, 60) end
  for _, lose in ipairs({ false, true }) do
    local t, p, o, n = tag .. (lose and "_lost" or "_won"), nil, nil, 0
    repeat
      n = n + 1; p = PLACES[1 + n % 2]
      setVar(VAR_NEXT_DAY, n); setVar(VAR_TALKS, 0); setVar(VAR_STATE, 1 << 14); setVar(VAR_EXTRA, 1)
      visit(p); o = objectAt(p[4], p[5])
    until o and F.r16(o + S.ObjectEvent.graphicsId) == gfx or n > 30
    if F.check(t .. ": meets them", n <= 30) then
      F.w16(S.gParties + 0x56, 1)
      local x, y = F.pos()
      F.press("A", 2); F.idle(90)
      F.w8(S.sActivity, ACTIVITY_BATTLE)
      local team = {}
      local r = play(t, "A", lose, function()
        for k = 1, F.r8(S.gPartiesCount + 1) do team[k] = decodeMon(S.gParties + (5 + k) * S.Pokemon.size).species end
      end)
      F.check(t .. ": there is a battle", r.battle)
      F.check(t .. ": their own roster", table.concat(team, ",") == table.concat(roster, ","), table.concat(team, ","))
      local nx, ny = F.pos()
      F.check(t .. ": it ends in place", r.back and nx == x and ny == y, where())
      if lose then
        F.check(t .. ": the party is healed after losing", F.outcome() == 2 and F.r16(S.gParties + 0x56) == F.r16(S.gParties + 0x58), F.outcome())
      end
    end
  end
end)

-- struct CompanionTalks: proposalReady and married, and the state's togetherTalk.
local function vows() local v = var(VAR_TALKS); return { ready = (v >> 14) & 1, married = (v >> 15) & 1, goodbye = (v >> 9) & 3 | (var(VAR_STATE) >> 15) << 2 } end
-- Once married, specialTalks and proposalReady count the talks away from home.
local function awayNumber() return ((var(VAR_STATE) >> 8) & 7 | vows().ready << 3) % 12 end
local SCRIPT_DATA = 100 -- ScriptContext.data, whose first word is the line on screen
local SUMMIT, CHURCH, HOME = { 47, 8 }, 6, { 15, 4 }
local OBJECT_INVISIBLE = 1 << 5 -- second byte of the object's flags
local VAR_PLAYER_PALETTE = 0x40FC
-- OBJ_EVENT_GFX_WEDDING_* of the personal couple, and of the companions as in GFX.
local WEDDING_ARI, WEDDING_FRANER, WEDDING_GFX = 522, 523, { [0] = { 526, 527, 528, gfxOf(S.gObjectEventGraphicsInfo_WeddingDawn) }, { 529, 530, 531, gfxOf(S.gObjectEventGraphicsInfo_WeddingLucas) } }
local LOOKS = { 18, 6, 12 } -- PLAYER_APPEARANCE_HOENN, KANTO and JOHTO
local LOOK_PERSONAL = 24
local function graphicsOf(o) return F.r16(o + S.ObjectEvent.graphicsId) end
local BRIDE, GROOM = { 6, 12 }, { 8, 12 }
local function wedding(tag, gender, name, who, look)
  local t = tag .. "_" .. name .. who
  local usual, usualLook = {}, var(VAR_PLAYER_PALETTE)
  for i = 0, 7 do usual[i] = F.r8(F.sb2() + S.SaveBlock2.playerName + i) end
  for _, id in ipairs({ MET_KANTO, MET_JOHTO, KANTO_DONE, JOHTO_DONE, JOHTO_CHAMPION, ISLAND_OWNED }) do setFlag(id) end
  -- A couple with one talk left.
  local function couple(name, chalet)
    setName(name); setFlag(ISLAND_CHALET, chalet); setFlag(GIFT_WAITING, false)
    setVar(VAR_PLAYER_PALETTE, look)
    setVar(VAR_STATE, who & 3 | (who & 3) << 2 | 5 << 8 | 4 << 11 | 1 << 14); setVar(VAR_TALKS, 0); setVar(VAR_EXTRA, who == 4 and 3 or 0); setVar(VAR_ISLAND_DAY, 0)
    setDay(50)
  end
  -- Meets them somewhere in the world, with or without the last talk.
  local function meet(t)
    local n, p, o = 0, nil, nil
    repeat
      n = n + 1; p = PLACES[1 + n % 2]
      setVar(VAR_NEXT_DAY, n); visit(p); o = objectAt(p[4], p[5])
    until isCompanion(o, who) or n > 30
    return play(t, "B").back
  end
  local function atSummit(t) warp(ISLAND, SUMMIT[1], SUMMIT[2] + 1); F.face("Up"); return isCompanion(objectAt(SUMMIT[1], SUMMIT[2]), who) end

  couple(name, false)
  F.check(t .. ": the last talk ends", meet(t .. "_hint"), where())
  F.check(t .. ": ready, but there is no house yet", vows().ready == 1 and not atSummit())
  setFlag(ISLAND_CHALET)

  -- The last talk on the island itself: they leave for the summit at once.
  couple(name, true); setVar(VAR_NEXT_DAY, 200)
  local spot
  for d = 1, 30 do
    setDay(50 + d)
    spot = SPOTS[islandSpots()[1] or 0]
    if spot and spot[1] == 0 then break end
  end
  warp(ISLAND, spot[3], spot[4] + 1); F.face("Up")
  F.check(t .. ": the last talk on the island ends", play(t .. "_invite", "B").back and vows().ready == 1, where())
  F.check(t .. ": they leave the spot", not objectAt(spot[3], spot[4]))
  local template = F.sb1() + TEMPLATES + (spot[2] - 1) * TEMPLATE_SIZE
  F.check(t .. ": for the summit", F.r16(template + 4) == SUMMIT[1] and F.r16(template + 6) == SUMMIT[2] and not flag(HIDE_COMPANION))
  F.check(t .. ": where they wait", atSummit())
  F.shot(t .. "_summit")
  local at = {}
  for _, s in ipairs(islandSpots()) do if s ~= 8 then at[#at + 1] = s end end
  F.check(t .. ": and nowhere else", #at == 0, #at)

  atSummit()
  F.check(t .. ": a no ends the talk", play(t .. "_no", "B").back, where())
  F.check(t .. ": and can be thought over", vows().married == 0 and F.r8(S.sSunset) == 0 and isCompanion(objectAt(SUMMIT[1], SUMMIT[2]), who))
  F.shot(t .. "_after_no")

  F.w16(S.gSaveAttemptStatus, SENTINEL)
  F.press("A", 2)
  local personal = name ~= "Lea" and who == 1
  local mine = personal and 0 or look == LOOKS[1] and 1 or look == LOOKS[2] and 2 or look == LOOKS[3] and 3 or 0
  mine = mine > 0 and WEDDING_GFX[1 - gender][mine] or gender == 0 and WEDDING_FRANER or WEDDING_ARI
  local theirs = personal and (gender == 0 and WEDDING_ARI or WEDDING_FRANER) or WEDDING_GFX[gender][who]
  local bride, groom = gender == 0 and theirs or mine, gender == 0 and mine or theirs
  local church, hidden, dressed, shots, saved, ended = false, true, nil, 0, false, false
  for i = 1, 6000 do
    -- Control flickers between the arrival and the last scene, which saves.
    if saved and hasControl() and F.mapn() == 1 then ended = true; break end
    if i % 40 == 0 and F.reportCrash(t) then break end
    if F.mapn() == CHURCH and F.ow() then
      church = true
      if i % 8 == 0 and F.r8(S.gPaletteFade + 7) & 0x80 == 0 then
        local o = S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride
        hidden = hidden and F.r8(o + 1) & OBJECT_INVISIBLE ~= 0
        local a, b = objectAt(BRIDE[1], BRIDE[2]), objectAt(GROOM[1], GROOM[2])
        if a and b then
          local shown = { graphicsOf(a), graphicsOf(b) }
          if dressed == nil then dressed = shown[1] == bride and shown[2] == groom end
          if not dressed and shots < 3 then F.L(string.format("  %s: %d and %d, expected %d and %d", t, shown[1], shown[2], bride, groom)) end
        end
      end
    end
    saved = saved or F.r16(S.gSaveAttemptStatus) == 1
    if i % 10 == 0 and shots < 60 then shots = shots + 1; F.shot(string.format("%s_scene%02d", t, shots)) end
    F.press("A", 2); F.idle(6)
  end
  F.check(t .. ": a yes leads to the church", church)
  F.check(t .. ": the player is only the camera there", hidden)
  F.check(t .. ": both wear their wedding clothes", dressed)
  local x, y = F.pos()
  F.check(t .. ": and home again", ended and F.grp() == 101 and x == HOME[1] and y == HOME[2], where())
  F.check(t .. ": the game is saved", saved)
  F.check(t .. ": the partner is there", isCompanion(objectAt(16, 4), who))
  F.check(t .. ": in the light of the day", F.r8(S.sSunset) == 0)
  F.shot(t .. "_home")

  client.reboot_core()
  F.idle(60)
  F.check(t .. ": Continue starts at home", F.boot(nil, true) and F.grp() == 101 and F.mapn() == 1, where())
  F.idle(60); free()
  F.check(t .. ": married, and the scene does not repeat", vows().married == 1 and hasControl() and F.mapn() == 1, where())
  F.shot(t .. "_continue")
  F.check(t .. ": nobody waits on the summit", not atSummit())

  -- They live together: every day in the house or outside it, and another line each time they talk.
  local function linesAt(spot, tries)
    local seen, count = {}, 0
    setVar(VAR_ISLAND_DAY, today())
    approach(spot)
    for i = 1, tries do
      F.press("A", 2); F.idle(60)
      local line = F.r32(S.sGlobalScriptContext + SCRIPT_DATA)
      if i == 1 then F.shot(t .. "_again" .. spot[1]) end
      if not seen[line] then seen[line] = true; count = count + 1 end
      free()
    end
    return count
  end
  local days, inside, outside = 0, nil, nil
  for d = 1, 12 do
    setDay(100 + d)
    local found = islandSpots()
    local spot = SPOTS[found[1] or 0]
    if #found == 1 then
      days = days + 1
      if spot[1] == 0 or spot[1] == 3 then outside = outside or linesAt(spot, 8) else inside = inside or linesAt(spot, 12) end
    end
  end
  F.check(t .. ": on the island every day", days == 12, days)
  F.check(t .. ": twelve lines for talking again in the house", inside == 12, inside)
  F.check(t .. ": eight outside", outside == 8, outside)
  local places, count, day = {}, 0, 0
  local before = {}
  for _, v in ipairs({ VAR_STATE, VAR_TALKS, VAR_EXTRA }) do before[v] = var(v) end
  while count < #SPOTS and day < 87 do
    day = day + 1; setDay(112 + day)
    local s = islandSpots()[1]
    if s and not places[s] then
      places[s] = true; count = count + 1
      setVar(VAR_ISLAND_DAY, today() - 1) -- no welcome back
      approach(SPOTS[s])
      F.check(t .. ": stands at spot " .. s, isCompanion(objectAt(SPOTS[s][3], SPOTS[s][4]), who))
      F.press("A", 2); F.idle(100); F.shot(t .. "_spot" .. s)
      free(200)
      F.check(t .. ": spot " .. s .. " counts as a talk", var(VAR_ISLAND_DAY) == today())
    end
  end
  F.L(string.format("  %s: seen at every spot after %d days", t, day))
  F.check(t .. ": in all twelve spots once married", count == #SPOTS, count)
  for v, value in pairs(before) do setVar(v, value) end

  setDay(200)
  for k = 1, 12 do
    F.check(t .. ": married talk " .. k, awayNumber() == k - 1 and vows().goodbye == (k - 1) % 8, awayNumber())
    local n, p, o = 0, nil, nil
    repeat
      n = n + 1; p = PLACES[1 + (n + k) % 2]
      setVar(VAR_NEXT_DAY, 10 * k + n); visit(p); o = objectAt(p[4], p[5])
    until isCompanion(o, who) or n > 30
    F.press("A", 2); F.idle(100); F.press("A", 2); F.idle(100); F.shot(t .. "_married" .. k)
    free(200)
  end
  F.check(t .. ": the talks start over", awayNumber() == 0 and vows().goodbye == 4 and vows().married == 1, awayNumber())
  setVar(VAR_STATE, 0); setVar(VAR_TALKS, 0); setVar(VAR_EXTRA, 0); setFlag(ISLAND_CHALET, false); setFlag(ISLAND_OWNED, false)
  setVar(VAR_PLAYER_PALETTE, usualLook)
  for i = 0, 7 do F.w8(F.sb2() + S.SaveBlock2.playerName + i, usual[i]) end
end
scenario("wedding", function(tag, gender)
  local own = gender == 1 and "Ari" or "Franer"
  -- A usual name with each partner and look, and the personal name with the Hoenn partner and with another.
  local cases = { { "Lea", 1, LOOKS[3] }, { "Lea", 2, LOOKS[1] }, { "Lea", 3, LOOKS[2] }, { own, 1, LOOK_PERSONAL }, { own, 3, LOOK_PERSONAL }, { "Lea", 4, LOOKS[3] } }
  for i, case in ipairs(cases) do
    if not WEDDING or WEDDING == i then
      reset(gender)
      wedding(tag, gender, case[1], case[2], case[3])
    end
  end
end)

local function setCount(mon, count)
  local personality = F.r32(mon)
  local at = mon + 32 + F.r8(S.sSubstructOffsets + personality % 24) * 12 + 8
  local old = (F.r32(at) ~ personality ~ F.r32(mon + 4))
  local new = old & ~0xFF00 | count << 8
  F.w32(at, new ~ personality ~ F.r32(mon + 4))
  F.w16(mon + 28, (F.r16(mon + 28) + (new & 0xFFFF) - (old & 0xFFFF)) & 0xFFFF)
end
-- The first battle on Route 103. With either name the rival gives an Egg afterwards.
scenario("egg", function(tag, gender)
  for _, name in ipairs({ gender == 1 and "Ari" or "Franer", "Lea" }) do
    local t = tag .. "_" .. name
    F.w8(S.gPartiesCount, 0)
    for i = 0, 6 * S.Pokemon.size - 1, 4 do F.w32(S.gParties + i, 0) end
    createMon(150, 60)
    setName(name); setVar(VAR_STARTER_MON, 0); setFlag(HIDE_ROUTE103_RIVAL, false)
    warp({ "Route103", 0, 18 }, 11, 3)
    F.face("Left"); F.press("A", 2)
    local done, before, class = false, 1, nil
    for _ = 1, 3000 do
      if hasControl() then done = true; break end
      if not class and not F.ow() and (lineHas("TRAINER") or lineHas("ENTRENADOR")) then
        class = lineHas("TRAINER") and "TRAINER" or lineHas("ENTRENADORA") and "ENTRENADORA" or "ENTRENADOR"
        F.idle(60); F.shot(t .. "_class")
      end
      if battleStarted() then F.w8(S.gBattleOutcome, 1) end
      local n = F.r8(S.gPartiesCount)
      if n > before then before = n; F.idle(90); F.shot(t) end
      F.press("A", 2); F.idle(6)
    end
    F.check(t .. ": the scene ends", done, where())
    -- Spanish has a feminine form (GetTrainerClassName); English does not.
    F.check(t .. ": the class agrees with the rival", class == "TRAINER" or class == (gender == 0 and "ENTRENADORA" or "ENTRENADOR"), class)
    F.check(t .. ": the rival leaves", flag(HIDE_ROUTE103_RIVAL))
    F.check(t .. ": the Egg", F.r8(S.gPartiesCount) == (name == "Lea" and 1 or 2), F.r8(S.gPartiesCount))
    if name ~= "Lea" then
      -- A new game's Egg has the same IVs, EVs and nature (CreateEggWithStarterStats).
      local egg = decodeMon(S.gParties + S.Pokemon.size)
      F.check(t .. ": an Eevee in an Egg", egg.species == SPECIES_EEVEE and egg.isEgg, egg.species)
      F.check(t .. ": 31 in every IV and 85 in every EV", egg.iv == "31,31,31,31,31,31" and egg.ev == "85,85,85,85,85,85", egg.iv .. " / " .. egg.ev)
      F.check(t .. ": Serious nature", egg.nature == 12, egg.nature)
      -- Franer's girl walks the whole way; the boy's Egg has the counter of one from before the change.
      local at, limit = S.gParties + S.Pokemon.size, RIVAL_EGG_STEPS
      if gender == 0 then setCount(at, OLD_EGG_CYCLES); limit = OLD_EGG_CYCLES * 4 end
      warp({ "Inn", 101, 1 }, 9, 6)
      local steps, left = 0, false
      while steps < limit + 8 and hasControl() do
        local x = F.pos()
        if not F.step(x == 9 and "Right" or "Left") then break end
        steps = steps + 1
      end
      F.check(t .. ": it hatches after " .. limit .. " steps", steps >= limit - 4 and steps <= limit + 4, steps)
      for _ = 1, 1500 do
        F.press("B", 2); F.idle(6)
        if not F.ow() then left = true elseif left and hasControl() then break end
      end
      local mon = decodeMon(S.gParties + S.Pokemon.size)
      F.check(t .. ": it hatches into an Eevee", left and mon.species == SPECIES_EEVEE and not mon.isEgg, mon.species)
      F.check(t .. ": the Eevee keeps them", mon.iv == egg.iv and mon.ev == egg.ev and mon.nature == egg.nature, mon.iv .. " / " .. mon.ev)
    end
  end
end)

-- COMPANION_TEXT_* of a kind: its first columns and the rest, in gCompanionMoreTexts.
local MORE = 54 + 35
local KINDS = {
  friend = { 18, 4, MORE + 21, 8 }, special = { 22, 5, MORE + 29, 10 }, together = { 27, 5, MORE + 39, 10 },
  married = { 54 + 8, 8, MORE + 49, 16 }, goodbye = { 54 + 16, 4, MORE + 65, 4 }, away = { 54 + 29, 4, MORE + 80, 8 },
  night = { MORE + 88, 2, 0, 0 }, rain = { MORE + 90, 2, 0, 0 }, back = { MORE + 92, 2, 0, 0 },
}
-- Every line of a talk with the Hoenn companion, as { kind = position }.
local function columnsOf(texts, who, count, first, seen, line)
  for i = 0, count - 1 do if F.r32(texts + (who * count + i) * 4) == line then seen[first + i] = true end end
end
local function listen(tag, gender)
  local who, seen, last, back = gender * 4, {}, nil, false
  F.press("A", 2)
  for _ = 1, 1500 do
    F.idle(2)
    local line = F.r32(S.sGlobalScriptContext + SCRIPT_DATA)
    if line ~= last then
      last = line
      columnsOf(S.gCompanionTexts, who, 54, 0, seen, line)
      columnsOf(S.gCompanionWeddingTexts, who, 35, 54, seen, line)
      columnsOf(S.gCompanionMoreTexts, who, 94, MORE, seen, line)
    end
    if hasControl() then back = true; break end
    F.press("B", 1)
  end
  if not back then F.check(tag .. ": the talk ends", false, where()) end
  local out = {}
  for name, k in pairs(KINDS) do
    for c in pairs(seen) do
      if c >= k[1] and c < k[1] + k[2] then out[name] = c - k[1] elseif c >= k[3] and c < k[3] + k[4] then out[name] = k[2] + c - k[3] end
    end
  end
  return out
end
-- Collects `kind` in the talks of `total` meetings around the regions, and checks that none comes back early.
local function collect(t, gender, kind, total, minDays, maxDays)
  local list, had, repeated, days = {}, {}, nil, {}
  for k = 1, total do
    local p = PLACES[1 + k % 2]
    setVar(VAR_NEXT_DAY, 20 + k); visit(p)
    local c = listen(t .. k, gender)[kind]
    if c and had[c] and not repeated then repeated = k end
    if c then had[c] = true; list[#list + 1] = c end
    local d = var(VAR_NEXT_DAY) - today(); days[d] = true
    if d < minDays or d > maxDays then F.check(t .. ": booked in time", false, d) end
  end
  F.check(t .. ": " .. total .. " talks and none repeated", #list == total and not repeated, #list .. ": " .. table.concat(list, ","))
  local n = 0; for _ in pairs(days) do n = n + 1 end
  F.check(t .. ": the wait goes from " .. minDays .. " to " .. maxDays .. " days", n == maxDays - minDays + 1, n)
  return list
end
local function inOrder(list, n, steps) for k = 1, n do if list[k] % steps ~= (k - 1) % steps then return false end end; return true end
scenario("rounds", function(tag, gender)
  local list = collect(tag .. "_friend", gender, "friend", 12, 1, 3)
  F.check(tag .. ": the first ones are the usual ones", inOrder(list, 12, 12))
  setVar(VAR_NEXT_DAY, 40); visit(PLACES[2])
  F.check(tag .. ": then they start over", listen(tag, gender).friend == 0)

  setVar(VAR_STATE, 1 | 1 << 2); setVar(VAR_TALKS, 0); setVar(VAR_EXTRA, 0)
  list = collect(tag .. "_special", gender, "special", 15, 2, 4)
  F.check(tag .. ": the steps to the sunset keep their order", inOrder(list, 15, 5) and state().special == 5)
  setVar(VAR_NEXT_DAY, 40); visit(PLACES[1])
  F.check(tag .. ": then everyday talk", listen(tag, gender).friend == 0)

  setVar(VAR_STATE, 1 | 1 << 2 | 3 << 8 | 1 << 14); setVar(VAR_TALKS, 0); setVar(VAR_EXTRA, 0)
  for k = 1, 4 do setVar(VAR_NEXT_DAY, k); visit(PLACES[1 + k % 2]); listen(tag, gender) end
  F.check(tag .. ": four talks as a couple are not enough", vows().ready == 0)
  setVar(VAR_NEXT_DAY, 5); visit(PLACES[2]); listen(tag, gender)
  F.check(tag .. ": the fifth one is", vows().ready == 1)
  setVar(VAR_STATE, 1 | 1 << 2 | 3 << 8 | 1 << 14); setVar(VAR_TALKS, 0); setVar(VAR_EXTRA, 0)
  list = collect(tag .. "_together", gender, "together", 15, 2, 4)
  F.check(tag .. ": the steps to the proposal keep their order", inOrder(list, 15, 5))

  setFlag(ISLAND_OWNED); setFlag(ISLAND_CHALET)
  setVar(VAR_STATE, 1 | 1 << 2 | 1 << 14); setVar(VAR_TALKS, 1 << 15); setVar(VAR_EXTRA, 0)
  collect(tag .. "_away", gender, "away", 12, 1, 3)

  -- At home. `hour` 12 or 23; a day without seeing each other every `gap` days.
  local rained
  local function home(day, hour)
    F.setLocalTime(hour, 0, day); setVar(VAR_NEXT_DAY, 60000)
    local s = islandSpots()[1]
    if not s then return {} end
    local q = SPOTS[s]
    approach(q)
    local out = listen(tag .. day, gender)
    if out.rain then rained = rained or day end
    return out
  end
  setVar(VAR_STATE, 1 | 1 << 2 | 1 << 14); setVar(VAR_TALKS, 1 << 15); setVar(VAR_EXTRA, 0)
  local had, n, early, day, byes, byeSeen = {}, 0, nil, 60, 0, {}
  while n < 24 and day < 110 do
    day = day + 1
    local out = home(day, 12)
    if out.night or out.back then F.check(tag .. ": no other moment by day", false, day) end
    if out.goodbye and byes < 8 then byes = byes + 1; byeSeen[out.goodbye] = true end
    if out.married then n = n + 1; if had[out.married] then early = early or n end; had[out.married] = true
    elseif not out.rain then F.check(tag .. ": something to say at home", false, day) end
  end
  F.check(tag .. ": twenty-four talks at home and none repeated", n == 24 and not early, n .. " " .. tostring(early))
  local kinds = 0; for _ in pairs(byeSeen) do kinds = kinds + 1 end
  F.check(tag .. ": eight goodbyes", kinds == 8, kinds)
  F.check(tag .. ": some day they talk about the rain", rained, rained)
  if rained then
    setDay(rained); warp(ISLAND, 47, 64); F.idle(120); F.shot(tag .. "_rain")
    F.check(tag .. ": and it rains outside", F.r8(S.gWeather + CURR_WEATHER) == WEATHER_RAIN, F.r8(S.gWeather + CURR_WEATHER))
  end
  local nights = 0
  for d = 1, 8 do if home(day + d, 23).night then nights = nights + 1 end end
  F.check(tag .. ": some nights they say good night", nights >= 1 and nights < 8, nights)
  F.check(tag .. ": three days away are not many", not home(day + 11, 12).back)
  F.check(tag .. ": four are", home(day + 15, 12).back)
  setFlag(ISLAND_OWNED, false); setFlag(ISLAND_CHALET, false)
end)

scenario("oldsave", function(tag, gender)
  local p = PLACES[2]
  setVar(VAR_NEXT_DAY, 1)
  visit(p)
  local last = 5 -- VerdanturfTown's companion is its fifth object
  local template = F.sb1() + TEMPLATES + (last - 1) * TEMPLATE_SIZE
  F.check(tag .. ": the template is the companion's", F.r8(template) == last, F.r8(template))
  -- What an older save has there: an empty template and no object.
  for i = 0, TEMPLATE_SIZE - 1 do F.w8(template + i, 0) end
  setFlag(0x2F); setVar(VAR_NEXT_DAY, 1)
  local o = objectAt(p[4], p[5]); if o then F.w8(o, F.r8(o) & ~1) end
  F.check(tag .. ": saved", save())
  client.reboot_core()
  F.idle(60)
  F.check(tag .. ": continued", F.boot(nil, true) and F.mapn() == p[3], where())
  F.check(tag .. ": the template is back", F.r8(F.sb1() + TEMPLATES + (last - 1) * TEMPLATE_SIZE) == last)
  F.shot(tag)
  F.check(tag .. ": and its companion is not hidden", not flag(0x2F))
  visit(p)
  F.check(tag .. ": coming back finds them", isCompanion(objectAt(p[4], p[5]), 1))
end)

F.run(function()
  if not F.boot(HUB) then F.check("boot", false); F.finish(); return end
  F.noWildPokemon() -- the companions also wait on the private island
  for gender = 0, 1 do
    if not GENDER or GENDER == gender then
      for _, s in ipairs(SCENARIOS) do
        local tag = s.tag .. (gender == 0 and "_m" or "_f")
        if ONLY == "" or tag:find(ONLY, 1, true) then
          F.L("-- " .. tag)
          reset(gender)
          s.fn(tag, gender)
        end
      end
    end
  end
  F.finish()
end)
