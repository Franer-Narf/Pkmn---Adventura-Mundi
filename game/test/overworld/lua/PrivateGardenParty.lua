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
          addr = obj, id = i, sprite = sprite,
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
  if os.getenv("PW_GARDEN_CROP_STRESS") == "1" then
    local hours = F.r16(F.sb2() + 14)
    if minute < F.r8(F.sb2() + 16) then F.w16(F.sb2() + 14, hours + 1) end
  else
    F.w16(F.sb2() + 14, 0)
  end
  F.w8(F.sb2() + 16, minute)
  F.w8(F.sb2() + 17, 0)
  F.idle(340)
end

local directions = {
  {0, 1, "Down", 1}, {0, -1, "Up", 2}, {-1, 0, "Left", 3}, {1, 0, "Right", 4},
}

-- Use the walkable paths around and inside the meadow to approach even a
-- resident which stays at the back. Object coordinates are only read.
local function routeToTile(x, y, accept, residents)
  local map = F.r32(S.gBackupMapLayout + 8)
  local width = F.r32(S.gBackupMapLayout)
  local occupied, seen, queue = {}, {}, {{x, y}}
  for _, obj in pairs(residents) do
    occupied[obj.y * 20 + obj.x] = true
    local oldX = F.rs16(obj.addr + 0x14) - 7
    local oldY = F.rs16(obj.addr + 0x16) - 7
    occupied[oldY * 20 + oldX] = true
  end
  seen[y * 20 + x] = true
  local i = 1
  while i <= #queue do
    local node = queue[i]
    if accept(node[1], node[2]) then return node[3] end
    for _, dir in ipairs(directions) do
      local nx, ny = node[1] + dir[1], node[2] + dir[2]
      local index = ny * 20 + nx
      if nx >= 6 and nx <= 13 and ny >= 7 and ny <= 11 and not (seen[index] or occupied[index])
        and F.r16(map + 2 * ((ny + 7) * width + nx + 7)) & 0x0C00 == 0 then
        seen[index] = true
        queue[#queue + 1] = {nx, ny, node[3] or dir[3]}
      end
    end
    i = i + 1
  end
  return nil
end

local function backToPath()
  for _ = 1, 100 do
    local x, y = F.pos()
    if y == 7 then return true end
    local direction = routeToTile(x, y, function(_, dy) return dy == 7 end, actors())
    if direction then F.step(direction) else F.idle(20) end
  end
  return false
end

local function approach(slot)
  if select(2,F.pos()) < 7 and not F.leg(10,7) then return nil end
  local player = S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride
  for _ = 1, 160 do
    local residents = actors()
    local target = residents and residents[slot]
    if not target then return nil end
    local x, y = F.pos()
    local nextStep
    for _, dir in ipairs(directions) do
      if x + dir[1] == target.x and y + dir[2] == target.y then
        if F.r8(player + S.ObjectEvent.facing) & 15 == dir[4] and target.visible then
          return target, residents
        end
        F.face(dir[3])
        nextStep = true
        break
      end
    end
    if not nextStep then
      local direction = routeToTile(x, y, function(rx, ry)
        return math.abs(rx - target.x) + math.abs(ry - target.y) == 1
      end, residents)
      if direction then F.step(direction) else F.idle(20) end
    end
  end
  return nil
end

local function talk(slot, options)
  options = options or {}
  local target, group = approach(slot)
  if not target then
    F.L("Unable to approach slot " .. slot)
    return nil
  end
  local label = options.label
  local outcome = {animation = false, icon = false, stable = true, frozen = false, overlap = false, peak = {}}
  for otherSlot, other in pairs(group) do
    if otherSlot ~= slot and target.size == 3 and other.size == 3
      and math.abs(target.x - other.x) < 4 and math.abs(target.y - other.y) < 3 then
      outcome.overlap = true
    end
  end

  local original = bytes(mon(0), teamSize() * S.Pokemon.size)
  F.w8(S.gStringVar4, 255)
  F.w16(S.gSpecialVar_LastTalked, 0)
  if label then F.shot(label .. "-before") end
  if options.setup then options.setup() end
  local function seedRoll()
    if not options.roll or outcome.icon then return end
    F.w32(S.gRngValue, 0)
    F.w32(S.gRngValue + 4, 0)
    F.w32(S.gRngValue + 8, 0)
    F.w32(S.gRngValue + 12, ((options.roll * 65536 - 32768) // 100) << 16)
    F.w8(S.sRngLoopUnlocked, 0)
  end
  local function observe(frame)
    if not B.unlocked() then
      outcome.selected = F.r8(S.gSelectedObjectEvent) == target.id
        and F.r16(S.gSpecialVar_LastTalked) == 128 + slot
      if F.r8(target.addr + S.ObjectEvent.flags1) & 1 ~= 0 then outcome.frozen = true end
      if F.r8(target.addr) & 0x40 ~= 0 and F.r8(target.addr + 0x1C) > 3 then
        if label and not outcome.animation then F.shot(label .. "-animation") end
        outcome.animation = true
      end
      local current = actors()
      for i, old in pairs(group) do
        local obj = current and current[i]
        if not obj or obj.x ~= old.x or obj.y ~= old.y
          or (i ~= slot and F.r8(obj.addr) & 0x40 ~= 0) then outcome.stable = false end
      end
    end
    if not outcome.icon then
      for i = 0, 63 do
        local sprite = S.gSprites + i * S.Sprite.stride
        if F.r8(sprite + S.Sprite.inUse) & 1 ~= 0 and (F.r32(sprite + 0x1C) & ~1) == (S.SpriteCB_TrainerIcons & ~1)
          and F.r16(sprite + 0x2E) == 128 + slot
          and F.r16(sprite + 0x30) == garden and F.r16(sprite + 0x32) == 101 then
          outcome.icon = true
          outcome.iconFrame = frame
          break
        end
      end
    end
    if label and outcome.iconFrame and frame == outcome.iconFrame + 12 then
      F.shot(label .. "-icon")
    end
    if options.measure then
      for resource, value in pairs(follower.resourceUsage()) do
        outcome.peak[resource] = math.max(value, outcome.peak[resource] or 0)
      end
    end
    if label and options.sequence and frame % 6 == 0 and frame <= 102 then
      F.shot(string.format("%s-frame-%03d", label, frame))
    end
  end
  seedRoll()
  F.press("A", 1)
  local limit = 340
  local lastFrame = 0
  for frame = 1, limit do
    lastFrame = frame
    observe(frame)
    outcome.message = follower.rawString(S.gStringVar4)
    if outcome.message ~= "" and not B.unlocked() then break end
    seedRoll()
    F.idle(1)
  end
  if options.roll then F.w8(S.sRngLoopUnlocked, 1) end
  outcome.name = follower.rawString(S.gStringVar1)
  if outcome.message == "" or B.unlocked() then return nil end
  for i = 1, 90 do
    F.idle(1)
    observe(lastFrame + i)
  end
  if label then F.shot(label .. "-message") end
  outcome.released = B.await(B.unlocked, "B", 600)
  outcome.unchanged = bytes(mon(0), teamSize() * S.Pokemon.size) == original
  if label then F.shot(label .. "-after") end
  F.L(string.format("TALK slot=%d name=%s frozen=%s icon=%s move=%s stable=%s text=%s",
    slot, outcome.name, tostring(outcome.frozen), tostring(outcome.icon), tostring(outcome.animation),
    tostring(outcome.stable), outcome.message))
  return outcome
end

local function receivedReaction(result, name)
  return result and result.selected and result.frozen and result.icon and result.stable and result.released
    and result.unchanged and (not name or result.name:upper() == name)
end

local function nickname(slot, name)
  for i = 1, #name do F.w8(mon(slot) + 7 + i, name:byte(i) - 65 + 187) end
  F.w8(mon(slot) + 8 + #name, 255)
end

local function setFriendship(slot, value)
  local addr = mon(slot)
  local pid = F.r32(addr)
  local key = pid ~ F.r32(addr + 4)
  local word = addr + 32 + F.r8(S.sSubstructOffsets + pid % 24) * 12 + 8
  local before = F.r32(word) ~ key
  local after = (before & ~0xFF00) | (value << 8)
  F.w16(addr + 28, (F.r16(addr + 28) + (after & 65535) - (before & 65535)) & 65535)
  F.w32(word, after ~ key)
end

local function berryCount()
  local pointer = F.r32(S.gBagPockets + 3 * S.BagPocket.stride)
  local key = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  local count = 0
  for i = 0, F.pocketCap(3) - 1 do
    local address = pointer + 4 * i
    if F.r16(address) ~= 0 then count = count + (F.r16(address + 2) ~ key) end
  end
  return count
end

local function isGift(result)
  return result and result.message:find("found a", 1, true) ~= nil
end

local function interactions()
  local entries = {{249}, {249, clone=1}, {208}, {321, shiny=true}, {382}, {384, faint=true}}
  if not F.check("six residents spawn through the actual door, including the fainted Pokémon",
    prepare(entries) and enter() and inspect(expectedGraphics(entries),true)) then return end
  setTime(12)
  script(string.char(0xA4, 0, 0, 0xA5, 2))
  F.idle(180)
  local exact = bytes(mon(0), S.Pokemon.size) == bytes(mon(1), S.Pokemon.size)
  local first = talk(0, {label="identical-first"})
  local second = talk(1, {label="identical-second"})
  F.check("two byte-for-byte identical Lugia take turns reacting at their own object and icon",
    exact and receivedReaction(first,"LUGIA") and receivedReaction(second,"LUGIA") and (first.overlap or second.overlap))

  nickname(0, "AURORA")
  nickname(1, "BRUMA")
  F.w32(mon(1) + S.Pokemon.status, 8)
  local marked = talk(1, {label="bruma", sequence=true, setup=function() F.w8(S.sFollowerGiftSteps, 0) end})
  F.check("the second Lugia uses its own nickname, status and in-place shiver",
    receivedReaction(marked,"BRUMA") and marked.animation and identity(0) == identity(1))
  F.w32(mon(1) + S.Pokemon.status, 0)
  F.check("the first Lugia still answers for its own slot", receivedReaction(talk(0), "AURORA"))
  F.check("an actual fainted team member can receive A without substitution",
    receivedReaction(talk(5), "RAYQUAZA") and F.r16(mon(5) + S.Pokemon.hp) == 0)

  local residents = actors()
  local x, y = residents[5].x, residents[5].y
  F.check("the selected resident resumes its ordinary wander after release", B.await(function()
    local current = actors()
    return current and (current[5].x ~= x or current[5].y ~= y)
  end, nil, 1300) and inspect(expectedGraphics(entries), true))
  F.check("returns to the chalet with the same follower selection", backToPath() and leave() and followerSlot() == 0)

  entries = {{25}, {133, egg=true}, {263, faint=true}}
  if not F.check("a three-member team gives the egg no field object",
    prepare(entries) and enter() and inspect(expectedGraphics(entries), true)) then return end
  F.check("slot IDs on both sides of the egg resolve the right Pokémon",
    receivedReaction(talk(0),"PIKACHU") and receivedReaction(talk(2),"ZIGZAGOON"))
end

local function gifts()
  local entries = {{25}, {25, clone=1}, {263}}
  if not F.check("three residents enter for the gift checks", prepare(entries) and enter()) then return end
  local steps = S.sFollowerGiftSteps
  local count = berryCount()
  local gift = talk(0, {roll=1, setup=function() F.w8(steps, 0) end})
  F.check("A alone neither accumulates credit nor grants an item",
    receivedReaction(gift,"PIKACHU") and not isGift(gift) and F.r8(steps) == 0 and berryCount() == count)

  local function atThreshold(slot, friendship, roll, wins)
    setFriendship(slot, friendship)
    local before = berryCount()
    local reaction = talk(slot, {roll=roll, setup=function() F.w8(steps, 128) end})
    return receivedReaction(reaction) and isGift(reaction) == wins and F.r8(steps) == 0
      and berryCount() == before + (wins and 1 or 0)
  end
  for _, band in ipairs({{80, 5}, {81, 10}, {170, 10}, {171, 15}}) do
    F.check(string.format("friendship %d accepts roll %d and rejects %d", band[1], band[2], band[2]+1),
      atThreshold(0, band[1], band[2], true) and atThreshold(0, band[1], band[2]+1, false))
  end
  setFriendship(0, 0)
  setFriendship(1, 255)
  F.check("roll 11 reads the selected clone's actual friendship rather than its species or PID",
    identity(0) == identity(1) and atThreshold(0, 0, 11, false) and atThreshold(1, 255, 11, true))
  count = berryCount()
  F.check("a second resident cannot retry a consumed opportunity",
    receivedReaction(talk(0, {roll=1})) and berryCount() == count and F.r8(steps) < 128)

  local pointer = F.r32(S.gBagPockets + 3 * S.BagPocket.stride)
  local key = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  local stock = {}
  for i = 0, F.pocketCap(3) - 1 do
    stock[i] = F.r32(pointer + 4*i)
    F.w16(pointer + 4*i, 521 + i)
    F.w16(pointer + 4*i + 2, key ~ 1)
  end
  local full = talk(1, {roll=1, setup=function() F.w8(steps, 128) end})
  F.check("a full bag keeps its contents, consumes the roll and runs a normal reaction",
    receivedReaction(full) and not isGift(full) and F.r8(steps) == 0 and berryCount() == F.pocketCap(3))
  for i, original in pairs(stock) do F.w32(pointer + 4*i, original) end

  F.check("leaving, reopening the party and returning does not refill gift credit",
    backToPath() and leave() and enter() and openParty() and closeParty()
    and not isGift(talk(1, {roll=1})) and F.r8(steps) < 128 and berryCount() == count)
  if not F.check("returns to the unobstructed path for the walking counter", backToPath() and F.leg(10,7) and F.leg(10,6)) then return end
  F.w8(steps, 0)
  local walked = true
  for i = 1, 128 do
    walked = F.step(i % 2 == 1 and "Up" or "Down") and walked
    if F.r8(steps) ~= i then walked = false end
  end
  F.check("128 actual steps earn exactly one shared roll", walked and F.r8(steps) == 128)
  local earned = talk(1, {roll=1, label="shared-gift"})
  F.check("redeems the walking reward once at the real A interaction",
    receivedReaction(earned) and isGift(earned) and F.r8(steps) == 0 and berryCount() == count + 1)
  F.check("Save/Continue preserves the item and grants no free roll",
    B.saveContinue() and at(garden) and F.r8(steps) == 0 and berryCount() == count + 1
    and receivedReaction(talk(0, {roll=1})) and berryCount() == count + 1)
  local returned = backToPath() and leave() and F.step("Down")
  local line, name
  if returned then line, name = follower.talk() end
  F.check("the restored companion uses the same spent walking credit outside the garden",
    line and name:upper() == "PIKACHU" and followerSlot() == 0 and F.r8(steps) < 128
    and berryCount() == count + 1)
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
      F.check("A beside the lone resident reacts and returns control", receivedReaction(talk(0), "PIKACHU") and backToPath())
    end
    if i == 3 then
      F.check("two identical fixtures have separate slot objects despite matching PID and OT",
        identity(0) == identity(1) and inspect(expected, true))
    end
    if i == 2 then
      local a, b = identity(0), identity(2)
      F.w8(S.sFollowerGiftSteps, 0)
      if not F.check("opens the real party menu beside the residents", openParty()) then return end
      B.tap("A",40)
      if not F.check("selects the original party switch action", F.selectPartyAction(1)) then return end
      B.tap("A",40)
      B.tap("Down")
      B.tap("Down")
      B.tap("A",90)
      expected[0], expected[2] = expected[2], expected[0]
      if not F.check("reordering updates the resident assigned to each active slot on menu exit",
          closeParty() and identity(0) == b and identity(2) == a and inspect(expected, true)
          and F.r8(S.sFollowerGiftSteps) == 0) then return end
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
          closeParty() and followerSlot() == 2 and inspect(expected, true)
          and F.r8(S.sFollowerGiftSteps) == 0) then return end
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

local function matureCrops()
  for i=0,27 do
    local addr = i < 3 and F.sb1()+S.SaveBlock1.berryTrees+(125+i)*8
      or F.sb1()+S.SaveBlock1.privateGardenTrees+(i-3)*8
    if F.r8(addr+1)&7~=5 then return false end
  end
  return true
end

local function stress()
  local expectedTeam = {{249}, {250, shiny=true}, {208}, {321, shiny=true}, {382}, {384, shiny=true}}
  local expected = expectedGraphics(expectedTeam)
  if not F.check("six large species spawn through the actual door", prepare(expectedTeam) and enter() and inspect(expected,true)) then return end
  local withCrops = os.getenv("PW_GARDEN_CROP_STRESS") == "1"
  local function cropGreen()
    return F.r16(S.gPlttBufferUnfaded + 12 * 32 + 3 * 2)
  end
  if withCrops and not F.check("28 fully grown crops coexist with only the seven field objects",
    matureCrops() and inspect(expected,true)) then return end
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
  if withCrops then
    F.check("daylight rain retains the local crop base palette", cropGreen() == 750)
  end
  follower.resources("six-large-day-rain")
  F.shot("six-day-rain")
  if withCrops then
    F.leg(8,7); F.shot("mature-six-day-west")
    F.leg(12,7); F.shot("mature-six-day-east")
    F.leg(10,7)
  end
  local day = talk(0, {label="rain-reaction", measure=true})
  F.check("daylight rain preserves six large sprites during a reaction", receivedReaction(day,"LUGIA")
    and F.r8(S.gWeather+0x210) == 3 and inspect(expected,true))
  local positions, moved = {}, {}
  local valid = true
  local firstMove = {}
  for frame = 1, 1440 do
    F.idle(1)
    local ok, current = inspect(expected,true)
    if not ok then valid = false; break end
    for slot, obj in pairs(current) do
      local p = obj.x + obj.y * 20
      if positions[slot] and positions[slot] ~= p then moved[slot] = true; firstMove[slot] = firstMove[slot] or frame end
      positions[slot] = p
    end
    if frame % 12 == 0 and frame <= 180 then F.shot(string.format("walk-%02d",frame//12)) end
  end
  local movers = 0
  for _ in pairs(moved) do movers = movers + 1 end
  local still = {}
  for slot = 0, 5 do if not moved[slot] then still[#still + 1] = tostring(slot) end end
  F.check("all six walk independently while respecting the meadow and other objects", valid and movers == 6,
    string.format("valid=%s movers=%d still=%s", tostring(valid), movers, table.concat(still, ",")))
  F.L(string.format("  first step frames %s", (function()
    local t = {}
    for slot = 0, 5 do t[#t + 1] = slot .. ":" .. tostring(firstMove[slot]) end
    return table.concat(t, " ")
  end)()))
  setTime(21)
  F.check("the same six palettes and graphics remain usable at night", F.r8(S.gTimeOfDay) == 3 and inspect(expected,true,true))
  if withCrops then
    F.check("night lighting tints crops without replacing their base palette",
      cropGreen() == 750 and F.r16(S.gPlttBufferFaded + 12 * 32 + 3 * 2) ~= cropGreen())
  end
  follower.resources("six-large-night-rain")
  F.shot("six-night")
  if withCrops then
    F.leg(8,7); F.shot("mature-six-night-west")
    F.leg(12,7); F.shot("mature-six-night-east")
    F.leg(10,7)
  end
  local night = talk(1, {label="night-reaction", measure=true})
  F.check("night rain preserves six large sprites during an individual reaction", receivedReaction(night,"HO OH")
    and F.r8(S.gTimeOfDay) == 3 and inspect(expected,true))
  for label, result in pairs({day=day, night=night}) do
    local peak = result.peak
    F.L(string.format("REACTION_PEAK %s heap=%d sprites=%d oam=%d obj_tiles=%d palettes=%d tasks=%d",
      label, peak.heap or 0, peak.sprites or 0, peak.oam or 0, peak.obj_tiles or 0, peak.palettes or 0, peak.tasks or 0))
  end
  if not F.check("rejoins the public path after the night reaction", backToPath() and F.leg(10,7)) then return end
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
  if withCrops then
    F.check("Continue keeps 28 ripe crops alongside all six reconstructed Pokémon", matureCrops() and inspect(expected,true))
  end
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
  F.check("the successor of the deposited Pokémon responds in the newly occupied slot",
    receivedReaction(talk(0), "RALTS") and backToPath())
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
  F.check("pressing A targets the Pokémon just withdrawn from the real box", receivedReaction(talk(5)))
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
    elseif mode == "legacy73" then
      F.check("a save made in 7.2 restores the original team and permits individual A",
        at(garden,10,8) and inspect(expectedFromParty(),false)
        and B.amounts(5002,799999997) and F.r8(S.sFollowerGiftSteps) == 0
        and F.leg(10,7) and receivedReaction(talk(0)))
    elseif F.check("enters the chalet fixture with ownership", at(ground,2,8)) then
      if mode == "phase7" then
        local expected = expectedFromParty()
        if F.check("six active residents enter the garden with all 28 mature crops",
          teamSize()==6 and enter() and matureCrops() and F.leg(10,7) and inspect(expected,false)) then
          F.shot("six-active-residents")
          F.check("two party members react through their own objects beside the crops",
            receivedReaction(talk(0,{label="own-resident"})) and receivedReaction(talk(5)))
          local current = actors()
          local x, y = current[5].x, current[5].y
          F.check("the resident resumes wandering among the same 28 mature crops",
            B.await(function()
              local now = actors()
              return now and (now[5].x~=x or now[5].y~=y)
            end,nil,1500) and matureCrops())
          F.check("exiting the garden and continuing retains the same active team",
            backToPath() and leave() and F.route({{6,8},{2,8}},"chalet-PC") and B.saveContinue() and teamSize()==6
              and follower.visibleCount()<=1)
        end
      elseif mode == "daycare" then
        local shared = F.sb1() + S.SaveBlock1.daycare
        local single = F.sb3() + S.SaveBlock3.route5DayCareMon
        local expected = expectedFromParty()
        local excluded = true
        for _,species in pairs(expected) do
          excluded = excluded and species ~= 16 and species ~= 132 and species ~= 19
        end
        F.check("both daycare banks remain occupied while the garden displays only the six active Pokémon",
          F.r32(shared)~=0 and F.r32(shared+140)~=0 and F.r32(single)~=0 and F.r32(shared+280)~=0
            and teamSize()==6 and excluded and enter() and inspect(expected,false))
        F.shot("active-party-only")
      elseif mode == "stress" then stress()
      elseif mode == "pc" then pc()
      elseif mode == "hatch" then hatch()
      elseif mode == "evolve" then evolve()
      elseif mode == "interactions" then interactions()
      elseif mode == "gifts" then gifts()
      else teams() end
    end
  end
  F.finish()
end)
