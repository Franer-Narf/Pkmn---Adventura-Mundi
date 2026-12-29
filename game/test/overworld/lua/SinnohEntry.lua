-- La entrada a Sinnoh: Israel en la Torre Batalla y fuera de ella, el ferry del Frente de Batalla, la misión de
-- Jericor, la visita de Serbal y los barcos de Sinnoh. Se preparan las marcas, el equipo y la Pokédex. Lo demás
-- se hace con los botones.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohEntry")
local B = require("bank_pc_lib")(F, S)

local HOENN_CHAMPION, TOWER_FOUGHT, HOST_MET = 0xA4A, 0x6780 + 0x3AC, 0x6780 + 0x3AF
local ACCESS = 0xA18A
local FRONTIER, TOWER_ROOM, EAST, WEST = 26, 8, 14, 4
local BARRY_GFX = 624
local SINNOH = 4
local MAPS = {}
for _, m in ipairs(require("sinnoh_recorrido").maps) do MAPS[m.name] = m end

local function at(group, map, x, y)
  local px, py = F.pos()
  return F.grp() == group and F.mapn() == map and (not x or px == x and py == y)
end
local function inSinnoh(name, x, y) return at(MAPS[name].grp, MAPS[name].num, x, y) end
-- struct SinnohSave: balance, 64 variables y las marcas
local SAVE = 14752
local function mark(id) return F.r8(F.sb1() + SAVE + 132 + (id - 0x6780) // 8) >> id % 8 & 1 == 1 end
local function hostMet() return mark(HOST_MET) end
local function script(...) F.runBytes({ ... }); F.idle(6) end
local function setvar(id, value) script(0x16, id & 255, id >> 8, value & 255, value >> 8, 2) end
local function access() return F.r16(F.sb1() + SAVE + 4 + 2 * 0xA) end
local function join(species, level)
  local f = S.ScrCmd_createmon | 1
  script(0x23, f & 255, f >> 8 & 255, f >> 16 & 255, f >> 24, 0, 6, species & 255, species >> 8, level, 0, 0, 0, 0, 0, 2)
end
local function listOpen() return F.taskLive(S.Task_HandleScrollingMultichoiceInput) end
local function region() return F.r8(F.sb2() + S.SaveBlock2.currentRegion) end
local function talkTo(dir)
  F.face(dir); F.press("A", 2); F.idle(20)
end
-- Pasa los mensajes con A y guarda una captura de cada página.
local function read(name, done, budget)
  local page = 0
  for i = 1, budget or 12000 do
    if done() then return true end
    if i % 50 == 40 then
      page = page + 1
      if page % 3 == 0 and page <= 60 then F.shot(name .. "-" .. page) end
      F.press("A", 2)
    else F.idle(1) end
  end
  F.L(string.format("  %s: acceso %d, sinnoh %s, sin bloqueo %s", name, access(), tostring(F.ow()), tostring(B.unlocked())))
  return done()
end
local function choose(row)
  if not B.await(listOpen, "A", 900) then return false end
  F.idle(20)
  for _ = 1, row do B.tap("Down", 10) end
  F.shot("lista"); F.press("A", 2)
  return true
end

local function tower()
  -- Séptimo combate individual a nivel 50, con un solo Pokémon elegido tres veces como en FrontierMidSave.
  script(0x2A, TOWER_FOUGHT & 255, TOWER_FOUGHT >> 8, 2); setvar(ACCESS, 0)
  F.w8(F.sb2() + 0xCA9, F.r8(F.sb2() + 0xCA9) & 0xF8)
  for i = 0, 2 do F.w16(F.sb2() + 0xCAA + 2 * i, i + 1) end
  F.w16(F.sb2() + 0xCB2, 6)
  setvar(0x40CE, 0); setvar(0x40CF, 0)
  F.check("se entra en la sala de la Torre Batalla", B.warp(FRONTIER, TOWER_ROOM, 4, 8) or at(FRONTIER, TOWER_ROOM))
  local gfx
  local ok = B.await(function() gfx = F.r16(F.sb1() + S.SaveBlock1.vars + 0x10 * 2); return F.ow() and gfx == BARRY_GFX end, "A", 2400)
  F.check("el séptimo rival es Israel", ok, tostring(gfx))
  read("torre", function() return not F.ow() end, 900)
  F.check("empieza el combate", B.await(function() return not F.ow() end, "A", 900))
  F.idle(500); F.shot("combate-1"); B.await(function() return false end, "A", 200); F.shot("combate-2")
  -- Gane o pierda el jugador, la historia sigue.
  F.w8(S.gBattleOutcome, 2)
  F.check("también cuenta si gana Israel", read("torre-perdida", function() return F.ow() and mark(TOWER_FOUGHT) end, 6000))
  F.check("y se vuelve a la recepción", read("recepcion", function() return B.unlocked() and not at(FRONTIER, TOWER_ROOM) end, 6000))
end

local function invitation()
  script(0x29, TOWER_FOUGHT & 255, TOWER_FOUGHT >> 8, 2); setvar(ACCESS, 0)
  F.check("se sale de la Torre Batalla", B.warp(FRONTIER, EAST, 16, 15) or at(FRONTIER, EAST, 16, 15))
  F.check("Israel se acerca y se le cae la tarjeta", read("israel", function() return B.unlocked() and access() == 1 end))
  F.shot("israel-se-va")
  F.check("se queda la zona como estaba", at(FRONTIER, EAST) and (F.step("Left") or F.step("Right")))
end

local function ferry()
  F.check("se llega al muelle del Frente de Batalla", B.warp(FRONTIER, WEST, 19, 67))
  talkTo("Down")
  F.check("el ferry ofrece la Zona de Combate", choose(2))
  F.check("el barco llega a la Zona de Combate", B.await(function() return inSinnoh("FightArea") end, "A", 1800))
  F.check("la región pasa a ser Sinnoh", region() == SINNOH, region())
  F.check("Jericor e Israel reciben la tarjeta", read("jericor", function() return B.unlocked() and F.ow() and inSinnoh("FightArea", 19, 18) and hostMet() end))
end

local function mission()
  F.check("se entra otra vez sin repetir la bienvenida", B.warp(MAPS.FightArea.grp, MAPS.FightArea.num, 22, 18) and B.unlocked())
  talkTo("Right")
  F.check("Jericor dice cuántas especies van", read("cuenta", B.unlocked) and access() == 1)
  for i = 0, 61 do F.w8(F.sb1() + S.SaveBlock1.dexCaught + i, 255) end
  talkTo("Right")
  F.check("Serbal abre el resto de Sinnoh", read("serbal", function() return B.unlocked() and access() == 2 end))
  F.idle(60); F.shot("isla-despues")
end

local function ports()
  local function board(name, x, y, dir)
    F.check("se llega a " .. name, inSinnoh(name) and at(MAPS[name].grp, MAPS[name].num, x, y) or B.warp(MAPS[name].grp, MAPS[name].num, x, y))
    talkTo(dir)
  end
  board("FightArea", 15, 18, "Down")
  F.check("hay barco a Pueblo Arena", choose(0) and B.await(function() return inSinnoh("Route219", 20, 10) and B.unlocked() end, "A", 1800))
  F.idle(30); F.shot("playa")
  F.check("se anda por la playa", F.step("Right"))
  board("Route219", 20, 10, "Left")
  F.check("y vuelta a la Zona de Combate", choose(0) and B.await(function() return inSinnoh("FightArea", 19, 18) and B.unlocked() end, "A", 1800))
  board("CanalaveCity", 15, 47, "Up")
  F.check("el marinero de Ciudad Canal lleva a otro puerto", choose(1) and choose(0)
    and B.await(function() return inSinnoh("FightArea", 19, 18) and B.unlocked() end, "A", 1800))
  board("SnowpointCity", 4, 57, "Down")
  F.check("de Ciudad Puntaneva a Ciudad Canal", choose(2) and B.await(function() return inSinnoh("CanalaveCity", 14, 46) and B.unlocked() end, "A", 1800))
  board("FightArea", 15, 18, "Down")
  F.check("y desde la isla se vuelve a Hoenn", choose(3) and B.await(function() return at(FRONTIER, WEST, 19, 67) and B.unlocked() end, "A", 1800))
  F.idle(30); F.shot("vuelta")
end

F.run(function()
  if not F.boot(100) then return F.finish() end
  F.noWildPokemon()
  F.setFlag(HOENN_CHAMPION); F.grantInternational()
  join(6, 50); join(9, 50); join(3, 50)
  invitation(); ferry(); mission(); ports(); tower()
  return F.finish()
end)
