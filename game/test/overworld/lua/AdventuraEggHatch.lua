local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "AdventuraEggHatch")
F.starterEgg = true
local BASE = 0xE66
local fromDaycare = os.getenv("PW_EGG_FROM_DAYCARE") == "1"
local ordinary = fromDaycare or os.getenv("PW_EGG_ORDINARY") == "1"
local female = os.getenv("PW_EGG_FEMALE") == "1"
local expectedSpecies = fromDaycare and 16 or ordinary and 175 or (female and 380 or 381)
local eggSlot = fromDaycare and 5 or 0
local B = require("bank_pc_lib")(F, S)
local OBJ_EVENT_ID_FOLLOWER = 0xFE
local OBJ_EVENT_MON = 0x4000
local ITEM_MACH_BIKE = 707
local VAR_REPEL_STEP_COUNT = 0x4021
local SUB0 = { 0,0,0,0,0,0,1,1,2,3,2,3,1,1,2,3,2,3,1,1,2,3,2,3 }
local STEP_COUNTER = 2 * 140 + 4

local seed = BASE
local function rnd()
  seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF
  return seed >> 8
end
local function seedFor(tag)
  local h = BASE & 0x7FFFFFFF
  for i = 1, #tag do h = ((h ~ tag:byte(i)) * 16777619) & 0x7FFFFFFF end
  return h
end

local SCRIPT_BUF = S.gStringVar4 + 960
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, 0)
  F.idle(20)
end
local function le16(t, v) t[#t + 1] = v & 0xFF; t[#t + 1] = (v >> 8) & 0xFF end
local function le32(t, v) le16(t, v & 0xFFFF); le16(t, (v >> 16) & 0xFFFF) end
local function addItem(id, qty) runScript({ 0x44, id & 0xFF, id >> 8, qty & 0xFF, qty >> 8, 0x02 }) end
local function setVar(id, v) local b = { 0x16 }; le16(b, id); le16(b, v); b[#b + 1] = 0x02; runScript(b) end
local function giveEgg(species) local b = { 0x7A }; le16(b, species); b[#b + 1] = 0x02; runScript(b) end
local function createMon(species, level, moves)
  local b = { 0x23 }; le32(b, S.ScrCmd_createmon | 1)
  b[#b + 1] = 0; b[#b + 1] = 6
  le16(b, species); le16(b, level)
  le32(b, (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20))
  for k = 1, 4 do le16(b, moves[k] or 0) end
  b[#b + 1] = 0x02
  runScript(b)
end

local function d3(n) return (n // 100) % 10, (n // 10) % 10, n % 10 end
local function warp(g, m, w, tag)
  local gh, gt, go = d3(g)
  local mh, mt, mo = d3(m)
  local wh, wt, wo = d3(w)
  return F.warpTo(gh, gt, go, mh, mt, mo, wh, wt, wo, g, m, tag)
end

local function count() return F.r8(S.gPartiesCount) end
local function slot(i) return S.gParties + i * S.Pokemon.size end
local function species(i)
  local box = slot(i)
  local pid, ot = F.r32(box), F.r32(box + 4)
  return (F.r32(box + 32 + SUB0[(pid % 24) + 1] * 12) ~ pid ~ ot) & 0x7FF
end
local function isEgg(i) return (F.r8(slot(i) + 19) & 0x04) ~= 0 end
local function eggCount()
  local eggs = 0
  for i = 0, count() - 1 do if isEgg(i) then eggs = eggs + 1 end end
  return eggs
end
local function checksumOk(i)
  local box = slot(i)
  local key = F.r32(box) ~ F.r32(box + 4)
  local sum = 0
  for o = 0, 44, 4 do
    local w = F.r32(box + 32 + o) ~ key
    sum = sum + (w & 0xFFFF) + (w >> 16)
  end
  return (sum & 0xFFFF) == F.r16(box + 28)
end
local function setCycles(i, v)
  local box = slot(i)
  local pid, ot = F.r32(box), F.r32(box + 4)
  local key = pid ~ ot
  local a = box + 32 + SUB0[(pid % 24) + 1] * 12 + 8
  local w = F.r32(a) ~ key
  local nw = (w & ~0xFF00) | ((v & 0xFF) << 8)
  F.w32(a, nw ~ key)
  F.w16(box + 28, (F.r16(box + 28) - (w & 0xFFFF) + (nw & 0xFFFF)) & 0xFFFF)
end
local function armCycle() F.w32(F.sb1() + S.SaveBlock1.daycare + STEP_COUNTER, 255) end

local function clearParty()
  for i = 0, 5 do for o = 0, S.Pokemon.size - 4, 4 do F.w32(slot(i) + o, 0) end end
  F.w8(S.gPartiesCount, 0)
end

local function follower()
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if (F.r8(o) & 1) ~= 0 and F.r8(o + 8) == OBJ_EVENT_ID_FOLLOWER then
      return o, ((F.r8(o + 1) >> 5) & 1) == 0
    end
  end
end

local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local DIRS = { "Up", "Down", "Left", "Right" }
-- Assign rolls in a fixed order so the same seed replays the same buttons across Lua processes.
local BUTTONS = { {"Start", 6}, {"L", 6}, {"Select", 6}, {"R", 6}, {"B", 25}, {"A", 35} }
local function mashFrame(dirBias)
  local t = {}
  for _, button in ipairs(BUTTONS) do
    if rnd() % 100 < button[2] then t[button[1]] = true end
  end
  if t.R and t.Start then t.R = nil end
  if t.A and t.B and t.Start and t.Select then t.Select = nil end
  if dirBias then t[dirBias] = true elseif rnd() % 100 < 40 then t[DIRS[rnd() % 4 + 1]] = true end
  joypad.set(t)
  emu.frameadvance()
end

-- Step in `dir` with noise until the hatch scene runs and the field is back under control.
local function hatchMash(tag, dir, frames)
  local sawScene, crashed = false, false
  local eggs0 = eggCount()
  -- Start/Select can open a menu before the D-pad starts a step. Wait for the
  -- movement to begin, then mash immediately, including the remainder of the step.
  local x0, y0 = F.pos()
  for _ = 1, 30 do
    joypad.set({ [dir] = true })
    emu.frameadvance()
    local x, y = F.pos()
    if x ~= x0 or y ~= y0 then break end
  end
  local x, y = F.pos()
  local stepped = x ~= x0 or y ~= y0
  F.check(tag .. ": hatch-triggering step started", stepped, string.format("(%d,%d) -> (%d,%d)", x0, y0, x, y))
  if not stepped then return false, F.reportCrash(tag) end
  for i = 1, frames do
    if i % 20 == 0 and F.reportCrash(tag) then crashed = true; break end
    if not F.ow() then sawScene = true end
    if sawScene and hasControl() and eggCount() < eggs0 and i > 200 then break end
    mashFrame(i < 40 and dir or nil)
  end
  if crashed then return false, true end
  for _ = 1, 3000 do
    if hasControl() then break end
    local k = (emu.framecount() % 30 < 2) and "B" or nil
    joypad.set(k and { [k] = true } or {})
    emu.frameadvance()
  end
  F.idle(60)
  return sawScene and eggCount() < eggs0, false
end

local SUB1 = {1,1,2,3,2,3,0,0,0,0,0,0,2,3,1,1,3,2,2,3,1,1,3,2}
local SUB3 = {3,2,3,2,1,1,3,2,3,2,1,1,3,2,3,2,1,1,0,0,0,0,0,0}
local function dec(a) return F.r32(a) ~ F.r32(slot(eggSlot)) ~ F.r32(slot(eggSlot)+4) end
local function sub(n)
  local p=F.r32(slot(eggSlot)) % 24 + 1
  local index = n==0 and SUB0[p] or n==1 and SUB1[p] or n==3 and SUB3[p]
  if n==2 then for i=0,3 do if i~=SUB0[p] and i~=SUB1[p] and i~=SUB3[p] then index=i;break end end end
  return slot(eggSlot)+32+12*index
end
local function evs()
  local a,b=dec(sub(2)),dec(sub(2)+4)
  return {a&255,(a>>8)&255,(a>>16)&255,(a>>24)&255,b&255,(b>>8)&255}
end
local function ivs()
  local w=dec(sub(3)+4)
  return {w&31,(w>>5)&31,(w>>10)&31,(w>>15)&31,(w>>20)&31,(w>>25)&31}
end
local function moves()
  local a,b=dec(sub(1)),dec(sub(1)+4)
  return {a&0x7FF,(a>>16)&0x7FF,b&0x7FF,(b>>16)&0x7FF}
end
F.run(function()
  if female then
    client.speedmode(800);F.idle(300)
    local found=false
    for _=1,4000 do
      if F.taskLive(S.Task_NewGameBirchSpeech_ChooseGender) then found=true;break end
      F.press("A",2);F.idle(13);F.press("Start",2);F.idle(13)
    end
    F.check("female gender selection reached",found)
    if not found then F.finish();return end
    F.press("Down",2);F.idle(100);F.press("A",2);F.idle(90)
  end
  local partySize = fromDaycare and 6 or 1
  if fromDaycare then
    if not F.check("Continue loads the collected Pidgey egg",
      F.boot(nil,true) and count()==partySize and eggCount()==1 and species(eggSlot)==expectedSpecies and checksumOk(eggSlot)) then
      F.finish();return
    end
    if not F.check("starts at a clear walkable tile",B.warp(101,1,6,8)) then F.finish();return end
    local walked = true
    for i=1,100 do
      if not F.step(i%2==1 and "Right" or "Left") then walked=false; break end
    end
    F.check("one hundred actual steps leave the ordinary egg in its original slot",
      walked and isEgg(eggSlot) and checksumOk(eggSlot) and eggCount()==1)
  else
    local reached=F.boot(25,true)
    F.check("new game boot",reached)
    if not reached then F.finish();return end
    F.check("starting egg exists",count()==1 and isEgg(0) and species(0)==(female and 380 or 381) and checksumOk(0))
    F.check("warp to safe walking map",warp(85,0,11,"ecruteak"))
  end
  if ordinary and not fromDaycare then
    clearParty()
    giveEgg(expectedSpecies)
    F.check("original giveegg creates one ordinary egg",count()==1 and isEgg(0) and species(0)==expectedSpecies and checksumOk(0))
  end
  local personality=F.r32(slot(eggSlot))
  local beforeMoves=table.concat(moves(),",")
  local beforeIV=table.concat(ivs(),",")
  setVar(VAR_REPEL_STEP_COUNT,0x7FFF)
  setCycles(eggSlot,0)
  F.check("fixture preserves valid egg checksum",checksumOk(eggSlot) and isEgg(eggSlot))
  if os.getenv("PW_EGG_BIKE") == "1" then
    addItem(ITEM_MACH_BIKE, 1)
    F.w16(F.sb1() + S.SaveBlock1.registeredItem, ITEM_MACH_BIKE)
    F.press("Select", 2); F.idle(90)
    F.check("ride before the hatching step", F.r8(S.gPlayerAvatar) & 6 ~= 0)
  end
  armCycle()
  local saw,crashed=hatchMash(fromDaycare and "daycare egg" or "starter egg",fromDaycare and "Right" or "Down",3000)
  F.check("original hatch scene runs",saw and not crashed)
  F.check("control returns",hasControl())
  F.check("hatched species and party count",count()==partySize and not isEgg(eggSlot) and species(eggSlot)==expectedSpecies and checksumOk(eggSlot))
  F.check("personality preserved",F.r32(slot(eggSlot))==personality and (ordinary or personality%25==12))
  local allIV,allEV=true,true
  for _,v in ipairs(ivs()) do if v~=31 then allIV=false end end
  for _,v in ipairs(evs()) do if v~=85 then allEV=false end end
  F.check("IVs survive hatch",ordinary and table.concat(ivs(),",")==beforeIV or allIV,table.concat(ivs(),","))
  F.check("EVs follow approved egg behavior",ordinary and table.concat(evs(),",")=="0,0,0,0,0,0" or allEV,table.concat(evs(),","))
  F.check("original legal moves survive hatch",table.concat(moves(),",")==beforeMoves,beforeMoves.." -> "..table.concat(moves(),","))
  F.check("friendship after hatch",((dec(sub(0)+8)>>8)&255)==(ordinary and 120 or 191),"friendship="..((dec(sub(0)+8)>>8)&255))
  F.check("original hatch level retained",F.r8(slot(eggSlot)+S.Pokemon.level)==1,"level="..F.r8(slot(eggSlot)+S.Pokemon.level))
  F.shot(ordinary and "hatched_ordinary" or (female and "hatched_latias" or "hatched_latios"))
  if os.getenv("PW_EGG_SAVE_LEGACY_HATCHED") == "1" then
    F.check("old ROM saves the already hatched individual's complete party record",
      B.warp(101,1,6,8) and B.saveContinue() and F.r32(slot(0)) == personality and not isEgg(0))
  end
  F.finish()
end)
