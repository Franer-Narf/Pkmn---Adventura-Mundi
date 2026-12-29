-- La campaña de Sinnoh en una sola partida, de la Torre Batalla a la Montaña Dura. No toca las marcas de la
-- historia ni salta de sitio: todo se consigue andando, hablando y ganando. Solo se prepara cómo llega el jugador
-- desde Hoenn (Campeón, equipo y seis victorias seguidas en la Torre) y las especies que pide Jericor. Los
-- combates se dan por ganados. Entre capítulos se guarda, se apaga y se continúa.
-- Tarda unos diez minutos: se lanza con --timeout 1800 y --env PW_MAX_FRAMES=9000000.
-- PW_FROM y PW_TO eligen capítulos, y PW_STATE la carpeta donde se deja el punto de partida de cada uno.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohCampaign")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)
local V = require("sinnoh_viaje")(F, S, B, L)
local STATES = os.getenv("PW_STATE")
if emu.framelimit then emu.framelimit(6000000) end

local FRONTIER = 26
local BADGE = 0x4F8 - 1
local function badge(i) return L.mark(BADGE + i) end
local function idle(name) F.idle(20); F.shot(name) end
-- Un paso de la historia: se hace algo y se mira qué ha cambiado.
local function step(name, done, test)
  local ok = done and (test == nil or test() and true)
  F.check(name, ok, string.format("historia %d, en %s", L.story(), V.place()))
  if not ok then F.shot("fallo"); error("campaña", 0) end
  idle(name:gsub("[^%w]+", "-"))
end
local function story(value) return function() return L.story() == value end end
local function marked(...) local t = { ... }; return function() for _, m in ipairs(t) do if not L.mark(m) then return false end end return true end end

-- Desde una casilla concreta y mirando hacia donde toca
local function speak(name, x, y, dir, on)
  if not V.go(name, x, y) then return false end
  F.idle(10); F.face(dir); F.press("A", 2); F.idle(15)
  return V.attend(name, nil, on)
end

local chapters = {}
local function chapter(name, fn) chapters[#chapters + 1] = { name = name, fn = fn } end

chapter("la invitación", function()
  local TOWER_FOUGHT, TOWER_ROOM, BARRY_GFX = 0x3AC, 8, 624
  F.w8(F.sb2() + 0xCA9, F.r8(F.sb2() + 0xCA9) & 0xF8)
  for i = 0, 2 do F.w16(F.sb2() + 0xCAA + 2 * i, i + 1) end
  F.w16(F.sb2() + 0xCB2, 6)
  L.setvar(0x40CE, 0); L.setvar(0x40CF, 0)
  B.warp(FRONTIER, TOWER_ROOM, 4, 8)
  step("séptimo combate de la Torre", B.await(L.battle, "A", 4000), function() return F.r16(F.sb1() + S.SaveBlock1.vars + 0x20) == BARRY_GFX end)
  F.idle(500); F.w8(S.gBattleOutcome, 1)
  step("vuelta a la recepción", V.attend("torre", 20000), marked(TOWER_FOUGHT))
end)

chapter("Puerto Gresca", function()
  step("salida de la Torre, con Israel", V.go("BattleFrontier_OutsideEast", 16, 16), function() return V.attend("israel") and L.var(0xA) == 1 end)
  step("el ferry del Frente", V.go("BattleFrontier_OutsideWest", 19, 67))
  L.talk("Down")
  local function list() return F.taskLive(S.Task_HandleScrollingMultichoiceInput) end
  step("se elige la Zona de Combate", B.await(list, "A", 900))
  F.idle(20); B.tap("Down", 10); B.tap("Down", 10); F.press("A", 2)
  step("Jericor e Israel en el muelle", B.await(function() return L.at("FightArea") end, "A", 1800) and V.attend("jericor"), marked(0x3AF))
  -- Las especies que pide Jericor
  for i = 0, 61 do F.w8(F.sb1() + S.SaveBlock1.dexCaught + i, 255) end
  step("Serbal abre el resto de Sinnoh", V.talk("FightArea", 23, 18), function() return L.var(0xA) == 2 end)
end)

chapter("Pueblo Arena", function()
  step("el barco a Pueblo Arena", V.go("FightArea", 15, 18))
  L.talk("Down"); F.idle(20)
  step("se llega a la playa", V.attend("barco"), function() return L.at("Route219") end)
  step("el laboratorio", V.go("SandgemTown_Lab", 7, 8), story(11))
  local before = L.party()
  F.check("se llega a la mesa", V.go("SandgemTown_Lab", 9, 5)); L.talk("Up")
  L.read("elige", function() return L.party() > before end)
  L.read("mote", function() return L.story() == 12 and B.unlocked() end, "B")
  step("el inicial", L.party() == before + 1, story(12))
end)

chapter("Ciudad Jubileo", function()
  step("los cuadernos", V.go("JubilifeCity", 50, 53), story(16))
  step("Israel se despide", V.go("JubilifeCity", 64, 20), story(17))
end)

chapter("Roco", function()
  step("Israel en la Ruta 203", V.go("Route203", 2, 20), marked(0x3BC))
  step("Roco en la mina", V.talk("OreburghMine_B2F", 18, 25), story(18))
  step("la medalla de Roco", V.talk("OreburghCity_Gym", 6, 5), function() return badge(1) and L.story() == 20 end)
end)

chapter("la central del Valle Eólico", function()
  step("la niña de Pueblo Aromaflor", V.go("FloaromaTown", 31, 22), story(21))
  step("el recluta de la puerta", speak("ValleyWindworks", 21, 82, "Up"))
  step("Manu y María en el prado", speak("FloaromaMeadow", 27, 43, "Right"), marked(0x3BB))
  step("con Aquiles en la central", V.go("ValleyWindoworks_Indoor", 11, 7))
  step("Sara", speak("ValleyWindoworks_Indoor", 11, 6, "Up"), story(22))
end)

chapter("Ciudad Vetusta", function()
  step("Malta en el Bosque Vetusto", V.go("EternaForest", 59, 50), story(23))
  step("la salida del bosque", V.go("EternaForest", 69, 27), story(26))
  step("la medalla de Gardenia", V.talk("EternaCity_Gym", 6, 4), function() return badge(2) and L.story() == 27 end)
  step("Magno y la puerta de servicio", V.go("EternaCity", 16, 7))
  step("Celia", speak("EternaCity_GalacticBuilding_4F", 7, 5, "Up"), story(28))
  step("el dueño de la tienda de bicis", speak("EternaCity_CycleShop", 4, 5, "Up"))
end)

chapter("Ciudad Corazón", function()
  -- El carril bici no deja pasar a pie: con la bici del dueño, y se baja al otro lado.
  step("el control del carril bici, en bici", V.go("EternaCity", 15, 47) and V.ride(true) and V.keys("DD") and V.ride(false))
  step("Óscar en la Montaña Corona", V.go("MtCoronet_1F_South", 18, 23), marked(0x24C))
  step("Israel en Ciudad Corazón", V.go("HearthomeCity", 52, 45), marked(0x3C2))
  step("la medalla de Corazón", V.talk("HearthomeCity_Gym", 14, 11), function() return badge(3) end)
end)

chapter("Ciudad Rocavelo", function()
  step("la medalla de Rocavelo", V.talk("VeilstoneCity_Gym", 4, 3), function() return badge(4) end)
  step("León a la salida", V.go("VeilstoneCity", 8, 37), marked(0x5E))
  step("los guardias del almacén", speak("VeilstoneCity", 25, 21, "Left"), marked(0x3C4))
  step("Diego en el almacén", marked(0x5F)() or V.go("VeilstoneCity_GalacticWarehouse", 9, 8), marked(0x5F))
end)

chapter("Ciudad Pradera", function()
  step("la medalla de Pradera", V.talk("PastoriaCity_Gym", 8, 6), function() return badge(5) end)
  step("Israel sale tras el recluta", V.go("PastoriaCity", 32, 12), marked(0x6A))
  step("el recluta del hotel", speak("ValorLakefront", 41, 56, "Right"))
  step("Cintia y la poción", V.go("ValorLakefront", 41, 51), marked(0x1B5))
  step("los Psyduck", speak("Route210_South", 25, 39, "Down"), marked(0xDC))
end)

chapter("Caelestis y Canal", function()
  step("el recluta de Caelestis", V.go("CelesticTown", 18, 20))
  step("las ruinas", speak("CelesticTown_Ruins", 10, 4, "Up"), marked(0x367))
  step("Israel en Ciudad Canal", V.go("CanalaveCity", 14, 25), marked(0x3C5))
  step("la medalla de Canal", V.talk("CanalaveCity_Gym", 2, 2), function() return badge(6) end)
  step("la biblioteca", V.go("CanalaveCity_Library_F3", 5, 2), story(31))
end)

chapter("los lagos", function()
  step("Celia en el Lago Valor", speak("LakeValor", 29, 7, "Left"), marked(0x3C9))
  step("Sara en el Lago Veraz", V.go("LakeVerity", 45, 28), marked(0x3CB))
  step("Israel en el Lago Agudeza", V.go("LakeAcuity", 6, 48), marked(0x3CE))
  -- Cada losa de hielo se pisa una sola vez, y la escalera sale al pisarlas todas
  step("el gimnasio de Puntaneva", V.go("SnowpointCity_Gym_1F", 8, 20))
  for i, floor in ipairs({ "ULURRUL", "UUULLLUURRDRRDRRUULLL", "UUULLULDLLUUURDRRURDRDRDRUURDRDRUUULLLLL", "UUU" }) do
    F.check("la escalera de hielo " .. i, V.keys(floor))
    F.idle(120); V.attend("hielo")
  end
  step("la medalla de Puntaneva", V.talk("SnowpointCity_Gym_1F", 8, 2), function() return badge(7) end)
end)

chapter("la sede del Team Rocket", function()
  step("María pierde la llave", V.go("VeilstoneCity", 47, 21), marked(0x3A8))
  step("la planta de la entrada", V.go("GalacticHQ_1F", 21, 15))
  step("el discurso de Óscar", V.go("GalacticHQ_Hall", 24, 13), marked(0x3D3))
  step("Juan", speak("GalacticHQ_2F", 52, 4, "Up"))
  step("Celia, otra vez", speak("GalacticHQ_3F", 11, 12, "Up"))
  step("Óscar en su despacho", V.go("GalacticHQ_4F", 9, 10), story(32))
  step("la antena", V.go("GalacticHQ_ControlRoom", 9, 12), function() return L.story() == 33 and L.mark(0x350) end)
end)

chapter("Ciudad Marina", function()
  step("Lectro en el faro", V.talk("SunyshoreCity_VistaLighthouse", 7, 2))
  -- Los interruptores del gimnasio abren unas barreras y cierran otras: se pisa el que se alcance, y antes el
  -- que menos veces se haya pisado.
  local GYM, open, last = "SunyshoreCity_Gym", false, nil
  local switches = { { 0, 15, 0 }, { 4, 12, 0 }, { 3, 9, 0 }, { 8, 9, 0 } }
  for i, w in ipairs(switches) do V.avoid[i] = { GYM, w[1], w[2] } end
  step("se entra en el gimnasio", V.go(GYM, 4, 19))
  for _ = 1, 14 do
    if V.can(GYM, 5, 2, true) and V.go(GYM, 5, 2, true) then open = true; break end
    local best
    for _, w in ipairs(switches) do
      if w ~= last and (not best or w[3] < best[3]) and V.can(GYM, w[1], w[2]) then best = w end
    end
    if not best then break end
    best[3] = best[3] + 1; last = best
    if not V.go(GYM, best[1], best[2]) then break end
    F.L(string.format("  interruptor %d,%d", best[1], best[2])); F.idle(60)
  end
  step("la medalla de Ciudad Marina", open and V.talk("SunyshoreCity_Gym", 5, 2), function() return badge(8) end)
  V.avoid = {}
end)

chapter("la Calle Victoria y la Liga", function()
  -- Al bajar del agua no salta la escena: salta al dar el primer paso por tierra
  step("Israel ante la Liga", V.go("PokmonLeague", 21, 60) and V.go("PokmonLeague", 20, 60), marked(0x3DA))
  step("Sémola", V.go("SinnohVictoryRoad_1F", 14, 74), marked(0x2D2))
  step("Sémola cura al equipo", V.go("SinnohVictoryRoad_1F", 40, 50), marked(0x3DB))
  step("Sémola se despide", V.go("SinnohVictoryRoad_1F", 33, 5), marked(0x2D1))
  step("los guardias de la puerta", speak("PokemonLeague_NorthPokemonCenter_1F", 9, 3, "Up"))
  for _, room in ipairs({ "Aaron", "Bertha", "Flint", "Lucian" }) do
    step("Alto Mando: " .. room, V.talk("PokemonLeague_" .. room .. "Room", 6, 5))
  end
  step("la última puerta", V.go("PokemonLeague_LucianRoom", 6, 3))
  F.step("Up")
  step("Cintia", B.await(L.battle, "A", 6000))
  F.idle(420); F.shot("cintia"); F.w8(S.gBattleOutcome, 1)
  step("el Hall de la Fama", B.await(function() return L.at("PokemonLeague_HallOfFameRoom") end, "A", 9000))
  -- El juego guarda solo, pone los créditos y vuelve al título
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  step("Campeón de Sinnoh", B.await(function() return L.mark(0x4F7) and F.r16(S.gSaveAttemptStatus) == 1 end, "A", 20000), story(34))
  F.idle(130); client.reboot_core(); F.idle(245)
  step("se continúa después de los créditos", F.boot(nil, true) and B.await(B.unlocked, nil, 900), story(34))
end)

chapter("la Montaña Dura", function()
  step("el barco y la fiesta de Puerto Gresca", V.talk("Route219", 19, 10), function() return L.at("FightArea") and L.story() == 35 end)
  -- A la montaña se sube por los puentes estrechos de la Ruta 227, que son para la bici
  step("los puentes de la Ruta 227, en bici", V.go("Route227", 21, 37) and V.ride(true) and V.go("StarkMountain", 16, 9))
  step("la entrada de la Montaña Dura", V.ride(false) and V.go("StarkMountain", 15, 8), story(36))
  step("los guardias, con Aquiles", V.go("StarkMountain_Room1", 17, 27), story(37))
  step("la primera roca de la montaña", V.go("StarkMountain_Room1", 25, 14) and V.push("L", 3))
  step("la segunda roca de la montaña", V.go("StarkMountain_Room1", 14, 10) and V.push("R", 2))
  step("Magno y la máquina", V.go("StarkMountain_Room2_West", 42, 71), story(38))
  V.go("StarkMountain_Room3", 6, 12) -- la escena final termina fuera de la montaña
  step("Juan, al final", V.attend("final"), story(40))
end)

F.run(function()
  local from, to = tonumber(os.getenv("PW_FROM") or "1"), tonumber(os.getenv("PW_TO") or "99")
  local function state(i) return STATES and string.format("%s/%02d.ss", STATES, i) end
  if not F.boot(100) then return F.finish() end
  F.noWildPokemon()
  if from == 1 then
    F.setFlag(0xA4A); F.grantInternational() -- Campeón de Hoenn
    for _, species in ipairs({ 6, 9, 3 }) do L.join(species, 60) end
    L.setvar(0x40D0, 1) -- ya conoce el Frente de Batalla
  else client.loadstate(state(from)); F.idle(30) end
  for i = from, math.min(to, #chapters) do
    F.L(string.format("== %d %s", i, chapters[i].name))
    local ok, why = pcall(chapters[i].fn)
    if not ok then F.check("se para en el capítulo " .. i, false, tostring(why)); break end
    if not F.check("guardar, apagar y continuar tras " .. chapters[i].name, B.saveContinue() and B.await(B.unlocked, nil, 900)) then break end
    if STATES then client.savestate(state(i + 1)) end
  end
  F.L(string.format("pasos %d, combates %d, caminos %d, casillas ocupadas %d", V.steps, V.battles, V.asks, V.learned))
  return F.finish()
end)
