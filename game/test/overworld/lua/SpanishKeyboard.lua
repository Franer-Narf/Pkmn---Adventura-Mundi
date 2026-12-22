-- The Spanish ROM's naming keyboard: Ñ and Ü close the letter pages and the vowels with an accent fill
-- the symbols page. A box is renamed with them through controller input; every key must write the
-- character it shows, and the name must survive a Start-menu save, soft reset and Continue.
--
-- Run via test/overworld/mgba-run.sh test/overworld/lua/SpanishKeyboard.lua adventuramundi-es.gba
--   --elf build/es/adventuramundi-es.elf   (with the symbols.lua of build/es)

local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "SpanishKeyboard")

local PC_MENU_ROWS = 5
local USM_ICO_SAVE = 7
local BOX_NAMES, BOX_NAME_SIZE = 0x8344, 9
local CURSOR_AREA_BOX_TITLE = 2
local EOS = 0xFF

-- Two boxes of eight characters: { page, row, column, byte }. Pages in the order Select shows them.
local UPPER, LOWER, SYMBOLS = 0, 1, 2
local NAMES = {
  { { UPPER, 2, 7, 0x14 }, { SYMBOLS, 0, 5, 0x17 }, { SYMBOLS, 0, 6, 0x1B }, { SYMBOLS, 0, 7, 0x6F },
    { SYMBOLS, 1, 5, 0x23 }, { SYMBOLS, 1, 6, 0x27 }, { LOWER, 2, 7, 0x29 }, { LOWER, 3, 7, 0xF6 } },
  { { SYMBOLS, 2, 6, 0x02 }, { SYMBOLS, 2, 7, 0x06 }, { SYMBOLS, 3, 5, 0x5A }, { SYMBOLS, 3, 6, 0x0E },
    { SYMBOLS, 3, 7, 0x12 }, { UPPER, 3, 7, 0xF3 }, { SYMBOLS, 0, 0, 0xA1 }, { SYMBOLS, 1, 4, 0xAA } },
}

local function nameBytes(b)
  local base = F.r32(S.gPokemonStoragePtr) + BOX_NAMES + b * BOX_NAME_SIZE
  local t = {}
  for i = 0, BOX_NAME_SIZE - 1 do t[#t + 1] = F.r8(base + i) end
  return t
end
local function hex(t) local o = {}; for _, v in ipairs(t) do o[#o + 1] = string.format("%02X", v) end; return table.concat(o, " ") end

local function openStorage()
  F.w8(S.sMenu + 2, 0); F.w8(S.sMenu + S.Menu.maxCursorPos, 0)
  F.dbg(); F.idle(60); F.press("Down", 3); F.idle(16); F.press("A", 3); F.idle(60); F.press("A", 3); F.idle(60)
  for _ = 1, 200 do
    if F.ow() and F.rs8(S.sMenu + S.Menu.maxCursorPos) == PC_MENU_ROWS - 1 then break end
    F.press("A", 2); F.idle(18)
  end
  F.press("A", 2)
  for _ = 1, 300 do F.idle(2); if not F.ow() then break end end
  F.idle(120)
  return not F.ow()
end

local function openNaming()
  if F.r8(S.sCursorArea) ~= CURSOR_AREA_BOX_TITLE then F.press("Up", 2); F.idle(30) end
  F.press("A", 2); F.idle(40)
  F.press("Down", 2); F.idle(15); F.press("Down", 2); F.idle(15); F.press("A", 2); F.idle(150)
end

local function tap(key, n) for _ = 1, n or 1 do F.press(key, 2); F.idle(12) end end

local function typeName(keys, tag)
  tap("B", 9)
  local page, row, col = UPPER, 0, 0
  for _, key in ipairs(keys) do
    while page ~= key[1] do F.press("Select", 2); F.idle(60); page = (page + 1) % 3 end
    while row > key[2] do tap("Up"); row = row - 1 end
    while row < key[2] do tap("Down"); row = row + 1 end
    while col > key[3] do tap("Left"); col = col - 1 end
    while col < key[3] do tap("Right"); col = col + 1 end
    tap("A")
  end
  F.shot(tag)
end

local function driveSave()
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  F.press("Start", 2); F.idle(60)
  if not F.selectStartIcon(USM_ICO_SAVE) then return false end
  for i = 1, 3000 do
    if F.r16(S.gSaveAttemptStatus) ~= 0xFFFF then
      F.idle(30); tap("B", 6)
      return F.r16(S.gSaveAttemptStatus) == 1
    end
    if i % 20 == 1 then joypad.set({ A = true }) else joypad.set({}) end
    emu.frameadvance()
  end
  return false
end

F.run(function()
  if not F.boot(25) then F.check("boot", false); F.finish(); return end
  F.check("opened the storage screen", openStorage())
  local expected = {}
  for box, keys in ipairs(NAMES) do
    openNaming()
    if box == 1 then for p = 1, 3 do F.shot("page" .. p); F.press("Select", 2); F.idle(60) end end
    typeName(keys, "typed" .. box)
    F.press("Start", 2); F.idle(20); F.press("A", 2); F.idle(200)
    local want = {}
    for _, key in ipairs(keys) do want[#want + 1] = key[4] end
    want[#want + 1] = EOS
    expected[box] = hex(want)
    F.check("box " .. box .. " keeps the typed characters", hex(nameBytes(box - 1)) == expected[box],
      hex(nameBytes(box - 1)) .. " / " .. expected[box])
    F.shot("box" .. box)
    F.press("R", 2); F.idle(120)
  end
  for _ = 1, 60 do if F.ow() and F.ensureFree() then break end; F.press("B", 2); F.idle(30) end
  F.check("saved", driveSave())
  for _ = 1, 8 do joypad.set({ A = true, B = true, Start = true, Select = true }); emu.frameadvance() end
  joypad.set({}); F.idle(60)
  F.check("Continue", F.boot(nil, true))
  for box = 1, #NAMES do
    F.check("box " .. box .. " survives Continue", hex(nameBytes(box - 1)) == expected[box], hex(nameBytes(box - 1)))
  end
  F.finish()
end)
