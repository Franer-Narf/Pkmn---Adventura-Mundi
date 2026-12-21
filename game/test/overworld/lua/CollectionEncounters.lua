-- Use the native DexNav search, walk to its real tile and capture the selected
-- species/form. The registered value and starting tile are fixture inputs.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "CollectionEncounters")
local B = require("bank_pc_lib")(F, S)

local function flag(id)
  local addr = F.sb1() + S.SaveBlock1.flags + id // 8
  F.w8(addr, F.r8(addr) | (1 << (id % 8)))
end

local function var(id, value)
  F.w16(F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2, value)
end

local function dex(field, nat)
  local bit = nat - 1
  return F.r8(F.sb1() + field + bit // 8) & (1 << (bit % 8)) ~= 0
end

local function battleInput()
  local fn = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, expected in ipairs(S.ActionInputFunctions) do
    if fn == expected then return true end
  end
  return false
end

local function supplyBall()
  local pocket = F.r32(S.gBagPockets + S.BagPocket.stride)
  local key = F.r16(F.sb2() + S.SaveBlock2.encryptionKey)
  F.w16(pocket, 4)
  F.w16(pocket + 2, 10 ~ key)
end

local directions = {{"Right", 1, 0}, {"Down", 0, 1}, {"Left", -1, 0}, {"Up", 0, -1}}

local function towards(tx, ty)
  local grid = S.gBackupMapLayout
  local width, height, tiles = F.r32(grid), F.r32(grid + 4), F.r32(grid + 8)
  local px, py = F.pos()
  px, py, tx, ty = px + 7, py + 7, tx + 7, ty + 7
  local function at(x, y) return y * width + x end
  local occupied = {}
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(o) & 1 ~= 0 then occupied[at(F.r16(o + S.ObjectEvent.x), F.r16(o + S.ObjectEvent.y))] = true end
  end
  local queue, first, seen = {{px, py}}, 1, {[at(px, py)] = true}
  while first <= #queue do
    local x, y, start = table.unpack(queue[first])
    first = first + 1
    if x == tx and y == ty then return start end
    for _, d in ipairs(directions) do
      local nx, ny = x + d[2], y + d[3]
      local i = at(nx, ny)
      if nx >= 7 and ny >= 7 and nx < width - 7 and ny < height - 7
        and not occupied[i] and not seen[i] and F.r16(tiles + i * 2) & 0xC00 == 0 then
        seen[i] = true
        queue[#queue + 1] = {nx, ny, start or d[1]}
      end
    end
  end
end

local function search(species)
  for attempt = 1, 25 do
    if not B.await(B.unlocked, "B", 900) then return false end
    if not B.warp(75, 5, 27, 19) then return false end
    var(0x4021, 220)
    var(0x40FE, species)
    supplyBall()
    B.tap("R", 25)
    local searchPtr = F.r32(S.sDexNavSearchDataPtr)
    if searchPtr ~= 0 then
      for _ = 1, 45 do
        searchPtr = F.r32(S.sDexNavSearchDataPtr)
        if searchPtr == 0 then break end
        local tx = F.r16(searchPtr + 18) - 7
        local ty = F.r16(searchPtr + 20) - 7
        local dir = towards(tx, ty)
        if not dir or not F.step(dir) then break end
      end
      if B.await(battleInput, "A", 600) then return true end
      F.L("search attempt " .. attempt .. " did not reach the moving encounter")
    end
  end
  return false
end

F.run(function()
  if not F.check("boots with own test party", F.boot(nil, true) and F.r8(S.gPartiesCount) > 0) then
    F.finish(); return
  end
  flag(0x948); flag(0x949); flag(0xA06)
  local paldeanWooper, wooperNational = 1405, 194
  if not F.check("real DexNav search enters battle on Route 32", search(paldeanWooper)) then
    F.finish(); return
  end
  F.check("the wild form is Paldean Wooper", F.r16(S.gBattleMons + S.BattlePokemon.size) == paldeanWooper)
  F.shot("wooper-paldea-encuentro")
  F.press("R", 4); F.idle(240)
  F.check("capture marks Wooper seen and caught",
    B.await(B.unlocked, "A", 4000) and F.outcome() == 7
    and dex(S.SaveBlock1.dexSeen, wooperNational) and dex(S.SaveBlock1.dexCaught, wooperNational))
  F.finish()
end)
