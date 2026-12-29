-- Batallas por las instalaciones de Sinnoh: el aviso del Centro Pokémon, los cuatro lugares con Aqua, con Magma y
-- con los dos, en solitario, con un aliado y con el cónyuge, ganando y perdiendo, las tres curas, el paso de los
-- días y la revancha semanal con Israel. Los combates se dan por acabados.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohSites")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)
local PART = os.getenv("PW_PART") or "12345678"
if emu.framelimit then emu.framelimit(1100000) end

local DAY, OWNERS, ACTIVE, SIDES, PHASE, SCENE, PARTNER, HEALS, WEEK, CALL = 0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15
local BATTLE, DECIDED, OCCUPIED, LOST = 1, 2, 3, 0x10
local POKEBLOCKS, MATCH_CALL, WAREHOUSE = 0xB6C, 0x12F, 0x5f -- el almacén, tras la historia
local AQUA, MAGMA, BOTH = 1, 2, 3
local PLAYER = S.SaveBlock2
local ARI = { 0xBB, 0xE6, 0xDD, 0xFF }
-- Casilla de entrada, casillas desde las que se habla con los esbirros y con el jefe, y hacia dónde.
local SITES = {
  [0] = { map = "ValleyWindoworks_Indoor", door = { 10, 14 }, grunt = { 7, 12, "Left" }, boss = { 4, 13, "Left" } },
  { map = "EternaCity_GalacticBuilding_1F", door = { 7, 10 }, grunt = { 6, 7, "Up" }, boss = { 8, 4, "Up" } },
  { map = "VeilstoneCity_GalacticWarehouse", door = { 9, 10 }, grunt = { 8, 7, "Up" }, boss = { 9, 5, "Up" } },
  { map = "GalacticHQ_1F", door = { 30, 21 }, grunt = { 26, 20, "Up" }, boss = { 27, 17, "Up" } },
}
local function idle(name) F.idle(20); F.shot(name) end
local function setv(i, value) L.setvar(0xA180 + i, value) end
local function free(tag) F.idle(4); return L.read(tag, B.unlocked) end
local function money() return F.r32(F.sb1() + 0x490) ~ F.r32(F.sb2() + PLAYER.encryptionKey) end
local function blocks()
  local n = 0
  for i = 0, 39 do if F.r8(F.sb1() + POKEBLOCKS + 8 * i) ~= 0 then n = n + 1 end end
  return n
end
-- 1 Hoenn, 2 Kanto, 3 Johto, 4 Sinnoh.
local function marry(who)
  L.setvar(0x409B, who & 3); L.setvar(0x409D, who > 0 and 0x8000 or 0); L.setvar(0x40B8, who >> 2)
end
local function name(bytes, gender)
  for i, c in ipairs(bytes) do F.w8(F.sb2() + PLAYER.playerName + i - 1, c) end
  F.w8(F.sb2() + PLAYER.playerGender, gender)
end
local function addDays(n)
  local minutes = F.r8(F.sb2() + 0x10) + 30 * n
  F.w16(F.sb2() + 0x0E, F.r16(F.sb2() + 0x0E) + minutes // 60)
  F.w8(F.sb2() + 0x10, minutes % 60)
end
-- Deja preparado un combate en un lugar, con el día de hoy. El día dura media hora de juego: se vuelve a su
-- principio para que no acabe a mitad de un combate, que entonces lo deciden los aliados solos.
local function prepare(site, sides, phase, owners)
  F.w8(F.sb2() + 0x10, F.r8(F.sb2() + 0x10) // 30 * 30)
  setv(ACTIVE, site); setv(SIDES, sides); setv(PHASE, phase or BATTLE); setv(OWNERS, owners or 8)
  setv(SCENE, 0); setv(PARTNER, 0); setv(HEALS, 0)
end
local function enter(site, x, y)
  local s = SITES[site]
  return L.go(s.map, x or s.door[1], y or s.door[2])
end
-- Entra sin esperar a que acabe la escena, para contestar a lo que preguntan.
local function arrive(site)
  local s = SITES[site]
  L.script(0x39, L.MAPS[s.map].grp, L.MAPS[s.map].num, 255, s.door[1], 0, s.door[2], 0, 0x27, 2); F.idle(100)
end
-- Va por su pie hasta una casilla, en línea recta y dando un paso atrás si hace falta.
local function walkTo(x, y)
  for _ = 1, 40 do
    local px, py = F.pos()
    if px == x and py == y then return true end
    local key = py ~= y and (py < y and "Down" or "Up") or (px < x and "Right" or "Left")
    F.step(key); local nx, ny = F.pos()
    if nx == px and ny == py then F.step(px ~= x and (px < x and "Right" or "Left") or "Down") end
  end
  F.L(string.format("  se queda en %d,%d", F.pos())); return false
end
local function talk(place, dx)
  F.check("se llega a " .. place[1] .. "," .. place[2], walkTo(place[1] + (dx or 0), place[2]))
  F.face(place[3]); F.press("A", 2)
end
local function double(tag, win)
  F.check(tag .. ": se elige equipo", L.read(tag, function() return not F.ow() and not L.battle() end, "A", 6000))
  F.idle(60); L.pick()
  L.fight(tag, win, 4)
  for t = 0, 3 do -- levels of player, rival A, partner and rival B
    local l = {}
    for i = 0, 5 do l[#l + 1] = F.r8(S.gParties + 100 * (6 * t + i) + 0x54) end
    F.L("  " .. tag .. ": niveles " .. table.concat(l, " "))
  end
end

local function mission(tag, site, who, win, dx)
  local s = SITES[site]
  talk(s.grunt, dx)
  if who == 1 then L.fight(tag .. "-esbirro1", true); L.fight(tag .. "-esbirro2", true) else double(tag .. "-esbirros", true) end
  F.check(tag .. ": los esbirros se van", free(tag) and L.var(SCENE) == 2); idle(tag .. "-paso")
  local before, party, food = money(), L.party(), blocks()
  talk(s.boss, dx)
  if who == 1 then L.fight(tag .. "-jefe", win) else double(tag .. "-jefe", win) end
  if win == false then
    F.check(tag .. ": al perder se despierta fuera", L.read(tag, function() return B.unlocked() and not L.at(s.map) end, "A", 6000))
    F.check(tag .. ": y se puede volver a intentar", L.var(SCENE) == 2 + LOST and L.var(PHASE) == BATTLE,
      string.format("escena %d, fase %d, minuto %d", L.var(SCENE), L.var(PHASE), F.r8(F.sb2() + 0x10)))
    return
  end
  F.check(tag .. ": el lugar queda para los aliados", free(tag .. "-fin") and L.var(OWNERS) >> site & 1 == 0 and L.var(PHASE) ~= BATTLE)
  F.check(tag .. ": hay premio", money() >= before + 13000)
  F.L(string.format("  equipo %d y %d, pokécubos %d y %d", party, L.party(), food, blocks()))
  F.check(tag .. ": un huevo y su comida", (party == 6 or L.party() == party + 1) and blocks() == food + 3); idle(tag .. "-despues")
end

local function report()
  marry(0); L.setStory(39); L.go("JubilifeCity_PokemonCenter_1F", 4, 7); idle("centro-antes")
  F.check("antes del final no empieza nada", L.var(PHASE) == 0 and L.mark(0x3E7))
  L.setStory(40); L.go("JubilifeCity_PokemonCenter_1F", 4, 7); idle("centro")
  F.check("empieza la primera batalla", L.var(PHASE) == BATTLE and L.var(OWNERS) == 8 and L.var(SIDES) >= 1 and L.var(SIDES) <= 3 and L.var(ACTIVE) < 4)
  for i, c in ipairs({ { 0, AQUA, BATTLE, 8 }, { 3, MAGMA, BATTLE, 8 }, { 1, BOTH, BATTLE, 8 }, { 2, BOTH, BATTLE, 12 }, { 3, AQUA, DECIDED, 0 }, { 1, AQUA, OCCUPIED, 8 }, { 2, AQUA, OCCUPIED, 15 } }) do
    prepare(table.unpack(c)); F.face("Left"); F.press("A", 2)
    F.check("el aviso " .. i, free("aviso" .. i))
  end
  -- El tiempo pasa y nadie ayuda
  local day = L.var(DAY); prepare(0, AQUA); addDays(1); L.go("JubilifeCity_PokemonCenter_1F", 4, 7)
  F.check("al día siguiente está ocupado", L.var(PHASE) == OCCUPIED and L.var(DAY) == day + 1 and L.var(ACTIVE) == 0)
  addDays(1); L.go("JubilifeCity_PokemonCenter_1F", 4, 7)
  F.check("y al otro se lucha en otro lugar", L.var(PHASE) == BATTLE and L.var(DAY) == day + 2 and L.var(ACTIVE) ~= 0)
  addDays(41); L.go("JubilifeCity_PokemonCenter_1F", 4, 7)
  F.check("con muchos días de golpe también", L.var(PHASE) == OCCUPIED and L.var(DAY) == day + 43)
  F.L(string.format("  dueños %x, lugar %d", L.var(OWNERS), L.var(ACTIVE)))
end

local function alone()
  marry(0); L.setStory(40)
  for site, sides in pairs({ [0] = AQUA, MAGMA, BOTH, AQUA }) do
    prepare(site, sides); F.check("se entra en " .. SITES[site].map, enter(site))
    F.check("reciben al jugador " .. site, L.read("llegada" .. site, function() return B.unlocked() and L.var(PARTNER) > 0 end)); idle("llegada" .. site .. "-fin")
    setv(PARTNER, 1)
    mission("solo" .. site, site, 1, true)
    F.check("al volver hay calma " .. site, enter(site) and B.unlocked()); idle("calma" .. site)
    talk(SITES[site].grunt); F.check("los aliados hablan " .. site, free("calma" .. site))
    -- Un lugar en manos del Team Rocket en el que hoy no se lucha
    prepare((site + 1) % 4, AQUA, BATTLE, 15); enter(site); idle("ocupado" .. site)
    talk(SITES[site].grunt); F.check("el Team Rocket hace turno " .. site, free("ocupado" .. site) and L.var(SCENE) == 0)
  end
  -- La otra puerta de la sede, y perder
  prepare(3, MAGMA); enter(3, 9, 21); F.check("también por la otra puerta", L.read("puerta2", function() return B.unlocked() and L.var(PARTNER) > 0 end)); idle("puerta2-fin")
  setv(PARTNER, 1); mission("puerta2", 3, 1, false, -21)
  enter(3, 9, 21); F.check("al volver le reciben", L.read("vuelve", function() return B.unlocked() and L.var(SCENE) == 2 end)); idle("vuelve-fin")
end

local function together()
  marry(0); L.setStory(40)
  for i, c in ipairs({ { 0, MAGMA, true }, { 1, BOTH, true }, { 2, AQUA, false }, { 2, AQUA, true, OCCUPIED, 12 } }) do
    local site = c[1]
    prepare(site, c[2], c[4], c[5]); arrive(site)
    F.check("un aliado se ofrece " .. i, L.read("aliado" .. i, function() return B.unlocked() and L.var(PARTNER) == 2 end)); idle("aliado" .. i .. "-fin")
    mission("aliado" .. i, site, 2, c[3])
  end
end

local function spouse()
  L.setStory(40)
  for i, c in ipairs({ { 1, 1, BOTH }, { 2, 0, MAGMA }, { 4, 3, AQUA }, { 1, 2, AQUA, ARI } }) do
    local site = c[2]
    marry(c[1]); if c[4] then name(c[4], 1) end
    if i == 1 then
      prepare(site, c[3]); arrive(site)
      F.check("se puede decir que no a todos", L.read("rechaza", function() return B.unlocked() and L.var(PARTNER) == 1 end, "B")); idle("rechaza-fin")
      F.check("y el cónyuge se queda", not L.mark(0x3E6))
    end
    prepare(site, c[3]); arrive(site)
    F.check("llega el cónyuge " .. i, L.read("conyuge" .. i, function() return B.unlocked() and L.var(PARTNER) == 3 end)); idle("conyuge" .. i .. "-fin")
    local x, y = F.pos()
    -- Tres curas, y ninguna más
    for heal = 1, 4 do
      F.w16(S.gParties + 86, 1); F.press("A", 2)
      F.check("la cura " .. heal, free("cura" .. i .. heal) and L.var(HEALS) == math.min(heal, 3))
      F.check("el equipo está " .. (heal < 4 and "sano" or "igual"), (F.r16(S.gParties + 86) > 1) == (heal < 4))
      F.idle(30)
    end
    mission("conyuge" .. i, site, 3, true)
    F.shot("conyuge" .. i .. "-final")
  end
end

local function weekly()
  marry(0); L.setStory(39); L.go("FightArea", 23, 20); idle("israel-antes")
  F.check("antes del final no está", L.mark(0x3E9))
  L.setStory(40); setv(WEEK, 0)
  for week = 1, 3 do
    L.go("FightArea", 23, 20); idle("israel" .. week); L.setvar(0xA183, week - 1)
    F.face("Left"); F.press("A", 2); L.fight("israel" .. week, true)
    F.check("Israel queda para la otra semana", free("israel-fin" .. week) and L.var(WEEK) > 0)
    F.face("Left"); F.press("A", 2); F.check("no repite", free("israel-otra" .. week) and not L.battle())
    addDays(7)
  end
  L.walk("Down"); F.face("Left"); F.press("A", 2); F.check("habla Jericor", free("jericor"))
end

-- Aquiles y Magno llaman una vez por incursión y otra si se pierde o se aguanta sin el jugador.
-- Da vueltas hasta que suena el PokéNav, o no.
local function ring(tag, due)
  local rang = false
  for i = 1, 26 do
    F.step(i % 4 < 2 and "Left" or "Right")
    if not B.unlocked() then rang = true; break end
  end
  F.check(tag .. (due and ": llaman" or ": no llaman"), rang == due)
  if rang then F.check(tag .. ": y cuelgan", free(tag) and L.var(CALL) == L.var(DAY) + 1) end
end

local function calls()
  marry(0); L.setStory(40); F.setFlag(MATCH_CALL); L.go("JubilifeCity", 37, 26); F.idle(20)
  for i, c in ipairs({ { 0, AQUA, BATTLE, 0 }, { 1, MAGMA, BATTLE, 0 }, { 2, AQUA, BATTLE, 15 }, { 3, MAGMA, BATTLE, 15 },
                       { 0, AQUA, OCCUPIED, 0 }, { 1, MAGMA, OCCUPIED, 0 }, { 2, AQUA, OCCUPIED, 15 }, { 3, MAGMA, OCCUPIED, 15 } }) do
    prepare(table.unpack(c)); setv(CALL, 0); ring("llamada" .. i, true)
  end
  ring("otra vez", false)
  prepare(0, AQUA, DECIDED, 0); setv(CALL, 0); ring("con el lugar ganado", false)
end

-- Llaman en las cuatro regiones, también en edificios y cuevas, y no donde molestarían.
local function everywhere()
  marry(0); L.setStory(40); F.setFlag(MATCH_CALL)
  for i, c in ipairs({ { "villa-raiz", 0, 9, 10, 12, true }, { "centro-verde", 39, 4, 6, 6, true }, { "cueva-union", 82, 2, 30, 6, true },
                       { "cueva-granito", 24, 8, 27, 14, true }, { "cueva-extravio", 103, 22, 74, 15, true },
                       { "torre-batalla", 26, 5, 12, 8, false } }) do
    B.warp(c[2], c[3], c[4], c[5]); prepare(0, i % 2 == 0 and MAGMA or AQUA); setv(CALL, 0)
    F.check(c[1] .. ": se llega", F.grp() == c[2] and F.mapn() == c[3]); ring(c[1], c[6]); idle(c[1] .. "-fin")
  end
  -- Dentro del lugar disputado ni llaman ni pasa el día
  prepare(0, AQUA); arrive(0); setv(CALL, 0)
  F.check("se entra", L.read("dentro", function() return B.unlocked() and L.var(PARTNER) > 0 end))
  local day = L.var(DAY); setv(SCENE, 0); addDays(1); ring("dentro", false)
  F.check("y la batalla sigue abierta", L.var(DAY) == day and L.var(PHASE) == BATTLE)
  L.go("ValleyWindworks", 20, 30); F.check("al salir ya es otro día", L.var(DAY) == day + 1 and L.var(PHASE) == OCCUPIED)
end

-- Replay the very same unattended battle from flash. Only the virtual clock
-- changes between visits. Ownership, rewards and the next site come from the game.
local function replay()
  L.setStory(40)
  F.w8(F.sb2() + S.SaveBlock2.currentRegion, 4)
  F.w32(S.gCurrentRegion, 4)
  local function state()
    local t = {}
    for i = DAY, HEALS do t[#t+1] = L.var(i) end
    return table.concat(t, ",")
  end
  local function rewards()
    return table.concat({money(), L.party(), blocks()}, ",")
  end
  if not F.check("llegada al Centro", L.go("SandgemTown_PokemonCenter_1F", 7, 7)) then return end
  prepare(0, BOTH)
  local start, prizes, day = state(), rewards(), L.var(DAY)
  if not F.check("guardar la batalla abierta", B.saveContinue() and state() == start) then return end
  local function advance(n, map)
    addDays(n)
    return L.go(map, 7, 7) and L.at(map)
  end
  local function result()
    return advance(1, "JubilifeCity_PokemonCenter_1F") and L.var(PHASE) == OCCUPIED
      and L.var(DAY) == day + 1 and state()
  end
  local first = result()
  F.check("ocupación sin premio", first and rewards() == prizes)
  client.reboot_core()
  F.idle(245)
  if not F.check("se recupera la batalla anterior", F.boot(nil, true) and state() == start) then return end
  F.check("misma ocupación al repetir el día", first and result() == first)
  F.check("700 días sin premios ni bloqueo", advance(699, "SandgemTown_PokemonCenter_1F")
    and L.var(DAY) == day + 700 and L.var(PHASE) == BATTLE and rewards() == prizes)
  local last = state()
  F.check("el cambio de mapa no repite el día", advance(0, "JubilifeCity_PokemonCenter_1F")
    and state() == last and rewards() == prizes)
end

F.run(function()
  if not L.start() then return F.finish() end
  L.setMark(WAREHOUSE)
  local parts = { report, alone, together, spouse, weekly, calls, everywhere, replay }
  for n in PART:gmatch("%d") do parts[tonumber(n)]() end
  return F.finish()
end)
