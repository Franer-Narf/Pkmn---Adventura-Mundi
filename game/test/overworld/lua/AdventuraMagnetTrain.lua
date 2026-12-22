local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "AdventuraMagnetTrain")
local caughtNational = {252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 862, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 281, 282, 475, 283, 284, 285, 286, 287, 288, 289, 63, 64, 65, 290, 291, 292, 293, 294, 295, 296, 297, 118, 119, 129, 130, 298, 183, 184, 74, 75, 76, 299, 476, 300, 301, 41, 42, 169, 72, 73, 302, 303, 304, 305, 306, 66, 67, 68, 307, 308, 309, 310, 311, 312, 81, 82, 462, 100, 101, 313, 314, 43, 44, 45, 182, 84, 85, 406, 315, 407, 316, 317, 318, 319, 320, 321, 322}
local function flag(id)
  local a=F.sb1()+S.SaveBlock1.flags+id//8
  F.w8(a,F.r8(a)|(1<<(id%8)))
end
local function caught(n)
  local base=F.sb1()+S.SaveBlock1.dexCaught
  local seen=F.sb1()+S.SaveBlock1.dexSeen
  for i=1,n do
    local bit=caughtNational[i]-1
    local byte=bit//8
    local mask=1<<(bit%8)
    F.w8(base+byte,F.r8(base+byte)|mask)
    F.w8(seen+byte,F.r8(seen+byte)|mask)
  end
end
local function bytes(addr,n)
  local t={}
  for i=0,n-1 do t[#t+1]=string.char(F.r8(addr+i)) end
  return table.concat(t)
end
local function drain()
  for _=1,80 do
    F.press("B",2);F.idle(25)
    if F.ensureFree() then return true end
  end
  return false
end
local function menuYes()
  for _=1,65 do
    for i=0,S.Task.count-1 do
      local a=S.gTasks+i*S.Task.stride
      local fn=F.r32(a+S.Task.func)&0xFFFFFFFE
      if F.r8(a+S.Task.isActive)~=0 and
         (fn==S.Task_HandleYesNoInput or fn==S.Task_HandleMultichoiceInput or fn==S.Task_CallYesOrNoCallback) then
        for _=1,8 do
          if F.mcur()==0 then F.press("A",2);F.idle(45);return true end
          F.press("Up",2);F.idle(12)
        end
      end
    end
    F.press("A",2);F.idle(25)
  end
  return false
end
local function givePartyMon()
  F.dbg();F.idle(50);F.sel(2);F.idle(50)
  for _=1,9 do F.press("Down",3);F.idle(16) end
  F.press("A",3);F.idle(180)
  return drain() and F.r8(S.gPartiesCount)==1
end
local function gate(x,tag,eg,em)
  if not F.route({{16,4},{x,4},{x,3}},tag.."_gate") then return false end
  F.face("Up");F.press("A",3);F.idle(60)
  if not menuYes() then F.shot(tag.."_menu");return false end
  for _=1,90 do
    F.press("A",2);F.idle(24)
    if F.grp()==eg and F.mapn()==em then return true end
  end
  F.shot(tag.."_failed")
  return false
end
local PASS=883
local function atMap(group,map) return F.grp()==group and F.mapn()==map end
local function free()
  return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) ~= 0
end

local function enter(group, map, x, y)
  local buf = S.gStringVar4 + 900
  local warp = {0x39, group, map, 0xFF, x, 0, y, 0, 0x27, 0x02}
  for i, byte in ipairs(warp) do F.w8(buf + i - 1, byte) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, buf)
  F.w8(S.sGlobalScriptContextStatus, 0)
  for _ = 1, 300 do
    F.idle(4)
    local px, py = F.pos()
    if atMap(group, map) and free() and px == x and py == y then return true end
  end
  return false
end

local function signals()
  local width = F.r32(S.gBackupMapLayout + S.BackupMapLayout.width)
  local grid = F.r32(S.gBackupMapLayout + S.BackupMapLayout.map)
  local left = grid + 2 * (27 * width + 15 + 7)
  return F.r16(left), F.r16(left + 4)
end

local function president()
  for i = 0, 15 do
    local obj = S.gObjectEvents + i * S.ObjectEvent.stride
    if (F.r8(obj) & 1) ~= 0 and F.r8(obj + S.ObjectEvent.localId) == 2 then
      return F.rs16(obj + S.ObjectEvent.x) - 7, F.rs16(obj + S.ObjectEvent.y) - 7
    end
  end
end

local function meetPresident()
  for _ = 1, 100 do
    local nx, ny = president()
    if not nx then return false end
    local x, y = F.pos()
    local dx, dy = nx - x, ny - y
    local horizontal = dx > 0 and "Right" or "Left"
    local vertical = dy > 0 and "Down" or "Up"
    local dir = dx ~= 0 and horizontal or vertical
    if math.abs(dx) + math.abs(dy) == 1 then
      F.face(dir)
      F.press("A", 2)
      F.idle(30)
      if not free() then return true end
    elseif not F.step(dir) then
      F.step(vertical)
    end
  end
  return false
end

local function talk()
  F.face("Up")
  F.press("A", 2)
  F.idle(160)
end

local function waitForChoice()
  for _ = 1, 120 do
    if F.taskLive(S.Task_HandleYesNoInput) then
      F.idle(10)
      return true
    end
    F.idle(4)
  end
  return false
end

local function clearDialogue()
  for _ = 1, 60 do
    if free() then return true end
    F.press("B", 2)
    F.idle(24)
  end
  return free()
end

F.run(function()
  F.check("own Hoenn game",F.boot(25,true))
  F.idle(1100)
  flag(0xDCF);flag(0xDD6);flag(0xDE3);flag(0xA4A);caught(107)
  F.check("controlled Hoenn party",givePartyMon())
  local pid=F.r32(S.gParties)
  local boxes=bytes(F.r32(S.gPokemonStoragePtr),34144)
  F.check("hub fixture prepared",F.warpTo(1,0,0,0,0,0,0,0,0,100,0,"hub_train"))
  F.check("real gate reaches Johto",gate(16,"johto_train",75,0))
  F.idle(160);drain()
  F.check("Johto party and PC before train",F.r8(S.gPartiesCount)==1 and F.r32(S.gParties)==pid and
    bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes)
  local state=F.sb3()+S.SaveBlock3.regionVars+0x83*2
  F.w16(state,10) -- Radio Tower completed: station service prerequisite, not under test.
  F.check("reach Goldenrod president",enter(84,23,20,25) and meetPresident())
  F.check("president grants original rail Pass",clearDialogue() and F.itemCount(883)==1)
  F.check("approach Goldenrod attendant",enter(84,23,16,21))
  talk()
  F.check("train boarding prompt",waitForChoice())
  F.press("A",2);F.idle(40)
  for _=1,130 do
    if F.grp()==100 and F.mapn()==0 then break end
    F.press("A",2);F.idle(30)
  end
  F.idle(140);drain()
  F.check("real train returns to international hub",F.grp()==100 and F.mapn()==0)
  F.check("train preserves team, PC and Johto progress",
    F.r8(S.gPartiesCount)==1 and F.r32(S.gParties)==pid and
    bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes and F.r16(state)==10)
  F.check("Kanto gate after train reaches Pallet",gate(11,"kanto_after_train",37,0))
  F.check("train-to-Kanto path retains global Pokemon and boxes",
    F.r8(S.gPartiesCount)==1 and F.r32(S.gParties)==pid and
    bytes(F.r32(S.gPokemonStoragePtr),34144)==boxes)
  F.finish()
end)
