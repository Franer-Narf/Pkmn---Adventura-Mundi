-- Boot an intact but incompatible disposable flash fixture. No save command is issued.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = dofile(os.getenv("PW_SYMBOLS") or here .. "symbols.lua")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "RefuseAdventuraSave")
local expected = tonumber(os.getenv("PW_EXPECT_REASON") or "1")

local function waitMenu()
  local menu
  for frame = 1, 4000 do
    for i = 0, S.Task.count - 1 do
      local task = S.gTasks + i * S.Task.stride
      if F.r8(task + S.Task.isActive) ~= 0 and
          (F.r32(task + S.Task.func) & ~1) == (S.Task_HandleMainMenuInput & ~1) then
        menu = task
        break
      end
    end
    if menu then break end
    joypad.set(frame % 18 < 2 and { A = true } or {})
    emu.frameadvance()
  end
  return menu
end

F.run(function()
  local menu = waitMenu()
  if not F.check("main menu reached", menu ~= nil) then F.finish(); return end
  joypad.set({})
  F.check("Continue unavailable", F.r16(menu + S.Task.data) == 0 and
    F.r16(menu + S.Task.data + 24) == 2 and F.r16(S.gSaveFileStatus) == 0)
  if os.getenv("PW_VISIT_OPTIONS") == "1" then
    F.tap("Down")
    F.check("Options selected", F.r16(menu + S.Task.data + 2) == 1)
    F.tap("A")
    F.idle(240)
    F.tap("B")
    F.idle(240)
    client.reboot_core()
    menu = waitMenu()
    if not F.check("main menu after restart", menu ~= nil) then F.finish(); return end
    F.check("Continue still unavailable", F.r16(menu + S.Task.data) == 0 and
      F.r16(S.gSaveFileStatus) == 0)
  end
  if not F.check("new game starts from refused fixture", F.boot()) then F.finish(); return end
  F.check("correct refusal reason", F.r8(S.gSaveVersionRefusal) == expected,
    "reason=" .. F.r8(S.gSaveVersionRefusal))
  local sb2 = F.sb2()
  F.check("new game stamps the running version", F.r8(sb2 + S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION)
  local marker = ""
  for i = 0, 3 do marker = marker .. string.char(F.r8(sb2 + 0xF2C + i)) end
  F.check("new game stamps AMND", marker == "AMND", marker)
  F.finish()
end)
