-- Anda por todos los mapas de Sinnoh que ya han llegado, casilla a casilla, por el camino que calcula
-- tools/sinnoh/recorrido.py. Entra y sale por cada puerta y cada borde. Después entra por las demás
-- puertas con un salto de guion, y termina con un entrenador de la Ruta 202 que ve al jugador.
-- Con las siete zonas: --timeout 1400 --env PW_MAX_FRAMES=1500000
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "SinnohWalk")
local T = require("sinnoh_recorrido")
local KEYS = { U = "Up", D = "Down", L = "Left", R = "Right" }
local TRAINER_BASE = 1806
-- struct SinnohSave (include/global.h; los STATIC_ASSERT de src/load_save.c fijan su sitio)
local SINNOH, TRAINER_FLAGS, OBSTACLE_BITS, END = 14752, 292, 372, 412

local function at(m) return F.grp() == m.grp and F.mapn() == m.num end
local function settle(test, frames)
  local f = 0
  while f < frames do
    if F.ow() and test() then return true end
    F.idle(1); f = f + 1
  end
  return false
end
local function warpTo(m, warp, x, y)
  F.runBytes({ 0x39, m.grp, m.num, warp, x & 255, x >> 8, y & 255, y >> 8, 0x27, 0x02 })
  local f = 0
  while F.ow() and f < 200 do F.idle(1); f = f + 1 end
  return settle(function() return at(m) end, 600) and (F.idle(40) or true)
end
local function isAt(p)
  local x, y = F.pos()
  return at(T.maps[p[2]]) and x == p[3] and y == p[4]
end

-- Una puerta puede saltar al pisarla o al empujar hacia ella.
local function door(p)
  local m = T.maps[p[2]]
  if p[1] == "W" and settle(function() return at(m) end, 300) then F.idle(60); return true end
  if settle(function() return isAt(p) end, 40) then return true end
  for _, key in ipairs({ KEYS[p[1]:sub(2)] or "Down", "Down", "Up", "Left", "Right" }) do
    local x0, y0 = F.pos()
    local g, n = F.grp(), F.mapn()
    for _ = 1, 24 do joypad.set({ [key] = true }); emu.frameadvance() end
    -- El cambio de mapa tarda en empezar: si se empuja ya hacia otro lado, se vuelve a salir.
    for _ = 1, 60 do
      local x, y = F.pos()
      if x ~= x0 or y ~= y0 or not F.ow() or F.grp() ~= g or F.mapn() ~= n then break end
      F.idle(1)
    end
    local x, y = F.pos()
    -- El jugador pisa la puerta y, tras la animación, cambia el mapa.
    if x ~= x0 or y ~= y0 or not F.ow() or F.grp() ~= g or F.mapn() ~= n then
      local moved = settle(function()
        local a, b = F.pos()
        return at(m) and (F.grp() ~= g or F.mapn() ~= n or (a - p[3]) ^ 2 + (b - p[4]) ^ 2 <= 4)
      end, 400)
      F.idle(60)
      return moved
    end
  end
  return false
end

-- Al llegar por una puerta o una escalera el juego da un paso más. En vez de volver a pisarla, se va
-- a la casilla siguiente. Devuelve si va bien y si esa casilla ya está hecha.
local function follow(p, nxt)
  if isAt(p) or not nxt then return true, false end
  if isAt(nxt) then return true, true end
  if not at(T.maps[p[2]]) then return false, false end
  -- Si lo siguiente es un salto, basta con haber entrado. En la Liga una escena mete al jugador en la sala.
  -- La de Cintia acaba en combate: es de SinnohStory4, y aquí se sale de ella.
  if nxt[1] == "J" then settle(function() return F.r8(S.sLockFieldControls) == 0 end, 600); return true, false end
  if #nxt[1] == 1 and nxt[2] == p[2] then return F.leg(nxt[3], nxt[4]), true end
  -- Es entrar y salir: se vuelve a pisar la puerta.
  local g, n = F.grp(), F.mapn()
  local x, y = F.pos()
  for _ = 1, 3 do
    F.step(x < p[3] and "Right" or x > p[3] and "Left" or y < p[4] and "Down" or "Up")
    if settle(function() return at(T.maps[nxt[2]]) end, 200) then F.idle(60); return true, true end
    x, y = F.pos()
    if isAt(p) then return true, false end
  end
  return false, false
end

-- Quien pasea y quiere venir hacia aquí no puede, ni con el acompañante detrás: se desanda un trozo, se
-- le deja sitio un momento y se vuelve.
local BACK = { U = "Down", D = "Up", L = "Right", R = "Left" }
local function giveWay(i, far)
  local from = i - 1
  while from > 1 and i - from < far and BACK[T.steps[from][1]] and T.steps[from - 1][2] == T.steps[i][2] do from = from - 1 end
  for j = i - 1, from + 1, -1 do
    for _ = 1, 10 do
      F.step(BACK[T.steps[j][1]])
      if settle(function() return isAt(T.steps[j - 1]) end, 30) then break end
    end
  end
  F.idle(100 + 17 * far) -- Cada vez distinto, para no volver siempre en el mismo punto de su paseo
  for j = from + 1, i - 1 do
    for _ = 1, 10 do
      F.step(KEYS[T.steps[j][1]])
      if settle(function() return isAt(T.steps[j]) end, 30) then break end
      F.idle(30)
    end
  end
end

F.run(function()
  if not F.boot(100) then return F.finish() end
  F.noWildPokemon()
  -- createmon: jugador, primer hueco libre, Bidoof, nivel 20
  local f = S.ScrCmd_createmon | 1
  F.runBytes({ 0x23, f & 255, f >> 8 & 255, f >> 16 & 255, f >> 24, 0, 6, 399 & 255, 399 >> 8, 20, 0, 0, 0, 0, 0, 0x02 })
  F.idle(10)
  -- Todos los entrenadores vencidos, y los árboles de Corte y las rocas quitados: así se puede pasar.
  for at = TRAINER_FLAGS, END - 1 do F.w8(F.sb1() + SINNOH + at, 255) end
  -- VAR_SINNOH_STORY 40: pasadas todas las escenas de la historia, que cierran el paso hasta entonces. Las que
  -- no dependen de ese valor llevan su marca: Israel, Óscar, el almacén, el pantano, Cintia,
  -- los tres lagos, la llave, el discurso, la antena, y otra vez Israel y Sémola en la Liga.
  F.runBytes({ 0x16, 0x80, 0xA1, 40, 0, 0x02 }); F.idle(5)
  -- La batalla de hoy por las instalaciones, ganada y en el Valle Eólico: la de la sede levanta a sus reclutas.
  F.runBytes({ 0x16, 0x90, 0xA1, 2, 0, 0x02 }); F.idle(5)
  for _, i in ipairs({ 0x3BC, 0x24C, 0x3C2, 0x5E, 0x3C4, 0x5F, 0x6A, 0x1B5, 0x3C5, 0x3C9, 0x3CB, 0x3CE, 0x3A8, 0x3D3, 0x350, 0x3DA, 0x2D2, 0x3DB, 0x2D1 }) do
    F.runBytes({ 0x29, 0x6780 + i & 255, 0x6780 + i >> 8, 0x02 }); F.idle(5)
  end
  for _, flag in ipairs(T.gone) do F.runBytes({ 0x29, flag & 255, flag >> 8, 0x02 }); F.idle(5) end
  -- Las ocho medallas, para los guardias de la Liga
  for id = 0x6780 + 0x4F8, 0x6780 + 0x4FF do F.runBytes({ 0x29, id & 255, id >> 8, 0x02 }); F.idle(5) end
  -- PW_WALK_PART=2/4 hace el segundo cuarto, para pasar los cuatro a la vez. Sin la variable se hace todo
  -- seguido.
  local part, parts = (os.getenv("PW_WALK_PART") or "1/1"):match("(%d+)/(%d+)")
  part, parts = tonumber(part), tonumber(parts)
  local function cut(k)
    if k == 0 then return 1 elseif k == parts then return #T.steps + 1 end
    -- En mitad de un trozo que se anda sin cambiar de mapa
    local best = math.floor(#T.steps * k / parts)
    for i = best, #T.steps - 3 do
      local plain = true
      for j = i - 3, i + 3 do plain = plain and #T.steps[j][1] == 1 and T.steps[j][1] ~= "J" and T.steps[j][2] == T.steps[i][2] end
      if plain then best = i; break end
    end
    return best
  end
  local from, to = cut(part - 1), cut(part) - 1
  F.L(string.format("pasos %d a %d de %d", from, to, #T.steps))

  local start = from == 1 and { "J", T.start[1], T.start[2], T.start[3] } or T.steps[from - 1]
  local first = T.maps[start[2]]
  F.check("se llega al primer mapa", warpTo(first, 255, start[3], start[4]))
  F.shot(first.name)

  local seen, walked, skip = { [start[2]] = true }, 0, false
  local function arrive(p)
    if seen[p[2]] or not at(T.maps[p[2]]) then return end
    seen[p[2]] = true
    F.idle(20)
    F.shot(T.maps[p[2]].name)
    F.check((p[1] == "J" and "de un salto a " or "a pie hasta ") .. T.maps[p[2]].name, true)
  end
  for i = from, to do
    local p, ok = T.steps[i], nil
    if skip or isAt(p) then
      ok = true -- La puerta ya nos ha dejado en la casilla siguiente
      skip = false
    elseif p[1] == "J" then
      -- Hasta aquí no se llega andando: hace falta Surf, la bici, un barco o una escena.
      ok = warpTo(T.maps[p[2]], 255, p[3], p[4])
        and (settle(function() return isAt(p) end, 60) or select(1, follow(p, T.steps[i + 1])))
    elseif p[1]:sub(1, 1) == "W" then
      ok = door(p)
      -- Al entrar en algunos sitios alguien se acerca a hablar: se le escucha y se vuelve a la puerta.
      for _ = 1, 3 do
        if ok or F.r8(S.sLockFieldControls) == 0 then break end
        F.shot("escena")
        for _ = 1, 200 do
          if F.r8(S.sLockFieldControls) == 0 then break end
          F.press("A", 2); F.idle(20)
        end
        F.idle(40)
        local x, y = F.pos()
        local before = T.steps[i - 1]
        ok = isAt(p) or ((x == before[3] and y == before[4] or F.leg(before[3], before[4])) and door(p))
      end
      F.idle(20)
      arrive(p)
      if ok then ok, skip = follow(p, T.steps[i + 1]) end
    else
      for try = 1, 25 do
        local x0, y0 = F.pos()
        F.step(KEYS[p[1]])
        ok = settle(function() return isAt(p) end, 30)
        -- En el hielo se resbala: se espera mientras siga moviéndose.
        while not ok do
          local x, y = F.pos()
          if x == x0 and y == y0 then break end
          x0, y0 = x, y
          ok = settle(function() return isAt(p) end, 30)
        end
        if ok then break end
        if not F.ow() or not at(T.maps[T.steps[math.max(i - 1, 1)][2]]) then ok = settle(function() return isAt(p) end, 300); break end
        -- Alguien está en medio, o ha empezado una escena
        local f = 0
        repeat F.press("A", 2); F.idle(20); f = f + 1 until F.r8(S.sLockFieldControls) == 0 or f > 200
        F.idle(20)
        if try % 5 == 0 then giveWay(i, 2 + try) end
      end
    end
    if not ok then
      local x, y = F.pos()
      F.shot("atascado")
      F.check("el camino sigue", false, string.format("paso %d (%s) hacia %s %d,%d; está en %d.%d %d,%d", i, p[1],
        T.maps[p[2]].name, p[3], p[4], F.grp(), F.mapn(), x, y))
      return F.finish()
    end
    walked = walked + 1
    arrive(p)
  end
  F.check("todo el camino andado", walked == to - from + 1, walked .. " pasos")

  local bad = {}
  for i, m in ipairs(T.maps) do
    for w = 0, i % parts == part - 1 and m.warps - 1 or -1 do
      if not warpTo(m, w, 255, 255) then bad[#bad + 1] = m.name .. ":" .. w end
    end
  end
  F.check("se llega bien por todas las puertas", #bad == 0, table.concat(bad, " "))

  -- El primero de la Ruta 202, que está en 4,13 y mira hacia abajo.
  local route
  for _, m in ipairs(T.maps) do if m.name == "Route202" then route = m end end
  F.check("el jugador lleva un Pokémon", F.r8(S.gPartiesCount) == 1)
  F.runBytes({ 0x62, TRAINER_BASE & 255, TRAINER_BASE >> 8, 0x02 }); F.idle(5) -- cleartrainerflag
  warpTo(route, 255, 4, 16)
  local fought = false
  for _ = 1, 120 do
    if F.cb2() == S.BattleMainCB2 & ~1 then fought = true; break end
    F.press("A", 2); F.idle(20)
  end
  F.idle(400)
  F.shot("combate")
  F.check("el entrenador de la Ruta 202 ve al jugador y combate", fought and F.battleFlags() & 8 ~= 0)
  F.finish()
end)
