-- Exercise the normal A interaction, never invoke the gift or reaction functions directly.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "FollowerInteractions")
local fresh = os.getenv("PW_FOLLOW_FRESH") == "1"
local audit = os.getenv("PW_FOLLOW_AUDIT") == "1"
local stepAddress = S.sFollowerGiftSteps
local berries = {514, 515, 516, 517, 518, 520}
local function mon(slot) return S.gParties + slot * S.Pokemon.size end
local function slotAddress() return F.sb2() + S.SaveBlock2.followerSlot end
local function standing()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) == 2
end
local function tap(key, settle)
  F.press(key, 2); F.idle(settle or 14)
end

local function halfword(t, n)
  t[#t + 1], t[#t + 2] = n & 255, (n >> 8) & 255
end
local function script(t)
  local buf, context = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i, b in ipairs(t) do F.w8(buf + i - 1, b) end
  F.w8(context, 0)
  F.w8(context + 1, 1)
  F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buf)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(25)
end
local function give(species)
  local t = {0x23}
  halfword(t, S.ScrCmd_createmon | 1); halfword(t, S.ScrCmd_createmon >> 16)
  t[#t + 1], t[#t + 2] = 0, 6
  halfword(t, species); halfword(t, 25); halfword(t, 0); halfword(t, 0)
  t[#t + 1] = 2
  script(t)
end
local function warp(group, map, x, y)
  local t = {0x39, group, map, 255}
  halfword(t, x); halfword(t, y)
  t[#t + 1], t[#t + 2] = 0x27, 2
  script(t)
  F.idle(160)
  return standing() and F.grp() == group and F.mapn() == map
end
local interaction = require("follower_interaction_lib")(F, S, standing)
local displayed, turnToFollower, resources = interaction.displayed, interaction.turnToFollower, interaction.resources

local function berriesHeld()
  local ptr = F.r32(S.gBagPockets + 3 * S.BagPocket.stride)
  local key = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  local items = {}
  for i = 0, F.pocketCap(3) - 1 do
    local at = ptr + 4 * i
    local id = F.r16(at)
    if id ~= 0 then items[id] = (items[id] or 0) + (F.r16(at + 2) ~ key) end
  end
  return items
end
local function count(items)
  local n = 0
  for _, q in pairs(items) do n = n + q end
  return n
end
local function seed(n)
  F.w32(S.gRngValue, n)
  F.w32(S.gRngValue + 4, 0)
  F.w32(S.gRngValue + 8, 0)
  F.w32(S.gRngValue + 12, 0)
end
local function talk(random, sample)
  return interaction.talk(random and function() seed(random) end, sample)
end

local function fieldAt(g,m,x,y,dir)
  return warp(g,m,x,y) and F.step(dir) and turnToFollower()
end

local function monBytes(slot)
  local parts = {}
  for i = 0, S.Pokemon.size - 1 do parts[#parts + 1] = string.char(F.r8(mon(slot) + i)) end
  return table.concat(parts)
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

local function auditContext()
  F.w8(stepAddress, 0)
  local obj = displayed()
  local x, y = F.rs16(obj + S.ObjectEvent.x), F.rs16(obj + S.ObjectEvent.y)
  local width, map = F.r32(S.gBackupMapLayout), F.r32(S.gBackupMapLayout + 8)
  local ocean, pond = map + 2 * (y * width + x + 2), map + 2 * (y * width + x - 1)
  local originalOcean, originalPond = F.r16(ocean), F.r16(pond)
  F.w16(ocean, (originalOcean & ~0x3FF) | 44) -- GeneralNight ocean, east.
  F.w16(pond, (originalPond & ~0x3FF) | 45) -- GeneralNight pond, west.
  local seen, facing, result = false
  for i = 1, 48 do
    local line = talk(i * 0x791234)
    if line and (line:find("waves",1,true) or line:find("sea",1,true)) then
      seen, facing, result = true, F.r8(obj + S.ObjectEvent.facing) & 15, F.r16(S.gSpecialVar_Result)
      break
    end
  end
  F.w16(ocean, originalOcean); F.w16(pond, originalPond)
  F.check("a seaside reaction was selected while both terrain conditions matched", seen)
  F.check("the selected seaside script faces the ocean to the east", seen and facing == 4 and result == 4,
    string.format("facing=%s result=%s", tostring(facing), tostring(result)))

  for _, friendship in ipairs({0, 255}) do
    setFriendship(5, friendship)
    local before = monBytes(5)
    local positive, reserved, delivered = false, false, 0
    seed(0xB68C9285)
    for _ = 1, 80 do
      local line = talk()
      if line then
        delivered = delivered + 1
        positive = positive or line:find("looks delighted",1,true) ~= nil
        reserved = reserved or line:find("watches you quietly",1,true) ~= nil
      end
      if reserved and (friendship == 0 or positive) and delivered >= 24 then break end
    end
    F.check("friendship " .. friendship .. " permits reserved petting", reserved and delivered >= 24,
      string.format("reserved=%s delivered=%d control=%s", tostring(reserved), delivered, tostring(standing())))
    if friendship == 255 then F.check("maximum friendship also permits delighted petting", positive) end
    F.check("dialogue preserves the selected individual at friendship " .. friendship, before == monBytes(5))
  end

  local function healthReaction(hp, status, expected)
    F.w16(mon(5) + S.Pokemon.hp, hp)
    F.w32(mon(5) + 80, status)
    local before = monBytes(5)
    for _ = 1, 60 do
      local line = talk()
      if line and expected(line) then return standing() and before == monBytes(5) end
    end
    return false
  end
  local max = F.r16(mon(5) + S.Pokemon.maxHP)
  local function strained(line) return line:find("trying very hard", 1, true) end
  F.check("HP below 20 percent can select the original imminent-fall reaction",
    healthReaction(max * 19 // 100, 0, function(line)
      return line:find("fall down", 1, true) or line:find("fall over", 1, true)
    end))
  F.check("HP between 20 and 50 percent can select the original strained reaction",
    healthReaction(max * 45 // 100, 0, strained))
  F.check("paralysis at full HP can select the same strained reaction",
    healthReaction(max, 64, strained))
end

local function partyAction(slot, action)
  tap("Start", 55)
  if not F.selectStartIcon(1) then return false end
  tap("A", 65)
  for _ = 1, 10 do
    local cursor = F.r8(S.gPartyMenu + 9)
    if cursor == slot then break end
    tap(cursor > slot and "Up" or "Down")
  end
  if F.r8(S.gPartyMenu + 9) ~= slot then return false end
  tap("A", 40)
  return F.selectPartyAction(action)
end

local function closeParty()
  for _ = 1, 5 do
    if standing() then return true end
    tap("B", 45)
  end
  return standing()
end

local function chooseFollower(slot)
  if not partyAction(slot, 28) then return false end
  tap("A", 65); tap("A", 45)
  return closeParty() and F.r8(slotAddress()) == slot + 1
end

local function swapAdjacent(a, b)
  if not partyAction(a, 1) then return false end
  tap("A", 40)
  tap(b < a and "Up" or "Down")
  tap("A", 100)
  return closeParty()
end

local function saveContinue()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  tap("Start", 55)
  if not F.selectStartIcon(7) then return false end
  for _ = 1, 70 do
    tap("A", 17)
    if F.r16(S.gSaveAttemptStatus) == 1 then
      F.idle(130); client.reboot_core(); F.idle(245)
      return F.boot(nil, true)
    end
  end
  return false
end

F.run(function()
  if not F.check("boots an own game", F.boot(fresh and 25 or nil, true)) then F.finish(); return end
  if fresh then
    F.idle(1100)
    if not F.check("fresh game reaches a field fixture", warp(1, 4, 6, 12)) then F.finish(); return end
  end
  local first = F.r8(S.gPartiesCount)
  give(1)
  for slot = first + 1, 4 do give(slot == 4 and 63 or 1) end
  give(25)
  if not F.check("real team contains the intended sixth member", F.r8(S.gPartiesCount) == 6) then F.finish(); return end
  local flags = F.sb1() + S.SaveBlock1.flags + (0x948 // 8)
  F.w8(flags, F.r8(flags) | 1)
  F.w8(slotAddress(), 6)
  if fresh then
    local reached = fieldAt(0, 16, 7, 6, "Down")
    local line, nick
    if reached then line, nick = talk() end
    F.check("a fresh file can talk to its chosen companion", line and nick:upper() == "PIKACHU",
      string.format("map=%d/%d standing=%s", F.grp(), F.mapn(), tostring(standing())))
    F.check("a fresh file has zero free gifts and retains the original egg",
      count(berriesHeld()) == 0 and F.r8(stepAddress) < 128 and F.r8(mon(0) + 19) & 4 ~= 0)
    F.finish()
    return
  end
  if not F.check("the sixth Pokémon appears and can be approached", warp(0, 9, 5, 9)
    and F.step("Down") and turnToFollower()) then F.finish(); return end
  if audit then
    auditContext()
    F.finish()
    return
  end
  -- Clear by day in Hoenn (see GetDynamicWeather): snowflakes would use up the seeded random numbers.
  F.setLocalTime(8,0,4); F.idle(300)
  local before = count(berriesHeld())
  local progress = F.r8(stepAddress)
  local unchanged = monBytes(5)
  local msg, name = talk(nil, "conversation")
  F.check("A talks directly to Pikachu and returns control", msg ~= nil and name:upper() == "PIKACHU" and standing(),
    tostring(msg) .. " / " .. tostring(name))
  F.check("talking does not build gift credit or grant a berry below 128",
    count(berriesHeld()) == before and F.r8(stepAddress) == progress)
  local unique, petted, stable = {}, false, true
  for _ = 1, 28 do
    local line, nick = talk(nil, not petted and "petting" or nil)
    stable = stable and line ~= nil and nick:upper() == "PIKACHU"
    if line then
      unique[line] = true
      if not petted and line:find("You pet",1,true) then
        petted = true
        resources("field after petting")
      end
    end
  end
  local lines = 0
  for _ in pairs(unique) do lines = lines + 1 end
  F.check("repeated A runs varied reactions and petting with no menu or lockup", stable and petted and lines >= 4, "texts=" .. lines)
  F.check("standing still yields no gifts", count(berriesHeld()) == before and F.r8(stepAddress) == progress)
  F.check("talk and petting preserve all Pokémon data and friendship", unchanged == monBytes(5))
  resources("field after repeated reactions")

  local x,y = F.pos()
  local seeker = {0x44}; halfword(seeker,714); halfword(seeker,1); seeker[#seeker+1] = 2
  script(seeker)
  local charge = F.sb1() + S.SaveBlock1.trainerRematchStepCounter
  F.w8(charge,0)
  local friendshipSteps = F.sb1() + S.SaveBlock1.vars + 0x2A * 2
  local friendshipBefore = F.r16(friendshipSteps)
  local walked = true
  for _ = 1, 70 do
    local _, py = F.pos()
    walked = F.step(py == y and "Down" or "Up") and walked
  end
  F.check("70 completed steps add exactly 70 credits", walked and F.r8(stepAddress) == progress + 70,
    "from "..progress.." to "..F.r8(stepAddress))
  F.check("walking also advances the VS Seeker exactly once per legal step", F.r8(charge) == 70)
  F.check("the original friendship interval still counts its own steps", F.r16(friendshipSteps) == (friendshipBefore + 70) % 128)
  for _ = 1, 65 do
    local _, py = F.pos()
    F.step(py == y and "Down" or "Up")
  end
  F.check("the gift opportunity saturates at 128 valid steps", F.r8(stepAddress) == 128 and count(berriesHeld()) == before)
  talk(0xFFFFFFFF)
  F.check("a missed chance spends the full opportunity", count(berriesHeld()) == before and F.r8(stepAddress) == 0)
  talk(0)
  F.check("another press after a miss cannot roll again", count(berriesHeld()) == before and F.r8(stepAddress) == 0)

  for _ = 1, 64 do
    local _, py = F.pos()
    F.step(py == y and "Down" or "Up")
    _, py = F.pos()
    F.step(py == y and "Down" or "Up")
  end
  local pid, ot = F.r32(mon(5)), F.r32(mon(5) + 4)
  F.check("Switch before the gift moves the chosen Pokémon and preserves its ready opportunity",
    swapAdjacent(5, 4) and F.r8(slotAddress()) == 5 and F.r32(mon(4)) == pid and F.r32(mon(4) + 4) == ot
      and F.r32(mon(5)) ~= pid and F.r8(stepAddress) == 128 and count(berriesHeld()) == before)
  local gift, who = talk(0, "berry handover")
  local received = berriesHeld()
  local legal = false
  for _, id in ipairs(berries) do legal = legal or received[id] == 1 end
  F.check("a real A interaction gives one common berry and confirms it in text", count(received) == before + 1
    and legal and gift and gift:find("found a",1,true) ~= nil and who:upper() == "PIKACHU" and F.r8(stepAddress) == 0,
    tostring(gift) .. " count=" .. count(received))
  talk(0)
  F.check("the successful gift cannot repeat without walking", count(berriesHeld()) == before + 1)

  local address, key = F.r32(S.gBagPockets + 3 * S.BagPocket.stride), F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  local stock = {}
  for i,id in ipairs(berries) do
    local a = address + (i - 1) * 4
    stock[i] = {F.r16(a), F.r16(a + 2)}
    F.w16(a, id); F.w16(a + 2, 999 ~ key)
  end
  F.w8(stepAddress, 128)
  local full = talk(0)
  F.check("at stack limit it consumes the roll and displays a normal reaction",
    full and not full:find("found a",1,true) and count(berriesHeld()) == 5994 and F.r8(stepAddress) == 0)
  for i,v in ipairs(stock) do
    F.w16(address + (i - 1) * 4, v[1]); F.w16(address + (i - 1) * 4 + 2, v[2])
  end
  stock = {}
  local cap = F.pocketCap(3)
  for i = 0, cap - 1 do
    stock[i] = F.r32(address + i * 4)
    F.w16(address + i * 4, 521 + i)
    F.w16(address + i * 4 + 2, 1 ~ key)
  end
  F.w8(stepAddress, 128)
  full = talk(0)
  F.check("a full berry pocket keeps its original contents and spends the opportunity",
    full and not full:find("found a",1,true) and count(berriesHeld()) == cap and F.r8(stepAddress) == 0)
  for i,v in pairs(stock) do F.w32(address + i * 4, v) end
  F.w8(stepAddress, 128)
  F.check("Save/Continue keeps the berry and the chosen individual, with zero free chances",
    saveContinue() and F.r8(stepAddress) == 0 and F.r8(slotAddress()) == 5 and F.r32(mon(4)) == pid and F.r32(mon(4) + 4) == ot
      and count(berriesHeld()) == before + 1 and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION)
  local moved = F.step("Down")
  local line, nick
  if moved then line, nick = talk(0) end
  F.check("one companion greets the player after Continue without duplicating the gift",
    line and nick:upper() == "PIKACHU" and interaction.visibleCount() == 1
      and F.r8(S.gPartiesCount) == 6 and F.r32(mon(5)) ~= pid and count(berriesHeld()) == before + 1)
  F.check("the chosen individual can be switched back via the party menu",
    swapAdjacent(4, 5) and F.r8(slotAddress()) == 6 and F.r32(mon(5)) == pid and F.r32(mon(5) + 4) == ot)
  local cap = F.r16(mon(5) + S.Pokemon.maxHP)
  F.w16(mon(5) + S.Pokemon.hp, 0)
  F.check("the conscious Bulbasaur takes over visually after a reload of the map", warp(0, 9, 5, 9) and F.step("Down")
    and displayed() ~= nil)
  local fallback, fallbackName = talk()
  F.check("the visible substitute receives the interaction without changing the saved choice",
    fallback and fallbackName:upper() == "BULBASAUR" and F.r8(slotAddress()) == 6)
  F.w16(mon(5) + S.Pokemon.hp, cap)
  F.check("the original companion can interact in a compatible interior with NPCs",
    fieldAt(2, 2, 7, 7, "Up") and tostring(select(2,talk())):upper() == "PIKACHU")
  F.check("a map change and Start menu preserve a consumed reward", count(berriesHeld()) == before + 1
    and (function()
      local credit = F.r8(stepAddress)
      tap("Start", 55); tap("B", 55)
      return F.r8(stepAddress) == credit and credit < 128
    end)())
  for _, point in ipairs({{75,0,20,12,"Down","Johto"},{37,0,6,8,"Down","Kanto"}}) do
    local reached = fieldAt(point[1],point[2],point[3],point[4],point[5])
    local line, nick
    if reached then line, nick = talk() end
    F.check(point[6] .. " field dialogue uses the same chosen Pokémon", line and nick:upper() == "PIKACHU")
  end
  if F.check("returns to the Hoenn weather fixture", fieldAt(0,9,5,9,"Down")) then
    local credit = F.r8(stepAddress)
    F.check("the party submenu changes the companion without adding gift credit", chooseFollower(first)
      and F.r8(stepAddress) == credit)
    F.check("A speaks to the newly selected Bulbasaur", fieldAt(0,9,5,9,"Down")
      and tostring(select(2,talk())):upper() == "BULBASAUR")
    F.check("selecting Pikachu again preserves the current walking interval", chooseFollower(5)
      and F.r8(stepAddress) == credit + 1 and fieldAt(0,9,5,9,"Down"))
    for _,weather in ipairs({{3,"rain"},{4,"snow"}}) do
      script({0xA4,weather[1],0,0xA5,2}); F.idle(200)
      local line = talk(nil,weather[2])
      F.check("a direct reaction works in " .. weather[2], line and F.r8(S.gWeather + 0x210) == weather[1])
    end
    F.w16(mon(5) + S.Pokemon.hp, 5)
    F.w32(mon(5) + 80, 8)
    local snapshot, sick = monBytes(5), false
    for _ = 1, 10 do
      local line = talk()
      if line and line:find("being poisoned",1,true) then sick = true; break end
    end
    F.check("the original low-health poison reaction leaves the Pokémon intact", sick and monBytes(5) == snapshot)
    F.w32(mon(5) + 80, 0)
    local bike = {0x44}; halfword(bike,707); halfword(bike,1); bike[#bike+1] = 2
    script(bike)
    F.w16(F.sb1() + S.SaveBlock1.registeredItem,707)
    tap("Select", 70)
    local mounted = F.r8(S.gPlayerAvatar) & 6 ~= 0
    local ready = F.r8(stepAddress)
    tap("A", 50)
    F.check("A cannot interact with the pocketed companion while cycling", mounted and not displayed()
      and standing() and F.r8(stepAddress) == ready and count(berriesHeld()) == before + 1)
  end
  if os.getenv("PW_FOLLOW_TRAVEL") == "1" then
    if F.r8(S.gPlayerAvatar) & 6 ~= 0 then tap("Select", 70) end
    F.check("reaches an ordinary corridor for walking, running and cycling", warp(0, 16, 7, 6))
    F.check("selects the non-lead Pikachu with the actual party submenu",
      chooseFollower(first) and chooseFollower(5))
    F.check("walks to the next tile", F.step("Down"))
    local x, y = F.pos()
    joypad.set({Down=true, B=true})
    for _ = 1, 24 do emu.frameadvance() end
    F.idle(24)
    F.check("running on foot moves further down the route", F.pos() == x and select(2,F.pos()) >= y + 2)
    F.check("A speaks to Pikachu on foot before cycling", tostring(select(2,talk())):upper() == "PIKACHU")
    F.check("starts the cycling segment on the same route", warp(0, 16, 7, 6))
    tap("Select", 70)
    local timings, py, previous = {}, 6, nil
    for frame = 1, 90 do
      joypad.set({Down=true}); emu.frameadvance()
      local now = select(2,F.pos())
      if now > py then
        if previous then timings[#timings+1] = frame - previous end
        py, previous = now, frame
        if #timings == 4 then break end
      end
    end
    F.idle(50)
    F.check("the bike attains the original Mach speed", F.r8(S.gPlayerAvatar) & 6 ~= 0
      and table.concat(timings,",") == "16,8,4,4", table.concat(timings,","))
    for _ = 1, 58 do joypad.set({B=true}); emu.frameadvance() end
    F.check("the same ride switches to Acro hopping", F.r8(S.gPlayerAvatar + 8) == 3)
    resources("land Acro hopping")
    F.idle(65); tap("Select", 70)
    F.check("walking after dismount restores the chosen Pikachu",
      F.r8(S.gPlayerAvatar) & 6 == 0 and F.step("Up") and tostring(select(2,talk())):upper() == "PIKACHU")
    local heal = F.sb1() + S.SaveBlock1.lastHealLocation
    local g,m = F.r8(heal), F.r8(heal+1)
    local chosen, selected = monBytes(5), partyAction(4, 38)
    if selected then tap("A", 70) end
    for _ = 1, 90 do
      if standing() and F.grp() == g and F.mapn() == m then break end
      tap("A", 15)
    end
    F.check("Abra uses Teleport and leaves Pikachu chosen and intact", selected and standing()
      and F.grp() == g and F.mapn() == m and F.r8(slotAddress()) == 6 and monBytes(5) == chosen,
      string.format("at %d/%d expected %d/%d", F.grp(), F.mapn(), g, m))
    resources("field after Teleport")
  end
  F.check("no crash", not F.crashScreen())
  F.finish()
end)
