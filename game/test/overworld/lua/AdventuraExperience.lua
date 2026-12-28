local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraExperience")
F.starterEgg = true

local priorSave = os.getenv("PW_EXP_PRIOR_SAVE") == "1"
local playerLevel, opponentLevel = 10, 9
local alakazam, caterpie, psychic = 65, 10, 94
local wildExpPercent = 10 -- B_WILD_EXP_PERCENT
local trainerExpPercent = 20 -- B_TRAINER_EXP_PERCENT
local keyExpPercent = 30 -- B_KEY_TRAINER_EXP_PERCENT
local calvin, roxanne = 318, 265
local experienceMask = (1 << 21) - 1
local legacyFlag = 0x21
local badgeFlags = 0x948 + 7 -- FLAG_BADGE01_GET
local scriptBuffer = S.gStringVar4 + 960

local function party(slot)
  return S.gParties + slot * S.Pokemon.size
end

local function growthOffset(address)
  return address + 32 + F.r8(S.sSubstructOffsets + F.r32(address) % 24) * 12
end

local function experience(address)
  return (F.r32(growthOffset(address) + 4) ~ F.r32(address) ~ F.r32(address + 4)) & experienceMask
end

local function setExperience(address, value)
  local word = growthOffset(address) + 4
  local key = F.r32(address) ~ F.r32(address + 4)
  local previous = F.r32(word) ~ key
  local updated = (previous & ~experienceMask) | value
  local checksum = F.r16(address + 28) - (previous & 65535) - (previous >> 16)
  F.w32(word, updated ~ key)
  F.w16(address + 28, (checksum + (updated & 65535) + (updated >> 16)) & 65535)
end

local function hasLegacyFlag()
  return F.r8(F.sb1() + S.SaveBlock1.flags + legacyFlag // 8) & (1 << (legacyFlag % 8)) ~= 0
end

local function rate()
  return F.r16(F.sb2() + S.SaveBlock2.ratesU16) & 3
end

local function tap(key)
  F.press(key, 2)
  F.idle(12)
end

local function le16(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = value >> 8
end

local function le32(bytes, value)
  le16(bytes, value & 65535)
  le16(bytes, value >> 16)
end

local function script(bytes)
  for i, value in ipairs(bytes) do F.w8(scriptBuffer + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, scriptBuffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function createRecipient(species, level, firstMove)
  local bytes = {0x23}
  le32(bytes, S.ScrCmd_createmon | 1)
  bytes[#bytes + 1] = 0
  bytes[#bytes + 1] = 6
  le16(bytes, species)
  le16(bytes, level)
  le32(bytes, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for _, move in ipairs({firstMove, 0, 0, 0}) do le16(bytes, move) end
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(30)
end

local function snapshot(address, size)
  local bytes = {}
  for i = 0, size - 1 do bytes[i + 1] = string.char(F.r8(address + i)) end
  return table.concat(bytes)
end

local function scale(levelSum) return math.floor(levelSum ^ 2.5 / 4) end

-- Fights a real Trainer with every opposing Pokemon left at 1 HP.
local function verifyTrainer(tag, trainerId, percent, lead, bench)
  local leadBefore, benchBefore = experience(lead), experience(bench)
  local level = F.r8(lead + S.Pokemon.level)
  local emptyText = scriptBuffer + 60
  local bytes = {0x5C, 0xF4, 0} -- trainerbattle_no_intro_no_reveal
  le16(bytes, trainerId)
  le32(bytes, 0); le32(bytes, emptyText); le32(bytes, 0)
  for _ = 1, 24 do bytes[#bytes + 1] = 0 end
  bytes[#bytes + 1] = 0x02
  F.w8(emptyText, 0xFF)
  script(bytes)

  local fought, returned, leadExpected, benchExpected, foes = false, false, 0, 0, 0
  for i = 1, 30000 do
    if F.cb2() == (S.BattleMainCB2 & ~1) then
      if not fought and F.r16(S.gBattleMons + S.BattlePokemon.size + S.BattlePokemon.maxHP) > 0 then
        fought = true
        for slot = 0, 5 do
          local foe = S.gParties + (6 + slot) * S.Pokemon.size
          local species = F.r32(foe) ~= 0
            and (F.r32(growthOffset(foe)) ~ F.r32(foe) ~ F.r32(foe + 4)) & 2047 or 0
          if species ~= 0 then
            local foeLevel = F.r8(foe + S.Pokemon.level)
            local base = F.r16(S.gSpeciesInfo + species * S.SpeciesInfo.stride + S.SpeciesInfo.expYield) * foeLevel // 5
            local function expected(share)
              return math.max(1, share * percent // 100) * scale(foeLevel * 2 + 10) // scale(foeLevel + level + 10) + 1
            end
            foes = foes + 1
            leadExpected = leadExpected + expected(base)
            benchExpected = benchExpected + expected(base * 3 // 4)
          end
        end
      end
      local foeHp = S.gBattleMons + S.BattlePokemon.size + S.BattlePokemon.hp
      if fought and F.r16(foeHp) > 1 then F.w16(foeHp, 1) end
      if fought then
        F.w16(S.gBattleMons + S.BattlePokemon.hp, F.r16(S.gBattleMons + S.BattlePokemon.maxHP))
        if F.r16(lead + S.Pokemon.hp) == 0 then -- a knocked-out participant would earn nothing
          F.w16(lead + S.Pokemon.hp, F.r16(lead + S.Pokemon.maxHP))
        end
        F.w32(S.gBattleMons + S.BattlePokemon.status1, 0)
        F.w8(S.gBattleScripting + S.BattleScripting.battleStyle, 1) -- no switch question between Pokemon
      end
    end
    if fought and F.ow() and F.r8(S.sGlobalScriptContextStatus) ~= 0 then returned = true; break end
    if i % 16 == 1 then F.press("A", 2) else F.idle(1) end
  end
  if not F.check(tag .. ": real trainer battle won", fought and returned and F.outcome() == 1,
    string.format("fought=%s returned=%s outcome=%d", fought, returned, F.outcome())) then return end
  local leadDelta, benchDelta = experience(lead) - leadBefore, experience(bench) - benchBefore
  F.check(tag .. ": participant and observer earn " .. percent .. "%",
    foes > 0 and leadDelta == leadExpected and benchDelta == benchExpected,
    string.format("foes=%d actual=%d/%d expected=%d/%d", foes, leadDelta, benchDelta, leadExpected, benchExpected))
end

local function verifyBattle(tag, lead, bench, multiplier, egg, charm)
  local leadBefore, benchBefore = experience(lead), experience(bench)
  local eggBefore = egg and snapshot(egg, 80)
  local box = F.r32(S.gPokemonStoragePtr) + 4
  -- Seed a disposable boxed recipient directly while the overworld is idle.
  if not priorSave then
    for i = 0, 79 do F.w8(box + i, F.r8(bench + i)) end
  end
  local boxBefore = snapshot(box, 80)

  script({0xB6, caterpie, 0, opponentLevel, 0, 0, 0, 0, 0, 0, 0, 0xB7, 0x02})
  local fought, returned = false, false
  for i = 1, 12000 do
    if F.cb2() == (S.BattleMainCB2 & ~1) then fought = true end
    if fought and F.ow() and F.r8(S.sGlobalScriptContextStatus) ~= 0 then returned = true; break end
    if i % 16 == 1 then F.press("A", 2) else F.idle(1) end
  end
  if not F.check(tag .. ": real wild battle won", fought and returned and F.outcome() == 1) then return end

  -- Shipping Caterpie yield is 39. Match the engine's integer steps, including the final +1.
  local base = 39 * opponentLevel // 5
  local function expected(share)
    if charm then share = share * 3 // 2 end
    local award = math.max(1, share * multiplier * wildExpPercent // 100)
    return award * scale(opponentLevel * 2 + 10) // scale(opponentLevel + playerLevel + 10) + 1
  end
  local leadDelta, benchDelta = experience(lead) - leadBefore, experience(bench) - benchBefore
  F.check(tag .. ": participant earns 10% of the complete share", leadDelta == expected(base),
    string.format("actual=%d expected=%d", leadDelta, expected(base)))
  F.check(tag .. ": observer earns 10% of the rounded three-quarter share", benchDelta == expected(base * 3 // 4),
    string.format("actual=%d expected=%d", benchDelta, expected(base * 3 // 4)))
  if egg then F.check(tag .. ": egg stays unchanged", snapshot(egg, 80) == eggBefore) end
  local boxAfter = F.r32(S.gPokemonStoragePtr) + 4
  F.check(tag .. ": boxed data stays unchanged", snapshot(boxAfter, 80) == boxBefore,
    string.format("box=%08X -> %08X xp=%d", box, boxAfter, experience(boxAfter)))
end

local function setRateFromOptions()
  if not F.ensureFree() then return false, "field input unavailable" end
  tap("Start"); F.idle(50)
  if not F.selectStartIcon(9) then return false, "Options icon unavailable" end
  tap("A")
  local function optionTask()
    for i = 0, S.Task.count - 1 do
      local address = S.gTasks + i * S.Task.stride
      if F.r8(address + S.Task.isActive) ~= 0
        and (F.r32(address + S.Task.func) & ~1) == S.Task_OptionMenuProcessInput then return address end
    end
  end
  local task
  for _ = 1, 100 do
    task = optionTask()
    if task then break end
    F.idle(4)
  end
  if not task then return false, "Options task unavailable" end
  -- Exp Rate follows Nicknames. Task data[13] is the staged Exp Rate.
  for _ = 1, 16 do
    if F.r16(task + S.Task.data) == 9 then break end
    tap("Down")
  end
  if F.r16(task + S.Task.data) ~= 9 then return false, "Exp Rate row unavailable" end
  for _ = 1, 4 do
    if F.r16(task + S.Task.data + 26) == 3 then break end
    tap("Right")
  end
  tap("B"); F.idle(90); tap("B"); F.idle(30)
  return rate() == 3 and F.ow() and F.ensureFree(), "saved rate index=" .. rate()
end

local function saveContinue()
  tap("Start"); F.idle(50)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 8 do tap("A"); F.idle(90) end
  F.idle(300)
  client.reboot_core(); F.idle(240)
  return F.boot()
end

F.run(function()
  local booted = priorSave and F.boot() or (not priorSave and F.boot(25, true))
  if not F.check("boot to Adventura overworld", booted) then F.finish(); return end
  F.idle(1100)
  if not F.check("field ready", F.ensureFree()) then F.finish(); return end

  local egg
  if priorSave then
    F.check("previous own save accepts Continue as v16/AMND", F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
      and snapshot(F.sb2() + 0xF2C, 4) == "AMND")
    F.check("previous save has the original default Exp Rate", rate() == 0)
    -- Clear only the disposable working team to isolate two equivalent recipients.
    for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
    F.w8(S.gPartiesCount, 0)
  else
    F.check("fresh game defaults to 1x with legacy sharing bit clear", rate() == 0 and not hasLegacyFlag())
    if not F.check("fresh game retains its special egg", F.r8(S.gPartiesCount) == 1
      and F.r8(party(0) + 19) & 4 ~= 0) then F.finish(); return end
    egg = party(0)
  end

  createRecipient(alakazam, playerLevel, psychic)
  createRecipient(alakazam, playerLevel, psychic)
  local first = egg and 1 or 0
  if not F.check("two equivalent recipients are in the party", F.r8(S.gPartiesCount) == first + 2
    and experience(party(first)) == experience(party(first + 1))) then F.finish(); return end
  verifyBattle("1x", party(first), party(first + 1), 1, egg)

  if not priorSave then
    createRecipient(caterpie, 6, 33) -- Tackle
    local evolving = party(first + 2)
    setExperience(evolving, 7 * 7 * 7 - 1) -- Caterpie has medium-fast growth.
    verifyBattle("1x with evolving observer", party(first), party(first + 1), 1, egg)
    local species = (F.r32(growthOffset(evolving)) ~ F.r32(evolving) ~ F.r32(evolving + 4)) & 2047
    F.check("a benched Caterpie gains level 7 and evolves to Metapod",
      F.r8(evolving + S.Pokemon.level) == 7 and species == 11)

    -- Every Hoenn Badge.
    for flag = badgeFlags, badgeFlags + 7 do
      local address = F.sb1() + S.SaveBlock1.flags + flag // 8
      F.w8(address, F.r8(address) | 1 << (flag % 8))
    end
    -- Two high-level recipients gain no level, so the level scaling stays constant.
    -- Surf also hits Mightyena, which is immune to Psychic.
    for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
    F.w8(S.gPartiesCount, 0)
    createRecipient(alakazam, 60, 57)
    createRecipient(alakazam, 60, 57)
    verifyTrainer("ordinary Trainer", calvin, trainerExpPercent, party(0), party(1))
    verifyTrainer("Gym Leader", roxanne, keyExpPercent, party(0), party(1))
  else
    local changed, detail = setRateFromOptions()
    if F.check("Options sets actual Exp Rate to 2x", changed, detail) then
      if F.check("Save action and Continue complete", saveContinue()) then
        F.check("2x survives flash save and Continue", rate() == 3)
        verifyBattle("continued 2x", party(0), party(1), 2)
        -- Only after reloading the disposable save, to keep the control battle unchanged.
        local expCharm = 693
        script({0x44, expCharm & 255, expCharm >> 8, 1, 0, 0x02})
        F.idle(30)
        if F.check("Exp. Charm in bag", F.itemCount(expCharm) == 1) then
          verifyBattle("continued 2x with Exp. Charm", party(0), party(1), 2, nil, true)
        end
      end
    end
  end
  F.finish()
end)
