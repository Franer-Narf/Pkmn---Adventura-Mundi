local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraTrainerScaling")

if emu.framelimit then emu.framelimit(450000) end -- it plays the same turns many times

local trainer = {calvin = 318, calvinRematch = 328, roxanne = 265, tateLiza = 271,
  brendan = 520, sidney = 261, wallace = 335, brawly = 266, aquaGrunt = 10, rival = 593, steven = 804}
local species = {alakazam = 65, geodude = 74, golem = 76, raichu = 26, xatu = 178,
  treecko = 252, poochyena = 261, mightyena = 262, nosepass = 299, latias = 380,
  lunatone = 337, solrock = 338, claydol = 344, cradily = 346, armaldo = 348,
  kabutops = 141, aggron = 306, rhydon = 112}
local legacyDifficulty, hoennChampion = 0x40F8, 0xA4A
local scriptBuffer = S.gStringVar4 + 960

local function party(trainerId, slot)
  return S.gParties + (trainerId * 6 + slot) * S.Pokemon.size
end

local function readSpecies(mon)
  local personality = F.r32(mon)
  local growth = F.r8(S.sSubstructOffsets + personality % 24)
  return (F.r32(mon + 32 + growth * 12) ~ personality ~ F.r32(mon + 4)) & 2047
end

-- Lowest and highest IV and EV of a Trainer's team.
local function training(trainerId)
  local ivLow, ivHigh, evLow, evHigh = 99, 0, 999, 0
  for slot = 0, 5 do
    local mon = party(trainerId, slot)
    if readSpecies(mon) ~= 0 then
      local personality = F.r32(mon)
      local key = personality ~ F.r32(mon + 4)
      local function word(substruct, index)
        local place = F.r8(S.sSubstructOffsets + substruct * 24 + personality % 24)
        return F.r32(mon + 32 + place * 12 + index * 4) ~ key
      end
      local evs = {word(2, 0), word(2, 1)}
      local ivs = word(3, 1)
      for stat = 0, 5 do
        local iv = (ivs >> (stat * 5)) & 31
        local ev = (evs[stat // 4 + 1] >> (stat % 4 * 8)) & 255
        ivLow, ivHigh = math.min(ivLow, iv), math.max(ivHigh, iv)
        evLow, evHigh = math.min(evLow, ev), math.max(evHigh, ev)
      end
    end
  end
  return ivLow, ivHigh, evLow, evHigh
end

local function verifyTraining(label, trainerId, ivFrom, ivTo, ev)
  local ivLow, ivHigh, evLow, evHigh = training(trainerId)
  F.check(label .. ": IVs " .. ivFrom .. "–" .. ivTo .. " and " .. ev .. " EVs in each stat",
    ivLow >= ivFrom and ivHigh <= ivTo and evLow == ev and evHigh == ev,
    string.format("IVs %d-%d EVs %d-%d", ivLow, ivHigh, evLow, evHigh))
end

local function setExperience(mon, value)
  local personality = F.r32(mon)
  local key = personality ~ F.r32(mon + 4)
  local growth = F.r8(S.sSubstructOffsets + personality % 24)
  local word = mon + 36 + growth * 12
  local previous = F.r32(word) ~ key
  local updated = (previous & ~((1 << 21) - 1)) | value
  local checksum = F.r16(mon + 28) - (previous & 65535) - (previous >> 16)
  F.w32(word, updated ~ key)
  F.w16(mon + 28, (checksum + (updated & 65535) + (updated >> 16)) & 65535)
end

local function var(id, value)
  F.w16(F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2, value)
end

local function flag(id, enabled)
  local at = F.sb1() + S.SaveBlock1.flags + id // 8
  local bit = 1 << (id % 8)
  F.w8(at, enabled and (F.r8(at) | bit) or (F.r8(at) & ~bit))
end

local function le16(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = (value >> 8) & 255
end

local function le32(bytes, value)
  le16(bytes, value)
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

local function createMon(monSpecies, level)
  local bytes = {0x23}
  le32(bytes, S.ScrCmd_createmon | 1)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0, 6
  le16(bytes, monSpecies)
  le16(bytes, level)
  le32(bytes, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for _, move in ipairs({94, 0, 0, 0}) do le16(bytes, move) end
  bytes[#bytes + 1] = 0x02
  script(bytes); F.idle(35)
end

local function trainerBattle(id, second)
  -- trainerbattle_no_intro_no_reveal, or trainerbattle_two_trainers.
  local bytes = {0x5C, second and 0xD4 or 0xF4, 0}
  local emptyText = scriptBuffer + 60
  le16(bytes, id)
  le32(bytes, 0); le32(bytes, emptyText); le32(bytes, 0)
  bytes[#bytes + 1] = 0
  le16(bytes, second or 0)
  le32(bytes, 0); le32(bytes, emptyText); le32(bytes, 0)
  le32(bytes, 0); le32(bytes, 0)
  bytes[#bytes + 1] = 0
  bytes[#bytes + 1] = 0x02
  F.w8(emptyText, 0xFF)
  script(bytes)
end

local function battleNet(mode)
  F.w16(S.gSpecialVar_0x8004, mode)
  F.w16(S.gSpecialVar_0x8005, 0)
  local bytes = {0x23}
  le32(bytes, S.DoBattleNetSimBattle | 1)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0x27, 0x02
  script(bytes)
end

local function frontier(mode)
  local frontierMode = F.sb2() + 0xCA9
  F.w8(frontierMode, (F.r8(frontierMode) & ~3) | mode)
  var(0x40CE, 0) -- singles
  var(0x40CF, 0) -- Battle Tower
  F.w16(S.gTrainerBattleParameter + 2, 0) -- existing facility trainer 0
  local bytes = {0x23}
  le32(bytes, S.DoFacilityTrainerBattle | 1)
  bytes[#bytes + 1], bytes[#bytes + 2], bytes[#bytes + 3] = 0, 0x27, 0x02
  script(bytes)
end

-- `lastMove` stands for the move that the opponent has just used.
local function awaitBattle(lastMove)
  for i = 1, 5000 do
    if lastMove then F.w16(S.gLastMoves + 2, lastMove) end
    if F.cb2() == (S.BattleMainCB2 & ~1) then
      local controller = F.r32(S.gBattlerControllerFuncs) & ~1
      for _, action in ipairs(S.ActionInputFunctions) do
        if controller == (action & ~1) then return true end
      end
    end
    if i % 23 == 1 then F.press("A", 2) else F.idle(1) end
  end
  return false
end

local function roster(trainerId)
  local speciesList, levels = {}, {}
  local healthy = true
  for slot = 0, 5 do
    local mon = party(trainerId, slot)
    local speciesId = readSpecies(mon)
    if speciesId ~= 0 then
      speciesList[#speciesList + 1] = speciesId
      levels[#levels + 1] = F.r8(mon + S.Pokemon.level)
      local hp = F.r16(mon + S.Pokemon.hp)
      healthy = healthy and hp > 0 and hp == F.r16(mon + S.Pokemon.maxHP)
    end
  end
  return table.concat(speciesList, ","), levels, healthy
end

local function verifyRoster(label, trainerId, expected, lower, upper)
  local actual, levels, healthy = roster(trainerId)
  local bounded = #levels > 0
  for _, level in ipairs(levels) do bounded = bounded and level >= lower and level <= upper end
  if expected then F.check(label .. ": existing species and order", actual == expected, actual) end
  F.check(label .. ": every level within " .. lower .. "–" .. upper, bounded, table.concat(levels, ","))
  F.check(label .. ": initial HP recomputed to maximum", healthy)
  return table.concat(levels, ",")
end

-- The two strongest valid members are Lv50 and Lv25. Three quarters of the way up is 44,
-- raised to 90% of the strongest, so the reference is 45. Bosses use 95%, which gives 48. Their ace is at 113%.
-- `expected` is the whole roster, or the last member and how many others may join at random.
local function verifyTeam(label, trainerId, expected)
  local whole = type(expected) ~= "table" and expected or nil
  local result = verifyRoster(label, trainerId, whole, 39, 49)
  local actual, levels = roster(trainerId)
  if type(expected) == "table" then
    F.check(label .. ": evolved last member after up to " .. expected.extras .. " others",
      #levels >= 1 and #levels <= expected.extras + 1 and actual:match("(%d+)$") == tostring(expected.last), actual)
  end
  table.sort(levels)
  F.check(label .. ": one roll for the team, two levels either way",
    #levels > 0 and levels[#levels] - levels[1] <= 4, result)
  return result
end

-- `expected` is the whole roster, or the written one with some others before its last member.
local function verifyBoss(label, trainerId, expected, extras)
  local actual, levels, healthy = roster(trainerId)
  if extras then
    local first, ace = expected:match("^(.*),(%d+)$")
    local _, commas = actual:gsub(",", "")
    local _, written = expected:gsub(",", "")
    F.check(label .. ": up to " .. extras .. " others before the ace",
      actual:sub(1, #first + 1) == first .. "," and actual:match("(%d+)$") == ace
      and commas >= written and commas <= written + extras, actual)
    expected = nil
  end
  local result = table.concat(levels, ",")
  -- One battle in ten adds nobody, and then a grunt written with one Pokemon has only the ace.
  local bounded = #levels > 0
  for slot = 1, #levels - 1 do bounded = bounded and levels[slot] >= 46 and levels[slot] <= levels[#levels] end
  if expected then F.check(label .. ": existing species and order", actual == expected, actual) end
  F.check(label .. ": team from 46 to the ace", bounded, result)
  F.check(label .. ": ace at 55", #levels > 0 and levels[#levels] == 55, result)
  F.check(label .. ": initial HP recomputed to maximum", healthy)
  return result
end

local function battleResources(label)
  local heap, sprites = 0, 0
  local address = S.gHeap
  for _ = 1, 1024 do
    if F.r16(address) & 1 ~= 0 then heap = heap + (F.r32(address + 4) & 0x3FFFF) end
    address = F.r32(address + 12)
    if address == S.gHeap then break end
  end
  for i = 0, S.Sprite.count - 1 do
    if F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1 ~= 0 then sprites = sprites + 1 end
  end
  F.L(string.format("RESOURCES %s heap=%d sprites=%d", label, heap, sprites))
end

local function enemyAI()
  return F.r32(F.r32(S.gAiThinkingStruct) + S.AiThinkingStruct.aiFlags + 8)
end

local function checkOptions()
  F.press("Start", 2); F.idle(60)
  if not F.selectStartIcon(9) then return false end
  F.press("A", 2); F.idle(80)
  for i = 0, S.Task.count - 1 do
    local task = S.gTasks + i * S.Task.stride
    if F.r8(task + S.Task.isActive) ~= 0
      and (F.r32(task + S.Task.func) & ~1) == (S.Task_OptionMenuProcessInput & ~1) then
      local cursor = task + S.Task.data
      F.press("Up", 2); F.idle(18)
      local last = F.r16(cursor)
      F.press("Down", 2); F.idle(18)
      return last == 13 and F.r16(cursor) == 0
    end
  end
  return false
end

local function waitNextTurn()
  local initial = F.r16(S.gBattleTurnCounter)
  for _ = 1, 20 do -- Fight, once the abilities have had their say
    F.press("A", 2); F.idle(25)
    if (F.r32(S.gBattlerControllerFuncs) & ~1) == (S.HandleInputChooseMove & ~1) then break end
  end
  if (F.r32(S.gBattlerControllerFuncs) & ~1) ~= (S.HandleInputChooseMove & ~1) then return false end
  F.press("A", 2); F.idle(20) -- Psychic
  for i = 1, 3000 do
    if F.r16(S.gBattleTurnCounter) > initial then return true end
    if i % 25 == 1 then F.press("A", 2) else F.idle(1) end
  end
  return false
end

F.run(function()
  if not F.check("own v16 Continue reaches the field", F.boot()) then F.finish(); return end
  -- Prepare a disposable party. The lead is weaker than a fainted member.
  -- One empty slot, a higher-level PC mon and the special egg candidate exercise exclusions.
  for i = 0, 6 * S.Pokemon.size - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  createMon(species.alakazam, 25)
  createMon(species.alakazam, 20)
  createMon(species.raichu, 50)
  F.w16(party(0, 2) + S.Pokemon.hp, 0)
  script({0x7A, species.latias & 255, species.latias >> 8, 0x02}) -- giveegg
  F.idle(35)
  local box = F.r32(S.gPokemonStoragePtr) + 4
  createMon(species.alakazam, 99)
  for i = 0, 79 do F.w8(box + i, F.r8(party(0, 4) + i)) end
  for i = 0, S.Pokemon.size - 1 do F.w8(party(0, 4) + i, 0) end
  F.w8(S.gPartiesCount, 4)
  F.w8(party(0, 3) + S.Pokemon.level, 99)
  F.check("fixture has a fainted Lv50, an egg, empty slots and a Lv99 PC mon",
    F.r16(party(0, 2) + S.Pokemon.hp) == 0 and F.r8(party(0, 3) + 19) & 4 ~= 0
    and readSpecies(party(0, 4)) == 0 and readSpecies(box) == species.alakazam)
  -- The fixture has a traveling party. Select Hoenn as the campaign context
  -- for these Hoenn trainer scripts, leaving all level selection to the game.
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, 3)
  F.w32(S.gCurrentRegion, 3)
  flag(hoennChampion, false)
  var(legacyDifficulty, 2)
  local start = F.out .. "field.ss"
  client.savestate(start)

  F.check("Options navigates the 14 existing rows without difficulty or level-scaling toggles", checkOptions())

  local function atBattle(label, trigger, seed)
    client.loadstate(start)
    F.w32(S.gRngValue, seed or 0x427)
    trigger()
    local reached = awaitBattle()
    F.check(label .. ": real trainer battle begins", reached and (F.battleFlags() & 8) ~= 0)
    if reached then battleResources(label) end
    return reached
  end

  if atBattle("Calvin", function() trainerBattle(trainer.calvin) end) then
    local original = verifyTeam("Calvin", 1, {last = species.mightyena, extras = 4})
    F.check("Calvin looks for the best move", enemyAI() == 7, tostring(enemyAI()))
    verifyTraining("Calvin", 1, 8, 18, 38)
    -- Keep the fight going while exercising a genuine command/turn, and change
    -- the player's reference in the party only. Enemy level writes are never used.
    F.w8(party(0, 2) + S.Pokemon.level, 90)
    F.check("a real turn completes after changing the reference", waitNextTurn())
    local _, afterwards = roster(1)
    F.check("enemy level stays fixed during the turn", table.concat(afterwards, ",") == original)
  end

  -- Nature Power (267) is a natural move of Lotad from level 7. On plain ground it becomes Earthquake (89),
  -- but a young user gets Pound (1) or Swift (129) instead.
  for _, case in ipairs({{8, 1}, {20, 129}, {32, 129}, {33, 89}}) do
    local level, expected = case[1], case[2]
    local label = "Nature Power at level " .. level
    if atBattle(label, function() trainerBattle(trainer.calvin) end) then
      local foe = S.gBattleMons + S.BattlePokemon.size
      for slot = 0, 3 do F.w16(foe + S.BattlePokemon.moves + slot * 2, 267) end
      F.w8(foe + S.BattlePokemon.level, level)
      F.w16(foe + S.BattlePokemon.hp, F.r16(foe + S.BattlePokemon.maxHP))
      F.w8(S.gBattleEnvironment, 9) -- BATTLE_ENVIRONMENT_PLAIN
      local seen = {}
      F.press("A", 2); F.idle(25); F.press("A", 2)
      for i = 1, 900 do
        F.w16(foe + S.BattlePokemon.hp, F.r16(foe + S.BattlePokemon.maxHP))
        F.w16(S.gBattleMons + S.BattlePokemon.hp, F.r16(S.gBattleMons + S.BattlePokemon.maxHP))
        seen[F.r16(S.gCurrentMove)] = true
        if i % 25 == 1 then F.press("A", 2) else F.idle(1) end
      end
      F.check(label .. " becomes the attack of its age", seen[expected] and (expected == 89 or not seen[89]))
    end
  end

  -- The same turn with different random sequences shows how often each move is chosen. Each roll
  -- also gives the Trainer new levels and IVs.
  local intro = F.out .. "intro.ss"
  local function choices(label, id, rolls, lastMove)
    rolls = rolls or 1
    local foe = S.gBattleMons + S.BattlePokemon.size
    local count, most, total = {}, 0, rolls == 1 and 60 or rolls * 20
    for roll = 1, rolls do
      local inRoll, favourite = {}, 0 -- each roll brings other Pokemon, with their own best move
      client.loadstate(start)
      F.w32(S.gRngValue, 0x427 * roll)
      trainerBattle(id)
      for _ = 1, 3000 do
        if F.cb2() == (S.BattleMainCB2 & ~1) and F.r16(foe + S.BattlePokemon.maxHP) > 0 then break end
        F.idle(1)
      end
      client.savestate(intro)
      for seed = 1, total // rolls do
        client.loadstate(intro)
        F.w32(S.gRngValue, seed * 0x9E3779B1 & 0xFFFFFFFF)
        if not awaitBattle(lastMove) then break end
        F.idle(30)
        local move = F.r16(S.gChosenMoveByBattler + 2)
        count[move] = (count[move] or 0) + 1
        inRoll[move] = (inRoll[move] or 0) + 1
        favourite = math.max(favourite, inRoll[move])
      end
      most = most + favourite
    end
    local detail = {}
    for move, times in pairs(count) do detail[#detail + 1] = move .. "x" .. times end
    F.L("  " .. label .. " first moves " .. table.concat(detail, " "))
    return most * 100 // total, table.concat(detail, " ")
  end
  local often, detail = choices("Calvin", trainer.calvin, 3)
  F.check("Calvin usually, but not always, uses the best move", often >= 70 and often < 100, detail)
  -- Mightyena's moves without damage: Sand Attack (28), Howl (336) and Odor Sleuth (316).
  local function withoutDamage(text)
    return (" " .. text):match(" 28x") or (" " .. text):match(" 336x") or (" " .. text):match(" 316x")
  end
  _, detail = choices("Calvin after Howl", trainer.calvin, 3, 336)
  F.check("Calvin never spends two turns in a row without attacking", detail ~= "" and not withoutDamage(detail), detail)
  often, detail = choices("Sidney", 261)
  F.check("Sidney always uses the best move", often == 100, detail)
  -- Xatu, beside Claydol, is immune to Earthquake (move 89). Psychic also knocks out one of the two
  -- Alakazam, so Claydol picks it at times.
  _, detail = choices("Claydol", trainer.tateLiza, 4)
  local quakes = tonumber((" " .. detail):match(" 89x(%d+)")) or 0
  F.check("Claydol opens with Earthquake beside Xatu", quakes >= 54, detail)

  client.loadstate(start)
  for slot = 0, 5 do F.w8(party(0, slot) + S.Pokemon.level, 0) end
  trainerBattle(trainer.calvin)
  F.idle(240)
  F.check("a party with no valid levels stays in the field", F.ow() and F.cb2() ~= (S.BattleMainCB2 & ~1))
  for _ = 1, 16 do F.press("A", 2); F.idle(20) end
  F.check("the refusal releases field controls", F.ow() and F.ensureFree())

  local firstRoll
  if atBattle("Roxanne with old Hard bit", function() trainerBattle(trainer.roxanne) end) then
    firstRoll = verifyBoss("Roxanne normal", 1, "74,347,345,299", 2)
    F.check("Roxanne retains the normal AI flags", enemyAI() == 7, tostring(enemyAI()))
    verifyTraining("Roxanne", 1, 19, 19, 46)
  end
  if atBattle("Roxanne with old Easy bit", function() var(legacyDifficulty, 0); trainerBattle(trainer.roxanne) end, 0x711) then
    local secondRoll = verifyBoss("Roxanne later battle", 1, "74,347,345,299", 2)
    F.check("subsequent battle rolls separately", firstRoll ~= nil and secondRoll ~= firstRoll)
  end
  if atBattle("Roxanne while the player levels up", function()
    -- Use a genuinely Lv50 lead and place it one point below Lv51.
    createMon(species.alakazam, 50)
    for i = 0, S.Pokemon.size - 1 do F.w8(party(0, 0) + i, F.r8(party(0, 4) + i)) end
    for i = 0, S.Pokemon.size - 1 do F.w8(party(0, 4) + i, 0) end
    F.w8(S.gPartiesCount, 4)
    for badge = 0x94F, 0x956 do flag(badge, true) end
    local options = F.sb2() + S.SaveBlock2.optionsU16
    F.w16(options, F.r16(options) | (1 << 9)) -- Set style skips the switch prompt.
    local n = 51
    setExperience(party(0, 0), 6 * n * n * n // 5 - 15 * n * n + 100 * n - 141)
    trainerBattle(trainer.roxanne)
  end) then
    local _, before = roster(1)
    local foe = S.gBattleMons + S.BattlePokemon.size
    F.w16(foe + S.BattlePokemon.hp, 1)
    F.w16(party(1, 0) + S.Pokemon.hp, 1)
    F.press("A", 2)
    for _ = 1, 200 do
      if (F.r32(S.gBattlerControllerFuncs) & ~1) == (S.HandleInputChooseMove & ~1) then break end
      F.idle(1)
    end
    F.press("A", 2)
    local nextSentOut = false
    for i = 1, 4500 do
      if F.r8(party(0, 0) + S.Pokemon.level) == 51 and F.r16(S.gBattlerPartyIndexes + 2) ~= 0 then
        nextSentOut = true; break
      end
      if i % 23 == 1 then F.press("A", 2) else F.idle(1) end
    end
    F.check("the lead gains Lv51 in battle and the next opponent enters", nextSentOut,
      string.format("lead=%d opponentSlot=%d foeHP=%d turn=%d", F.r8(party(0, 0) + S.Pokemon.level),
        F.r16(S.gBattlerPartyIndexes + 2), F.r16(foe + S.BattlePokemon.hp), F.r16(S.gBattleTurnCounter)))
    local _, after = roster(1)
    F.check("reserve opponents keep their first rolls after the level-up",
      nextSentOut and before[2] == after[2] and before[3] == after[3])
  end
  if atBattle("Route 103 rival", function() trainerBattle(trainer.brendan) end) then
    verifyTeam("Brendan", 1, tostring(species.treecko))
  end
  if atBattle("Brawly", function() trainerBattle(trainer.brawly) end) then
    verifyBoss("Brawly", 1, "214,286,302,296", 2)
    verifyTraining("Brawly", 1, 19, 19, 47)
  end
  if atBattle("Team Aqua grunt", function() trainerBattle(trainer.aquaGrunt) end) then
    verifyBoss("Team Aqua grunt", 1, nil)
    verifyTraining("Team Aqua grunt", 1, 2, 4, 8)
  end
  if atBattle("Rustboro rival", function() trainerBattle(trainer.rival) end) then
    verifyBoss("Rustboro rival", 1, nil)
    verifyTraining("Rustboro rival", 1, 19, 19, 46)
  end
  if atBattle("Tate and Liza", function() trainerBattle(trainer.tateLiza) end) then
    F.check("gym battle is doubles", F.battlers() == 4 and F.battleFlags() & 1 ~= 0)
    verifyBoss("double gym roster", 1, "344,178,337,326,97,338")
    verifyTraining("Tate and Liza", 1, 22, 22, 54)
  end
  if atBattle("two trainers", function() trainerBattle(trainer.calvin, trainer.calvinRematch) end) then
    verifyTeam("first trainer in doubles", 1, {last = species.mightyena, extras = 2})
    verifyTeam("second trainer in doubles", 3, {last = species.mightyena, extras = 2})
  end
  if atBattle("Sidney", function() trainerBattle(trainer.sidney) end) then
    verifyBoss("Elite Four", 1, "262,275,332,342,229,359")
    verifyTraining("Elite Four", 1, 23, 23, 55)
  end
  if atBattle("Wallace", function() trainerBattle(trainer.wallace) end) then
    verifyBoss("Champion", 1, nil)
    verifyTraining("Champion", 1, 27, 27, 63)
    local _, levels = roster(1)
    F.check("champion has six opponents", #levels == 6)
  end
  if atBattle("Steven", function() trainerBattle(trainer.steven) end) then
    verifyBoss("Ultra Elite", 1, nil)
    verifyTraining("Ultra Elite", 1, 31, 31, 85)
  end
  if atBattle("Roxanne post-League rematch", function()
    flag(hoennChampion, true); var(legacyDifficulty, 0); trainerBattle(trainer.roxanne)
  end) then
    verifyBoss("Roxanne rematch", 1, "76,346,141,306,112,348")
    F.check("rematch retains its smarter AI flags", enemyAI() == 0x2400F, tostring(enemyAI()))
  end
  if atBattle("Battle Net Leader Sim", function()
    local bytes = {0x05}
    le32(bytes, S.BattleNet_EventScript_SimRoxanne)
    script(bytes)
  end) then
    verifyBoss("Leader Sim rematch", 1, "76,346,141,306,112,348")
  end
  if atBattle("Hoenn Cup, first round", function()
    -- The desk only opens in the League lobby. The rest is its own script, from
    -- the entry question to the battle. The seed gives a League trainer or a leader.
    flag(hoennChampion, true)
    F.w8(F.sb1() + 4, 16); F.w8(F.sb1() + 5, 10) -- SaveBlock1.location
    local bytes = {0x05}
    le32(bytes, S.RegionalTournament_EventScript_Play)
    script(bytes)
  end) then
    F.L("  cup opponent " .. F.r16(S.gTrainerBattleParameter + 2))
    verifyBoss("Hoenn Cup", 1, nil)
  end
  if atBattle("Battle Net scaling room", function() battleNet(0) end) then
    verifyTeam("Battle Net open", 1, nil)
  end
  if atBattle("Battle Net Lv50 room", function() battleNet(2) end) then
    verifyRoster("Battle Net fixed Lv50", 1, nil, 50, 50)
  end
  if atBattle("Battle Tower Open Level", function() frontier(1) end) then
    verifyTeam("Battle Tower Open", 1, nil)
  end
  if atBattle("Battle Tower Lv50", function() frontier(0) end) then
    verifyRoster("Battle Tower fixed Lv50", 1, nil, 50, 50)
  end
  F.finish()
end)
