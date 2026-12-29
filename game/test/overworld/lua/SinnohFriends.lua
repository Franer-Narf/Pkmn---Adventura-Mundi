-- Maiza en la Cueva Extravío y Quinoa en Isla Hierro: se les encuentra, ayudan y se despiden. El combate se da por
-- acabado.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohFriends")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)
local PART = os.getenv("PW_PART") or "12"
if emu.framelimit then emu.framelimit(1100000) end

local STRENGTH, GRUNTS, EGG, ESCORTED, MET, TEAM, HIDDEN = 0x214, 0x276, 0x27c, 0x291, 0x292, 0x3ea, 0x28a
local CAVE, MINE = "WaywardCave_1F", "IronIsland_B2F_Left"
local function free(tag) F.idle(4); return L.read(tag, B.unlocked) end
local function idle(name) F.idle(20); F.shot(name) end

local function mira()
  local function meet(tag, x, y, key)
    L.go(CAVE, x, y); idle(tag .. "-antes")
    for _ = 1, 12 do -- pasea una casilla a cada lado
      for _, k in ipairs({ "Up", "Down", "Left", "Right" }) do
        F.face(k); F.press("A", 2); F.idle(6)
        if not B.unlocked() then free(tag); if L.mark(HIDDEN) then return true end end -- también hay un objeto oculto
      end
    end
    return false
  end
  F.check("Maiza pide ayuda", meet("maiza", 73, 15) and L.mark(MET)); idle("maiza-fin")
  F.check("va detrás", L.var(0) ~= nil and not L.mark(ESCORTED))
  L.go("Route206", 40, 40); L.go(CAVE, 43, 50); L.walk("Down", "Down", "Down")
  F.check("si se sale por otro lado no está en la salida", B.unlocked() and not L.mark(ESCORTED)); idle("maiza-sola")
  F.check("vuelve a su sitio", not L.mark(HIDDEN) and meet("maiza-otra", 73, 15) and L.mark(HIDDEN))
  F.L("  se va a la salida andando")
  L.setvar(0x4000 + 13, 1) -- el salto de la prueba cambia de mapa
  L.go(CAVE, 43, 50); L.setvar(0x4000 + 13, 1); L.walk("Down", "Down", "Down")
  F.check("en la salida se despide", free("maiza-salida") and L.mark(ESCORTED)); idle("maiza-salida-fin")
  L.go(CAVE, 73, 15); F.check("y ya no vuelve", L.mark(HIDDEN)); idle("maiza-despues")
end

local function riley()
  L.go(MINE, 25, 39); F.check("sin la MO Fuerza no hay nadie", L.mark(GRUNTS) and L.mark(0x278))
  L.setMark(STRENGTH); L.go(MINE, 38, 5); idle("quinoa-antes")
  F.step("Up"); F.check("Quinoa vigila la escalera", free("quinoa") and L.mark(TEAM)); idle("quinoa-fin")
  L.go(MINE, 37, 4); F.face("Left"); F.press("A", 2); F.check("y cura", free("quinoa-cura"))
  for i, win in ipairs({ false, true }) do
    local tag = "jaulas" .. i
    L.go(MINE, 24 + i, 39); F.step("Down"); F.step("Down")
    F.check(tag .. ": se elige equipo", L.read(tag, function() return not F.ow() and not L.battle() end, "A", 6000))
    F.idle(60); L.pick(); L.fight(tag, win, 4)
    if win then
      F.check("Quinoa da el Huevo", free(tag .. "-fin") and L.mark(EGG) and L.mark(GRUNTS) and L.party() == 4)
    else
      F.check("al perder se despierta fuera", L.read(tag, function() return B.unlocked() and not L.at(MINE) end, "A", 6000))
    end
    idle(tag .. "-despues")
  end
  -- Con el equipo completo espera junto a la escalera
  L.go(MINE, 25, 39); F.step("Down"); F.step("Down"); F.check("ya no queda nadie", B.unlocked() and L.mark(GRUNTS) and L.mark(0x278))
  L.setMark(EGG, false); L.join(6, 5); L.join(6, 5); L.go(MINE, 37, 4)
  F.face("Left"); F.press("A", 2); F.check("sin sitio, espera", free("quinoa-lleno") and not L.mark(EGG) and L.party() == 6); idle("quinoa-lleno-fin")
end

F.run(function()
  if not L.start() then F.check("arranca", false); return F.finish() end
  if PART:find("1") then mira() end
  if PART:find("2") then riley() end
  F.finish()
end)
