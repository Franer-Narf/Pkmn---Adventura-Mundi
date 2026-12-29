-- Segundo acto de Sinnoh: Israel, el Valle Eólico con Aquiles, el Bosque Vetusto con Malta, el edificio de Ciudad
-- Vetusta con Magno, Óscar en el Monte Corona, el almacén de Rocavelo, el Gran Pantano, Cintia, Caelestis y Ciudad
-- Canal. Los pasos y las conversaciones se hacen con los botones; los combates se dan por acabados.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohStory2")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)
local PART = os.getenv("PW_PART") or "12345678"
local PARTNER = tonumber(os.getenv("PW_PARTNER") or "0")
if emu.framelimit then emu.framelimit(1100000) end

local WORKS_KEY, BARRY_203 = 0x3BB, 0x3BC
local CYRUS, BARRY_HEARTHOME, GYM_SCENE, GUARDS, WAREHOUSE = 0x24c, 0x3c2, 0x5e, 0x3c4, 0x5f
local BOMB, POTION, SURF, BARRY_CANAL = 0x6a, 0x1b5, 0x367, 0x3c5
local BADGE_4, BADGE_5, PSYDUCK = 0x4FB, 0x4FC, 0xdc

-- Ruta 203 y Ciudad Pirita
local function barry()
  L.setStory(17); L.setvar(0xA183, PARTNER)
  F.check("se llega a la Ruta 203", L.go("Route203", 1, 20))
  F.step("Right")
  L.fight("israel-203", false)
  F.check("perder no avanza", L.read("perder", function() return B.unlocked() and not L.at("Route203") end, "A", 4000) and not L.mark(BARRY_203))
  F.idle(60); L.go("Route203", 1, 20); F.step("Right")
  L.fight("israel-203", true)
  F.check("Israel sigue su camino", L.read("israel-se-va", function() return L.mark(BARRY_203) and B.unlocked() end) and L.at("Route203", 2, 20))
  F.idle(30); F.shot("ruta203-despues")
  F.check("se llega al Gimnasio de Pirita", L.go("OreburghCity", 30, 26))
  L.walk("Up", "Up", "Up")
  F.check("Israel tapa la puerta", L.at("OreburghCity", 30, 24), select(2, F.pos()))
  L.talk("Up")
  F.idle(20)
  L.read("pirita", B.unlocked)
  L.setStory(18); L.go("OreburghCity", 30, 26); L.walk("Up", "Up")
  F.step("Up")
  F.check("con Roco de vuelta la puerta queda libre", L.at("OreburghCity", 30, 23), select(2, F.pos())); F.shot("pirita-libre")
end

-- Pueblo Aromaflor, el prado y la central
local function windworks()
  L.setStory(20)
  F.check("se llega a Pueblo Aromaflor", L.go("FloaromaTown", 30, 22))
  F.idle(20); F.shot("aromaflor")
  F.step("Right")
  F.check("la niña pide ayuda", L.free("nina", 21))
  F.idle(20); F.shot("aromaflor-despues")
  F.check("el puente sigue cortado", L.go("Route205_South", 15, 68) and (F.step("Up") or true) and (F.step("Up") or true) and L.at("Route205_South", 15, 67), select(2, F.pos()))
  F.shot("puente")
  F.check("se llega al valle", L.go("ValleyWindworks", 19, 81))
  L.walk("Right", "Right"); L.talk("Up")
  L.fight("puerta", true)
  F.check("el de la puerta se encierra", L.read("puerta-huye", B.unlocked)); F.idle(20)
  F.step("Up"); F.idle(30)
  F.check("sin la llave no se entra", L.read("cerrada", function() return B.unlocked() and L.at("ValleyWindworks", 21, 81) end), select(2, F.pos()))
  F.check("se llega al prado", L.go("FloaromaMeadow", 26, 43))
  F.step("Right"); L.talk("Right")
  L.fight("manu", true); L.fight("maria", true)
  F.check("dejan la llave y el apicultor da miel", L.read("apicultor", function() return L.mark(WORKS_KEY) and B.unlocked() end))
  F.idle(20); F.shot("prado-despues")
  for _, win in ipairs({ false, true }) do
    L.go("ValleyWindworks", 20, 81); F.idle(20); F.shot("aquiles-espera")
    F.step("Right"); F.step("Up")
    F.check("Aquiles entra con el jugador", L.read("aquiles", function() return L.at("ValleyWindoworks_Indoor") end))
    B.await(F.ow, nil, 600); F.idle(60)
    F.check("se elige equipo", L.read("dentro", function() return not F.ow() and not L.battle() end, "A", 4000))
    F.idle(60); L.pick()
    L.fight("doble", win, 4)
    if not win then F.check("perder saca de la central", L.read("perder2", function() return B.unlocked() and not L.at("ValleyWindoworks_Indoor") end, "A", 4000)) end
  end
  F.check("Aquiles se queda en la puerta", L.read("aquiles-puerta", B.unlocked)); F.idle(20); F.shot("central-puerta")
  F.check("se llega a Sara", L.go("ValleyWindoworks_Indoor", 11, 7)); F.idle(20); F.shot("sara-sala")
  F.step("Up"); L.talk("Up")
  L.fight("sara", true)
  F.check("el padre vuelve con su hija", L.free("padre", 22))
  F.idle(30); F.shot("central-libre")
  F.check("el puente queda libre", L.go("Route205_South", 15, 68) and (L.walk("Up", "Up") or true) and L.at("Route205_South", 15, 66), select(2, F.pos()))
end

-- Bosque Vetusto
local function forest()
  L.setStory(22)
  F.check("se entra en el bosque", L.go("Route205_South", 14, 14) and (L.walk("Up", "Up", "Up") or true) and B.await(function() return L.at("EternaForest") end, nil, 400))
  F.idle(60)
  if L.story() == 22 then F.step("Up") end
  F.check("Malta acompaña al jugador", L.free("malta", 23)); F.idle(20); F.shot("malta-se-adelanta")
  L.go("EternaForest", 59, 50); F.idle(20); F.step("Right"); L.talk("Right"); F.idle(20)
  F.check("Malta cura a mitad de camino", L.read("malta-cura", B.unlocked))
  L.go("EternaForest", 66, 27); F.idle(20); F.shot("malta-salida"); L.walk("Right", "Right", "Right")
  F.check("Malta se despide a la salida", L.free("malta-adios", 26)); F.idle(20); F.shot("bosque-despues")
end

-- Ciudad Vetusta
local function building()
  L.setStory(27)
  F.check("se llega al edificio", L.go("EternaCity", 18, 7)); F.idle(20); F.shot("magno")
  L.walk("Left", "Left")
  F.check("Magno enseña la puerta", L.read("magno", B.unlocked) and L.at("EternaCity", 16, 7))
  F.step("Up")
  F.check("se entra en el edificio", B.await(function() return L.at("EternaCity_GalacticBuilding_1F") end, nil, 400)); F.idle(40); F.shot("edificio-1")
  F.check("la tienda está cerrada", L.go("EternaCity_CycleShop", 4, 6)); F.idle(20); F.shot("tienda-cerrada")
  F.check("se llega arriba", L.go("EternaCity_GalacticBuilding_4F", 9, 5)); F.idle(20); F.shot("celia-sala")
  L.walk("Left", "Left"); L.talk("Up")
  L.fight("celia", true)
  F.check("Magno abre las jaulas", L.free("jaulas", 28)); F.idle(30); F.shot("edificio-despues")
  F.check("el dueño vuelve a la tienda", L.go("EternaCity_CycleShop", 4, 6)); L.walk("Up"); L.talk("Up"); F.idle(20)
  F.check("da las gracias", L.read("tienda", B.unlocked))
  L.go("EternaCity_GalacticBuilding_1F", 7, 8); F.idle(20); F.shot("edificio-vacio")
  L.go("EternaCity", 14, 43); L.walk("Down"); L.talk("Down"); F.idle(20)
  L.read("huevo", B.unlocked); F.shot("huevo-despues")
end

-- Monte Corona y Ciudad Corazón
local function coronet()
  L.setStory(28); L.setvar(0xA183, PARTNER)
  for i = 1, 2 do
    L.setMark(CYRUS, false)
    F.check("se llega al Monte Corona", L.go("MtCoronet_1F_South", 17, 23)); F.idle(20); F.shot("oscar")
    F.step("Right")
    local ticks = 0
    F.check("Óscar habla y se marcha " .. i, L.read("oscar" .. i, function() -- la segunda vez se elige callar
      ticks = ticks + 1
      if i == 2 and ticks % 25 == 0 then F.press("Down", 2) end
      return L.mark(CYRUS) and B.unlocked()
    end) and L.at("MtCoronet_1F_South", 18, 18))
    F.idle(20); F.shot("oscar-despues")
  end
  F.check("se llega a Ciudad Corazón", L.go("HearthomeCity", 51, 45)); F.idle(20); F.shot("israel-corazon")
  F.step("Right")
  L.fight("corazon", true)
  F.check("Israel se despide en Corazón", L.read("corazon-fin", function() return L.mark(BARRY_HEARTHOME) and B.unlocked() end))
  F.idle(20); F.shot("corazon-despues")
end

-- Ciudad Rocavelo y el almacén
local function warehouse()
  L.setStory(28)
  F.check("se llega al almacén sin la medalla", L.go("VeilstoneCity", 25, 21)); F.idle(20); F.shot("guardias")
  L.walk("Up", "Up"); F.step("Up")
  F.check("los guardias cierran el paso", L.at("VeilstoneCity", 25, 19), select(2, F.pos()))
  L.talk("Up"); F.idle(20); L.read("guardias", B.unlocked)
  L.setMark(BADGE_4)
  F.check("se entra en el Gimnasio", L.go("VeilstoneCity", 8, 38)); F.idle(20); F.shot("gimnasio-fuera")
  L.walk("Up"); F.step("Up")
  F.check("dentro del Gimnasio", B.await(function() return L.at("VeilstoneCity_Gym") end, nil, 400)); F.idle(40)
  F.step("Down")
  F.check("León espera a la salida", B.await(function() return L.at("VeilstoneCity") end, nil, 400) and L.read("leon", function() return L.mark(GYM_SCENE) and B.unlocked() end))
  F.idle(20); F.shot("leon-despues")
  for _, option in ipairs({ 0, 1 }) do
    L.setMark(GUARDS, false)
    L.go("VeilstoneCity", 25, 22); F.idle(20); F.shot("maleta")
    F.step("Up"); F.face("Left"); F.press("A", 2)
    local ticks = 0
    local function choosing() -- la segunda vez se baja hasta Maya
      ticks = ticks + 1
      if option == 1 and ticks % 25 == 0 then F.press("Down", 2) end
      return not F.ow() and not L.battle()
    end
    F.check("se elige equipo", L.read("maleta", choosing, "A", 5000))
    F.idle(60); L.pick()
    L.fight("almacen", option == 1, 4)
    if option == 0 then F.check("perder saca de Rocavelo", L.read("perder3", function() return B.unlocked() end, "A", 4000) and not L.mark(GUARDS)) end
  end
  F.check("se entra en el almacén", L.read("dentro", function() return L.at("VeilstoneCity_GalacticWarehouse") end)); F.idle(60); F.shot("almacen-dentro")
  L.fight("juan", true)
  F.check("Diego da el disco", L.read("diego", function() return L.mark(WAREHOUSE) and B.unlocked() end))
  F.idle(20); F.shot("almacen-vacio")
  L.go("VeilstoneCity", 25, 21); F.idle(20); F.shot("rocavelo-despues")
end

-- Ciudad Pradera, la Orilla Valor y la Ruta 210
local function marsh()
  L.setStory(28)
  L.go("PastoriaCity", 31, 11); F.idle(20); F.shot("pradera-antes")
  L.setMark(BADGE_5)
  F.check("se llega a Ciudad Pradera", L.go("PastoriaCity", 31, 12)); F.idle(20); F.shot("pradera")
  F.step("Right")
  F.check("Israel sale tras el esbirro", L.read("pradera", function() return L.mark(BOMB) and B.unlocked() end))
  F.idle(20); F.shot("pradera-despues")
  L.talk("Up"); F.idle(20); L.read("mananti", B.unlocked)
  F.check("se llega a la Orilla Valor", L.go("ValorLakefront", 41, 57)); F.idle(20); F.shot("orilla")
  L.walk("Up"); L.talk("Right")
  L.fight("orilla", true)
  F.check("Israel llega tarde", L.read("wooper", B.unlocked)); F.idle(20); F.shot("orilla-despues")
  L.go("ValorLakefront", 41, 52); F.idle(20); F.shot("cintia"); F.step("Up")
  F.check("Cintia da la poción", L.read("cintia", function() return L.mark(POTION) and B.unlocked() end)); F.idle(20); F.shot("cintia-despues")
  L.go("Route210_South", 25, 38); F.idle(20); F.shot("psyduck"); L.walk("Down"); L.talk("Down"); F.idle(20)
  F.check("los Psyduck dejan el paso", L.read("psyduck", function() return L.mark(PSYDUCK) and B.unlocked() end)); F.idle(20); F.shot("psyduck-despues")
end

-- Pueblo Caelestis y Ciudad Canal
local function canal()
  L.setStory(28); L.setvar(0xA183, PARTNER)
  F.check("se llega a Caelestis", L.go("CelesticTown", 18, 21)); F.idle(20); F.shot("caelestis")
  F.step("Up")
  L.fight("caelestis", true)
  F.check("la anciana da el disco", L.read("anciana", B.unlocked)); F.idle(20); F.shot("caelestis-despues")
  F.check("se llega a las ruinas", L.go("CelesticTown_Ruins", 10, 4)); L.talk("Up"); F.idle(20)
  F.check("la anciana da Surf", L.read("ruinas", function() return L.mark(SURF) and B.unlocked() end))
  F.check("se llega a Ciudad Canal", L.go("CanalaveCity", 15, 25)); F.idle(20); F.shot("canal")
  F.step("Left")
  L.fight("canal", true)
  F.check("Israel va a la biblioteca", L.read("canal-fin", function() return L.mark(BARRY_CANAL) and B.unlocked() end)); F.idle(20); F.shot("canal-despues")
end

F.run(function()
  if not L.start() then return F.finish() end
  if PART:find("1") then barry() end
  if PART:find("2") then windworks() end
  if PART:find("3") then forest() end
  if PART:find("4") then building() end
  if PART:find("5") then coronet() end
  if PART:find("6") then warehouse() end
  if PART:find("7") then marsh() end
  if PART:find("8") then canal() end
  return F.finish()
end)
