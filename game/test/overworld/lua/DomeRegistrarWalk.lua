-- Exercise the World registrar on all four sides without moving to the old singles counter.

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "DomeRegistrarWalk")

local LOBBY_G, LOBBY_M = 26, 18
local CHAMPION_FLAGS = { 0xA48, 0xA49, 0xA4A }
local MODE = 0x40F7
local REGISTRAR, PLAYER, FOLLOWER = 5, 0xFF, 0xFE

local function flag(id)
  local address = F.sb1() + S.SaveBlock1.flags + id // 8
  F.w8(address, F.r8(address) | (1 << (id % 8)))
end

local function var(id) return F.r16(F.sb1() + S.SaveBlock1.vars + (id - 0x4000) * 2) end

local function objects()
  local list = {}
  for i = 0, 15 do
    local a = S.gObjectEvents + i * S.ObjectEvent.stride
    if (F.r8(a) & 1) ~= 0 then
      list[#list + 1] = {
        id = F.r8(a + S.ObjectEvent.localId),
        x = F.rs16(a + S.ObjectEvent.x) - 7, y = F.rs16(a + S.ObjectEvent.y) - 7,
        invisible = (F.r8(a + 1) & 0x20) ~= 0,
      }
    end
  end
  return list
end

local function object(id)
  for _, o in ipairs(objects()) do if o.id == id then return o end end
end

local function collides(x, y)
  local L = S.gBackupMapLayout
  local w = F.r32(L + S.BackupMapLayout.width)
  local block = F.r16(F.r32(L + S.BackupMapLayout.map) + 2 * ((x + 7) + (y + 7) * w))
  return ((block >> 10) & 3) ~= 0
end

local function liveMenu()
  for i = 0, S.Task.count - 1 do
    local task = S.gTasks + i * S.Task.stride
    local fn = F.r32(task + S.Task.func) & 0xFFFFFFFE
    if F.r8(task + S.Task.isActive) ~= 0 then
      if fn == S.Task_HandleYesNoInput or fn == S.Task_CallYesOrNoCallback then return "yesno" end
      if fn == S.Task_HandleMultichoiceInput then return "multi" end
    end
  end
end

local function untilMenu(tag)
  for _ = 1, 60 do
    if F.reportCrash("menu_" .. tag) then return nil end
    local kind = liveMenu()
    if kind then F.idle(12); return kind end
    F.press("A", 2); F.idle(30)
  end
  F.L("  " .. tag .. ": no menu went live"); F.shot(tag .. "_nomenu")
end

local function choose(want, tag, settle)
  for _ = 1, 8 do
    local c = F.mcur()
    if c == want then F.press("A", 2); F.idle(settle or 45); return true end
    F.press(c > want and "Up" or "Down", 2); F.idle(12)
  end
  F.L("  " .. tag .. ": cursor never reached " .. want)
  return false
end

local function scriptRunning() return F.r8(S.sGlobalScriptContextStatus) ~= 2 end

local SIDES = {
  { name = "below", dx = 0, dy = 1, face = "Up" },
  { name = "left", dx = -1, dy = 0, face = "Right" },
  { name = "right", dx = 1, dy = 0, face = "Left" },
  { name = "above", dx = 0, dy = -1, face = "Down" },
}

local function talkFrom(side)
  for _ = 1, 20 do
    local r = object(REGISTRAR)
    assert(r, "Registrar object missing")
    local tx, ty = r.x + side.dx, r.y + side.dy
    local ax = side.dx < 0 and 6 or 10
    if not collides(tx, ty) and F.route({ { ax, 12 }, { ax, ty }, { tx, ty } }, "to_" .. side.name) then
      r = object(REGISTRAR)
      if r.x + side.dx == tx and r.y + side.dy == ty then
        F.face(side.face); F.press("A", 2); F.idle(30)
        if scriptRunning() then
          F.L(string.format("  talked from %s: player (%d,%d) registrar (%d,%d)", side.name, tx, ty, r.x, r.y))
          return true
        end
      end
    end
    F.idle(40)
  end
  return false
end


local function competition()
  local data = {}
  local addr = F.sb2() + S.SaveBlock2.competition
  for i = 0, 23 do data[#data + 1] = F.r8(addr + i) end
  return table.concat(data, ",")
end

F.run(function()
  assert(F.boot(100), "Fresh game did not boot")
  assert(F.warpTo(0, 2, 6, 0, 1, 8, 0, 0, 0, LOBBY_G, LOBBY_M, "dome"), "Dome warp failed")
  F.idle(60)
  for _, id in ipairs(CHAMPION_FLAGS) do flag(id) end
  local base = F.out .. "DomeRegistrarWalk_base.ss"
  client.savestate(base)

  for _, side in ipairs(SIDES) do
    client.loadstate(base); F.idle(10)
    local tag = "registrar_" .. side.name
    local expected = competition()
    if F.check(tag .. ": approached and spoke to the registrar", talkFrom(side)) then
      local before = object(PLAYER)
      F.check(tag .. ": registration can be declined", untilMenu(tag) == "multi"
        and choose(0, tag) and untilMenu(tag .. "_entry") == "yesno"
        and choose(1, tag .. "_decline") and untilMenu(tag .. "_return") == "multi")
      for _ = 1, 30 do
        if not scriptRunning() then break end
        F.press("B", 2); F.idle(20)
      end
      local p = object(PLAYER)
      local free = not collides(p.x, p.y)
      for _, o in ipairs(objects()) do
        if o.id ~= PLAYER and o.id ~= FOLLOWER and not o.invisible and o.x == p.x and o.y == p.y then
          free = false
        end
      end
      F.check(tag .. ": back in control on original free tile",
        not scriptRunning() and F.grp() == LOBBY_G and F.mapn() == LOBBY_M
          and p.x == before.x and p.y == before.y and free and F.ensureFree())
      F.check(tag .. ": cancellation preserves legacy mode and the competition record",
        var(MODE) == 0 and competition() == expected)
    end
  end
  F.finish()
end)
