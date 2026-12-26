-- Exercise the six-column Bag panel against the underlying diagonal on the loaded ROM.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "BagPartyFrames")

local function tap(key, frames)
  F.press(key, 2)
  F.idle(frames or 60)
end

local function openBag()
  tap("Start")
  assert(F.selectStartIcon(2), "missing Items icon")
  tap("A", 180)
  assert(F.taskLive(S.Task_BagMenu_HandleInput), "Bag input unavailable")
end

-- Read the actual 4bpp BG2 tiles in VRAM. Ignore sprites and BG1 overlays (icons and HP).
local function framePixels()
  local control = F.r16(0x0400000C)
  local map = 0x06000000 + ((control >> 8) & 31) * 0x800
  local tiles = 0x06000000 + ((control >> 2) & 3) * 0x4000
  local pixels = {}
  for y = 8, 151 do
    for x = 8, 55 do
      local entry = F.r16(map + ((y // 8) * 32 + x // 8) * 2)
      local dx = (x % 8) ~ ((entry & 0x400 ~= 0) and 7 or 0)
      local dy = (y % 8) ~ ((entry & 0x800 ~= 0) and 7 or 0)
      local packed = F.r8(tiles + (entry & 0x3FF) * 32 + dy * 4 + dx // 2)
      pixels[#pixels + 1] = ((packed >> (4 * (dx % 2))) & 15) | ((entry >> 12) << 4)
    end
  end
  return pixels
end

local SLOT_PIXELS = 48 * 24
-- The slot's rounded silhouette is white (4), with a thin grey edge (9) wherever it meets the empty
-- grid (0). The lower slots lean on the yellow diagonal and have no edge there.
local function slotPixel(empty, mask, i)
  local at = (i - 1) % SLOT_PIXELS
  if not mask[at + 1] then return nil end
  local x, y = at % 48, (i - 1) // 48
  local function grid(px, py)
    if px < 0 or px > 47 then return true end
    local n = py * 48 + px
    return empty[n + 1] == 0 and not mask[n % SLOT_PIXELS + 1]
  end
  return (grid(x - 1, y) or grid(x + 1, y) or grid(x, y - 1) or grid(x, y + 1)) and 9 or 4
end

F.run(function()
  assert(F.boot(100), "fresh hub")
  assert(F.r8(S.gPartiesCount) == 0, "expected a fresh party")
  local items = F.r32(S.gBagPockets)
  F.w16(items, 28) -- Potion
  F.w16(items + 2, 3 ~ (F.r32(F.sb2() + S.SaveBlock2.encryptionKey) & 0xFFFF))
  F.w8(S.gBagPosition + 5, 0)
  openBag()
  local empty = framePixels()
  tap("B", 180)
  F.bOut(3); assert(F.ensureFree(), "field controls locked")

  F.dbg(); F.idle(30); F.bOut(4)
  F.dbg(); F.sel(3); F.sel(1); F.idle(20)
  F.spin(0, 0, 0); F.idle(20); F.spin(0, 1, 9); F.idle(60); F.bOut(4)
  assert(F.r8(S.gPartiesCount) == 1, "debug Give did not create the lead")
  local mask
  local function checkFrame(tag, count, selected)
    local actual = framePixels()
    local bad = 0
    for i, background in ipairs(empty) do
      local slot = (i - 1) // SLOT_PIXELS
      local expected = background
      if slot < count then
        expected = slotPixel(empty, mask, i) or expected
        if slot == selected then expected = expected | 0x20 end
      end
      if expected ~= actual[i] then bad = bad + 1 end
    end
    F.check(tag, bad == 0, bad .. " mismatched BG pixels")
  end
  for count = 1, 6 do
    if count > 1 then
      for offset = 0, S.Pokemon.size - 4, 4 do
        F.w32(S.gParties + (count - 1) * S.Pokemon.size + offset, F.r32(S.gParties + offset))
      end
      F.w8(S.gPartiesCount, count)
    end
    openBag()
    if count == 1 then
      mask = {}
      local first, filled = framePixels(), 0
      for i = 1, SLOT_PIXELS do
        mask[i] = first[i] == 4 or first[i] == 9
        if mask[i] then filled = filled + 1 end
      end
      assert(filled > 0 and filled < SLOT_PIXELS, "missing rounded slot silhouette")
    end
    checkFrame("party of " .. count, count)
    if count == 6 then
      F.shot("full_party")
      tap("Right")
      F.check("next pocket", F.r8(S.gBagPosition + 5) == 1)
      checkFrame("next pocket keeps the diagonal", count)
      tap("Left")
      tap("A"); tap("A")
      for slot = 0, 5 do
        checkFrame("target slot " .. (slot + 1), count, slot)
        if slot < 5 then tap("Down") end
      end
      F.shot("last_selected")
      tap("B")
      checkFrame("cancel restores every palette", count)
    end
    tap("B", 180)
    F.bOut(3); assert(F.ensureFree(), "Bag did not return to field")
  end
  F.finish()
end)
