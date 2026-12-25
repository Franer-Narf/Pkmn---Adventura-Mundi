-- Private Island route: dive in the waterfall lake, inner shore, caverns, summit, one-way ledge,
-- meadow cave and the tree that Cut removes. Instrumented: ownership, badges, clock, the party
-- and the first arrival at the lake. Every dive, step, warp, jump and cut uses field input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateIslandRoute")
local B = require("bank_pc_lib")(F, S)

local ISLAND, OUTSIDE, LAKE_BED, CAVERNS = 101, 0, 4, 5
local LEAGUES, OWNED = { 0xA48, 0xA49, 0xA4A }, 0xDD8
local JIRACHI, CUT_TREE = 3, 4
local SURFING, UNDERWATER = 1 << 3, 1 << 4

-- Cut trees keep one saved bit each. The island's tree is entry 293, the last one.
local REGION = 8
local TABLE_HASH, TREE_BITS, OLD_HASH = REGION + 1132, REGION + 1136, 0xCF719B0B

local function at(map, x, y)
  local px, py = F.pos()
  return F.grp() == ISLAND and F.mapn() == map and px == x and py == y
end
local function avatar(bit) return F.r8(S.gPlayerAvatar) & bit ~= 0 end

local function object(id)
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(o) & 1 ~= 0 and F.r8(o + S.ObjectEvent.localId) == id then
      return F.r16(o + S.ObjectEvent.x) - 7, F.r16(o + S.ObjectEvent.y) - 7
    end
  end
end

-- One tile while surfing or diving; F.step would carry the player a second tile.
local function glide(dir)
  local x0, y0 = F.pos()
  for _ = 1, 40 do
    joypad.set({ [dir] = true }); emu.frameadvance()
    local x, y = F.pos()
    if x ~= x0 or y ~= y0 then F.idle(24); return B.await(B.unlocked) end
  end
  return false
end
local function glideTo(...)
  for _, p in ipairs({ ... }) do
    for _ = 1, 40 do
      local x, y = F.pos()
      if x == p[1] and y == p[2] then break end
      local dir = x < p[1] and "Right" or x > p[1] and "Left" or y < p[2] and "Down" or "Up"
      if not glide(dir) then F.L(string.format("  stopped at (%d,%d) going %s", x, y, dir)); return false end
    end
  end
  return true
end

-- A dives and B rises; the question that follows defaults to YES.
local function fieldMove(key, map, x, y)
  F.press(key, 2)
  for i = 1, 1500 do
    if at(map, x, y) and B.unlocked() then return true end
    if i % 20 == 0 then F.press("A", 2) else F.idle(1) end
  end
  return false
end

local function through(dir, map, x, y)
  for i = 1, 900 do
    joypad.set({ [dir] = i <= 20 }); emu.frameadvance()
    if i > 20 and at(map, x, y) and B.unlocked() then F.idle(20); return true end
  end
  local px, py = F.pos()
  F.L(string.format("  %s led to %d/%d (%d,%d)", dir, F.grp(), F.mapn(), px, py))
  return false
end

local function blocked(dir)
  local x, y = F.pos()
  F.face(dir); F.press(dir, 24); F.idle(24)
  local nx, ny = F.pos()
  return x == nx and y == ny
end

local function route()
  if not F.check("arrives surfing in the waterfall lake", B.warp(ISLAND, OUTSIDE, 20, 34) and avatar(SURFING)) then return end
  F.press("A", 2); F.idle(60)
  F.check("the shallow water does not offer Dive", B.unlocked() and at(OUTSIDE, 20, 34))
  F.shot("lake")
  if not F.check("dives in the dark water", glideTo({ 20, 32 }) and fieldMove("A", LAKE_BED, 6, 12) and avatar(UNDERWATER)) then return end
  F.shot("lake-bed-west")
  F.check("the west clearing rises to the same lake", fieldMove("B", OUTSIDE, 19, 32) and avatar(SURFING) and not avatar(UNDERWATER))
  if not F.check("dives again and crosses the lake bed", fieldMove("A", LAKE_BED, 6, 12)
    and glideTo({ 9, 12 }, { 9, 9 }, { 11, 9 })) then F.shot("lake-bed-stuck"); return end
  F.press("B", 2); F.idle(60)
  F.check("the dark floor does not let the player rise", at(LAKE_BED, 11, 9) and B.unlocked())
  F.shot("lake-bed-middle")
  if not F.check("reaches the east clearing", glideTo({ 11, 8 }, { 14, 8 }, { 14, 6 }, { 17, 6 }, { 17, 3 })) then F.shot("lake-bed-stuck"); return end
  if not F.check("rises to the inner shore", fieldMove("B", OUTSIDE, 25, 22) and avatar(SURFING)) then return end
  F.shot("inner-shore")
  if not F.check("steps ashore", glideTo({ 28, 22 }) and not avatar(SURFING)) then return end
  F.check("the shore leads only to its cave", F.leg(28, 24) and blocked("Down") and blocked("Right") and F.leg(28, 22)
    and F.leg(32, 22) and blocked("Right") and blocked("Down"))
  if not F.check("Save/Continue on the inner shore", B.saveContinue() and at(OUTSIDE, 32, 22)) then return end

  if not F.check("enters the caverns", F.leg(31, 22) and through("Up", CAVERNS, 7, 17)) then return end
  F.shot("caverns-inner-entrance")
  F.check("the inner entrance leads back outside", through("Down", OUTSIDE, 31, 22) and through("Up", CAVERNS, 7, 17))
  if not F.check("walks to the stairs", F.route({ { 7, 15 }, { 6, 15 }, { 6, 6 }, { 14, 6 }, { 14, 4 } }, "stairs")) then return end
  F.shot("caverns-stairs")
  if not F.check("climbs to the summit", F.step("Up") and through("Up", OUTSIDE, 45, 9)) then F.shot("stairs-failed"); return end
  F.setLocalTime(23, 30, 5); F.idle(240)
  local x, y = object(JIRACHI)
  F.check("Jirachi waits at the summit at night", x == 49 and y == 9, string.format("(%s,%s)", tostring(x), tostring(y)))
  F.shot("summit")
  F.check("the summit is closed on every side", F.leg(44, 9) and blocked("Left") and F.leg(44, 10) and blocked("Down")
    and F.leg(51, 10) and blocked("Right") and blocked("Down") and F.leg(51, 8) and blocked("Up") and F.leg(50, 7) and blocked("Up"))
  F.check("Save/Continue on the summit", F.leg(47, 8) and B.saveContinue() and at(OUTSIDE, 47, 8))
  if not F.check("goes back down", F.leg(47, 9) and F.leg(45, 9) and through("Up", CAVERNS, 14, 3)) then return end

  if not F.check("reaches the ledge", F.route({ { 14, 6 }, { 17, 6 }, { 17, 7 }, { 21, 7 }, { 21, 11 } }, "ledge")) then return end
  F.face("Down"); F.press("Down", 6); B.await(function() return at(CAVERNS, 21, 13) and B.unlocked() end)
  if not F.check("jumps down the ledge", at(CAVERNS, 21, 13)) then F.shot("ledge-failed"); return end
  F.idle(20); F.shot("caverns-ledge")
  F.check("nobody can climb it", blocked("Up") and F.leg(24, 13) and blocked("Up") and F.leg(17, 13) and blocked("Up"))
  if not F.check("leaves to the meadow side", F.leg(22, 13) and F.leg(22, 17) and through("Down", OUTSIDE, 41, 23)) then return end
  local tx, ty = object(CUT_TREE)
  F.check("the tree closes the hedge", tx == 41 and ty == 25 and F.leg(41, 24) and blocked("Down"))
  F.shot("meadow-cave-tree")
  if not F.check("Cut removes the tree", (function()
    F.press("A", 2)
    return B.await(function() return not object(CUT_TREE) and B.unlocked() end, "A", 1500)
  end)()) then return end
  F.check("walks out to the meadow", F.leg(41, 27))
  F.shot("meadow-open")
  F.check("the meadow cave stops at the ledge", F.leg(41, 23) and through("Up", CAVERNS, 22, 17)
    and F.leg(22, 13) and blocked("Up"))
end

-- An older island save has neither the tree nor the new place for Jirachi in its templates.
local function olderSave()
  F.check("stands in the meadow", B.warp(ISLAND, OUTSIDE, 41, 28))
  local templates, size = F.sb1() + 0xF94, 24 -- struct ObjectEventTemplate objectEventTemplates[]
  for i = 0, size - 1 do F.w8(templates + (CUT_TREE - 1) * size + i, 0) end
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if F.r8(o) & 1 ~= 0 and F.r8(o + S.ObjectEvent.localId) == CUT_TREE then F.w8(o, 0) end
  end
  local bits = F.sb3() + TREE_BITS
  F.w8(bits, 0xA5); F.w32(F.sb3() + TABLE_HASH, OLD_HASH)
  F.check("Save/Continue without the tree", B.saveContinue() and at(OUTSIDE, 41, 28))
  F.check("the trees cut before the update stay cut", F.r8(F.sb3() + TREE_BITS) == 0xA5 and F.r32(F.sb3() + TABLE_HASH) ~= OLD_HASH)
  F.w8(F.sb3() + TREE_BITS, 0)
  F.check("the tree is there before the player reaches it", F.step("Up") and F.leg(41, 26) and object(CUT_TREE) == 41 and blocked("Up"))
  F.shot("older-save-tree")
end

local function regrow()
  local addr = F.sb3() + TREE_BITS + 293 // 8
  F.w8(addr, F.r8(addr) & ~(1 << 293 % 8))
end

-- The lower half of the caverns has no way back, so its exit must open without Cut.
local function withoutCut()
  if not F.check("reaches the tree from the meadow", B.warp(ISLAND, OUTSIDE, 41, 26) and object(CUT_TREE) == 41) then return end
  F.face("Up"); F.press("A", 2)
  F.check("the meadow side needs Cut", B.await(B.unlocked, "A", 900) and object(CUT_TREE) == 41)
  F.check("leaves the meadow cave", B.warp(ISLAND, OUTSIDE, 41, 24) and object(CUT_TREE) == 41)
  F.face("Down"); F.press("A", 2)
  F.check("the cave side opens without a Pokemon that can Cut",
    B.await(function() return not object(CUT_TREE) and B.unlocked() end, "A", 900) and F.leg(41, 26))
  F.check("the tree stays open on the next visit", B.warp(ISLAND, CAVERNS, 22, 14) and B.warp(ISLAND, OUTSIDE, 41, 27)
    and not object(CUT_TREE) and F.leg(41, 24))
  regrow()
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  F.noWildPokemon() -- PrivateIslandWild.lua covers them
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  local create, buffer, context = S.ScrCmd_createmon | 1, S.gStringVar4 + 960, S.sGlobalScriptContext
  local function join(species)
    for i, b in ipairs({ 0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24, 0, 6, species, 0, 100, 0, 0, 0, 0, 0, 2 }) do
      F.w8(buffer + i - 1, b)
    end
    F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
    F.w32(context + S.ScriptCtx.scriptPtr, buffer); F.w8(S.sGlobalScriptContextStatus, 0)
    return B.await(B.unlocked)
  end
  F.check("a Lapras leads the party", join(131) and F.r8(S.gPartiesCount) == 1)
  for i = 0, 7 do F.setFlag(0x94F + i); F.setFlag(0xA4B + i) end
  for _, league in ipairs(LEAGUES) do F.setFlag(league) end
  F.setFlag(OWNED)
  F.setLocalTime(11, 30, 5)
  withoutCut()
  F.check("a Scyther joins", join(123) and F.r8(S.gPartiesCount) == 2)
  olderSave()
  route()
  F.finish()
end)
