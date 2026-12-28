-- The Rotom of the chalet's kitchen. One touch in ten of the fridge, the sink, the stove or the
-- cupboard starts a wild battle against it, and it keeps coming back after every outcome.
-- Instrumented: ownership, the party, the arrivals and, where the text says so, the roll. Every
-- touch, battle and escape uses field input.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "ChaletRotom")
local B = require("bank_pc_lib")(F, S)

local ISLAND, GROUND = 101, 1
local HOENN_CHAMPION, OWNED, CHALET = 0xA4A, 0xDD8, 0xDD9
local ROTOM, LAPRAS, MASTER_BALL, SMOKE_BALL = 479, 131, 4, 468
local KITCHEN = { { "fridge", 1 }, { "sink", 2 }, { "sink", 3 }, { "stove", 4 }, { "cupboard", 5 }, { "cupboard", 6 } }
local ROLL = 10 -- a multiple of ten
local FOE = S.gBattleMons + S.BattlePokemon.size

local function run(bytes)
  local buffer, context = S.gStringVar4 + 960, S.sGlobalScriptContext
  for i, b in ipairs(bytes) do F.w8(buffer + i - 1, b) end
  F.w8(context, 0); F.w8(context + 1, 1); F.w32(context + 4, 0)
  F.w32(context + S.ScriptCtx.scriptPtr, buffer); F.w8(S.sGlobalScriptContextStatus, 0)
  return B.await(B.unlocked)
end

local function party(level)
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  F.w8(S.gPartiesCount, 0)
  if not level then return true end
  -- Guarantee escape even when a faster Rotom is 30 levels above Lapras.
  local create = S.ScrCmd_createmon | 1
  return run({ 0x23, create & 255, create >> 8 & 255, create >> 16 & 255, create >> 24, 0, 6, LAPRAS, 0, level,
    0, 1, 0, 0, 0, SMOKE_BALL & 255, SMOKE_BALL >> 8, 2 }) and F.r8(S.gPartiesCount) == 1
end

local function at(x)
  local px, py = F.pos()
  return F.grp() == ISLAND and F.mapn() == GROUND and px == x and py == 2
end

local function stand(x) return at(x) or B.warp(ISLAND, GROUND, x, 2) and at(x) end

local function caught()
  local bit = ROTOM - 1
  -- Dex flags follow the National order, which is the species number up to Generation 4.
  return F.r8(F.sb1() + S.SaveBlock1.dexCaught + bit // 8) & (1 << (bit % 8)) ~= 0
end

local function armed()
  local fn = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, expected in ipairs(S.ActionInputFunctions) do
    if fn == expected then return true end
  end
  return false
end

-- Touches the furniture above and says whether it ends in a battle. A given roll is held only until
-- the script has read it; without one the game decides.
local function touch(roll)
  F.face("Up")
  if roll then F.holdRandom(roll) end
  F.w16(S.gSpecialVar_Result, 0x7777)
  F.press("A", 2)
  if not B.await(function() return not B.unlocked() end, nil, 90) then F.holdRandom(nil); return nil end
  local battle = false
  for i = 1, 3600 do
    if roll and F.r16(S.gSpecialVar_Result) == roll % 10 then F.holdRandom(nil) end
    if not F.ow() then battle = true; break end
    if B.unlocked() then break end
    if i % 30 == 0 then F.press("A", 2) else F.idle(1) end
  end
  F.holdRandom(nil)
  F.idle(20)
  return battle
end

local function fight(shot)
  if not B.await(function() return armed() and F.r16(FOE) ~= 0 end, "A", 2400) then return 0, 0 end
  if shot then F.shot(shot) end
  return F.r16(FOE), F.r8(FOE + S.BattlePokemon.level)
end

local function escape()
  for _ = 1, 12 do
    if not armed() then break end
    B.tap("Right", 8); B.tap("Down", 8); B.tap("A", 8)
    B.await(function() return armed() or B.unlocked() end, "A", 1500)
  end
  return B.await(B.unlocked, "A", 3600)
end

F.run(function()
  if not F.check("a fresh game reaches the field", F.boot(100)) then return F.finish() end
  F.noWildPokemon()
  for _, flag in ipairs({ HOENN_CHAMPION, OWNED, CHALET }) do F.setFlag(flag) end
  F.check("a level 60 Lapras leads the party", party(60))

  for _, spot in ipairs(KITCHEN) do
    local name, x = spot[1], spot[2]
    if not F.check(name .. ": reaches x=" .. x, stand(x)) then return F.finish() end
    F.check(name .. ": nine rolls in ten only show the text", touch(1) == false and touch(9) == false and at(x))
    F.check(name .. ": the tenth wakes Rotom", touch(ROLL) == true)
    local species, level = fight("battle-" .. name .. x)
    F.check(name .. ": it is a wild Rotom in its usual form, near the party's level",
      species == ROTOM and level >= 30 and level <= 90, string.format("species %d at level %d", species, level))
    F.check(name .. ": running returns to the kitchen", escape() and at(x))
    F.check(name .. ": the player walks again", F.step(x == 1 and "Down" or "Left") and F.step(x == 1 and "Up" or "Right") and at(x))
  end

  F.check("a level 5 party arrives", party(5) and stand(4))
  F.check("a new team wakes it too", touch(ROLL) == true)
  local _, low = fight()
  F.check("at a level for that team", low >= 1 and low <= 7, "level " .. low)
  F.check("and can run", escape())

  party(60)
  F.check("back at the fridge", stand(1))
  local touches, battles = 100, 0
  for _ = 1, touches do
    local battle = touch()
    if battle == nil then F.check("every touch answers", false); break end
    if battle then
      battles = battles + 1
      local species, level = fight()
      if species ~= ROTOM or level < 30 or level > 90 then
        F.check("every battle is against Rotom in the party's range", false, string.format("species %d level %d", species, level))
        break
      end
      if not escape() or not at(1) then
        F.check("return to the fridge after escaping", false, string.format("level %d, outcome %d", level, F.outcome()))
        break
      end
    end
  end
  F.check("the game's own rolls wake it now and then", battles >= 3 and battles <= 22,
    string.format("%d battles in %d touches", battles, touches))

  F.check("a Master Ball in the bag", run({ 0x44, MASTER_BALL, 0, 1, 0, 2 }) and F.itemCount(MASTER_BALL) >= 1)
  F.check("Rotom is not registered yet", not caught())
  F.check("it wakes again", stand(4) and touch(ROLL) == true and fight() == ROTOM)
  F.press("R", 4); F.idle(240)
  F.check("the ball catches it and the Pokedex registers it", B.await(B.unlocked, "B", 6000)
    and F.outcome() == 7 and caught() and F.r8(S.gPartiesCount) == 2)
  F.shot("caught")
  F.check("another one still appears after the catch", stand(4) and touch(ROLL) == true and fight() == ROTOM and escape())
  F.check("Save and Continue keep the kitchen working", B.saveContinue() and at(4) and touch(ROLL) == true
    and fight() == ROTOM and escape())

  party()
  F.check("without a Pokemon only the text appears", touch(ROLL) == false and at(4))
  F.finish()
end)
