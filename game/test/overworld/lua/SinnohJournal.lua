-- El Diario en Sinnoh: se abre por el menú de Inicio, muestra la cuarta región y sus páginas, y cambia con la historia.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "SinnohJournal")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)

local function inStory() return F.cb2() & ~1 == S.CB2_Story & ~1 end
local function id()
  local p, t = F.r32(F.r32(S.sStoryProgress + 3 * 16)), {}
  for i = 0, 63 do local c = F.r8(p + i); if c == 0 then break end; t[#t + 1] = string.char(c) end
  return table.concat(t)
end

F.run(function()
  if not L.start() then return F.finish() end
  local steps = {
    { 0, "sandgem", "SandgemTown", 9, 9 }, { 21, "works-key", "SandgemTown", 9, 9 }, { 31, "lake-valor", "SandgemTown", 9, 9 },
    { 35, "stark-mountain", "SandgemTown", 9, 9 }, { 40, "complete", "SandgemTown", 9, 9 },
  }
  for _, s in ipairs(steps) do
    L.setStory(s[1])
    F.w8(F.sb2() + S.SaveBlock2.currentRegion, 4); F.w32(S.gCurrentRegion, 4)
    L.go(s[3], s[4], s[5]); F.idle(30)
    B.tap("Start", 60)
    F.check(s[2] .. ": el Diario está en el menú", F.selectStartIcon(6))
    B.tap("A", 90)
    F.check(s[2] .. ": se abre por Sinnoh", inStory() and F.r8(S.sStoryRegion) == 3, F.r8(S.sStoryRegion))
    F.check(s[2] .. ": dice qué toca", id() == "sinnoh." .. s[2], id())
    F.shot(s[2] .. "-regiones")
    B.tap("A", 60); F.shot(s[2] .. "-1"); B.tap("Right", 60); F.shot(s[2] .. "-2"); B.tap("Right", 60); F.shot(s[2] .. "-3")
    B.tap("A", 120); F.shot(s[2] .. "-mapa")
    B.tap("B", 120); F.check(s[2] .. ": se vuelve del mapa", inStory())
    B.tap("B", 60); B.tap("B", 120); B.tap("B", 60)
    F.check(s[2] .. ": se sale del Diario", F.ow() and B.unlocked())
  end
  return F.finish()
end)
