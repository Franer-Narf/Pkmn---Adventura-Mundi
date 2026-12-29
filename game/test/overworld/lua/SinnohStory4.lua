-- Cuarto acto de Sinnoh: Israel ante la Calle Victoria, Sémola, Cintia y el Hall de la Fama, la fiesta de Puerto
-- Gresca y la Montaña Dura, con cónyuge y sin él. Los pasos y las conversaciones se hacen con los botones; los
-- combates se dan por acabados.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohStory4")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)
local PART = os.getenv("PW_PART") or "1234567"
if emu.framelimit then emu.framelimit(1100000) end

local BADGE_8, CHAMPION = 0x4FF, 0x4F7
local BARRY, MET, HEALED, ESCORTED = 0x3da, 0x2d2, 0x3db, 0x2d1
local HEATRAN, ELITE = 0x2ef, { 0x37b, 0x37c, 0x37d, 0x37e }
local ARI, PLAYER = { 0xBB, 0xE6, 0xDD, 0xFF }, S.SaveBlock2
local function idle(name) F.idle(20); F.shot(name) end
local function free(tag, mark) return L.read(tag, function() return (not mark or L.mark(mark)) and B.unlocked() end) end
local function lost(tag, map) return L.read(tag, function() return B.unlocked() and not L.at(map) end, "A", 6000) end

-- Con quién está casada la persona que juega: 0 nadie, 1 Hoenn, 2 Kanto, 3 Johto, 4 Sinnoh.
local function marry(who)
  L.setvar(0x409B, who & 3); L.setvar(0x409D, who > 0 and 0x8000 or 0); L.setvar(0x40B8, who >> 2)
end
-- El equipo se elige y empieza un combate de cuatro.
local function double(tag, win)
  F.check(tag .. ": se elige equipo", L.read(tag, function() return not F.ow() and not L.battle() end, "A", 6000))
  F.idle(60); L.pick()
  L.fight(tag, win, 4)
end

local function barry()
  L.setStory(33); L.setMark(BARRY, false); L.setMark(BADGE_8, false)
  L.go("PokmonLeague", 22, 61); idle("liga-sin-medalla"); L.walk("Up"); F.step("Up"); F.idle(20)
  F.check("sin la octava medalla no está Israel", B.unlocked() and not L.mark(BARRY))
  L.setMark(BADGE_8)
  for starter = 0, 2 do
    L.setvar(0xA183, starter); L.setMark(BARRY, false)
    -- Andando desde el Centro, o desde el agua por delante de él y por delante del cartel
    F.check("se llega a la Liga " .. starter, L.go("PokmonLeague", starter == 0 and 18 or 20 + starter, starter == 0 and 60 or 61)); idle("liga-israel")
    if starter == 0 then L.walk("Right"); F.step("Right") else F.step("Up"); F.idle(40) end
    if starter == 2 then F.step("Left") end
    L.fight("israel-liga" .. starter, true)
    F.check("Israel se despide " .. starter, free("israel-fin" .. starter, BARRY)); idle("israel-despues")
  end
end

local function marley()
  local ROAD = "SinnohVictoryRoad_1F"
  L.setStory(33); L.setMark(BARRY)
  for _, m in ipairs({ MET, HEALED, ESCORTED }) do L.setMark(m, false) end
  F.check("se entra en la Calle Victoria", L.go(ROAD, 14, 76)); idle("semola")
  L.walk("Up"); F.step("Up")
  F.check("Sémola se presenta", free("semola", MET)); idle("semola-despues")
  L.go(ROAD, 40, 52); F.idle(20); L.walk("Up"); idle("semola-pasillo"); F.step("Up")
  F.check("Sémola cura al equipo", free("semola-cura", HEALED)); idle("semola-cura-despues")
  F.check("y espera a la salida", L.go(ROAD, 35, 5)); idle("semola-salida"); L.walk("Left"); F.step("Left")
  F.check("Sémola se despide", free("semola-adios", ESCORTED)); idle("semola-adios-despues")
end

local function champion()
  local gender, name = PLAYER.playerGender, PLAYER.playerName
  local base = os.tmpname()
  client.savestate(base)
  for round = 1, 3 do -- Abedul, el alcalde del bosque para Ari y la revancha
    client.loadstate(base); F.idle(30)
    L.setStory(round == 3 and 40 or 33); L.setMark(CHAMPION, round == 3)
    for _, m in ipairs(ELITE) do L.setMark(m) end
    L.setvar(0xA188, 4)
    if round == 2 then
      for i, c in ipairs(ARI) do F.w8(F.sb2() + name + i - 1, c) end
      F.w8(F.sb2() + gender, 1)
    end
    F.check("se llega ante Cintia " .. round, L.go("PokemonLeague_ChampionRoom", 6, 11)); F.shot("cintia")
    if round == 1 then
      L.fight("cintia-perder", false)
      F.check("perder vuelve a cerrar la Liga", lost("perder-liga", "PokemonLeague_ChampionRoom") and L.var(8) == 0 and not L.mark(ELITE[1]))
      for _, m in ipairs(ELITE) do L.setMark(m) end
      L.setvar(0xA188, 4); L.go("PokemonLeague_ChampionRoom", 6, 11)
    end
    L.fight("cintia" .. round, true)
    F.check("se pasa al Hall de la Fama " .. round, L.read("cintia-fin" .. round, function() return L.at("PokemonLeague_HallOfFameRoom") end))
    F.check("queda en el registro " .. round, L.read("hall" .. round, function() return L.mark(CHAMPION) and L.var(8) == 0 end, "A", 12000))
    F.check("la fiesta espera " .. round, L.story() == (round == 3 and 40 or 34) and L.var(8) == 0 and not L.mark(ELITE[4]))
  end
  client.loadstate(base); F.idle(30); os.remove(base)
end

local function party()
  for i = 0, 1 do
    L.setStory(34); L.setMark(CHAMPION)
    F.w8(F.sb2() + PLAYER.playerGender, i)
    F.check("se llega a Puerto Gresca " .. i, L.go("FightArea", 30 + 4 * i, 30))
    F.check("la fiesta se acaba " .. i, L.free("fiesta" .. i, 35)); idle("fiesta-despues")
    L.go("FightArea", 51, 14); idle("puerto-vecinos")
  end
end

-- La montaña entera con quien toque
local function mountain(who, first)
  local tag = "monte" .. who
  marry(who)
  L.setStory(35); L.setMark(HEATRAN, false)
  F.check(tag .. ": se llega", L.go("StarkMountain", 16, 10)); idle(tag .. "-llegada")
  L.walk("Up", "Up"); F.step("Left")
  F.check(tag .. ": se organizan", L.free(tag .. "-entrada", 36)); idle(tag .. "-vacia")
  F.check(tag .. ": se entra", L.go("StarkMountain_Room1", 17, 31))
  if first then
    double(tag .. "-guardias-perder", false)
    F.check(tag .. ": perder no avanza", lost("perder-guardias", "StarkMountain_Room1") and L.story() == 36)
    L.go("StarkMountain_Room1", 17, 31)
  end
  double(tag .. "-guardias", true)
  F.check(tag .. ": Aquiles se queda", L.free(tag .. "-aquiles", 37)); idle(tag .. "-aquiles-despues")
  F.check(tag .. ": se llega a los calentadores", L.go("StarkMountain_Room2_West", 42, 73)); idle(tag .. "-calentadores")
  L.walk("Up"); F.step("Up")
  double(tag .. "-cientificos", true)
  F.check(tag .. ": Magno apaga la máquina", L.free(tag .. "-magno", 38)); idle(tag .. "-magno-despues")
  F.check(tag .. ": se llega a la última sala", L.go("StarkMountain_Room3", 6, 12))
  if first then
    double(tag .. "-juan-perder", false)
    F.check(tag .. ": perder con Juan no avanza", lost("perder-juan", "StarkMountain_Room3") and L.story() == 38)
    L.go("StarkMountain_Room3", 6, 12)
  end
  double(tag .. "-juan", true)
  F.check(tag .. ": todos miran el mar", L.free(tag .. "-final", 40) and L.at("StarkMountain")); idle(tag .. "-fin")
end

local function after()
  marry(0); L.setStory(40); L.setMark(HEATRAN, false)
  L.go("StarkMountain_Room1", 17, 28); idle("sala1-despues")
  L.go("StarkMountain_Room2_West", 42, 70); idle("sala2-despues")
  L.go("StarkMountain_Room3", 6, 8); idle("sala3-despues")
  F.check("la montaña queda tranquila", B.unlocked() and L.story() == 40)
end

F.run(function()
  if not L.start() then return F.finish() end
  if PART:find("1") then barry() end
  if PART:find("2") then marley() end
  if PART:find("3") then champion() end
  if PART:find("4") then party() end
  if PART:find("5") then mountain(0, true) end
  if PART:find("6") then mountain(1) end
  if PART:find("7") then mountain(4); after() end
  return F.finish()
end)
