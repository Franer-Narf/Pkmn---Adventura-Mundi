-- Use the real party menu, field callbacks and save slots with disposable parties.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraFieldAbilities")
local mode = os.getenv("PW_FIELD_CASE") or "own"
local action = { Flash=31, Surf=34, Teleport=38, Dig=39, Secret=40, Milk=41, Soft=42,
                 Scent=43, RockClimb=44, Defog=45, Whirlpool=46, Headbutt=47 }
local function tap(key, settle)
  F.press(key, 2); F.idle(settle or 14)
end
local function waitFor(done, frames, key)
  for n = 1, frames or 400 do
    if done() then return true end
    if key and n % 17 == 0 then tap(key, 0) else F.idle(1) end
  end
  return not not done()
end
local function field()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end
local function script(bytes)
  local buf = S.gStringVar4 + 960
  for i, b in ipairs(bytes) do F.w8(buf + i - 1, b) end
  local context = S.sGlobalScriptContext
  F.w8(context, 0)
  F.w8(context + 1, 1)
  F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buf)
  F.w8(S.sGlobalScriptContextStatus, 0)
end
local function word(t, n)
  t[#t + 1] = n & 255
  t[#t + 1] = (n >> 8) & 255
end
local function create(species)
  local t = {0x23}
  word(t, (S.ScrCmd_createmon | 1) & 65535)
  word(t, S.ScrCmd_createmon >> 16)
  t[#t + 1], t[#t + 2] = 0, 6
  word(t, species)
  word(t, 25)
  word(t, 0)
  word(t, 30) -- four supplied moves, masks 17 through 20
  for _, move in ipairs({33, 45, 98, 129}) do word(t, move) end
  t[#t + 1] = 2
  script(t); F.idle(25)
end
local function flag(id)
  local addr = F.sb1() + S.SaveBlock1.flags + id // 8
  F.w8(addr, F.r8(addr) | (1 << (id % 8)))
end
local function warp(group, map, x, y)
  local t = {0x39, group, map, 255}
  word(t, x); word(t, y)
  t[#t + 1], t[#t + 2] = 0x27, 2
  script(t)
  local ok = waitFor(function() return F.grp() == group and F.mapn() == map and field() end, 1000, "B")
  F.idle(80)
  return ok
end
local function open(slot)
  tap("Start", 55)
  if not F.selectStartIcon(1) then return false end
  tap("A", 65)
  if F.cb2() ~= S.CB2_UpdatePartyMenu then return false end
  for _ = 1, 10 do
    local current = F.r8(S.gPartyMenu + 9)
    if current == slot then break end
    tap(current > slot and "Up" or "Down")
  end
  if F.r8(S.gPartyMenu + 9) ~= slot then return false end
  tap("A", 40)
  return F.taskLive(S.Task_HandleSelectionMenuInput)
end
local function choose(slot, which)
  if not open(slot) or not F.selectPartyAction(which) then return false end
  tap("A", 60)
  return true
end
local function mon(slot) return S.gParties + slot * S.Pokemon.size end
local function snapshot(addr, count)
  local bytes = {}
  for i = 0, count - 1 do bytes[i + 1] = string.char(F.r8(addr + i)) end
  return table.concat(bytes)
end
local function unchangedMon(slot)
  local addr = mon(slot)
  -- hpLost is a derived 12-bit field updated by intentional HP transfer and save.
  return snapshot(addr, 30) .. string.char(F.r8(addr + 31) & 0xF0) .. snapshot(addr + 32, 54)
end
local function hp(slot) return F.r16(mon(slot) + 86) end
local function capacity(slot) return F.r16(mon(slot) + 88) end
local function setHp(slot, value) F.w16(mon(slot) + 86, value) end
local function saveContinue()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  tap("Start", 60)
  if not F.selectStartIcon(7) or not waitFor(function() return F.r16(S.gSaveAttemptStatus) == 1 end, 1000, "A") then return false end
  F.idle(100)
  client.reboot_core(); F.idle(240)
  return F.boot(nil, true) and F.r8(F.sb2() + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
    and F.r32(F.sb2() + 0xF2C) == 0x444E4D41
end
local function heapUsed()
  local total, addr = 0, S.gHeap
  for _ = 1, 512 do
    if addr < S.gHeap or addr >= S.gHeap + 0x1C500 or F.r16(addr + 2) ~= 0xA3A3 then return end
    local size = F.r32(addr + S.MemBlock.size) & S.MemBlock.sizeMask
    if F.r16(addr) & 1 ~= 0 then total = total + size end
    addr = F.r32(addr + S.MemBlock.next)
    if addr == S.gHeap then return total end
  end
end
local function resources(tag)
  local sprites, palettes, tiles = 0, 0, 0
  for i = 0, 63 do
    if F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1 ~= 0 then sprites = sprites + 1 end
  end
  for i = 0, 15 do if F.r16(S.sSpritePaletteTags + i * 2) ~= 0xFFFF then palettes = palettes + 1 end end
  for i = 0, 127 do
    local bits = F.r8(S.sSpriteTileAllocBitmap + i)
    for j = 0, 7 do tiles = tiles + ((bits >> j) & 1) end
  end
  local oam = F.r8(S.sOamDummyIndex)
  local window = S.gWindows + F.r8(S.sMenu + 5) * S.Window.stride
  local windowTiles = F.r8(window + S.Window.width) * F.r8(window + S.Window.height)
  F.L(string.format("FIELD_RESOURCES %s heap=%s sprites=%d oam=%d palettes=%d obj_tiles=%d window_tiles=%d",
      tag, tostring(heapUsed()), sprites, oam, palettes, tiles, windowTiles))
  return heapUsed()
end

local function repertoire()
  if not F.check("open the Smeargle submenu", open(0)) then return end
  local actions = F.partyActions()
  local list = {}
  for _, id in ipairs(actions) do list[#list + 1] = tostring(id) end
  F.L("actions " .. table.concat(list, ","))
  local expected = {0}
  for id = 30, 47 do expected[#expected + 1] = id end
  for _, id in ipairs({1, 3, 28, 29, 2}) do expected[#expected + 1] = id end
  F.check("all 18 abilities plus the six original actions, without duplicate or truncation",
    #actions == #expected and table.concat(actions, ",") == table.concat(expected, ","))
  local menuHeap = resources("first")
  F.shot("repertoire_top")
  for id = 30, 47 do
    F.check("select field action " .. id, F.selectPartyAction(id))
  end
  F.shot("repertoire_end")
  F.check("can reach the ordinary Cancel at the bottom", F.selectPartyAction(2))
  F.check("can scroll all the way back to Summary", F.selectPartyAction(0))
  F.check("same heap allocation across the whole list", menuHeap and resources("after_scroll") == menuHeap)
  tap("B", 50)
  F.check("B cancels without closing the party", F.cb2() == S.CB2_UpdatePartyMenu)
  tap("A", 40)
  F.check("reopening restores the first entry and allocation", F.mcur() == 0 and heapUsed() == menuHeap)
  tap("B", 40); tap("B", 80)
end

local function transfer(slot, move, title)
  setHp(slot, capacity(slot))
  setHp(0, 1)
  local sender = hp(slot)
  local recipient = hp(0)
  local before = unchangedMon(slot) .. unchangedMon(0)
  local selected = choose(slot, move)
  F.check(title .. ": selects the native transfer ability from the menu", selected)
  if selected then
    for _ = 1, slot do tap("Up") end
    tap("A", 100)
    waitFor(function() return hp(slot) < sender and hp(0) > recipient end, 240)
    F.check(title .. ": transfers exactly one fifth of the donor's maximum HP",
      hp(slot) == sender - capacity(slot) // 5 and hp(0) == recipient + capacity(slot) // 5,
      string.format("donor %d->%d, target %d->%d", sender, hp(slot), recipient, hp(0)))
    F.check(title .. ": donor and recipient retain their combat and identity records",
      before == unchangedMon(slot) .. unchangedMon(0))
  end
  F.idle(240)
  waitFor(field, 500, "B")
end

local function rockClimb()
  if not F.check("arrive on Route 101 for the temporary Rock Climb terrain", warp(0, 16, 10, 12)) then return end
  F.face("Up")
  local x, y = F.pos()
  local layout = F.r32(S.gMapHeader)
  local source = F.r32(layout + S.MapLayout.primaryTileset)
  local attrs = F.r32(source + S.Tileset.metatileAttributes)
  -- A temporary copy of the active Emerald tileset and two metatiles, in a
  -- preserved scratch range of the disposable save. This case never saves.
  local scratch = F.r32(S.gPokemonStoragePtr) + 0x3000
  local original = snapshot(scratch, 0x840)
  local temporaryTileset, temporaryAttrs = scratch + 0x20, scratch + 0x40
  for i = 0, 0x18 - 4, 4 do F.w32(temporaryTileset + i, F.r32(source + i)) end
  for i = 0, 0x400 - 4, 4 do F.w32(temporaryAttrs + i, F.r32(attrs + i)) end
  for i = 0, 0x1C - 4, 4 do F.w32(scratch + i, F.r32(layout + i)) end
  F.w32(scratch + S.MapLayout.primaryTileset, temporaryTileset)
  F.w32(temporaryTileset + S.Tileset.metatileAttributes, temporaryAttrs)
  local tile = 0x7F
  F.w16(temporaryAttrs + tile * 2, (F.r16(temporaryAttrs + tile * 2) & 0xFF00) | 239)
  local grid = F.r32(S.gBackupMapLayout + S.BackupMapLayout.map)
  local width = F.r32(S.gBackupMapLayout + S.BackupMapLayout.width)
  local tile1 = grid + (x + 7 + (y + 6) * width) * 2
  local tile2 = tile1 - width * 2
  local first, second = F.r16(tile1), F.r16(tile2)
  F.w16(tile1, (first & 0xFC00) | tile)
  F.w16(tile2, (second & 0xFC00) | tile)
  F.w32(S.gMapHeader, scratch)
  tap("A", 35)
  F.check("Rock Climb offers the field action after A", F.r8(S.sGlobalScriptContextStatus) == 0)
  local moved = waitFor(function()
    local px, py = F.pos()
    return px == x and py == y - 3 and field()
  end, 1000, "A")
  F.check("Rock Climb crosses the two metatiles and returns movement", moved)
  F.w32(S.gMapHeader, layout)
  F.w16(tile1, first); F.w16(tile2, second)
  for i = 1, #original do F.w8(scratch + i - 1, original:byte(i)) end
end

local function defog()
  if not F.check("enter the original fog in Lavaridge Gym", warp(4, 2, 11, 17)
      and F.r8(S.gWeather + 0x210) == 6) then return end
  local before = unchangedMon(0)
  F.check("select Defog from the end of the repertoire", choose(0, action.Defog))
  F.check("Defog clears the fog and returns control", waitFor(function()
    return F.r8(S.gWeather + 0x210) == 0 and field()
  end, 1200, "A"))
  F.check("Defog leaves the user and its moves intact", unchangedMon(0) == before)
end

local function dig()
  if not F.check("arrive at the Route 116 cave entrance", warp(0, 31, 47, 9)) then return end
  F.press("Up", 16)
  if not F.check("walk into Rusturf Tunnel", waitFor(function() return F.grp() == 24 and F.mapn() == 4 and field() end, 400, "B")) then return end
  F.check("select Dig from the submenu", choose(0, action.Dig))
  F.check("Dig returns to the Route 116 entrance", waitFor(function()
    return F.grp() == 0 and F.mapn() == 31 and field()
  end, 1200, "A"))
end

local function teleport()
  local heal = F.sb1() + S.SaveBlock1.lastHealLocation
  local group, map = F.r8(heal), F.r8(heal + 1)
  if not F.check("arrive on Route 101 for Teleport", warp(0, 16, 10, 12)) then return end
  setHp(5, 0)
  local before = unchangedMon(5)
  F.check("fainted Abra without Teleport learned offers the move", choose(5, action.Teleport))
  F.check("Teleport returns to the last healing map", waitFor(function()
    return F.grp() == group and F.mapn() == map and field()
  end, 1200, "A"))
  F.check("Teleport leaves the user and its moves intact", unchangedMon(5) == before)
end

local function scent()
  if not F.check("arrive in the wild grass on Route 101", warp(0, 16, 12, 12)) then return end
  F.check("select Sweet Scent from the submenu", choose(0, action.Scent))
  F.check("Sweet Scent triggers a wild battle in the grass",
    waitFor(function() return F.battlers() == 2 and F.cb2() == S.BattleMainCB2 and F.battleFlags() & 8 == 0 end, 1200))
end

local function secretPower()
  if not F.check("arrive at a real Secret Base entrance", warp(0, 33, 47, 15)) then return end
  F.face("Up")
  local before = unchangedMon(0)
  F.check("select Secret Power without its TM or the move learned", choose(0, action.Secret))
  F.check("Secret Power opens the cave and accepts creation of the Secret Base",
    waitFor(function() return F.grp() == 25 and F.mapn() == 0 and field() end, 1500, "A"))
  F.check("Secret Power leaves the user and its moves intact", unchangedMon(0) == before)
end

F.run(function()
  if not F.check("boot", F.boot(nil, mode ~= "fresh")) then F.finish(); return end
  for i = 0, 6 * S.Pokemon.size - 1, 4 do F.w32(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  create(235); create(113); create(241); create(381); create(380); create(63)
  flag(0x948)
  F.check("create six compatible fixtures with unrelated combat moves", F.r8(S.gPartiesCount) == 6)
  if mode == "fresh" then
    repertoire()
  elseif mode == "rock" then
    rockClimb()
  elseif mode == "fog" then
    defog()
  elseif mode == "dig" then
    dig()
  elseif mode == "teleport" then
    teleport()
  elseif mode == "scent" then
    scent()
  elseif mode == "secret" then
    secretPower()
  else
    repertoire()
    transfer(1, action.Soft, "Soft-Boiled")
    transfer(2, action.Milk, "Milk Drink")
    local before = {}
    local pass = F.keyItemSlot(893)
    for slot = 0, 5 do before[slot] = unchangedMon(slot) end
    F.check("save and Continue with the AMND marker and version 16", saveContinue())
    local same = F.r8(S.gPartiesCount) == 6
    for slot = 0, 5 do same = same and unchangedMon(slot) == before[slot] end
    F.check("Continue keeps the team's combat and identity records", same)
    F.check("Continue keeps the same Hub Pass inventory slot", F.keyItemSlot(893) == pass)
    F.check("Continue rebuilds the full repertoire", open(0) and F.selectPartyAction(action.Headbutt))
  end
  F.finish()
end)
