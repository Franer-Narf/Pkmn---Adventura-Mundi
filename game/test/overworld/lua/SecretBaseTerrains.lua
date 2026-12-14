-- Secret bases in the red, brown and yellow caves, decorated, saved, left by HUB PASS and moved, with a
-- follower out the whole time. SecretBaseMoveStress covers the blue cave, the tree and the shrub.
--
-- With real input the suite makes a base in the Route 118 red cave, reads the PC's top menu (no
-- REGISTRY row: other players' bases came only from record mixing), places a SMALL DESK through the
-- PC's Decorate menu, saves inside, soft resets and continues. The desk must still be drawn and the
-- player must stand on the saved tile with control. It then leaves through a SELECT-registered HUB
-- PASS, comes back through the entrance it left open, and moves the base to the Route 114 brown cave
-- and the Route 111 yellow cave, ending with PACK UP. On every route visited, only the player's own
-- entrance may draw open: each other entrance must read the layout's own metatile.
-- Use a disposable AMND save with the chalet owned. Setup instruments the party, items and
-- initial approach tiles; every interaction, move, menu choice and save uses the controller.

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SecretBaseTerrains")
local Base = require("secret_base_test_lib")(F,S)
local B = Base.input
local followerTools = require("follower_interaction_lib")(F,S,B.unlocked)
local mode = os.getenv("PW_SB_CASE") or "terrains"

local function bytes(addr, count)
  local out = {}
  for i=0,count-1 do out[#out+1] = string.char(F.r8(addr+i)) end
  return table.concat(out)
end

local function flag(id, enabled)
  local addr = F.sb1()+S.SaveBlock1.flags+id//8
  local bit = 1<<(id%8)
  if enabled~=nil then F.w8(addr,enabled and (F.r8(addr)|bit) or (F.r8(addr)&~bit)) end
  return F.r8(addr)&bit~=0
end

-- SavePatch --probe checks these original v16 offsets, including the two decoration arrays.
local function baseRecord() return F.sb1()+0x1E9C end
local function roomDecorations() return bytes(F.sb1()+0x2B1C,24) end
local function inventory() return bytes(F.sb1()+0x2B34,152) end
local function decorRecord() return bytes(baseRecord()+18,32) end
local function roster()
  local members = {}
  for i=0,F.r8(S.gPartiesCount)-1 do members[#members+1]=bytes(S.gParties+i*S.Pokemon.size,8) end
  return table.concat(members)
end

local function moveData(slot)
  local mon=S.gParties+slot*S.Pokemon.size
  local index=F.r8(S.sSubstructOffsets+24+F.r32(mon)%24)
  return bytes(mon+32+12*index,12)
end
local function residential()
  return flag(0xDD8) and flag(0xDD9) and B.amounts(5001,899999998)
end

local function prepareInternational()
  flag(0xDD6,true)
  flag(0xA4A,true)
  for bit=251,379 do
    local addr = F.sb1()+S.SaveBlock1.dexCaught+bit//8
    F.w8(addr,F.r8(addr)|1<<(bit%8))
  end
end

local HUB = 100
local REGION_HOENN = 3
local ITEM_HUB_RETURN = 893
local DECOR_SMALL_DESK, DECOR_TIRE, DECOR_PICHU_DOLL = 1, 37, 76
local ITEM_TM_SECRET_POWER = 624
local SECRET_BASE_GROUP = 25
local CONTEXT_RUNNING, CONTEXT_SHUTDOWN = 0, 2
local USM_ICO_SAVE = 7
local SENTINEL = 0xFFFF
local OBJ_FOLLOWER = 0xFE
local MENU_MAX_CURSOR = 4
local FLAG_SYS_POKEMON_GET = 0x948

-- Entrances on each route (data/maps/*/map.json bg_events of type secret_base).
local ENTRANCES = {
  ["0.33"] = { { 47, 14 }, { 67, 6 }, { 29, 5 }, { 47, 5 }, { 46, 5 } },
  ["0.29"] = { { 9, 47 }, { 30, 51 }, { 11, 62 }, { 19, 70 }, { 11, 27 }, { 12, 27 }, { 32, 57 } },
  ["0.26"] = { { 24, 36 }, { 34, 50 }, { 33, 34 }, { 35, 1 }, { 35, 31 }, { 27, 27 }, { 14, 19 }, { 13, 19 } },
}

local BASES = {
  { tag = "red", group = 0, map = 33, ex = 47, ey = 14, base = 0, px = 1, py = 3,
    found = "DISCOVERED A SMALL CAVERN" },
  { tag = "brown", group = 0, map = 29, ex = 9, ey = 47, base = 1, px = 2, py = 3,
    found = "DISCOVERED A SMALL CAVERN", leaving = "NEAR ROUTE 118", partyFirst = true },
  { tag = "yellow", group = 0, map = 26, ex = 33, ey = 34, base = 3, px = 9, py = 3,
    found = "DISCOVERED A SMALL CAVERN", leaving = "NEAR ROUTE 114" },
}
local DESK_X, DESK_Y = 1, 5

local function where() local x, y = F.pos(); return string.format("%d/%d (%d,%d)", F.grp(), F.mapn(), x, y) end
local function hasControl()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= CONTEXT_RUNNING
end

local SCRIPT_BUF = S.gStringVar4 + 960
local function runScript(bytes)
  for i, b in ipairs(bytes) do F.w8(SCRIPT_BUF + i - 1, b) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, SCRIPT_BUF)
  F.w8(S.sGlobalScriptContextStatus, CONTEXT_RUNNING)
  for _ = 1, 200 do F.idle(2); if F.r8(S.sGlobalScriptContextStatus) == CONTEXT_SHUTDOWN then break end end
  F.idle(4)
end

local function warpToCoords(grp, map, x, y, tag)
  local ok = Base.warp(grp,map,x,y)
  if not ok then F.shot(tag .. "_warpfail") end
  return ok
end

local function mapEntryAt(x, y)
  local L = S.gBackupMapLayout
  local w = F.r32(L + S.BackupMapLayout.width)
  return F.r16(F.r32(L + S.BackupMapLayout.map) + 2 * ((x + 7) + (y + 7) * w))
end
local function metatileAt(x,y) return mapEntryAt(x,y)&0x3FF end
-- The current layout's own block at (x, y): gMapHeader.mapLayout (+0) -> MapLayout {width, height,
-- border, map}. Route 111 swaps its layout on transition; setmaplayoutindex updates this pointer.
local function layoutMetatileAt(x, y)
  local layout = F.r32(S.gMapHeader)
  local w = F.r32(layout)
  return F.r16(F.r32(layout + 12) + 2 * (x + y * w)) & 0x3FF
end

-- Every entrance on this route except `mine` must draw as the layout draws it.
local function onlyMineOpen(tag, mine)
  local list = ENTRANCES[F.grp() .. "." .. F.mapn()]
  if not list then F.check(tag .. ": route has an entrance list", false, where()); return end
  local open = {}
  for _, e in ipairs(list) do
    if metatileAt(e[1], e[2]) ~= layoutMetatileAt(e[1], e[2]) then open[#open + 1] = string.format("(%d,%d)", e[1], e[2]) end
  end
  local want = mine and string.format("(%d,%d)", mine[1], mine[2]) or ""
  F.check(tag .. ": only the player's entrance draws open", table.concat(open, " ") == want,
    "open=" .. table.concat(open, " ") .. " want=" .. want)
end

-- gStringVar4 as uppercase ASCII; Gen 3 A = 0xBB, a = 0xD5.
local function message()
  local s = {}
  for i = 0, 300 do
    local c = F.r8(S.gStringVar4 + i)
    if c == 0xFF then break end
    if c >= 0xBB and c <= 0xD4 then s[#s + 1] = string.char(65 + c - 0xBB)
    elseif c >= 0xD5 and c <= 0xEE then s[#s + 1] = string.char(65 + c - 0xD5)
    elseif c >= 0xA1 and c <= 0xAA then s[#s + 1] = string.char(48 + c - 0xA1)
    else s[#s + 1] = " " end
  end
  return (table.concat(s):gsub("%s+", " "))
end

local function taskUp(fn) return F.taskLive(fn) end
local function scriptMenuUp() return taskUp(S.Task_HandleYesNoInput) or taskUp(S.Task_HandleMultichoiceInput) end

-- Talk, answer YES to every prompt, and read each message until the script lets go.
local function talkYes(tag, decline)
  F.press("A", 2); F.idle(30)
  local seen, confirmations = {}, 0
  for _ = 1, 500 do
    if F.reportCrash(tag) then break end
    local m = message()
    if seen[#seen] ~= m then seen[#seen + 1] = m end
    if scriptMenuUp() then
      F.idle(16)
      confirmations = confirmations+1
      if confirmations==decline then
        F.press("B",2)
      else
        for _=1,4 do if F.mcur()==0 then break end; F.press("Up",2); F.idle(10) end
        F.press("A",2)
      end
      F.idle(30)
    elseif hasControl() and F.r8(S.sGlobalScriptContextStatus) == CONTEXT_SHUTDOWN then
      F.idle(20); if hasControl() then break end
    else
      F.press("A", 2); F.idle(14)
    end
  end
  return table.concat(seen, " | ")
end

-- A field Yes/No that no script owns (the HUB PASS confirm rests on NO): probe the sMenu cursor with
-- Down/Up until it moves, then drive it to `want` (0 YES, 1 NO). A before the box is up pages text.
local function yesNo(want, tag)
  for _ = 1, 24 do
    if F.reportCrash("yesno_" .. tag) then return false end
    local c0 = F.mcur()
    F.press("Down", 2); F.idle(12)
    local live = F.mcur() ~= c0
    if not live then c0 = F.mcur(); F.press("Up", 2); F.idle(12); live = F.mcur() ~= c0 end
    if live then
      for _ = 1, 6 do
        if F.mcur() == want then F.press("A", 2); F.idle(60); return true end
        F.press(F.mcur() > want and "Up" or "Down", 2); F.idle(12)
      end
      return false
    end
    F.press("A", 2); F.idle(35)
  end
  return false
end

local function objByLocal(id)
  for i = 0, 15 do
    local o = S.gObjectEvents + i * S.ObjectEvent.stride
    if (F.r8(o) & 1) ~= 0 and F.r8(o + S.ObjectEvent.localId) == id then return o end
  end
end
local function follower()
  local o = objByLocal(OBJ_FOLLOWER)
  if not o then return nil end
  return { x = F.rs16(o + S.ObjectEvent.x) - 7, y = F.rs16(o + S.ObjectEvent.y) - 7,
           shown = (F.r8(o + S.ObjectEvent.flags1) & 0x20) == 0 }
end
local function followerBeside(tag)
  local px, py = F.pos()
  local f = follower()
  local ok = f and f.shown and followerTools.visibleCount()==1 and math.abs(f.x - px) + math.abs(f.y - py) == 1
  F.check(tag .. ": the follower stands beside the player", ok,
    f and string.format("follower (%d,%d) %s, player (%d,%d)", f.x, f.y, f.shown and "shown" or "hidden", px, py) or "no follower")
end

local function decorCount(category)
  local inv = S.gDecorationInventories + category * 8
  local items, size = F.r32(inv), F.r8(inv + 4)
  local n = 0
  for i = 0, size - 1 do if F.r8(items + i) ~= 0 then n = n + 1 end end
  return n
end

local function driveSave()
  F.w16(S.gSaveAttemptStatus, SENTINEL)
  F.press("Start", 2); F.idle(60)
  if not F.selectStartIcon(USM_ICO_SAVE) then return "noicon" end
  for i = 1, 3000 do
    if F.r16(S.gSaveAttemptStatus) ~= SENTINEL then
      F.idle(30)
      for _ = 1, 6 do F.press("B", 2); F.idle(20) end
      return F.r16(S.gSaveAttemptStatus) == 1 and "done" or "failed"
    end
    if i % 20 == 1 then joypad.set({ A = true }) else joypad.set({}) end
    emu.frameadvance()
  end
  return "timeout"
end

local function softReset()
  for _ = 1, 8 do joypad.set({ A = true, B = true, Start = true, Select = true }); emu.frameadvance() end
  joypad.set({})
end

local function awaitControl(budget)
  for i = 1, budget or 600 do
    if hasControl() then return true end
    if i % 30 == 0 then F.press("B", 2) else F.idle(1) end
  end
  return hasControl()
end

-- Open the PC in front of the player and wait for its top multichoice.
local function openPc(tag)
  F.face("Up")
  F.press("A", 2); F.idle(20)
  for _ = 1, 40 do
    if taskUp(S.Task_HandleMultichoiceInput) then F.idle(20); return true end
    F.press("A", 2); F.idle(30)
  end
  F.shot(tag .. "_nopc")
  return F.check(tag .. ": opens the base PC",false,where())
end
local function closeMenus(tag)
  for _ = 1, 20 do
    if hasControl() and F.r8(S.sGlobalScriptContextStatus) == CONTEXT_SHUTDOWN then break end
    F.press("B", 2); F.idle(30)
  end
  F.check(tag .. ": control returns after backing out of the PC", hasControl(), where())
end

-- PC > DECORATION > DECORATE > DESK > SMALL DESK, cursor two tiles down, A, YES.
local function placeDecoration(tag, category, right, down, rejectAtPlayer)
  if not openPc(tag) then return false end
  F.press("A", 2); F.idle(60)
  F.shot(tag .. "_decor_actions")
  F.press("A", 2); F.idle(60)
  F.shot(tag .. "_decor_categories")
  for _=1,category do B.tap("Down",20) end
  F.press("A", 2); F.idle(60)
  F.shot(tag .. "_decor_choice")
  F.press("A", 2); F.idle(120)
  if rejectAtPlayer then
    B.tap("A",65)
    F.check("placement on the player's tile is rejected",message():find("CAN T BE PLACED HERE")~=nil
      and F.r8(baseRecord()+18)==0,message())
    B.tap("B",35)
  end
  for _=1,right do B.tap("Right",20) end
  for _=1,down do B.tap("Down",20) end
  F.shot(tag .. "_cursor")
  F.press("A", 2); F.idle(40)
  for _ = 1, 30 do if taskUp(S.Task_HandleYesNoInput) then break end; F.idle(10) end
  F.shot(tag .. "_place_prompt")
  F.press("A", 2); F.idle(200)
  for _ = 1, 10 do F.press("A", 2); F.idle(30) end
  F.shot(tag .. "_placed")
  closeMenus(tag)
  return true
end

local function removeDesk()
  if not openPc("put_away") then return false end
  B.tap("A",65)
  B.tap("Down")
  B.tap("A",130)
  B.tap("Down",25)
  B.tap("Down",25)
  F.shot("put_away_cursor")
  B.tap("A",40)
  if not B.await(function()return taskUp(S.Task_CallYesOrNoCallback)end,"A",420) then return false end
  B.tap("A",150)
  if not B.await(function()return F.r8(baseRecord()+18)==0 end) then return false end
  B.tap("A",60)
  B.tap("B",35)
  if B.await(function()return taskUp(S.Task_CallYesOrNoCallback)end,"A",420) then B.tap("A",120) end
  closeMenus("put_away")
  return hasControl()
end

local function inPartyMenu()
  local c = F.cb2()
  return c == S.CB2_UpdatePartyMenu or c == S.CB2_InitPartyMenu or c == S.CB2_PartyMenuFromStartMenu
end

-- Start > PARTY > lead > SECRET POWER (row 1: the debug lead knows no other field move). Returns
-- whether the party menu closed into the field move rather than staying open on a refusal.
local function partySecretPower(tag, slot)
  awaitControl(300)
  if not Base.selectSecretPower(slot) then
    F.shot(tag .. "_noaction"); return false
  end
  F.shot(tag .. "_actions")
  F.press("A", 3)
  for _ = 1, 120 do F.idle(4); if not inPartyMenu() then return true end end
  F.shot(tag .. "_refused")
  for _ = 1, 20 do
    if not inPartyMenu() and hasControl() then break end
    F.press("B", 2); F.idle(30)
  end
  return false
end

-- Read every message of a script already running (no opening A: with control back, A would talk to
-- the entrance and start the other path), answering YES.
local function followScript(tag)
  for _ = 1, 120 do if F.r8(S.sGlobalScriptContextStatus) == CONTEXT_RUNNING or not hasControl() then break end; F.idle(2) end
  local seen = {}
  for _ = 1, 500 do
    if F.reportCrash(tag) then break end
    local m = message()
    if seen[#seen] ~= m then seen[#seen + 1] = m end
    if scriptMenuUp() then
      F.idle(16)
      for _ = 1, 4 do if F.mcur() == 0 then break end; F.press("Up", 2); F.idle(10) end
      F.press("A", 2); F.idle(30)
    elseif hasControl() and F.r8(S.sGlobalScriptContextStatus) == CONTEXT_SHUTDOWN then
      F.idle(20); if hasControl() then break end
    else
      F.press("A", 2); F.idle(14)
    end
  end
  return table.concat(seen, " | ")
end

-- Walk out through the base's exit, the south arrow warp at (5,7): the saved dynamic warp must put the player back on the
-- approach tile below the entrance.
local function walkOut(sp, tag)
  F.route({ { 5, 3 }, { 5, 6 } }, tag .. "_to_exit")
  F.step("Down")
  F.press("Down", 20)                         -- the exit is a south arrow warp
  for i = 1, 600 do
    if F.ow() and F.grp() == sp.group and F.mapn() == sp.map then break end
    if i % 15 == 0 then F.press("B", 2) else F.idle(4) end
  end
  local ok = awaitControl(900)
  F.idle(30)
  local x, y = F.pos()
  F.check(tag .. ": the exit leads back below the entrance",
    ok and F.grp() == sp.group and F.mapn() == sp.map and x == sp.ex and y == sp.ey + 1, where())
  return ok and F.grp() == sp.group and F.mapn() == sp.map
end

local function enterBase(sp, tag, slot)
  if not F.check(tag .. ": reach the entrance", warpToCoords(sp.group, sp.map, sp.ex, sp.ey + 1, tag)) then return nil end
  F.face("Up")
  if sp.partyFirst then
    -- With a base already made, the party menu's SECRET POWER is refused (SetUpFieldMove_SecretPower).
    F.check(tag .. ": party-menu SECRET POWER is refused while a base exists", not partySecretPower(tag .. "_party",slot), where())
    F.check(tag .. ": control and the route after the refusal", awaitControl(600) and F.grp() == sp.group and F.mapn() == sp.map, where())
    F.face("Up")
  end
  local text = talkYes(tag)
  F.L("  " .. tag .. ": " .. text)
  F.idle(60)
  return text
end

F.run(function()
  if not F.boot(nil,true) then F.check("boot",false); F.finish(); return end
  if mode=="restore" then
    F.check("Continue selects the preceding decorated red cave with coherent property and bank",
      F.grp()==25 and F.mapn()==0 and residential() and F.r8(baseRecord()+18)==DECOR_SMALL_DESK
      and F.r8(baseRecord())==1 and F.r8(baseRecord()+34)==((DESK_X<<4)|DESK_Y)
      and F.r8(baseRecord()+19)==DECOR_TIRE and F.r8(baseRecord()+20)==DECOR_PICHU_DOLL
      and F.r8(F.sb1()+0x2B1C)==88 and F.r32(S.gSaveCounter)==14
      and metatileAt(DESK_X,DESK_Y)==0x287 and hasControl())
    F.finish(); return
  end
  if mode=="buy" then
    flag(0xDD8,false)
    flag(0xDD9,false)
    B.put(5001,999999998)
  else
    F.check("begins with both residential purchases and no secret base",residential() and F.r8(baseRecord())==0)
  end
  local userSlot = Base.setupUser(runScript)
  if not F.check("prepare a compatible party member without Secret Power learned",userSlot~=nil) then F.finish(); return end
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, REGION_HOENN)
  -- PW_SB_GENDER=1 plays May (her decorating sprite); PW_SB_TEXT=<0..3> sets the text speed.
  if os.getenv("PW_SB_GENDER") == "1" then F.w8(F.sb2() + S.SaveBlock2.playerGender, 1) end
  local speed = tonumber(os.getenv("PW_SB_TEXT") or "")
  if speed then F.w8(F.sb2() + S.SaveBlock2.optionsU16, (F.r8(F.sb2() + S.SaveBlock2.optionsU16) & ~7) | speed) end
  F.w32(S.gCurrentRegion, REGION_HOENN)
  runScript({ 0x44, ITEM_HUB_RETURN & 0xFF, ITEM_HUB_RETURN >> 8, 1, 0, 0x02 })                -- additem
  runScript({ 0x4B, DECOR_TIRE, 0, 0x02 })
  runScript({ 0x4B, DECOR_PICHU_DOLL, 0, 0x02 })
  -- A separate Treecko Doll on the original Hoenn bedroom mat makes independence observable.
  runScript({ 0x4B, 88, 0, 0x02 })
  F.w8(F.sb1()+0x2B1C,88)
  F.w8(F.sb1()+0x2B28,0x44)
  local room = roomDecorations()
  runScript({ 0x4B, DECOR_SMALL_DESK, 0, 0x02 })                                                 -- adddecoration
  local fa = F.sb1() + S.SaveBlock1.flags + FLAG_SYS_POKEMON_GET // 8
  F.w8(fa, F.r8(fa) | (1 << (FLAG_SYS_POKEMON_GET % 8)))                                         -- the PARTY icon
  F.check("setup: one SMALL DESK in the PC", decorCount(0) == 1, "desks=" .. decorCount(0))
  F.check("no Secret Power TM in the bag", F.itemCount(ITEM_TM_SECRET_POWER)==0)
  local function dollPlaced()
    local object = objByLocal(2)
    return F.r8(baseRecord()+20)==DECOR_PICHU_DOLL and F.r8(baseRecord()+36)==0x34
      and object and F.rs16(object+S.ObjectEvent.x)-7==3 and F.rs16(object+S.ObjectEvent.y)-7==4
  end

  local red = BASES[1]
  if not F.check("red: reach the entrance", warpToCoords(red.group, red.map, red.ex, red.ey + 1, "red")) then F.finish(); return end
  F.face("Up")
  talkYes("cancel_creation",2)
  F.check("declining the red cave after the animation leaves it unoccupied",
    hasControl() and F.grp()==0 and F.mapn()==33 and F.r8(baseRecord())==0
    and metatileAt(red.ex,red.ey)==layoutMetatileAt(red.ex,red.ey))
  F.face("Up")
  local originalMoves=moveData(userSlot)
  F.check("red: SECRET POWER from the party menu starts the field move", partySecretPower("red_party",userSlot), where())
  local text = followScript("red")
  F.L("  red: " .. text)
  F.idle(60)
  F.shot("red_inside")
  F.check("red: Secret Power opens it", text:find(red.found) ~= nil, text)
  F.check("the field ability keeps the user's moves and PP",moveData(userSlot)==originalMoves)
  local x, y = F.pos()
  F.check("red: land in the red cave base in front of its PC",
    F.grp() == SECRET_BASE_GROUP and F.mapn() == red.base and x == red.px and y == red.py, where())

  if openPc("red_pc") then
    F.shot("red_pc_menu")
    local rows = F.r8(S.sMenu + MENU_MAX_CURSOR) + 1
    F.check("red: the base PC offers DECORATION, PACK UP and TURN OFF only", rows == 3, "rows=" .. rows)
    closeMenus("red_pc")
  end

  local contents = inventory()
  local before = layoutMetatileAt(DESK_X, DESK_Y)
  placeDecoration("red_desk",0,0,2,true)
  local desk = metatileAt(DESK_X, DESK_Y)
  F.check("red: the SMALL DESK is drawn where it was placed", desk ~= before,
    string.format("metatile 0x%03X, layout 0x%03X", desk, before))
  F.check("red: control after decorating", awaitControl(600), where())
  F.step("Down"); F.step("Up")
  followerBeside("red after decorating")

  followerTools.resources("red cave with desk")
  F.check("placed desk blocks movement and neither inventory changes",
    mapEntryAt(DESK_X,DESK_Y)&0xC00~=0 and F.leg(1,4) and not F.step("Down") and F.leg(1,3)
    and inventory()==contents and roomDecorations()==room,where())
  F.check("the original Tire ornament is placed using the PC",placeDecoration("red_tire",3,2,2)
    and F.r8(baseRecord()+19)==DECOR_TIRE and F.r8(baseRecord()+35)==0x35)
  F.check("Pichu Doll sits on the Tire as a decoration sprite",placeDecoration("red_pichu",6,2,1) and dollPlaced())
  F.shot("desk_and_doll")
  followerTools.resources("red cave with furniture and doll")
  if mode=="buy" then
    local occupied, decorations = F.r8(baseRecord()), decorRecord()
    local function purchase(selection)
      F.face("Up")
      if not B.await(B.main,"A",1200) then return false end
      F.idle(24)
      for row=0,F.r8(S.sMenu+S.Menu.maxCursorPos) do
        if F.r8(S.sLilycoveSSTidalSelections+row)==selection then
          return B.choose(row) and B.await(function()return taskUp(S.Task_HandleYesNoInput)end,"A")
            and (function() F.idle(12); return B.choose(0) and B.await(B.unlocked,"A") end)()
        end
      end
      return false
    end
    local function retainsBase()
      return F.r8(baseRecord())==occupied and decorRecord()==decorations
        and inventory()==contents and roomDecorations()==room
    end
    if F.check("reach the public harbor with an established decorated base",Base.warp(13,10,8,11) and retainsBase()) then
      F.check("buy the island through the clerk and keep the base and decorations",
        purchase(7) and flag(0xDD8) and not flag(0xDD9) and B.amounts(5001,949999998) and retainsBase())
      F.check("build the chalet through the clerk and keep the base and decorations",
        purchase(8) and residential() and retainsBase())
      F.shot("purchase_with_base")
      if F.check("travel back to the existing red entrance",Base.warp(0,33,47,15)) then
        F.face("Up")
        talkYes("return_after_purchase")
        F.check("the installed desk survives both purchases and reentry",F.grp()==25 and F.mapn()==0
          and metatileAt(DESK_X,DESK_Y)==desk and residential() and retainsBase())
      end
    end
    F.finish(); return
  end

  F.check("Put Away returns the placed desk to the inventory",removeDesk()
    and inventory()==contents and metatileAt(DESK_X,DESK_Y)==before
    and dollPlaced())
  F.check("the same desk can be reused after Put Away",placeDecoration("red_reuse",0,0,2)
    and metatileAt(DESK_X,DESK_Y)==desk and inventory()==contents)


  local sx, sy = F.pos()
  F.check("red: save inside the base", driveSave() == "done")
  softReset()
  F.idle(60)
  F.check("red: continued to the field", F.boot(nil, true))
  F.idle(30)
  local cx, cy = F.pos()
  F.check("red: continue in the base on the saved tile",
    F.grp() == SECRET_BASE_GROUP and F.mapn() == red.base and cx == sx and cy == sy, where())
  F.check("red: the desk is drawn after Continue", metatileAt(DESK_X, DESK_Y) == desk,
    string.format("metatile 0x%03X want 0x%03X", metatileAt(DESK_X, DESK_Y), desk))
  F.check("red: Continue restores the Pichu Doll sprite",dollPlaced())
  F.check("red: control after Continue", awaitControl(600), where())
  F.shot("red_continued")
  if mode=="decorated" then F.finish(); return end
  F.check("red: the player can walk after Continue", F.step("Down") and F.step("Up"), where())
  followerBeside("red after Continue")
  if walkOut(red, "red_after_continue") then
    local moved = F.step("Left")             -- (47,16) below the approach tile is a ledge wall
    F.check("red: the player can walk outside after Continue", moved, where())
    followerBeside("red outside after Continue")
    if moved then F.step("Right") end
    F.face("Up")
    talkYes("red_back_in")
    F.idle(60)
    F.check("red: back inside through the entrance", F.grp() == SECRET_BASE_GROUP and F.mapn() == red.base, where())
    awaitControl(600)
  end

  F.check("red: the HUB PASS is in the bag", F.itemCount(ITEM_HUB_RETURN) == 1)
  prepareInternational()
  F.w16(F.sb1() + S.SaveBlock1.registeredItem, ITEM_HUB_RETURN)
  F.press("Select", 2); F.idle(90)
  F.shot("red_hubpass_select")
  F.check("red: the HUB PASS asks to confirm", yesNo(0, "hubpass"), where())
  for i = 1, 600 do
    if F.ow() and F.grp() == HUB then break end
    if i % 10 == 0 then F.press("B", 2) else F.idle(4) end
  end
  F.check("red: the HUB PASS leaves the base for the hub", F.grp() == HUB, where())
  F.check("red: control in the hub", F.grp()==HUB and awaitControl(900), where())

  local savedBase, placed = F.r8(baseRecord()), decorRecord()
  local team, boxes = roster(), bytes(F.r32(S.gPokemonStoragePtr),34144)
  local followerSlot = F.r8(F.sb2()+S.SaveBlock2.followerSlot)
  local function rooted()
    return residential() and F.r8(baseRecord())==savedBase and decorRecord()==placed
      and inventory()==contents and roomDecorations()==room and roster()==team
      and bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes and F.r8(F.sb2()+S.SaveBlock2.followerSlot)==followerSlot
  end
  local function toHub()
    F.w16(F.sb1()+S.SaveBlock1.registeredItem,ITEM_HUB_RETURN)
    B.tap("Select",90)
    return yesNo(0,"regional_hubpass") and B.await(function()return F.grp()==HUB and B.unlocked()end,"A",1600)
  end
  local function gate(x,region)
    if not F.route({{16,4},{x,4},{x,3}},"travel_gate") then return false end
    F.face("Up")
    if not B.await(scriptMenuUp,"A",900) then return false end
    F.idle(18)
    if not B.choose(0) then return false end
    local ready=function()return F.grp()~=HUB and B.unlocked()end
    for _=1,100 do
      if ready() then break end
      if scriptMenuUp() then F.idle(12); B.choose(0) else B.tap("A",20) end
    end
    F.shot("gate_"..region)
    F.L("regional arrival: "..where()..", region="..F.r8(S.gCurrentRegion))
    return ready() and F.r8(S.gCurrentRegion)==region
  end
  if F.check("real international gate reaches Johto with the decorated base intact",gate(16,2) and rooted()) then
    F.check("Hub Pass from Johto preserves the decorated base",toHub() and rooted())
    if F.check("real international gate reaches Kanto with the decorated base intact",gate(11,1) and rooted()) then
      F.check("Hub Pass from Kanto preserves the decorated base",toHub() and rooted())
      F.check("real Hoenn gate returns with the base and both properties",gate(21,3) and rooted())
    end
  end

  if F.check("red: back on Route 118", warpToCoords(red.group, red.map, red.ex, red.ey + 1, "red_back")) then
    onlyMineOpen("Route 118 with the base", { red.ex, red.ey })
    F.face("Up")
    talkYes("red_reenter")
    F.idle(60)
    F.shot("red_reentered")
    F.check("red: the open entrance leads into the player's base", F.grp() == SECRET_BASE_GROUP and F.mapn() == red.base, where())
    F.check("red: the desk is still there", metatileAt(DESK_X, DESK_Y) == desk,
      string.format("metatile 0x%03X want 0x%03X", metatileAt(DESK_X, DESK_Y), desk))
    F.check("red: control inside", awaitControl(600), where())
  end

  for i = 2, 3 do
    local sp = BASES[i]
    if i==2 then
      local occupied, placed = F.r8(baseRecord()), decorRecord()
      F.check("approach a new location without moving the base",Base.warp(sp.group,sp.map,sp.ex,sp.ey+1))
      F.face("Up")
      talkYes("cancel_move",2)
      F.check("declining the move keeps the prior base and its furnishings",
        hasControl() and F.r8(baseRecord())==occupied and decorRecord()==placed and residential()
        and metatileAt(sp.ex,sp.ey)==layoutMetatileAt(sp.ex,sp.ey))
    end
    local t = enterBase(sp, sp.tag,userSlot)
    if not t then break end
    F.shot(sp.tag .. "_inside")
    F.check(sp.tag .. ": Secret Power opens it", t:find(sp.found) ~= nil, t)
    F.check(sp.tag .. ": the move names the base being left", t:find(sp.leaving) ~= nil, t)
    local bx, by = F.pos()
    F.check(sp.tag .. ": land in the new base in front of its PC",
      F.grp() == SECRET_BASE_GROUP and F.mapn() == sp.base and bx == sp.px and by == sp.py, where())
    F.check(sp.tag .. ": the desk went back to the PC", decorCount(0) == 1, "desks=" .. decorCount(0))
    if openPc(sp.tag .. "_pc") then
      local rows = F.r8(S.sMenu + MENU_MAX_CURSOR) + 1
      F.check(sp.tag .. ": the PC still offers three rows", rows == 3, "rows=" .. rows)
      closeMenus(sp.tag .. "_pc")
    end
    if i==2 then F.check("save the moved base in the next generation",driveSave()=="done") end
    F.step("Down"); F.step("Up")
    followerBeside(sp.tag .. " inside after a step")
    if walkOut(sp, sp.tag .. "_out") then
      onlyMineOpen(sp.tag .. " route with the base", { sp.ex, sp.ey })
    end
  end

  if F.check("Route 118 after the move", warpToCoords(0, 33, 47, 15, "red_after")) then
    onlyMineOpen("Route 118 after the move", nil)
  end
  if F.check("Route 114 after the move", warpToCoords(0, 29, 9, 48, "brown_after")) then
    onlyMineOpen("Route 114 after the move", nil)
  end

  local yellow = BASES[3]
  if F.check("yellow: back at the entrance", warpToCoords(yellow.group, yellow.map, yellow.ex, yellow.ey + 1, "yellow_back")) then
    F.face("Up")
    talkYes("yellow_reenter")
    F.idle(60)
    if F.check("yellow: in the base again", F.grp() == SECRET_BASE_GROUP and F.mapn() == yellow.base, where()) then
      F.route({ { 5, 3 }, { yellow.px, yellow.py } }, "yellow_to_pc")
      if openPc("yellow_pack") then
        F.press("Down", 2); F.idle(12)
        F.press("A", 2); F.idle(40)
        local packed = talkYes("yellow_pack")
        F.L("  pack up: " .. packed)
        for _ = 1, 600 do if F.ow() and F.grp() == yellow.group and F.mapn() == yellow.map then break end; F.idle(4) end
        F.idle(60)
        F.shot("yellow_packed")
        F.check("yellow: PACK UP returns the player to Route 111", F.grp() == yellow.group and F.mapn() == yellow.map, where())
        F.check("yellow: control after PACK UP", awaitControl(900), where())
        onlyMineOpen("Route 111 after PACK UP", nil)
      end
    end
  end

  F.check("packing up preserves the chalet, both balances and decoration inventories",
    residential() and F.r8(baseRecord())==0 and inventory()==contents and roomDecorations()==room)
  F.check("no crash", not F.crashScreen())
  F.finish()
end)
