-- RF-17. Fixtures prepare eligibility and the player's party. The item, movement,
-- battle, EXP, payment and Continue each use the normal engine entry points.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "VsSeekerRematch")
local B = require("bank_pc_lib")(F,S)

local mode = os.getenv("PW_SEEKER_CASE") or "fresh"
local rewardCase = os.getenv("PW_TRAINER_REWARD")
local phase7 = os.getenv("PW_PHASE7_CHAIN") == "1"
local seeker = 714
local buffer = S.gStringVar4 + 960

local function le16(bytes, value)
  bytes[#bytes + 1] = value & 255
  bytes[#bytes + 1] = value >> 8
end

local function le32(bytes, value)
  le16(bytes, value & 65535)
  le16(bytes, value >> 16)
end

local function script(bytes)
  for i, value in ipairs(bytes) do F.w8(buffer + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function setRecords(trainers, flags, clearFlags, clearTrainers)
  local bytes = {}
  for _, trainer in ipairs(trainers) do
    bytes[#bytes + 1] = 0x61
    le16(bytes, trainer)
  end
  for _, trainer in ipairs(clearTrainers or {}) do
    bytes[#bytes + 1] = 0x62
    le16(bytes, trainer)
  end
  for _, flag in ipairs(flags or {}) do
    bytes[#bytes + 1] = 0x29
    le16(bytes, flag)
  end
  for _, flag in ipairs(clearFlags or {}) do
    bytes[#bytes + 1] = 0x2A
    le16(bytes, flag)
  end
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(20)
end

local function awake()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function waitFor(predicate, key, limit)
  for i = 1, limit do
    if predicate() then return true end
    if key and i % 20 == 0 then F.press(key, 2) else F.idle(1) end
  end
  return predicate()
end

local function warp(group, map, x, y, allowMovement)
  local bytes = {0x39, group, map, 255}
  le16(bytes, x)
  le16(bytes, y)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0x27, 0x02
  script(bytes)
  return waitFor(function()
    local px, py = F.pos()
    return awake() and F.grp() == group and F.mapn() == map and (allowMovement or (px == x and py == y))
  end, "B", 900)
end

local function charge()
  return F.r8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter)
end

local function fixtureCharge(value)
  F.w8(F.sb1() + S.SaveBlock1.trainerRematchStepCounter, value)
end

local function offerCount() return F.r8(S.sOfferCount) end

local function offer(localId)
  for i = 0, offerCount() - 1 do
    local entry = F.r32(S.sOffers + i * 4)
    if ((entry >> 24) & 127) == localId then return entry & 4095 end
  end
end

local readResources
local function useSeeker()
  local registered = F.sb1() + S.SaveBlock1.registeredItem
  F.w16(registered, seeker)
  for i = 1, 7 do F.w16(registered + i * 2, 0) end
  F.press("Select", 2)
  local heap, sprites = 0, 0
  for _ = 1, 25 do
    F.idle(4)
    local h, n = readResources()
    heap, sprites = math.max(heap, h), math.max(sprites, n)
  end
  F.L(string.format("RESOURCES activation samples heap=%d sprites=%d", heap, sprites))
  return waitFor(awake, "B", 900)
end

local function seedRng(seed)
  local a, b, c, n = 0, 0, seed, 1
  for _ = 1, 16 do
    local result = (a + b + n) & 0xFFFFFFFF
    a, b, c, n = b ~ (b >> 9), (c * 9) & 0xFFFFFFFF,
      (result + ((c << 21) | (c >> 11))) & 0xFFFFFFFF, n + 1
  end
  for i, value in ipairs({a, b, c, n}) do F.w32(S.gRngValue + (i - 1) * 4, value) end
end

local function request(localId, extraId, seedOffset)
  for attempt = 1, 18 do
    fixtureCharge(100)
    seedRng(0x4510 + attempt + (seedOffset or 0))
    if not useSeeker() or charge() ~= 0 then return false end
    if offer(localId) and (not extraId or offer(extraId)) then return true end
  end
  return false
end

local function mon(slot) return S.gParties + slot * S.Pokemon.size end

local function createMon(species, level, move, item)
  local bytes = {0x23}
  le32(bytes, S.ScrCmd_createmon | 1)
  bytes[#bytes + 1], bytes[#bytes + 2] = 0, 6
  le16(bytes, species)
  le16(bytes, level)
  le32(bytes, (item and 1 or 0) | (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  if item then le16(bytes,item) end
  for _, value in ipairs({move, 0, 0, 0}) do le16(bytes, value) end
  bytes[#bytes + 1] = 0x02
  script(bytes)
  F.idle(25)
end

local function prepare()
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  -- Four badges in each region.
  setRecords({}, {0x94F, 0x950, 0x951, 0x952, 0xA4B, 0xA4C, 0xA4D, 0xA4E,
                  0x63F8, 0x63F9, 0x63FA, 0x63FB})
  local attack = mode == "double" and 605 or 585 -- Dazzling Gleam hits both foes.
  createMon(150, 50, attack, rewardCase == "coin" and 466 or nil)
  createMon(150, 50, attack)
  for slot = 0, 1 do
    F.w16(mon(slot) + 86, 700)
    F.w16(mon(slot) + 88, 700)
    F.w16(mon(slot) + 96, 999) -- Special Attack for decisive hits through the real battle.
    F.w16(mon(slot) + 94, 999) -- Speed.
  end
  if F.itemCount(seeker) == 0 then script({0x44, 202, 2, 1, 0, 0x02}); F.idle(25) end
end

readResources = function()
  local heap, sprites, address = 0, 0, S.gHeap
  for _ = 1, 1024 do
    if F.r16(address) & 1 ~= 0 then heap = heap + (F.r32(address + S.MemBlock.size) & S.MemBlock.sizeMask) end
    address = F.r32(address + S.MemBlock.next)
    if address == S.gHeap then break end
  end
  for i = 0, S.Sprite.count - 1 do
    if F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1 ~= 0 then sprites = sprites + 1 end
  end
  return heap, sprites
end

local function resources(label)
  local heap, sprites = readResources()
  F.L(string.format("RESOURCES %s heap=%d sprites=%d", label, heap, sprites))
end

local function inBattle()
  return F.cb2() == (S.BattleMainCB2 & ~1) and F.battlers() >= 2
end

local function activeBattle()
  if not inBattle() then return false end
  local controller = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, action in ipairs(S.ActionInputFunctions) do
    if controller == (action & ~1) then return true end
  end
  return false
end

local function foeLevels()
  local levels = {}
  for slot = 6, 11 do
    local level = F.r8(mon(slot) + S.Pokemon.level)
    if level ~= 0 then levels[#levels + 1] = level end
  end
  return levels
end

local function getBattleState()
  local foe = S.gBattleMons + S.BattlePokemon.size
  return string.format("callback=%08X state=%08X outcome=%d turn=%d HP=%d move=%d pp=%d cursor=%d/%d",
    F.cb2(), F.r32(S.gBattlerControllerFuncs) & ~1, F.outcome(), F.r16(S.gBattleTurnCounter),
    F.r16(foe + S.BattlePokemon.hp), F.r16(S.gBattleMons + S.BattlePokemon.moves),
    F.r8(S.gBattleMons + S.BattlePokemon.pp), F.r8(S.gActionSelectionCursor), F.r8(S.gMoveSelectionCursor))
end

-- Whether a buffer shows the start of a ROM line. The battle window places its own breaks and
-- non-breaking spaces (0x39), so they all count as a space. A line stops at its first other code.
local function plain(byte) return (byte == 0x39 or byte == 0xFA or byte == 0xFB or byte == 0xFE) and 0 or byte end

local function holdsLine(buffer, size, address)
  local line, shown = {}, {}
  for i = 0, 23 do
    local byte = plain(F.r8(address + i))
    if byte >= 0xF7 then break end
    line[#line + 1] = string.char(byte)
  end
  for i = 0, size - 1 do shown[#shown + 1] = string.char(plain(F.r8(buffer + i))) end
  return #line > 0 and table.concat(shown):find(table.concat(line), 1, true) ~= nil
end

local speeches = {
  hoenn = {"Route102_Text_CalvinRematchIntro", "Route102_Text_CalvinRematchDefeated"},
  kanto = {"Route3_Text_BenRematchIntro", "Route3_Text_BenDefeat"},
  sinnoh = {"Route202_Text_TristanIntro", "Route202_Text_TristanDefeat"},
  sinnohTeam = {"Route203_Text_DallasIntro", "Route203_Text_DallasDefeat"},
  cave = {"VictoryRoad_1F_Text_EdgarIntro", "VictoryRoad_1F_Text_EdgarDefeat"},
  johto = {"SproutTower_Text_SageLi_Seen", "SproutTower_Text_SageLi_Beaten"},
  gym = {"RustboroCity_Gym_Text_RoxannePreRematch", "RustboroCity_Gym_Text_RoxanneRematchDefeat"},
  lorelei = {"VSSeeker_Text_LoreleiIntro", "VSSeeker_Text_LoreleiDefeat"},
  koga = {"VSSeeker_Text_KogaIntro", "FuchsiaCity_Gym_Text_RematchDefeat"},
  double = {"Route117_Text_MegRematchIntro", "Route117_Text_MegRematchDefeat"},
  rival = {"VictoryRoad_1F_Text_WallyIntro", "VictoryRoad_1F_Text_WallyDefeat"},
  story = {"MeteorFalls_StevensCave_Text_MyPredictionCameTrue", "MeteorFalls_StevensCave_Text_StevenDefeat"},
}
speeches.last = speeches.kanto

local function displayedRewardText()
  local text = {}
  for i=0,127 do
    local byte=F.r8(S.gDisplayedStringBattle+i)
    if byte==255 then break
    elseif byte>=161 and byte<=170 then text[#text+1]=string.char(48+byte-161)
    elseif byte>=187 and byte<=212 then text[#text+1]=string.char(65+byte-187)
    elseif byte>=213 and byte<=238 then text[#text+1]=string.char(97+byte-213)
    else text[#text+1]=" " end
  end
  return table.concat(text)
end

local function finishBattle(originalLevels)
  local lastTurn, stable = -1, true
  local rewardText
  local defeatLine, defeatSaid = F.r32(S.gTrainerBattleParameter + 8), false
  local budget = (mode == "story" or phase7) and 24000 or 12500
  for frame = 1, budget do
    if awake() then return true, stable, rewardText, defeatSaid end
    if not defeatSaid and defeatLine ~= 0 and F.outcome() == 1 and inBattle()
     and holdsLine(S.gDisplayedStringBattle, 200, defeatLine) then
      defeatSaid = true
      F.idle(100)
      F.shot("defeat_line")
    end
    if rewardCase and not rewardText and inBattle() and F.outcome() == 1 then
      local text = displayedRewardText()
      if text:find("Wallet",1,true) or text:find("for winning",1,true) then
        rewardText = text
        F.idle(120)
        F.shot("trainer-payout")
      end
    end
    local turn = F.r16(S.gBattleTurnCounter)
    if activeBattle() and turn ~= lastTurn then
      lastTurn = turn
      stable = stable and table.concat(foeLevels(), ",") == originalLevels
      F.L(getBattleState())
      if turn <= 1 then F.shot("turn_" .. turn) end
    end
    if frame % 16 == 1 then
      if F.cb2() == S.CB2_UpdatePartyMenu then
        F.press("B", 2) -- Decline the normal Shift-mode switch.
      elseif activeBattle() and F.r8(S.gActionSelectionCursor) ~= 0 then
        F.press("Left", 2)
      else
        F.press("A", 2)
      end
    else
      F.idle(1)
    end
  end
  F.shot("battle_timeout")
  return false, stable, rewardText, defeatSaid
end

local function experience(slot)
  local address = mon(slot)
  local growthOffset = 32 + F.r8(S.sSubstructOffsets + F.r32(address) % 24) * 12
  return (F.r32(address + growthOffset + 4) ~ F.r32(address) ~ F.r32(address + 4)) & 0x1FFFFF
end

local function foeSpecies()
  local found = {}
  for slot = 6, 11 do
    local address = mon(slot)
    local growthOffset = 32 + F.r8(S.sSubstructOffsets + F.r32(address) % 24) * 12
    if F.r8(address + S.Pokemon.level) ~= 0 then
      found[(F.r32(address + growthOffset) ~ F.r32(address) ~ F.r32(address + 4)) & 0x7FF] = true
    end
  end
  return found
end

local function localFlag(flag)
  return F.r8(F.sb1() + S.SaveBlock1.flags + flag // 8) & (1 << (flag % 8)) ~= 0
end

local function battle(localId, direction, expected, doubles)
  local money, lead, bench, bank = F.money(), experience(0), experience(1), B.word()
  local group, map = F.grp(), F.mapn()
  F.face(direction)
  F.press("A", 2)
  if mode ~= "ordinary" then
    local speech = speeches[mode]
    local said = waitFor(function()
      return not awake() and F.r32(S.gTrainerBattleParameter + 4) == S[speech[1]]
        and holdsLine(S.gStringVar4, 200, S[speech[1]])
    end, nil, 200)
    F.check("the trainer speaks before the rematch", said and F.ow(), speech[1])
    F.check("the rematch loads its defeat line", F.r32(S.gTrainerBattleParameter + 8) == S[speech[2]], speech[2])
    F.idle(150)
    F.shot("intro_line")
  end
  if not F.check(mode .. " real battle starts", waitFor(activeBattle, "A", 2400),
      "pending=" .. offerCount() .. " trainer=" .. F.r16(S.gTrainerBattleParameter + 2)) then return end
  F.L(string.format("SETUP hp=%d atk=%d spatk=%d move=%d pp=%d enemy=%d",
    F.r16(S.gBattleMons + S.BattlePokemon.hp), F.r16(S.gBattleMons + S.BattlePokemon.attack),
    F.r16(S.gBattleMons + S.BattlePokemon.spAttack), F.r16(S.gBattleMons + S.BattlePokemon.moves),
    F.r8(S.gBattleMons + S.BattlePokemon.pp), F.r16(S.gBattleMons + S.BattlePokemon.size)))
  if mode == "sinnohTeam" then
    local foes = foeSpecies()
    F.check("with 8 badges the Shinx trainer brings Luxray, Bibarel, Golem and Staraptor", foes[405] and foes[400] and foes[76] and foes[398])
  end
  local levels = foeLevels()
  local bounded = #levels > 0
  for _, level in ipairs(levels) do bounded = bounded and level >= 43 and level <= 57 end
  F.check("original opponent and battle format", F.r16(S.gTrainerBattleParameter + 2) == expected
      and F.battlers() == (doubles and 4 or 2), "trainer=" .. F.r16(S.gTrainerBattleParameter + 2))
  if mode ~= "ordinary" then F.check("scaled enemy levels are within 43–57", bounded, table.concat(levels, ",")) end
  resources("battle")
  local levelList = table.concat(levels, ",")
  local returned, stable, rewardText, defeatSaid = finishBattle(levelList)
  F.check("battle returns safely to same field", returned and F.outcome() == 1 and F.grp() == group and F.mapn() == map,
    getBattleState())
  F.check("opponent levels stay fixed during battle", stable)
  if mode ~= "ordinary" then F.check("the defeated trainer speaks at the end of the battle", defeatSaid) end
  if not doubles and mode ~= "ordinary" then
    local deltaLead, deltaBench = experience(0) - lead, experience(1) - bench
    local totals = deltaLead .. "/" .. deltaBench
    if F.r8(mon(0) + S.Pokemon.level) ~= F.r8(mon(1) + S.Pokemon.level) then
      F.check("both earn EXP even when the participant levels up first", deltaLead > deltaBench and deltaBench > 0, totals)
    else
      F.check("participant and observer earn the expected EXP proportions", deltaLead > 0
        and math.abs(deltaBench - deltaLead * 3 / 4) <= #levels * 3, totals)
    end
  end
  if rewardCase then
    -- Unscaled final party levels from trainers.party. Amulet Coin doubles the single prize.
    local totals = {[318]=80,[328]=432,[329]=480,[287]=544}
    local amount = totals[expected] * (rewardCase=="coin" and 2 or 1)
    local wallet = math.min(amount,999999-money)
    local saved = math.min(amount-wallet,999999999-(bank&0x3FFFFFFF))
    F.check("victory credits the expected wallet and bank amounts",
      F.money()==money+wallet and B.word()==bank+saved,
      string.format("reward=%d wanted=%d/%d actual=%d/%d", amount,wallet,saved,F.money()-money,B.word()-bank))
    F.check("victory reports the amounts actually credited", rewardText and
      (saved>0 and wallet>0 and rewardText:match("Wallet%D*"..wallet.."%D+Bank%D*"..saved.."%f[%D]")
       or (saved==0 or wallet==0) and rewardText:match("got%D*"..(wallet+saved).."%D+for winning")), rewardText)
    F.idle(90)
    F.check("returning to the field does not credit the victory again",F.money()==money+wallet and B.word()==bank+saved)
  else
    F.check("normal money reward is paid in cash", F.money() > money and B.word() == bank, money .. " -> " .. F.money())
  end
  F.check("completed offer is removed", offer(localId) == nil)
  return levelList
end

local function saveContinue()
  F.press("Start", 2); F.idle(55)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 8 do F.press("A", 2); F.idle(100) end
  F.idle(300)
  client.reboot_core()
  F.idle(240)
  return F.boot(nil, true)
end

local locations = {
  hoenn = {0, 17, 33, 15, 2, "Up", 318, 328, {615, 0x953}},
  kanto = {37, 21, 17, 5, 9, "Up", 1097, 1109, {1113, 1123, 1124, 1114, 1098, 1115, 1125}},
  sinnoh = {102, 4, 4, 14, 1, "Up", 1806, 1806, {}},
  sinnohTeam = {102, 9, 28, 19, 4, "Up", 1814, 1814, {}},
  last = {37, 21, 17, 5, 9, "Up", 1097, 1481, {1113, 1123, 1124, 1114, 1098, 1115, 1125,
      1109, 1480, 1481, 0xA4F, 0xA50, 0xA51}},
  cave = {24, 43, 33, 23, 1, "Up", 79, 79, {}},
  johto = {78, 8, 11, 4, 4, "Up", 860, 860, {}},
  gym = {11, 3, 5, 3, 1, "Up", 265, 265, {320, 321}},
  lorelei = {67, 4, 7, 5, 1, "Up", 1406, 1712, {0xA48}},
  koga = {45, 3, 7, 14, 7, "Up", 1088, 1414, {0xA49}},
  double = {0, 32, 43, 7, 19, "Up", 287, 287, {}},
  rival = {24, 43, 2, 25, 4, "Up", 519, 519, {}},
  story = {24, 107, 19, 4, 1, "Up", 804, 804, {}},
}

local function testBattle()
  local l = locations[mode]
  local trainers, flags = {l[7]}, {}
  for _, value in ipairs(l[9]) do
    if value >= 0x948 then flags[#flags + 1] = value
    else trainers[#trainers + 1] = value end
  end
  if mode == "sinnoh" then flags = {0x6C78, 0x6C79, 0x6C7A} end
  if mode == "sinnohTeam" then for badge = 0, 7 do flags[#flags + 1] = 0x6C78 + badge end end
  if mode == "gym" then flags[#flags + 1] = 0xA5 end
  if mode == "story" then flags[#flags + 1] = 0x4F8 end
  if mode == "rival" then
    flags[#flags + 1] = 0x7E
    F.w16(F.sb1() + S.SaveBlock1.vars + (0x40C3 - 0x4000) * 2, 1)
  end
  local clear = ({lorelei = {0xACC, 0xD14}, rival = {0x35A}, koga = {0xA4F}})[mode]
  setRecords(trainers, flags, clear)
  if not F.check("warp to original trainer", warp(l[1], l[2], l[3], l[4])) then return end
  F.idle(50)
  if not F.check("loaded party and Buscapelea available", F.r8(S.gPartiesCount) == 2 and F.itemCount(seeker) == 1) then return end

  if not F.check("normal use obtains the defeated trainer's offer", request(l[5], mode == "kanto" and 7 or nil),
      "charge=" .. charge() .. " offers=" .. offerCount()) then return end
  F.check("activation consumes charge", charge() == 0)
  resources("field after activation")
  if mode == "double" then F.check("the two objects share one offer", offer(20) == nil) end
  local first = battle(l[5], l[6], l[8], mode == "double")
  if mode == "kanto" then F.check("the other accepted offer survives", offer(7) ~= nil) end
  if mode == "gym" then F.check("badge and unique TM flags remain set", localFlag(0x94F) and localFlag(0xA5)) end
  if mode == "lorelei" then F.check("original house dialogue state is untouched", not localFlag(0xD14)) end
  if mode == "koga" then F.check("the League rematch grants no Fuchsia badge", not localFlag(0xA4F)) end
  if mode == "rival" then
    F.check("Wally's story state stays at 1", F.r16(F.sb1() + S.SaveBlock1.vars + (0x40C3 - 0x4000) * 2) == 1)
  end
  if (mode == "hoenn" or mode == "last") and first then
    prepare()
    if F.check("an offer can be obtained again", request(l[5], nil, mode == "last" and 0x71 or 0)) then
      local second = battle(l[5], l[6], mode == "last" and 1481 or 329, false)
      F.check("the next rematch rolls new levels", second and first ~= second, first .. " -> " .. tostring(second))
    end
  end
end

local function ordinaryTrainerReward()
  local l = locations.hoenn
  setRecords({}, {}, {}, {318})
  if not F.check("reaches the original trainer for the first ordinary battle",warp(l[1],l[2],l[3],l[4])) then return end
  battle(l[5],l[6],318,false)
  if phase7 then
    F.check("returns to the chalet with the same six Pokémon and both daycare banks occupied",
      B.warp(101,1,2,8) and B.saveContinue() and F.r8(S.gPartiesCount)==6
        and F.r32(F.sb1()+S.SaveBlock1.daycare+280)~=0 and F.r32(F.sb3()+S.SaveBlock3.route5DayCareMon)~=0)
  end
end

local function phase7Interest()
  if not (B.openBank(false) and B.await(B.bank,"A")) then return false end
  local account = B.word()
  local balance = account & 0x3FFFFFFF
  local paid = F.r32(F.sb2()+S.SaveBlock2.bankInterestDay)
  local clock = F.sb2()
  F.w8(clock+16,F.r8(clock+16)//30*30+29); F.w8(clock+17,59); F.w8(clock+18,0)
  F.idle(65)
  F.shot("interest-before-trainer-award")
  return account & 0xC0000000==0x80000000 and balance>0
    and B.word()==account+balance//50 and F.r32(F.sb2()+S.SaveBlock2.bankInterestDay)==paid+1
    and B.leaveBank(false)
end

local function fresh()
  F.check("new game holds exactly one fully charged Buscapelea", F.itemCount(seeker) == 1 and charge() == 100)
end

local function chargeTest()
  if not F.check("warp to clear Route 101 path", warp(0, 16, 8, 10)) then return end
  fixtureCharge(100)
  F.idle(40)
  F.check("empty valid activation consumes full charge", useSeeker() and charge() == 0 and offerCount() == 0,
    "charge=" .. charge() .. " offers=" .. offerCount() .. " lock=" .. F.r8(S.sLockFieldControls))
  F.check("attempt at low charge preserves the counter", useSeeker() and charge() == 0)
  local steps = 0
  for i = 1, 101 do
    if not F.step(i % 2 == 1 and "Down" or "Up") then break end
    steps = steps + 1
    if i == 99 or i >= 100 then
      F.check("walking " .. i .. " steps saturates at 100", charge() == math.min(i, 100), charge())
    end
  end
  F.check("101 actual steps completed", steps == 101, steps)
  fixtureCharge(73)
  F.check("warp to Johto preserves charge", warp(75, 0, 6, 7) and charge() == 73, charge())
  F.check("Johto increments charge", F.step("Down") and charge() == 74, charge())
  F.check("warp to Kanto preserves charge", warp(37, 0, 9, 8) and charge() == 74, charge())
  F.check("Kanto increments charge", F.step("Down") and charge() == 75, charge())
  F.check("normal Save and Continue preserve charge", saveContinue() and charge() == 75 and F.itemCount(seeker) == 1, charge())
end

local function leagueTest()
  setRecords({261, 1086, 1406}, {0x4FB, 0xA48, 0xA49, 0xA4A})
  F.w16(F.sb1() + S.SaveBlock1.vars + (0x409C - 0x4000) * 2, 1)
  for _, location in ipairs({{16, 0, 6, 6}, {99, 5, 6, 16}, {35, 75, 6, 15}}) do
    if F.check("enter the League circuit " .. location[1], warp(location[1], location[2], location[3], location[4], true)) then
      fixtureCharge(100)
      F.check("the League refuses activation and preserves charge", useSeeker() and charge() == 100 and offerCount() == 0)
    end
  end
end

local function giftTest()
  F.check("one Buscapelea before the original gift", F.itemCount(seeker) == 1)
  if not F.check("enter Vermilion Pokémon Center", warp(43, 1, 6, 5)) then return end
  for _ = 1, 2 do
    F.face("Up"); F.press("A", 2); F.idle(60)
    F.check("original giver responds and keeps one copy", not awake()
      and waitFor(awake, "A", 1500) and F.itemCount(seeker) == 1)
  end
end

local function pendingTest()
  setRecords({1097, 1123, 1124, 1114, 1098, 1115, 1125}, {}, {}, {1113})
  if not F.check("enter Route 3 with distinct eligibility", warp(37, 21, 17, 5)) then return end
  if not F.check("two trainers can accept independently in one activation", request(9, 7)) then return end
  F.check("visible unfought Colton receives no offer", offer(8) == nil)
  F.check("defeated trainers beyond the screen receive no offer", offer(2) == nil and offer(4) == nil)
  local steps = 0
  for i = 1, 100 do
    if not F.step(i % 2 == 1 and "Down" or "Up") then break end
    steps = steps + 1
    if i == 99 then F.check("offers survive step 99", charge() == 99 and offer(9) and offer(7)) end
  end
  F.check("step 100 clears the offers", steps == 100 and charge() == 100 and offerCount() == 0)
  if not F.check("can accept again after expiry", request(9)) then return end
  if not F.check("leaving map clears offers and preserves charge", warp(37, 0, 9, 8) and offerCount() == 0 and charge() == 0) then return end
  if not F.check("return to Route 3 keeps the offers expired", warp(37, 21, 17, 5) and offerCount() == 0) then return end
  if not F.check("obtain an offer before saving", request(9)) then return end
  F.check("Save, reboot and Continue clear offers and preserve charge", saveContinue() and charge() == 0 and offerCount() == 0)
end

F.run(function()
  if not F.check("boot to field", mode == "fresh" and F.boot(25, true) or mode ~= "fresh" and F.boot()) then
    F.finish(); return
  end
  if mode == "fresh" then
    fresh()
  else
    F.check("older own v16/AMND save loads", F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION and F.r32(F.sb2() + 0xF2C) == 0x444E4D41)
    if phase7 then
      if not F.check("the domestic bank credits one day of 2 percent before the actual battle",phase7Interest()) then F.finish(); return end
      setRecords({}, {0x94F, 0x950, 0x951, 0x952})
    else
      prepare()
    end
    if rewardCase and not phase7 then
      local cash = rewardCase=="wallet-full" and 999999 or 420
      local funds = rewardCase=="bank-near-cap" and 999999990 or 200
      B.put(cash,funds)
      if rewardCase=="disabled" then F.w32(F.sb2()+S.SaveBlock2.bankAccount,B.word()|0x40000000) end
    end
    if mode == "charge" then chargeTest()
    elseif mode == "league" then leagueTest()
    elseif mode == "gift" then giftTest()
    elseif mode == "pending" then pendingTest()
    elseif mode == "ordinary" then ordinaryTrainerReward()
    else testBattle() end
  end
  F.finish()
end)
