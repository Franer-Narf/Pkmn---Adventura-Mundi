-- In the Bug-Catching Contest the team is parked in SaveBlock1 and only the lead goes in. Poison and
-- burns hurt while walking, so the lead can faint there without a battle. That must end the contest
-- like a lost battle does: the gate, the parked team back whole and no contest mode. A normal white
-- out would drop the player at a Pokemon Center with the stand-in party.
--
-- The entry uses real input. The lead gets poison and 1 HP, and real steps finish it.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "BugContestFieldFaint")

local ONLY = os.getenv("PW_LEAD_ONLY")
local REGION_JOHTO = 2
local GATE_G, GATE_M = 83, 7
local CONTEST_G, CONTEST_M = 83, 5
local FLAG_SYS_POKEMON_GET = 0x948
local FLAG_SYS_BUG_CONTEST_MODE = 0x948 + 0x21
local VAR_BUG_CONTEST_STATE = 0xA080 + 0x0E
local DAILY_CONTEST_BIT = 0xC1
local ATTENDANT_STAND = { 4, 2 }
local PARTY_SIZE = 6
local MON = S.Pokemon.size
local USM_ICO_BAG = 2
local POCKET_ITEMS = 0
local POCKET_POKE_BALLS = 1
local SPECIES_PIDGEY = 16
local SPECIES_CATERPIE = 10
local SPECIES_NINCADA, SPECIES_NINJASK, SPECIES_SHEDINJA = 290, 291, 292
local ITEM_POKE_BALL, ITEM_RARE_CANDY = 1, 102
local BOXES, PER_BOX, BOX_MON = 14, 30, S.BoxPokemon.size

local function where() local x, y = F.pos(); return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y) end
local function count() return F.r8(S.gPartiesCount) end
local function inContest() return F.grp() == CONTEST_G and F.mapn() == CONTEST_M end
local function atGate() return F.grp() == GATE_G and F.mapn() == GATE_M end
local function slotAddr(i) return S.gParties + i * MON end

local function sb1Flag(id, on)
  local a, m = F.sb1() + S.SaveBlock1.flags + (id // 8), 1 << (id % 8)
  if on == nil then return (F.r8(a) & m) ~= 0 end
  F.w8(a, on and (F.r8(a) | m) or (F.r8(a) & ~m & 0xFF))
end
local function clearDailyContest()
  local a = F.sb3() + S.SaveBlock3.johtoFlags + DAILY_CONTEST_BIT // 8
  F.w8(a, F.r8(a) & ~(1 << (DAILY_CONTEST_BIT % 8)) & 0xFF)
end
local function contestState() return F.r16(F.sb3() + S.SaveBlock3.regionVars + (VAR_BUG_CONTEST_STATE - 0xA000) * 2) end
local function setJohto()
  F.w32(S.gCurrentRegion, REGION_JOHTO)
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, REGION_JOHTO)
end
local function instantText()
  local a = F.sb2() + S.SaveBlock2.optionsU16
  F.w16(a, (F.r16(a) & ~7) | 3)
end

local function decode(a)
  local pers, otid = F.r32(a), F.r32(a + 4)
  local key = pers ~ otid
  local w = {}
  for i = 0, 11 do w[i] = F.r32(a + 32 + i * 4) ~ key end
  local sum = 0
  for i = 0, 11 do sum = sum + (w[i] & 0xFFFF) + (w[i] >> 16) end
  local s0 = F.r8(S.sSubstructOffsets + pers % 24) * 3
  return { species = w[s0] & 0x7FF, level = F.r8(a + S.Pokemon.level), pers = pers,
           checksumOk = (sum & 0xFFFF) == F.r16(a + 28) }
end
local function describe(i)
  local m = decode(slotAddr(i))
  return string.format("[%d] sp=%d lv=%d sum=%s", i, m.species, m.level, m.checksumOk and "ok" or "BAD")
end

local function pocketPtr(p) return F.r32(S.gBagPockets + p * S.BagPocket.stride) end
local function qtyKey() return F.r32(F.sb2() + S.SaveBlock2.encryptionKey) & 0xFFFF end
local function countItem(id, pocket)
  pocket = pocket or POCKET_ITEMS
  local n, ptr, cap = 0, pocketPtr(pocket), F.pocketCap(pocket)
  for s = 0, cap - 1 do
    if F.r16(ptr + s * 4) == id then n = n + (F.r16(ptr + s * 4 + 2) ~ qtyKey()) end
  end
  return n
end
local function setPocket(p, id, qty)
  local ptr, cap = pocketPtr(p), F.pocketCap(p)
  for s = 0, cap - 1 do F.w16(ptr + s * 4, 0); F.w16(ptr + s * 4 + 2, qtyKey()) end
  if qty > 0 then F.w16(ptr, id); F.w16(ptr + 2, qty ~ qtyKey()) end
end
local function inBag() return F.cb2() == (S.CB2_BagMenuRun & ~1) end

local function zeroParty()
  for off = 0, PARTY_SIZE * MON - 4, 4 do F.w32(S.gParties + off, 0) end
  F.w8(S.gPartiesCount, 0)
end
local function digits(n) n = n - 1; return n // 100, (n // 10) % 10, n % 10 end
local function giveMon(slot, species, level)
  for _ = 1, 3 do
    for off = slot * MON, PARTY_SIZE * MON - 4, 4 do F.w32(S.gParties + off, 0) end
    F.w8(S.gPartiesCount, slot)
    F.dbg(); F.idle(30); F.bOut(4)
    F.dbg(); F.sel(3); F.sel(1); F.idle(20)
    F.spin(digits(species)); F.idle(20)
    F.spin(digits(level)); F.idle(60); F.bOut(4)
    local m = decode(slotAddr(slot))
    if count() == slot + 1 and m.species == species and m.level == level and m.checksumOk then return true end
    F.idle(60)
  end
  return false
end

local function drain(tries)
  for i = 1, tries or 40 do
    F.press("B", 3); F.idle(20)
    if i % 5 == 0 and F.ensureFree() then return true end
  end
  return F.ensureFree()
end
local function backToField()
  for _ = 1, 40 do
    if F.ow() then break end
    F.press("B", 2); F.idle(20)
  end
  F.idle(30)
  return F.ow() and drain(10)
end

local function enterContest(tag)
  clearDailyContest()
  if not F.warpTo(0, 8, 3, 0, 0, 7, 0, 0, 0, GATE_G, GATE_M, "gate") then
    F.check(tag .. ": warp to the National Park gate", false, where()); return false
  end
  setJohto()
  if not F.leg(ATTENDANT_STAND[1], ATTENDANT_STAND[2]) then
    F.check(tag .. ": walk to the contest attendant", false, where()); return false
  end
  F.face("Left")
  F.press("A", 3); F.idle(40)
  for _ = 1, 400 do
    F.press("A", 2); F.idle(18)
    if inContest() and F.ow() and contestState() == 2 then break end
    if F.reportCrash(tag .. " entry") then break end
  end
  drain(30)
  local ok = inContest() and sb1Flag(FLAG_SYS_BUG_CONTEST_MODE) and count() == 1
  F.check(tag .. ": the attendant takes only the lead into the contest", ok,
    string.format("at %s state=%d count=%d", where(), contestState(), count()))
  return ok
end


F.run(function()
  if not F.boot(100) then F.check("boot to the hub", false); F.finish(); return end
  instantText()
  zeroParty()
  F.check("a team of three", giveMon(0, SPECIES_PIDGEY, 20) and giveMon(1, SPECIES_CATERPIE, 5) and giveMon(2, SPECIES_PIDGEY, 10))
  sb1Flag(FLAG_SYS_POKEMON_GET, true)
  if not enterContest("faint") then F.finish(); return end
  F.holdWildSpawns()

  local STATUS1_POISON, VAR_POISON_STEP_COUNTER = 1 << 3, 0x402B
  F.w32(slotAddr(0) + S.Pokemon.status, STATUS1_POISON)
  F.w16(slotAddr(0) + S.Pokemon.hp, 1)
  F.w16(F.sb1() + S.SaveBlock1.vars + (VAR_POISON_STEP_COUNTER - 0x4000) * 2, 2)
  for _, dir in ipairs({ "Up", "Down", "Up", "Down" }) do
    F.step(dir)
    if F.r16(slotAddr(0) + S.Pokemon.hp) == 0 then break end
  end
  F.idle(90); F.shot("lead_faints")
  F.check("the lead faints while walking in the contest", F.r16(slotAddr(0) + S.Pokemon.hp) == 0 and inContest(), where())
  for i = 1, 400 do
    F.press("A", 2); F.idle(18)
    if i % 4 == 0 and F.reportCrash("contest end") then break end
    if atGate() and F.ow() and count() == 3 and F.r8(S.sLockFieldControls) == 0 then break end
  end
  drain(30)
  F.shot("after")
  F.check("back at the gate", atGate(), where())
  F.check("contest mode is over", not sb1Flag(FLAG_SYS_BUG_CONTEST_MODE), "state=" .. contestState())
  local a, b, c = decode(slotAddr(0)), decode(slotAddr(1)), decode(slotAddr(2))
  F.check("the whole team is back", count() == 3 and a.species == SPECIES_PIDGEY and b.species == SPECIES_CATERPIE
    and c.species == SPECIES_PIDGEY and a.checksumOk and b.checksumOk and c.checksumOk,
    describe(0) .. describe(1) .. describe(2))
  F.check("the player can walk", F.ensureFree())
  F.finish()
end)
