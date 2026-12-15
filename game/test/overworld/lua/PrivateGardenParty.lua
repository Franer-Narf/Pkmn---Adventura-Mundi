-- Disposable party fixtures, real door, field, menu, storage and save inputs.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateGardenParty")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)
local group, ground, garden = 101, 1, 3

local function bytes(addr, n)
  local t = {}
  for i = 0, n - 1 do t[#t + 1] = string.char(F.r8(addr + i)) end
  return table.concat(t)
end
local function mon(slot) return S.gParties + slot * S.Pokemon.size end
local function identity(slot) return bytes(mon(slot), 8) end
local function teamSize() return F.r8(S.gPartiesCount) end
local function followerSlot() return F.r8(F.sb2() + S.SaveBlock2.followerSlot) end
local function at(map, x, y)
  local px, py = F.pos()
  return F.grp() == group and F.mapn() == map and B.unlocked() and (not x or (x == px and y == py))
end

local function script(code)
  local buffer, ctx = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i = 1, #code do F.w8(buffer + i - 1, code:byte(i)) end
  F.w8(ctx, 0)
  F.w8(ctx + 1, 1)
  F.w32(ctx + 4, 0)
  F.w32(ctx + S.ScriptCtx.scriptPtr, buffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(25)
end

local function prepare(entries)
  for i = 0, 6 * S.Pokemon.size - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  for slot, e in ipairs(entries) do
    if e.egg then
      script(string.pack("<BI2B", 0x7A, e[1], 2))
    else
      script(string.pack("<BI4BBI2I2I4I2I2B",
        0x23, S.ScrCmd_createmon | 1, 0, 6, e[1], 35, (1 << 21) | (1 << 4),
        e.female and 254 or 0, e.shiny and 0 or 2, 2))
      if e.clone then
        local copied = bytes(mon(e.clone - 1), S.Pokemon.size)
        for i = 1, #copied do F.w8(mon(slot - 1) + i - 1, copied:byte(i)) end
      end
      if e.faint then F.w16(mon(slot - 1) + S.Pokemon.hp, 0) end
    end
  end
  F.w8(F.sb2() + S.SaveBlock2.followerSlot, 0)
  return teamSize() == #entries
end

local function expectedFromParty()
  local expected = {}
  for slot = 0, teamSize() - 1 do
    local p = mon(slot)
    if F.r8(p + 19) & 4 == 0 then
      local pid, ot = F.r32(p), F.r32(p + 4)
      local offset = F.r8(S.sSubstructOffsets + pid % 24)
      expected[slot] = (F.r32(p + 32 + offset * 12) ~ pid ~ ot) & 0x7FF
    end
  end
  return expected
end

local function actors()
  local residents, companions, count = {}, 0, 0
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(obj) & 1 ~= 0 then
      count = count + 1
      local id = F.r8(obj + S.ObjectEvent.localId)
      if id == 254 then companions = companions + 1 end
      if id >= 128 and id < 134 then
        local slot = id - 128
        if residents[slot] then return nil end
        local sprite = S.gSprites + F.r8(obj + 0x23) * S.Sprite.stride
        residents[slot] = {
          x = F.rs16(obj + S.ObjectEvent.x) - 7, y = F.rs16(obj + S.ObjectEvent.y) - 7,
          gfx = F.r16(obj + S.ObjectEvent.graphicsId),
          palette = F.r16(sprite + 4) >> 12, size = F.r16(sprite + 2) >> 14,
          live = F.r8(sprite + S.Sprite.inUse) & 1 ~= 0,
          visible = F.r8(obj + S.ObjectEvent.flags1) & 0x60 == 0,
        }
      end
    end
  end
  return residents, companions, count
end

local function inspect(expected, exact, requireVisible)
  local residents, companions, count = actors()
  if not residents or companions ~= 0 then return false end
  local occupancy, n = {}, 0
  local px, py = F.pos()
  for slot, obj in pairs(residents) do
    local cell = obj.y * 20 + obj.x
    if expected[slot] == nil or not obj.live or (requireVisible and not obj.visible)
      or (obj.gfx & (exact and 0x7FFF or 0x0FFF)) ~= expected[slot]
      or obj.x < 7 or obj.x > 12 or obj.y < 8 or obj.y > 11 or occupancy[cell]
      or (obj.x == px and obj.y == py) then
      F.L(string.format("slot=%d expected=%s gfx=%04x sprite=%s pos=(%d,%d) player=(%d,%d)",
        slot, tostring(expected[slot]), obj.gfx, tostring(obj.live), obj.x, obj.y, px, py))
      return false
    end
    occupancy[cell] = true
    n = n + 1
  end
  for slot in pairs(expected) do if not residents[slot] then return false end end
  return count == n + 1, residents
end

local function expectedGraphics(entries)
  local expected = {}
  for i, e in ipairs(entries) do
    if not e.egg then
      expected[i - 1] = e[1] | 0x4000 | (e.shiny and 0x2000 or 0) | (e.female and 0x1000 or 0)
    end
  end
  return expected
end

local function enter()
  if not F.route({{6,8},{6,2}}, "garden-door") then return false end
  F.press("Up", 18)
  return B.await(function() return at(garden, 10, 4) end, nil, 900)
end
local function leave()
  if not F.leg(10,4) then return false end
  F.press("Up", 18)
  return B.await(function() return at(ground, 6, 2) end, nil, 900)
end
local function openParty()
  B.tap("Start", 55)
  if not F.selectStartIcon(1) then return false end
  B.tap("A", 95)
  return F.cb2() == (S.CB2_UpdatePartyMenu & ~1)
end
local function closeParty()
  return B.await(function() return at(garden) end, "B", 700)
end
local function setTime(minute)
  F.w16(F.sb2() + 14, 0)
  F.w8(F.sb2() + 16, minute)
  F.w8(F.sb2() + 17, 0)
  F.idle(340)
end

local function tryTalkToResident(expected)
  if not F.leg(10, 7) then return false end
  -- Wait along the north path and face a resident that wanders next to it.
  for _ = 1, 24 do
    local residents = actors()
    local obj = residents and residents[0]
    if obj and obj.y == 8 and F.leg(obj.x, 7) then
      F.face("Down")
      residents = actors()
      local nextToPlayer = residents and residents[0]
      local x, y = F.pos()
      if nextToPlayer and nextToPlayer.x == x and nextToPlayer.y == y + 1 and y == 7 then
        F.w16(S.gSpecialVar_LastTalked, 0)
        B.tap("A", 45)
        return at(garden) and F.r16(S.gSpecialVar_LastTalked) == 0 and inspect(expected, true)
      end
    end
    F.idle(125)
  end
  return false
end

local function teams()
  local configs = {
    {{25}},
    {{25}, {25, female=true, shiny=true}, {961}},
    {{25}, {25, clone=1}, {263}, {280, female=true}, {6}, {133}},
    {{25}, {133, egg=true}, {25, female=true, shiny=true}, {280, female=true, faint=true}, {6}, {263}},
    {{25}, {133, egg=true}, {280, egg=true}, {961, faint=true}, {263, egg=true}, {6}},
  }
  for i, entries in ipairs(configs) do
    local expected = expectedGraphics(entries)
    if not F.check("actual door entry, expected party slots and exact graphics for fixture " .. i,
      prepare(entries) and enter() and inspect(expected, true) and followerSlot() == 0) then return end
    if i == 1 or i == 2 or i == 3 then
      F.leg(10, 7)
      F.shot("party-"..i)
    end
    if i == 1 then
      F.check("A beside a resident starts neither follower dialogue nor encounter", tryTalkToResident(expected))
    end
    if i == 3 then
      F.check("two identical fixtures have separate slot objects despite matching PID and OT",
        identity(0) == identity(1) and inspect(expected, true))
    end
    if i == 2 then
      local a, b = identity(0), identity(2)
      if not F.check("opens the real party menu beside the residents", openParty()) then return end
      B.tap("A",40)
      if not F.check("selects the original party switch action", F.selectPartyAction(1)) then return end
      B.tap("A",40)
      B.tap("Down")
      B.tap("Down")
      B.tap("A",90)
      expected[0], expected[2] = expected[2], expected[0]
      if not F.check("reordering updates the resident assigned to each active slot on menu exit",
          closeParty() and identity(0) == b and identity(2) == a and inspect(expected, true)) then return end
      if not F.check("reopens the party to select the shiny follower", openParty()) then return end
      for _ = 1, 5 do
        if F.r8(S.gPartyMenu+9)==1 then break end
        B.tap(F.r8(S.gPartyMenu+9) > 1 and "Up" or "Down")
      end
      B.tap("A",40)
      if not F.check("the original follow action changes selection without adding a seventh object", F.selectPartyAction(28)) then return end
      B.tap("A",55)
      B.tap("A",35)
      if not F.check("changing the selected follower retains the same active-party objects",
          closeParty() and followerSlot() == 2 and inspect(expected, true)) then return end
    end
    if not F.check("returns to the chalet through the real door for fixture "..i,
      leave() and F.leg(6,3) and follower.visibleCount() == 1) then return end
    if i == 2 then
      local obj = follower.displayed()
      F.check("the manually selected shiny female returns as the ordinary follower",
        obj ~= nil and F.r16(obj + S.ObjectEvent.graphicsId) == expected[1] and followerSlot() == 2)
      F.shot("follower-restored")
      if not F.check("selected Pokémon remains represented after fainting",
        enter() and (function() F.w16(mon(1)+S.Pokemon.hp,0); return inspect(expected,true) end)()) then return end
      if not F.check("ordinary fallback returns outside while the fainted choice stays selected",
        leave() and F.leg(6,3) and followerSlot()==2 and (function()
          local backup = follower.displayed()
          return backup ~= nil and F.r16(backup + S.ObjectEvent.graphicsId)==expected[0]
        end)()) then return end
    end
  end
end

local function stress()
  local expectedTeam = {{249}, {250, shiny=true}, {208}, {321, shiny=true}, {382}, {384, shiny=true}}
  local expected = expectedGraphics(expectedTeam)
  if not F.check("six large species spawn through the actual door", prepare(expectedTeam) and enter() and inspect(expected,true)) then return end
  F.leg(10,7)
  setTime(10)
  script(string.char(0xA4, 3, 0, 0xA5, 2))
  F.idle(180)
  local present, residents = inspect(expected,true,true)
  local palettes, large = {}, 0
  if residents then
    for _,obj in pairs(residents) do
      palettes[obj.palette] = true
      large = large + (obj.size == 3 and 1 or 0)
    end
  end
  local unique = 0
  for _ in pairs(palettes) do unique = unique + 1 end
  F.L(string.format("STRESS unique_palettes=%d large=%d reserved=%d", unique, large,
    S.gReservedSpritePaletteCount and F.r8(S.gReservedSpritePaletteCount) or -1))
  F.check("six different live palettes and six 64x64 sprites in daylight rain",
    present and unique == 6 and large == 6 and F.r8(S.gTimeOfDay) == 1 and F.r8(S.gWeather+0x210) == 3)
  follower.resources("six-large-day-rain")
  F.shot("six-day-rain")
  local positions, moved = {}, {}
  local valid = true
  for frame = 1, 720 do
    F.idle(1)
    local ok, current = inspect(expected,true)
    if not ok then valid = false; break end
    for slot, obj in pairs(current) do
      local p = obj.x + obj.y * 20
      if positions[slot] and positions[slot] ~= p then moved[slot] = true end
      positions[slot] = p
    end
    if frame % 12 == 0 and frame <= 180 then F.shot(string.format("walk-%02d",frame//12)) end
  end
  local movers = 0
  for _ in pairs(moved) do movers = movers + 1 end
  F.check("all six walk independently while respecting the meadow and other objects", valid and movers == 6)
  setTime(21)
  F.check("the same six palettes and graphics remain usable at night", F.r8(S.gTimeOfDay) == 3 and inspect(expected,true,true))
  follower.resources("six-large-night-rain")
  F.shot("six-night")
  B.tap("Start",55)
  F.check("the start menu opens with the group still assigned", F.selectStartIcon(1) and inspect(expected,true))
  follower.resources("six-large-start-menu")
  B.tap("B")
  F.check("the start menu closes normally", B.await(function() return at(garden) end))
  for _, route in ipairs({
    {{10,4},{2,4},{6,4},{6,7},{2,7},{2,4},{10,4}},
    {{13,4},{17,4},{17,7},{13,7},{13,4},{10,4}},
    {{6,4},{6,7},{6,8},{1,8},{1,11},{6,11},{6,8},{6,7},{6,4},{10,4}},
    {{13,4},{13,7},{13,8},{18,8},{18,11},{13,11},{13,8},{13,7},{13,4},{10,4}},
  }) do
    if not F.check("walks the complete perimeter with six 64x64 Pokémon", F.route(route,"perimeter")) then return end
  end
  F.check("the well and house approach remain free", F.route({{16,4},{10,4},{10,7}}, "well") and inspect(expected,true))
  local original = bytes(mon(0), 6 * S.Pokemon.size)
  F.check("Continue rebuilds six residents and preserves the actual team",
    B.saveContinue() and at(garden,10,7) and inspect(expected,true) and original == bytes(mon(0), 6*S.Pokemon.size))
  F.shot("saved-team")
  local cleanSnapshot = true
  for i = 0, 15 do
    local savedId = F.r8(F.sb1() + 0xD54 + i*S.ObjectEvent.stride + S.ObjectEvent.localId)
    if savedId >= 128 and savedId < 134 then cleanSnapshot = false end
  end
  F.check("no resident local ID is written into the saved object snapshots", cleanSnapshot)
  script(string.char(0xA4, 4, 0, 0xA5, 2))
  F.idle(180)
  F.check("snow animation can coexist with the six distinct large residents",
    F.r8(S.gWeather+0x210)==4 and inspect(expected,true,true))
  follower.resources("six-large-snow")
end

local function pc()
  local entries = {{25}, {280, female=true}, {263}, {6}, {9}, {133}}
  if not F.check("builds the disposable party and enters the garden", prepare(entries) and enter() and inspect(expectedGraphics(entries),true)) then return end
  local lead = identity(0)
  if not F.check("walks to and opens storage from the domestic PC",
    leave() and F.route({{6,8},{2,8}}, "pc") and (function() F.face("Up"); return B.await(B.main, "A") end)()
    and B.choose(0) and B.await(function() return F.taskLive(S.Task_PCMainMenu) end, "A")) then return end
  local storage = F.r32(S.gPokemonStoragePtr)
  local boxOffset = 4 + F.r8(storage) * 30 * S.BoxPokemon.size
  local firstBoxSlot = storage + boxOffset
  local stored = bytes(firstBoxSlot,8)
  local openSlot
  for i = 0, 29 do
    local entry = firstBoxSlot + i * S.BoxPokemon.size
    if F.r8(entry + 19) & 2 == 0 then openSlot = entry; break end
  end
  if not F.check("fixture has another Pokémon in the first box slot and a free destination",
    openSlot ~= nil and openSlot ~= firstBoxSlot) then return end
  if not F.check("chooses Deposit in the real storage menu", B.choose(1) and B.await(function() return not F.ow() end)) then return end
  F.idle(125)
  B.tap("A",40); B.tap("A",40); B.tap("A",110)
  if not F.check("deposit stores the real identity and removes its resident on re-entry",
    B.await(function() return bytes(openSlot,8)==lead end) and B.await(B.unlocked,"B",900)
    and teamSize()==5 and enter() and inspect(expectedFromParty(),false)) then return end
  if not F.check("returns to the domestic PC to withdraw",
    leave() and F.route({{6,8},{2,8}}, "pc") and (function() F.face("Up"); return B.await(B.main, "A") end)()
    and B.choose(0) and B.await(function() return F.taskLive(S.Task_PCMainMenu) end, "A")
    and B.choose(2) and B.await(function() return not F.ow() end)) then return end
  F.idle(125)
  F.shot("withdraw-cursor")
  B.tap("A",40); B.tap("A",120)
  local exited = B.await(B.unlocked,"B",900)
  local kept = false
  local currentBox = F.r32(S.gPokemonStoragePtr) + boxOffset
  for i = 0, 29 do
    if bytes(currentBox + i * S.BoxPokemon.size, 8)==lead then kept = true; break end
  end
  F.L(string.format("WITHDRAW count=%d selected=%s retained=%s", teamSize(), tostring(identity(5)==stored), tostring(kept)))
  F.check("withdrawing a different boxed Pokémon creates the corresponding resident in slot six",
    exited and teamSize()==6 and identity(5)==stored and kept
    and enter() and inspect(expectedFromParty(),false))
end

local function hatch()
  local entries = {{25}, {133, egg=true}, {263}}
  if not F.check("egg starts absent from the garden", prepare(entries) and enter() and inspect(expectedGraphics(entries),true)) then return end
  -- Prepare the existing egg cycle, then let a real step trigger hatching.
  local p = mon(1)
  local pid = F.r32(p)
  local key = pid ~ F.r32(p + 4)
  local timer = p + 32 + F.r8(S.sSubstructOffsets + pid % 24) * 12 + 8
  local old = F.r32(timer) ~ key
  F.w32(timer, (old & ~0xFF00) ~ key)
  F.w16(p + 28, (F.r16(p + 28) - (old & 0xFF00)) & 0xFFFF)
  F.w32(F.sb1() + S.SaveBlock1.daycare + 284, 255)
  F.press("Down", 18)
  local sawScene = false
  for i = 1, 2000 do
    sawScene = sawScene or not F.ow()
    if sawScene and at(garden) and F.r8(p+19) & 4 == 0 then break end
    if i % 20 == 1 then B.tap("B",2)
    elseif i % 20 == 10 then B.tap("A",2)
    else F.idle(1) end
  end
  F.check("natural hatch refreshes the garden on field return", sawScene and at(garden)
    and teamSize() == 3 and expectedFromParty()[1] == 133 and inspect(expectedFromParty(),false))
  F.shot("hatched-in-garden")
end

local function evolve()
  local entries = {{25}, {263}}
  if not F.check("Pikachu and Zigzagoon are present before using a stone",
    prepare(entries) and enter() and inspect(expectedGraphics(entries),true)) then return end
  -- Instrument only the disposable bag and cursor. The stone is used from the
  -- original menu and the normal evolution screen returns to the garden.
  local item = 213
  local pocket = F.r32(S.gBagPockets)
  local key = F.r32(F.sb2() + S.SaveBlock2.encryptionKey) & 0xFFFF
  for i = 0, F.pocketCap(0) - 1 do
    F.w16(pocket + 4*i, 0)
    F.w16(pocket + 4*i + 2, key)
  end
  F.w16(pocket, item)
  F.w16(pocket + 2, 1 ~ key)
  F.w8(S.gBagPosition + 5, 0)
  F.w16(S.gBagPosition + 8, 0)
  F.w16(S.gBagPosition + 18, 0)
  B.tap("Start",55)
  if not F.check("opens the normal bag menu from the garden", F.selectStartIcon(2)) then return end
  B.tap("A",90)
  if not F.check("the Items pocket opens on the stone", F.cb2() == (S.CB2_BagMenuRun & ~1)) then return end
  B.tap("A",40)
  B.tap("A",80)
  if not F.check("uses the Thunder Stone through the original item action", F.r16(S.gSpecialVar_ItemId) == item
    and (F.r32(S.gItemUseCB) & ~1) == (S.ItemUseCB_EvolutionStone & ~1)) then return end
  local original = identity(0)
  B.tap("A",80)
  local sawScene = F.r32(S.sEvoStructPtr) ~= 0
  local returnedToBag = B.await(function()
    sawScene = sawScene or F.r32(S.sEvoStructPtr) ~= 0
    return sawScene and F.cb2() == (S.CB2_BagMenuRun & ~1)
  end, "A", 4000)
  local returnedToGarden = returnedToBag and B.await(function() return at(garden) end, "B", 1000)
  F.check("evolution replaces the visual species in the same slot and preserves identity",
    returnedToGarden and expectedFromParty()[0] == 26 and identity(0) == original
    and inspect(expectedFromParty(),false),
    string.format("scene=%s bag=%s garden=%s species=%s identity=%s",
      tostring(sawScene), tostring(returnedToBag), tostring(returnedToGarden),
      tostring(expectedFromParty()[0]), tostring(identity(0) == original)))
  F.shot("evolved-in-garden")
end

F.run(function()
  if F.check("boots through Continue", F.boot(nil,true)) then
    local mode = os.getenv("PW_GARDEN_PARTY_CASE") or "teams"
    if mode == "legacy" then
      F.check("7.1 garden save reconstructs the team and preserves money and selection",
        at(garden,10,8) and inspect(expectedFromParty(),false)
        and B.amounts(5002,799999997) and followerSlot() ~= 0)
    elseif F.check("enters the chalet fixture with ownership", at(ground,2,8)) then
      if mode == "stress" then stress()
      elseif mode == "pc" then pc()
      elseif mode == "hatch" then hatch()
      elseif mode == "evolve" then evolve()
      else teams() end
    end
  end
  F.finish()
end)
