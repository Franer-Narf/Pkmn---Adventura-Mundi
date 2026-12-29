-- Tercer acto de Sinnoh: la reunión en la biblioteca de Ciudad Canal, los tres lagos en cualquier orden, la llave,
-- la sede de Ciudad Rocavelo con Juan, Celia y Óscar, la antena y Ciudad Marina. Los pasos y las conversaciones se
-- hacen con los botones; los combates se dan por acabados.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohStory3")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)
local PART = os.getenv("PW_PART") or "12345678"
if emu.framelimit then emu.framelimit(1100000) end

local BADGE_6, CANAL, WAREHOUSE, BOMB = 0x4FD, 0x3c5, 0x5f, 0x6a
local VALOR, VERITY, ACUITY, KEY = 0x3c9, 0x3cb, 0x3ce, 0x3a8
local SPEECH, MASTER_BALL, LEFT = 0x3d3, 0x3d9, 0x350
local GIOVANNI, GOLDENROD = 0xEF7, 0xA083
local function pos() return select(2, F.pos()) end
local function free(tag, mark) return L.read(tag, function() return (not mark or L.mark(mark)) and B.unlocked() end) end
local function lost(tag, map) return L.read(tag, function() return B.unlocked() and not L.at(map) end, "A", 4000) end

-- La biblioteca de Ciudad Canal
local function library()
  L.setStory(28); L.setMark(CANAL); L.setMark(BADGE_6)
  local LIB = "CanalaveCity_Library_F3"
  for i, mark in ipairs({ WAREHOUSE, BOMB }) do
    F.check("se llega a la biblioteca " .. i, L.go(LIB, 9, 2)); F.idle(30); F.shot("biblioteca-israel")
    F.check("faltan pistas y no hay reunión " .. i, L.story() == 28 and B.unlocked())
    L.talk("Down"); F.idle(20); L.read("pista", B.unlocked)
    L.setMark(mark)
  end
  L.setMark(BADGE_6, false)
  L.go(LIB, 3, 2); F.idle(30); F.shot("biblioteca-sin-medalla")
  F.check("sin la sexta medalla esperan", L.story() == 28 and B.unlocked())
  L.setMark(BADGE_6)
  L.go(LIB, 1, 2)
  F.check("Serbal reparte los lagos", L.free("reunion", 31)); F.idle(20); F.shot("biblioteca-despues")
  L.go("CanalaveCity", 15, 25); F.idle(20); F.shot("canal-lagos")
end

local function valor()
  for _, win in ipairs({ false, true }) do
    F.check("se llega al Lago Valor", L.go("LakeValor", 29, 6)); F.idle(20); F.shot("valor")
    L.walk("Down"); L.talk("Left")
    L.fight("juan-lago", win)
    if not win then F.check("perder no libera el lago", lost("perder-valor", "LakeValor") and not L.mark(VALOR)) end
  end
  F.check("el Lago Valor queda libre", free("valor", VALOR)); F.idle(20); F.shot("valor-despues")
end
local function verity()
  F.check("se llega al Lago Veraz", L.go("LakeVerity", 45, 30)); F.idle(20); F.shot("veraz")
  L.walk("Up"); F.step("Up")
  L.fight("sara-lago", true)
  F.check("el Lago Veraz queda libre", free("veraz", VERITY)); F.idle(20); F.shot("veraz-despues")
end
local function acuity()
  F.check("se llega al Lago Agudeza", L.go("LakeAcuity", 6, 48))
  F.check("Israel se levanta", free("agudeza", ACUITY)); F.idle(20); F.shot("agudeza-despues")
end
local function lakes(...)
  for _, mark in ipairs({ VALOR, VERITY, ACUITY, KEY }) do L.setMark(mark, false) end
  L.setStory(31)
  for _, lake in ipairs({ ... }) do lake() end
  F.check("los tres lagos quedan libres", L.mark(VALOR) and L.mark(VERITY) and L.mark(ACUITY) and L.story() == 31)
end

-- La llave y la puerta de la sede
local function key()
  L.setMark(ACUITY, false) -- por si antes han ido los lagos
  L.setStory(31); L.setMark(VALOR); L.setMark(VERITY)
  L.go("VeilstoneCity", 47, 22); F.idle(20); F.step("Up"); F.idle(20)
  F.check("con dos lagos no hay llave", B.unlocked() and not L.mark(KEY))
  L.setMark(ACUITY)
  F.check("se llega a Ciudad Rocavelo", L.go("VeilstoneCity", 47, 22)); F.idle(20); F.shot("llave")
  F.step("Up")
  F.check("María pierde la llave", free("llave", KEY)); F.idle(20); F.shot("llave-despues")
  L.go("VeilstoneCity", 44, 16); F.idle(20); F.step("Up"); F.idle(20)
  F.check("la puerta del este solo sale", L.read("puerta-este", function() return B.unlocked() and L.at("VeilstoneCity", 44, 16) end), pos())
  L.go("VeilstoneCity", 41, 17); L.walk("Up"); F.idle(20); F.shot("puertas"); F.step("Up"); F.step("Up")
  F.check("la llave abre la sede", B.await(function() return L.at("GalacticHQ_1F") end, nil, 400)); F.idle(40); F.shot("sede-1")
end

-- La planta y el discurso
local function speech()
  L.setStory(31); L.setMark(KEY)
  for i = 0, 3 do
    L.setMark(SPEECH, false)
    F.setFlag(GIOVANNI, i % 2 == 1); L.setvar(GOLDENROD, i >= 2 and 10 or 0)
    if i == 0 then
      F.check("se llega a la planta", L.go("GalacticHQ_1F", 21, 16)); F.idle(20); F.shot("planta")
      F.step("Up")
      F.check("la planta habla", free("planta")); F.idle(20)
    end
    F.check("se llega a la sala " .. i, L.go("GalacticHQ_Hall", 24, 13)); F.idle(4)
    F.check("Óscar habla " .. i, free("discurso" .. i, SPEECH)); F.idle(20)
  end
  F.shot("sala-vacia")
  F.setFlag(GIOVANNI, false); L.setvar(GOLDENROD, 0)
end

local function bosses()
  L.setStory(31); L.setMark(SPEECH)
  F.check("se llega a Juan", L.go("GalacticHQ_2F", 52, 5)); F.idle(20); F.shot("juan-sede")
  L.walk("Up"); L.talk("Up"); L.fight("juan-sede", true)
  F.check("Juan se aparta", free("juan-fin")); F.idle(20); L.walk("Up"); F.step("Up")
  F.check("se sube a la tercera planta", B.await(function() return L.at("GalacticHQ_3F") end, nil, 400)); F.idle(40)
  F.check("se llega a Celia", L.go("GalacticHQ_3F", 11, 13)); F.idle(20); F.shot("celia-sede")
  L.walk("Up"); L.talk("Up"); L.fight("celia-sede", true)
  F.check("Celia se aparta", free("celia-fin")); F.idle(20); L.walk("Up"); F.step("Up")
  F.check("se sube a la última planta", B.await(function() return L.at("GalacticHQ_4F") end, nil, 400)); F.idle(40); F.shot("despacho-llegada")
end

local function oscar()
  L.setStory(31)
  for i, win in ipairs({ false, true }) do
    F.setFlag(GIOVANNI, i == 2); L.setvar(GOLDENROD, i == 2 and 10 or 0)
    F.check("se llega al despacho " .. i, L.go("GalacticHQ_4F", 9, 11)); F.idle(20); F.shot("despacho")
    F.step("Up")
    local ticks = 0
    F.check("Óscar ofrece una silla " .. i, L.read("oscar" .. i, function() -- la segunda vez se elige callar
      ticks = ticks + 1
      if i == 2 and ticks % 25 == 0 then F.press("Down", 2) end
      return L.battle()
    end))
    L.fight("oscar" .. i, win)
    if not win then F.check("perder no avanza " .. i, lost("perder-oscar", "GalacticHQ_4F") and L.story() == 31) end
  end
  F.check("Óscar se va y deja la Master Ball", free("oscar-fin", MASTER_BALL) and L.story() == 32); F.idle(20); F.shot("despacho-vacio")
  L.setMark(MASTER_BALL, false)
  L.go("GalacticHQ_4F", 8, 8); L.talk("Up"); F.idle(20)
  F.check("si no cabía, espera en la mesa", free("mesa", MASTER_BALL))
  F.check("se llega a la antena", L.go("GalacticHQ_ControlRoom", 9, 12))
  F.check("Manu y María abren las jaulas", L.free("antena", 33) and L.mark(LEFT)); F.idle(20); F.shot("antena-despues")
end

-- Después: la sede sin jefes, la puerta del este, la Ruta 222 y Ciudad Marina
local function after()
  L.setStory(33); L.setMark(LEFT); L.setMark(KEY)
  L.go("VeilstoneCity", 44, 17); F.idle(20); F.shot("rocavelo-despues"); L.walk("Up"); F.step("Up"); F.step("Up")
  F.check("la puerta del este se abre", B.await(function() return L.at("GalacticHQ_1F") end, nil, 400)); F.idle(40); F.shot("sede-despues")
  L.go("GalacticHQ_1F", 21, 16); F.idle(20); F.step("Up"); F.idle(20)
  F.check("la planta ya no está", B.unlocked()); F.shot("planta-despues")
  L.setMark(0x86)
  F.check("se llega a Ciudad Marina", L.go("SunyshoreCity_Gym", 5, 5)); F.idle(20)
  L.walk("Up", "Up"); L.talk("Up")
  L.fight("lectro", true); L.read("lectro-fin", B.unlocked)
end

F.run(function()
  if not L.start() then return F.finish() end
  if PART:find("1") then library() end
  if PART:find("2") then lakes(valor, acuity, verity) end
  if PART:find("3") then lakes(verity, valor, acuity) end
  if PART:find("4") then key() end
  if PART:find("5") then speech() end
  if PART:find("6") then bosses() end
  if PART:find("7") then oscar() end
  if PART:find("8") then after() end
  return F.finish()
end)
