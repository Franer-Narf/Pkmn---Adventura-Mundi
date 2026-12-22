-- The ROM to play (DEBUG_MENUS=0) opens no debug menu with R + START in the overworld or SELECT in
-- battle and in the summary screen. Run it on that ROM; on the test ROM it fails.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "PlayRomNoDebugMenus")
local scriptBuffer = S.gStringVar4 + 960

local function taskActive(func)
  for i = 0, S.Task.count - 1 do
    local task = S.gTasks + i * S.Task.stride
    if F.r8(task + S.Task.isActive) ~= 0 and (F.r32(task + S.Task.func) & ~1) == (func & ~1) then return true end
  end
  return false
end

local function script(bytes)
  for i, value in ipairs(bytes) do F.w8(scriptBuffer + i - 1, value) end
  F.w8(S.sGlobalScriptContext, 0)
  F.w8(S.sGlobalScriptContext + 1, 1)
  F.w32(S.sGlobalScriptContext + 4, 0)
  F.w32(S.sGlobalScriptContext + S.ScriptCtx.scriptPtr, scriptBuffer)
  F.w8(S.sGlobalScriptContextStatus, 0)
end

local function atAction()
  local controller = F.r32(S.gBattlerControllerFuncs) & ~1
  for _, action in ipairs(S.ActionInputFunctions) do
    if controller == (action & ~1) then return true end
  end
  return false
end

F.run(function()
  if not F.check("boot to the field", F.boot(25, true)) then F.finish(); return end
  F.idle(1100)
  if not F.check("field ready", F.ensureFree()) then F.finish(); return end

  joypad.set({R = true}); F.idle(1)
  for _ = 1, 8 do joypad.set({R = true, Start = true}); emu.frameadvance() end
  F.idle(40); F.shot("field")
  F.check("R + START opens no debug menu", not taskActive(S.DebugTask_HandleMenuInput_General))
  F.press("B", 2); F.idle(40)
  F.ensureFree()

  F.w8(S.gPartiesCount, 0)
  for i = 0, S.Pokemon.size * 6 - 1 do F.w8(S.gParties + i, 0) end
  local bytes = {0x23}
  local create = S.ScrCmd_createmon | 1
  for shift = 0, 24, 8 do bytes[#bytes + 1] = (create >> shift) & 255 end
  for _, b in ipairs({0, 6, 65, 0, 20, 0, 0, 0, 30, 0, 94, 0, 0, 0, 0, 0, 0, 0, 2}) do bytes[#bytes + 1] = b end
  script(bytes); F.idle(40)
  F.check("one Pokemon in the party", F.r8(S.gPartiesCount) == 1)

  -- FLAG_SYS_POKEMON_GET shows the party icon.
  local flags = F.sb1() + S.SaveBlock1.flags + 0x948 // 8
  F.w8(flags, F.r8(flags) | 1)
  -- Party menu, first Pokemon, Summary.
  F.press("Start", 2); F.idle(60)
  F.check("party icon", F.selectStartIcon(1)); F.press("A", 2); F.idle(240)
  F.press("A", 2); F.idle(40); F.press("A", 2); F.idle(300)
  local summary = F.cb2()
  F.check("summary screen", summary ~= (S.CB2_UpdatePartyMenu & ~1) and not F.ow())
  F.press("Select", 3); F.idle(120); F.shot("summary")
  F.check("SELECT stays in the summary screen", F.cb2() == summary)
  for _ = 1, 8 do if F.ow() then break end; F.press("B", 2); F.idle(120) end
  F.press("B", 2); F.idle(60)
  if not F.check("back to the field", F.ensureFree()) then F.finish(); return end

  script({0xB6, 10, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0xB7, 0x02})
  for i = 1, 4000 do
    if F.cb2() == (S.BattleMainCB2 & ~1) and atAction() then break end
    if i % 16 == 1 then F.press("A", 2) else F.idle(1) end
  end
  F.check("battle action menu", atAction())
  F.idle(30); F.press("Select", 3); F.idle(60); F.shot("battle")
  F.check("SELECT keeps the battle action menu", F.cb2() == (S.BattleMainCB2 & ~1) and atAction())
  F.finish()
end)
