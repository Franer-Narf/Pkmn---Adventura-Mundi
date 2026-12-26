-- Real new game, movement, PC, Save/Continue and regional gates.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraStarterEggSteps")
F.starterEgg = true
local B = require("bank_pc_lib")(F, S)
local mode = os.getenv("PW_STARTER_STEPS") or "fresh"
local female = os.getenv("PW_STARTER_FEMALE") == "1"
local expectedSpecies = female and 380 or 381
local PARTY_SIZE, STARTER_EGG_BIT = 6, 8
local function party() return F.r8(S.gPartiesCount) end
local function mon(i) return S.gParties + i * S.Pokemon.size end
local function boxed()
  local storage = F.r32(S.gPokemonStoragePtr)
  return storage + 4 + F.r8(storage) * 30 * S.BoxPokemon.size
end
local function isEgg(p) return F.r8(p + 19) & 4 ~= 0 end
local function marked(p) return F.r8(p + 19) & STARTER_EGG_BIT ~= 0 end
local function migrated() return F.r8(F.sb2() + S.SaveBlock2.currentRegion + 2) & 8 ~= 0 end
local function read(p, sub, word)
  local pid = F.r32(p)
  local offset = F.r8(S.sSubstructOffsets + sub * 24 + pid % 24)
  return F.r32(p + 32 + offset * 12 + word * 4) ~ pid ~ F.r32(p + 4)
end
local function steps(p) return (read(p, 0, 2) >> 8) & 255 end
local function species(p) return read(p, 0, 0) & 0x7FF end
local function details(p)
  return string.format("species=%d pid=%08X egg=%s mark=%s steps=%d", species(p), F.r32(p),
    tostring(isEgg(p)), tostring(marked(p)), steps(p))
end
local function handle(cmd)
  local buffer, ctx = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i = 1, #cmd do F.w8(buffer + i - 1, cmd:byte(i)) end
  F.w8(ctx, 0); F.w8(ctx + 1, 1)
  F.w32(ctx + 4, 0)
  F.w32(ctx + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(25)
end
local function addSlugma()
  handle(string.pack("<BI4BBI2I2I4B", 0x23, S.ScrCmd_createmon | 1, 0, PARTY_SIZE, 218, 10, 0, 2))
  return party() == 2 and species(mon(1)) == 218
end
local function start()
  if not female then return F.boot(25, true) end
  client.speedmode(800); F.idle(300)
  for _ = 1, 4000 do
    if F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then
      B.tap("Down", 100); B.tap("A", 90)
      return F.boot(25, true)
    end
    B.tap("A", 13); B.tap("Start", 13)
  end
  return false
end

local function walker()
  return B.warp(101, 1, 6, 8)
end
local function walk(n)
  for _ = 1, n do
    local x, y = F.pos()
    local delta = x == 6 and 1 or -1
    if y ~= 8 or not F.step(delta == 1 and "Right" or "Left") or F.pos() ~= x + delta then return false end
  end
  return true
end
local function storage() return F.taskLive(S.Task_PCMainMenu) end
local function openPC()
  if not B.warp(101, 1, 3, 9) then return false end
  F.face("Up")
  return B.await(B.main, "A") and B.choose(0) and B.await(storage, "A")
end
local function menuStorage(row)
  return openPC() and B.choose(row) and B.await(function()return not F.ow()end)
end
local function depositLead(pid)
  if not menuStorage(1) then return false end
  F.idle(125)
  B.tap("A", 40); B.tap("A", 40); B.tap("A", 110)
  return B.await(function()return F.r32(boxed()) == pid and isEgg(boxed())end)
    and B.await(storage, "B") and B.await(B.unlocked, "B") and party() == 1
end
local function withdrawFirst(pid)
  if not menuStorage(2) then return false end
  F.idle(125)
  B.tap("A", 40); B.tap("A", 120)
  return B.await(storage, "B") and B.await(B.unlocked, "B")
    and party() == 2 and F.r32(mon(1)) == pid and isEgg(mon(1)) and F.r32(boxed()) ~= pid
end
local function finishHatch(index, remaining, ordinaryIndex)
  local p = mon(index)
  local pid, ot = F.r32(p), F.r32(p+4)
  local before = { read(p,1,0) & 0x07FF07FF, read(p,1,1) & 0x07FF07FF, read(p,3,2) >> 29 & 3 }
  if not F.check("step 99 leaves the marked egg with one step",
    walker() and walk(remaining - 1) and steps(p) == 1 and isEgg(p), details(p)) then return end
  F.shot("step-99")
  local x = F.pos()
  F.step(x == 6 and "Right" or "Left")
  local started, savedScene = false, false
  for i = 1, 4200 do
    started = started or not F.ow()
    if not savedScene and started and not F.ow() and not isEgg(p) and i > 140 then
      savedScene = true
      F.shot("step-100-hatch")
    end
    if started and not isEgg(p) and B.unlocked() then break end
    if i % 36 == 0 then B.tap("B", 2) else F.idle(1) end
  end
  if not F.check("step 100 starts the hatch and returns control", started and not isEgg(p) and B.unlocked(), details(p)) then return end
  F.check("the hatch keeps identity, nature, ability, moves, 31 IV, 85 EV and friendship 191",
    F.r32(p) == pid and F.r32(p+4) == ot and pid % 25 == 12 and species(p) == expectedSpecies
      and read(p,3,1) & 0x3FFFFFFF == 0x3FFFFFFF
      and read(p,2,0) == 0x55555555 and read(p,2,1) & 0xFFFF == 0x5555
      and read(p,1,0) & 0x07FF07FF == before[1] and read(p,1,1) & 0x07FF07FF == before[2]
      and read(p,3,2) >> 29 & 3 == before[3] and steps(p) == 191 and not marked(p), details(p))
  F.check("Save/Continue keeps the hatched individual and creates no egg",
    B.saveContinue() and F.r32(p) == pid and not isEgg(p) and not marked(p) and steps(p) == 191 and migrated())
  if ordinaryIndex then
    local other = mon(ordinaryIndex)
    F.check("the otherwise identical unmarked egg is still incubating",
      isEgg(other) and not marked(other) and F.r32(other) == pid and F.r32(other+4) == ot)
  end
end

local function mixed()
  if not F.check("the mixed test starts with the original egg and a heat-ability companion",
    marked(mon(0)) and steps(mon(0)) == 100 and addSlugma() and walker()) then return end
  for i = 0, S.Pokemon.size - 1 do F.w8(mon(2) + i, F.r8(mon(0) + i)) end
  F.w8(mon(2) + 19, F.r8(mon(2) + 19) & ~STARTER_EGG_BIT)
  F.w8(S.gPartiesCount, 3)
  F.w32(F.sb1() + S.SaveBlock1.daycare + 2 * 140 + 4, 127)
  if not F.check("one step counts once for the starter and two cycles for the ordinary egg with Slugma",
    walk(1) and steps(mon(0)) == 99 and steps(mon(2)) == 98 and isEgg(mon(2))) then return end
  finishHatch(0, 99, 2)
end

local DRAGON_BREATH, HELPING_HAND, RECOVER = 225, 270, 105
local function moves(p)
  local a, b = read(p,1,0), read(p,1,1)
  return { a & 0x7FF, a >> 16 & 0x7FF, b & 0x7FF, b >> 16 & 0x7FF }
end
local function knows(p, move)
  for slot, m in ipairs(moves(p)) do if m == move then return slot end end
end

local function legacyFixture(box)
  if not F.check("old ROM creates its initial unmarked egg", start() and party()==1 and isEgg(mon(0))
    and not marked(mon(0)) and not migrated() and species(mon(0))==expectedSpecies) then return end
  local pid = F.r32(mon(0))
  if not F.check("prepares a non-egg companion in the old file", addSlugma()) then return end
  if box then
    if not F.check("old PC really deposits the unmarked initial egg", depositLead(pid)) then return end
  end
  F.check("old save persists without the migration bit", B.saveContinue() and not migrated()
    and not marked(box and boxed() or mon(0)) and isEgg(box and boxed() or mon(0)))
end

local function migrateLegacy(box)
  local p = box and boxed() or mon(0)
  if not F.check("Continue migrates the unique old egg to 100 steps", migrated() and marked(p)
    and isEgg(p) and steps(p) == 100 and species(p) == expectedSpecies, details(p)) then return end
  F.check("the old egg learns Dragon Breath in its empty slot", knows(p, DRAGON_BREATH) == 3, table.concat(moves(p), ","))
  local pid = F.r32(p)
  if box and not F.check("the legacy egg can be retrieved from the PC with all 100 steps",
    withdrawFirst(pid) and marked(mon(1)) and steps(mon(1)) == 100) then return end
  local index = box and 1 or 0
  if not F.check("saving at step 25 makes the old-file migration idempotent",
    walker() and walk(25) and steps(mon(index)) == 75
      and B.saveContinue() and F.r32(mon(index)) == pid and steps(mon(index)) == 75 and migrated()) then return end
  finishHatch(index, 75)
end

local function fresh()
  if not F.check("new game marks exactly its initial egg at 100 steps",
    party() == 1 and migrated() and isEgg(mon(0)) and marked(mon(0))
      and species(mon(0)) == expectedSpecies and steps(mon(0)) == 100, details(mon(0))) then return end
  local pid = F.r32(mon(0))
  if not F.check("a Slugma with the native incubation ability leaves the starter at one unit per step",
    addSlugma() and walker() and walk(36) and steps(mon(0)) == 64, details(mon(0))) then return end
  F.idle(180)
  F.check("idle frames do not count", steps(mon(0)) == 64)
  F.check("pressing into the PC desk without moving does not count",
    B.warp(101, 1, 3, 9) and not F.step("Up") and steps(mon(0)) == 64)
  if not F.check("the original PC deposits the starter after 36 steps with its mark intact",
    depositLead(pid) and steps(boxed()) == 64 and marked(boxed()), details(boxed())) then return end
  if not F.check("walking and rebooting while boxed leave the starter at 64 steps",
    walker() and walk(12) and B.saveContinue() and steps(boxed()) == 64 and marked(boxed()) and migrated()) then return end
  if not F.check("withdrawing moves the same starter to slot two and keeps all 64 steps",
    withdrawFirst(pid) and steps(mon(1)) == 64 and marked(mon(1)), details(mon(1))) then return end
  finishHatch(1, 64)
end

-- A file from before Dragon Breath: the starter already hatched, with four moves, and the rival's Egg
-- still counting cycles. "prepare-breath" needs the older ROM; "breath" clears the bit and the move here.
local function write(p, sub, word, value)
  local pid = F.r32(p)
  local at = p + 32 + F.r8(S.sSubstructOffsets + sub * 24 + pid % 24) * 12 + word * 4
  local old = read(p, sub, word)
  F.w32(at, value ~ pid ~ F.r32(p + 4))
  F.w16(p + 28, F.r16(p + 28) + (value & 0xFFFF) + (value >> 16) - (old & 0xFFFF) - (old >> 16) & 0xFFFF)
end
local function breathBit() return F.sb2() + S.SaveBlock2.currentRegion + 2 end
local function learned() return F.r8(breathBit()) & 0x10 ~= 0 end
local function forget(p, third)
  write(p, 1, 0, read(p,1,0)) -- keeps the first two
  write(p, 1, 1, read(p,1,1) & ~0x07FF07FF | RECOVER << 16 | third)
  F.w8(breathBit(), F.r8(breathBit()) & ~0x10)
end
local function prepareBreath(older)
  walker()
  finishHatch(0, 100)
  handle(string.pack("<BI4B", 0x23, S.RivalVariant_ScrGiveEgg | 1, 2))
  forget(mon(0), HELPING_HAND)
  local count = (read(mon(1),0,2) & ~0xFF00) | 35 << 8
  if not older then write(mon(1), 0, 2, count) end
  F.check("the file has the hatched starter without the move and the rival's Egg with 35 cycles",
    B.saveContinue() and party() == 2 and species(mon(1)) == 133 and isEgg(mon(1)) and steps(mon(1)) == 35
      and (not older or not learned() and not knows(mon(0), DRAGON_BREATH) and knows(mon(0), HELPING_HAND) == 3),
    table.concat(moves(mon(0)), ",").." / "..steps(mon(1)))
end
local function migrateBreath()
  local p = mon(0)
  if not F.check("Continue puts Dragon Breath in the place of Helping Hand", learned()
    and knows(p, DRAGON_BREATH) == 3 and knows(p, RECOVER) == 4 and not knows(p, HELPING_HAND)
    and not isEgg(p) and steps(p) == 191, table.concat(moves(p), ",")) then return end
  F.shot("dragon-breath")
  walker()
  local n, left = 0, false
  while n < 150 and B.unlocked() and walk(1) do n = n + 1 end
  for i = 1, 4200 do
    left = left or not F.ow()
    if left and not isEgg(mon(1)) and B.unlocked() then break end
    if i % 36 == 0 then B.tap("B", 2) else F.idle(1) end
  end
  F.check("the rival's Egg from that file hatches within 140 steps", n >= 130 and n <= 144 and not isEgg(mon(1)), n)
  -- Forgetting the move later is final.
  write(p, 1, 1, read(p,1,1) & ~0x7FF | HELPING_HAND)
  F.check("it is taught only once", B.saveContinue() and learned() and not knows(p, DRAGON_BREATH),
    table.concat(moves(p), ","))
end

-- The starter still in its Egg, in the party and then in the PC.
local function breathEgg()
  addSlugma()
  for _, box in ipairs({ false, true }) do
    local pid = F.r32(mon(0))
    if box and not F.check("the PC takes the starter's Egg", depositLead(pid)) then return end
    local p = box and boxed() or mon(0)
    write(p, 1, 1, read(p,1,1) & ~0x07FF07FF)
    F.w8(breathBit(), F.r8(breathBit()) & ~0x10)
    F.check("the Egg "..(box and "in the PC" or "in the party").." learns Dragon Breath on Continue",
      B.saveContinue() and learned() and F.r32(box and boxed() or mon(0)) == pid
        and knows(box and boxed() or mon(0), DRAGON_BREATH) == 3 and marked(box and boxed() or mon(0)),
      table.concat(moves(box and boxed() or mon(0)), ","))
  end
end

local function travel()
  local function setFlag(base, id)
    local address = base + id // 8
    F.w8(address, F.r8(address) | 1 << (id % 8))
  end
  local flags = F.sb1() + S.SaveBlock1.flags
  for _, flag in ipairs({ 0xDCF, 0xDD6, 0xDE3, 0xA4A, 0xA4B }) do setFlag(flags, flag) end
  setFlag(F.sb3() + S.SaveBlock3.johtoFlags, 0x3F8)
  local introductions = F.sb2() + S.SaveBlock2.currentRegion + 2
  F.w8(introductions, F.r8(introductions) | 7)
  for bit = 251, 379 do setFlag(F.sb1() + S.SaveBlock1.dexCaught, bit) end
  local hub, pass = 100, 893
  handle(string.pack("<BI2I2B", 0x44, pass, 1, 2))
  if not F.check("regional trip starts with the starter, a usable companion and 90 remaining steps",
    addSlugma() and walker() and walk(10) and steps(mon(0)) == 90) then return end
  local pid = F.r32(mon(0))
  local function sameEgg(remaining)
    return F.r32(mon(0)) == pid and marked(mon(0)) and isEgg(mon(0)) and steps(mon(0)) == remaining
  end
  local function toHub()
    F.w16(F.sb1() + S.SaveBlock1.registeredItem, pass)
    B.tap("Select", 65)
    for _ = 1, 24 do
      local cursor = F.mcur()
      B.tap("Up", 12)
      if F.mcur() ~= cursor then
        return B.choose(0) and B.await(function()return F.grp() == hub and B.unlocked()end, "A", 1600)
      end
      B.tap("A", 35)
    end
    return false
  end
  local function gate(x, region, tag)
    if not F.route({{16,4},{x,4},{x,3}}, tag) then return false end
    F.face("Up")
    local remaining = steps(mon(0))
    local function gateMenu() return B.main() or F.taskLive(S.Task_HandleYesNoInput) end
    if not B.await(gateMenu, "A", 900) then return false end
    F.idle(22)
    if not B.choose(0) then return false end
    local function ready() return F.grp() ~= hub and B.unlocked() end
    for _ = 1, 100 do
      if ready() then break end
      if gateMenu() then
        F.idle(18); B.choose(0)
      else
        B.tap("A", 20)
      end
    end
    if not ready() then F.shot(tag.."-no-arrival") end
    return ready() and F.r8(S.gCurrentRegion) == region and sameEgg(remaining)
  end
  if not F.check("the real Hub Pass preserves exactly 90 remaining steps", toHub() and sameEgg(90)) then return end
  for _, destination in ipairs({{16,2,"Johto"},{11,1,"Kanto"},{21,3,"Hoenn"}}) do
    local x, region, tag = table.unpack(destination)
    if not F.check("the real gate to "..tag.." preserves the count at the warp",
      gate(x, region, tag), details(mon(0))) then return end
    if region ~= 3 then
      local remaining = steps(mon(0))
      if not F.check("the pass back from "..tag.." preserves the same egg and remaining steps",
        toHub() and sameEgg(remaining), details(mon(0))) then return end
    end
  end
  finishHatch(0, steps(mon(0)))
end

F.run(function()
  if mode == "prepare-party" or mode == "prepare-box" then
    legacyFixture(mode == "prepare-box")
  elseif mode == "migrate-party" or mode == "migrate-box" then
    if F.check("boots through actual Continue", F.boot(nil, true)) then migrateLegacy(mode == "migrate-box") end
  elseif mode == "migrate-breath" then
    if F.check("boots through actual Continue", F.boot(nil, true)) then migrateBreath() end
  elseif mode == "legacy-hatched" then
    if F.check("opens the old save with Latios already hatched",
      F.boot(nil, true) and species(mon(0)) == 381 and not isEgg(mon(0)) and not marked(mon(0))
        and migrated() and party() == 1 and steps(mon(0)) == 191) then
      local pid = F.r32(mon(0))
      F.check("saving the migrated file keeps that Pokémon and adds no egg",
        B.saveContinue() and F.r32(mon(0)) == pid and party() == 1 and not isEgg(mon(0))
          and not marked(mon(0)) and steps(mon(0)) == 191 and migrated())
    end
  elseif mode == "recover-box" then
    if F.check("Continue recovers the older slot with the still-boxed starter",
      F.boot(nil, true) and F.r32(S.gSaveCounter) == 1 and party() == 1 and marked(boxed())
        and migrated() and isEgg(boxed()) and steps(boxed()) == 64) then
      F.check("recovering the box keeps its 64 steps upon withdrawal",
        withdrawFirst(F.r32(boxed())) and marked(mon(1)) and steps(mon(1)) == 64)
    end
  elseif F.check("starts a real new game", start()) then
    if mode == "travel" then travel()
    elseif mode == "breath-egg" then breathEgg()
    elseif mode == "breath" or mode == "prepare-breath" then
      prepareBreath(mode == "prepare-breath")
      if mode == "breath" then migrateBreath() end
    elseif mode == "mixed" then mixed()
    else fresh() end
  end
  F.finish()
end)
