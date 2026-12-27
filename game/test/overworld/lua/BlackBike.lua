-- The Black Bike: a present from the staff of the three bike shops to a player who already has a
-- bike, ridden like the Acro Bike under its own sprite.
--
-- 1. Shops (Mauville, Goldenrod, Cerulean): nothing for a player without a bike (Mauville), one
--    Black Bike for a player with one, and never a second.
-- 2. Sprite: SELECT mounts it with the black sprite of the player's look and the Acro Bike's
--    physics; it stays black through the Bag, a save and Continue; the red bikes are red
--    after it, and it is black again after them.
-- 3. The Cycling Road gate lets its owner through and seats them on it.
--
-- PW_APPEARANCE=<gender>:<look> repeats it with another look; lib.lua's sampler then checks every pose.
-- Run via test/overworld/mgba-run.sh test/overworld/lua/BlackBike.lua <rom>
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "BlackBike")

local HUB = 100
local MAUVILLE_SHOP, GOLDENROD_SHOP, CERULEAN_SHOP = { 10, 1 }, { 84, 0 }, { 41, 6 }
local PETALBURG = { 0, 0 }
local GATE16, ROUTE16 = { 59, 1 }, { 37, 34 }
local BICYCLE, MACH, ACRO, BLACK = 706, 707, 708, 895
local FLAG_RECEIVED_BIKE, FLAG_GOT_BICYCLE, FLAG_BLACK_BIKE = 0x5A, 0xA40 + 0x271, 0x37
local AVATAR_MACH, AVATAR_ACRO = 0x02, 0x04
local ASSISTANT = 2 -- local id in Mauville's shop; the assistant wanders
local USM_ICO_BAG, USM_ICO_SAVE, SENTINEL = 2, 7, 0xFFFF
local CONTEXT_RUNNING = 0
-- OBJ_EVENT_GFX_*_BLACK_BIKE, by look and gender
local BLACK_GFX = {
  [0] = { [0] = 532, [1] = 533 }, [1] = { [0] = 536, [1] = 537 }, [2] = { [0] = 534, [1] = 535 },
  [3] = { [0] = 538, [1] = 539 }, [4] = { [1] = 540 },
}

local function where() local x, y = F.pos(); return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y) end
local function mapIs(m) return F.grp() == m[1] and F.mapn() == m[2] end
local function flagGet(id) return (F.r8(F.sb1() + S.SaveBlock1.flags + id // 8) >> (id % 8)) & 1 == 1 end
local function d(n) return (n // 100) % 10, (n // 10) % 10, n % 10 end
local function warp(m, w, tag)
  local gh, gt, go = d(m[1]); local mh, mt, mo = d(m[2]); local wh, wt, wo = d(w)
  return F.warpTo(gh, gt, go, mh, mt, mo, wh, wt, wo, m[1], m[2], tag)
end
local SCRIPT_BUF = S.gStringVar4 + 960
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, CONTEXT_RUNNING)
  F.idle(20)
end
local function addItem(id) runScript({ 0x44, id & 0xFF, id >> 8, 1, 0, 0x02 }) end
local function removeItem(id) runScript({ 0x45, id & 0xFF, id >> 8, 1, 0, 0x02 }) end
local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= CONTEXT_RUNNING
end
-- The Bag stores each key item's quantity XORed with the low half of the encryption key.
local function qty(id)
  local key = F.r32(F.sb2() + S.SaveBlock2.encryptionKey) & 0xFFFF
  local ptr = F.r32(S.gBagPockets + 4 * S.BagPocket.stride)
  local n = 0
  for s = 0, F.pocketCap(4) - 1 do
    if F.r16(ptr + s * 4) == id then n = n + (F.r16(ptr + s * 4 + 2) ~ key) end
  end
  return n
end
local function talk(dir, tag)
  F.face(dir)
  F.press("A", 2)
  local started = false
  for _ = 1, 120 do
    if not hasControl() then started = true; break end
    F.idle(1)
  end
  if not started then return false end
  F.idle(100)
  F.shot(tag)
  for i = 1, 200 do
    F.press("A", 2); F.idle(60)
    if hasControl() then return true end
    if i <= 5 then F.shot(tag .. "_" .. i) end
  end
  return false
end

local function assistantPos()
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(o) & 1 == 1 and F.r8(o + S.ObjectEvent.localId) == ASSISTANT then
      return F.rs16(o + S.ObjectEvent.x) - 7, F.rs16(o + S.ObjectEvent.y) - 7
    end
  end
end
-- Follows the wandering assistant until they stand on a tile beside the player, then talks.
local function talkToAssistant(tag)
  for _ = 1, 60 do
    local x, y = F.pos()
    local ax, ay = assistantPos()
    if not ax then return false end
    local dx, dy = ax - x, ay - y
    local dir = dx ~= 0 and (dx > 0 and "Right" or "Left") or (dy > 0 and "Down" or "Up")
    if math.abs(dx) + math.abs(dy) == 1 then
      if talk(dir, tag) then return true end
    elseif not F.step(dir) and dy ~= 0 then
      F.step(dy > 0 and "Down" or "Up")
    end
  end
  return false
end

local function shop(tag, map, reach)
  F.check(tag .. ": warped into the shop", warp(map, 0, tag), where())
  F.idle(30)
  F.check(tag .. ": the staff hand over the Black Bike", reach(tag .. "_gift") and qty(BLACK) == 1, "black=" .. qty(BLACK))
  F.check(tag .. ": and never a second", reach(tag .. "_again") and qty(BLACK) == 1, "black=" .. qty(BLACK))
end
local function goldenrodClerk(tag) return F.leg(3, 6) and talk("Left", tag) end
local function ceruleanClerk(tag)
  local _, y = F.pos()
  if y == 9 then F.step("Up") end -- off the doormat
  return (y == 3 or F.leg(6, 8) and F.leg(6, 3)) and F.leg(7, 3) and talk("Right", tag)
end

local function avatar() return F.r8(S.gPlayerAvatar) end
local function blackGfx()
  local look = (os.getenv("PW_APPEARANCE") or ""):match(":(%d)$")
  return BLACK_GFX[tonumber(look or 0)][F.r8(F.sb2() + S.SaveBlock2.playerGender)]
end
local function state()
  return string.format("avatar=%02X gfx=%s want=%d flag=%s", avatar(), tostring(F.playerGfxId()), blackGfx(),
    tostring(flagGet(FLAG_BLACK_BIKE)))
end
local function register(id)
  for i = 0, 3 do F.w16(F.sb1() + S.SaveBlock1.registeredItem + i * 2, i == 0 and id or 0) end
end
local function onBike() return avatar() & (AVATAR_MACH | AVATAR_ACRO) ~= 0 end
local function toggle(id)
  register(id)
  local was = onBike()
  F.press("Select", 2)
  for _ = 1, 150 do F.idle(1); if onBike() ~= was then break end end
  F.idle(40)
  return onBike() ~= was
end
local function ridesBlack() return avatar() & AVATAR_ACRO ~= 0 and F.playerGfxId() == blackGfx() end
local function save()
  F.w16(S.gSaveAttemptStatus, SENTINEL)
  F.press("Start", 2); F.idle(60)
  if not F.selectStartIcon(USM_ICO_SAVE) then return false end
  for _ = 1, 200 do
    if F.r16(S.gSaveAttemptStatus) ~= SENTINEL then break end
    F.press("A", 2); F.idle(18)
  end
  F.idle(60)
  return F.r16(S.gSaveAttemptStatus) == 1
end

F.run(function()
  if not F.boot(HUB) then F.check("boot to the hub", false); F.finish(); return end
  F.noWildPokemon()

  F.check("nobike: warped into Mauville's shop", warp(MAUVILLE_SHOP, 0, "nobike"), where())
  F.check("nobike: nothing for a player without a bike", talkToAssistant("nobike") and qty(BLACK) == 0)

  F.setFlag(FLAG_RECEIVED_BIKE); addItem(MACH)
  shop("mauville", MAUVILLE_SHOP, talkToAssistant)
  removeItem(BLACK)
  shop("goldenrod", GOLDENROD_SHOP, goldenrodClerk)
  removeItem(BLACK); removeItem(MACH); F.setFlag(FLAG_RECEIVED_BIKE, false)
  F.setFlag(FLAG_GOT_BICYCLE); addItem(BICYCLE)
  shop("cerulean", CERULEAN_SHOP, ceruleanClerk)
  addItem(MACH); addItem(ACRO)

  F.check("ride: warped to Petalburg City", warp(PETALBURG, 0, "petalburg"), where())
  F.check("ride: SELECT mounts the Black Bike", toggle(BLACK) and ridesBlack(), state())
  F.shot("ride_side_a")
  F.press("B", 40); F.shot("ride_wheelie")
  for _, dir in ipairs({ "Down", "Right", "Up", "Left" }) do
    F.press(dir, 24); F.shot("ride_" .. dir); F.idle(30)
  end
  F.check("ride: still black after moving", ridesBlack(), state())
  F.press("Start", 2); F.idle(60)
  F.check("bag: opened while riding", F.selectStartIcon(USM_ICO_BAG))
  F.press("A", 2); F.idle(200); F.shot("bag")
  for _ = 1, 20 do if hasControl() then break end; F.press("B", 2); F.idle(40) end
  F.check("bag: still on the Black Bike back in the field", hasControl() and ridesBlack(), state())
  F.check("save: saved while riding", save())
  client.reboot_core()
  F.idle(60)
  F.check("save: Continue starts in Petalburg City", F.boot(nil, true) and mapIs(PETALBURG), where())
  F.idle(60)
  F.check("save: Continue seats the player on the Black Bike", ridesBlack(), state())
  F.shot("continue")
  F.check("swap: SELECT dismounts", toggle(BLACK) and not onBike(), state())

  for _, id in ipairs({ MACH, ACRO, BICYCLE }) do
    F.check(id .. ": mounts", toggle(id), state())
    F.check(id .. ": is not black", F.playerGfxId() ~= blackGfx() and not flagGet(FLAG_BLACK_BIKE), state())
    F.check(id .. ": dismounts", toggle(id), state())
    F.check(id .. ": the Black Bike is black again after it", toggle(BLACK) and ridesBlack(), state())
    F.check(id .. ": and dismounts", toggle(BLACK), state())
  end

  for _, id in ipairs({ MACH, ACRO, BICYCLE }) do removeItem(id) end
  F.setFlag(FLAG_BLACK_BIKE, false)
  F.check("gate: warped to the Route 16 gate", warp(GATE16, 3, "gate"), where())
  F.idle(40)
  F.leg(2, 12)
  for _ = 1, 60 do if hasControl() then break end; F.press("B", 2); F.idle(20) end
  F.press("Left", 30)
  for _ = 1, 300 do if mapIs(ROUTE16) and hasControl() then break end; F.idle(1) end
  F.idle(60)
  F.check("gate: the owner of only a Black Bike reaches the Cycling Road", mapIs(ROUTE16), where())
  F.check("gate: seated on it", ridesBlack(), state())
  F.shot("gate")
  F.finish()
end)
