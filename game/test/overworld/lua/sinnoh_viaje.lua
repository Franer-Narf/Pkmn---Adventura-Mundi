-- Andar por Sinnoh hasta donde haga falta. Pregunta el camino a tools/sinnoh/camino.py con lo que hay en la
-- partida en ese momento y lo anda con los botones. Atiende a quien se cruce: mensajes, entrenadores que ven al
-- jugador, árboles, rocas y agua. Los combates se dan por ganados.
return function(F, S, B, L)
  local V = { battles = 0, steps = 0, asks = 0, learned = 0,
    avoid = {} } -- avoid: casillas que no se pisan salvo que se vaya a ellas, { mapa, x, y }
  local KEYS = { U = "Up", D = "Down", L = "Left", R = "Right" }
  local ROOT = os.getenv("PW_REPO") or ((debug.getinfo(1, "S").source:sub(2)):match("^(.*)/test/overworld/lua/") or ".")
  local answer = os.tmpname()
  local server = assert(io.popen("python3 '" .. ROOT .. "/tools/sinnoh/camino.py'", "w"))
  local walls = {}

  local function hex(addr, n)
    local t = {}
    for i = 0, n - 1 do t[#t + 1] = string.format("%02x", F.r8(addr + i)) end
    return table.concat(t)
  end
  local function playerObject() return S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride end
  -- El suelo del mapa actual, sin el borde de 7 casillas que lo rodea
  local function grid()
    local w, h, map = F.r32(S.gBackupMapLayout), F.r32(S.gBackupMapLayout + 4), F.r32(S.gBackupMapLayout + 8)
    local rows = {}
    for y = 7, h - 8 do rows[#rows + 1] = hex(map + 2 * (y * w + 7), 2 * (w - 15)) end
    return table.concat(rows)
  end
  -- Dónde está ahora la gente del mapa actual que se ve: un entrenador que se ha acercado ya no está en su sitio.
  local function people()
    local t = {}
    for i = 0, 15 do
      local b = S.gObjectEvents + i * S.ObjectEvent.stride
      if F.r8(b) & 1 == 1 and F.r8(b + 2) & 1 == 0 and F.r8(b + 9) == F.mapn() and F.r8(b + 10) == F.grp() then
        t[#t + 1] = string.format("[%d,%d,%d]", F.r8(b + 8), F.r16(b + S.ObjectEvent.x) - 7, F.r16(b + S.ObjectEvent.y) - 7)
      end
    end
    return table.concat(t, ",")
  end
  local function at(p) local x, y = F.pos(); return F.grp() == p[2] and F.mapn() == p[3] and x == p[4] and y == p[5] end
  local function place() local x, y = F.pos(); return string.format("%d.%d %d,%d", F.grp(), F.mapn(), x, y) end
  V.place = place

  local function reply()
    server:flush()
    local file
    repeat file = io.open(answer) until file
    local text = file:read("a"); file:close(); os.remove(answer)
    return text
  end
  os.remove(answer); server:write(string.format('{"out":"%s","maps":true}\n', answer))
  V.MAPS = {} -- los de Sinnoh y los del Frente de Batalla
  for name, g, n in reply():gmatch("([%w_]+) (%d+) (%d+)\n") do V.MAPS[name] = { grp = tonumber(g), num = tonumber(n) } end

  local function ask(name, x, y, near, free)
    V.asks = V.asks + 1
    local px, py = F.pos()
    local all = {}
    for _, w in ipairs(V.avoid) do all[#all + 1] = string.format('["%s",%d,%d]', w[1], w[2], w[3]) end
    for _, w in ipairs(walls) do all[#all + 1] = string.format('["%s",%d,%d]', w[1], w[2], w[3]) end
    local question = string.format('{"out":"%s","at":[%d,%d,%d,%d,%d,%d],"to":["%s",%d,%d],"near":%s,"free":%s,"bike":%s,"marks":"%s","grid":"%s","walls":[%s],"people":[%s]}\n',
      answer, F.grp(), F.mapn(), px, py, F.r8(playerObject() + 11) & 15, F.r8(S.gPlayerAvatar) & 8 ~= 0 and 1 or 0,
      name, x, y, tostring(near or false), tostring(free or false), tostring(F.r8(S.gPlayerAvatar) & 6 ~= 0), hex(F.sb1() + L.SAVE + 132, 160), grid(), table.concat(all, ","), people())
    if os.getenv("PW_TRACE") then local f = io.open(os.getenv("PW_TRACE"), "w"); f:write(question); f:close() end
    server:write(question)
    local text = reply()
    if text:find("^ERROR") then F.L("  " .. text) end
    if not text:find("FIN\n$") then return nil end
    local path = {}
    for key, g, n, a, b in text:gmatch("(%u+) (%d+) (%d+) (%-?%d+) (%-?%d+)\n") do
      path[#path + 1] = { key, tonumber(g), tonumber(n), tonumber(a), tonumber(b) }
    end
    return path
  end

  -- Lo que pare al jugador: se leen los mensajes, se gana el combate y se elige lo primero de cada lista.
  function V.attend(tag, budget, on)
    local calm, away = 0, 0
    for i = 1, budget or 14000 do
      if L.battle() then
        F.idle(420); L.shot(tag .. "-combate")
        V.battles = V.battles + 1
        F.w8(S.gBattleOutcome, 1)
        if not B.await(function() return not L.battle() end, "A", 3000) then return false end
        away = 0
      elseif B.unlocked() then
        calm = calm + 1
        if calm > 25 then return true end
        F.idle(1)
      else
        calm = 0
        away = F.ow() and 0 or away + 1
        if away == 200 then L.pick(); away = 0 end -- la pantalla para elegir equipo
        if on then on(i) end
        if i % 60 == 30 then L.shot(tag) end
        if i % 40 == 39 and away == 0 then F.press("A", 2) else F.idle(1) end
      end
    end
    return false
  end

  -- Un solo paso: se suelta la tecla al empezar a moverse, porque en el agua se va al doble de rápido.
  local function step(key)
    local x, y = F.pos()
    for _ = 1, 30 do
      joypad.set({ [key] = true }); emu.frameadvance()
      local a, b = F.pos()
      if a ~= x or b ~= y then F.idle(17); return true end
    end
    F.idle(4)
    return false
  end

  local function settle(test, frames)
    for _ = 1, frames do
      if F.ow() and test() then return true end
      F.idle(1)
    end
    return false
  end

  local function follow(path, tag)
    local i = 1
    while i <= #path do
      local p = path[i]
      local key = KEYS[p[1]:sub(-1)]
      local g, n = F.grp(), F.mapn()
      V.steps = V.steps + 1
      local before = place()
      step(key)
      local ok = settle(function() return at(p) end, 12)
      if not ok and g == F.grp() and n == F.mapn() and place() ~= before then
        -- El hielo y las flechas del suelo siguen solos
        local last, calm = place(), 0
        for _ = 1, 900 do
          if at(p) or calm > 24 then break end
          F.idle(1)
          if place() == last then calm = calm + 1 else last, calm = place(), 0 end
        end
        F.idle(16); ok = at(p)
      end
      if not ok and p[1]:sub(1, 1) == "W" then
        ok = settle(function() return F.grp() == p[2] and F.mapn() == p[3] end, 300)
        F.idle(45)
        ok = ok and at(p)
      elseif not ok and (g ~= F.grp() or n ~= F.mapn()) then F.idle(45) end
      if not ok then
        -- ¿Se ha adelantado? En una puerta el juego da pasos solo.
        for j = i + 1, math.min(i + 4, #path) do if at(path[j]) then i, ok = j, true; break end end
      end
      if not ok or not B.unlocked() then
        if not B.unlocked() then
          if not V.attend(tag) then return "atascado" end
          if not at(p) then return "otra vez", p end
        else return "parado", p end
      end
      i = i + 1
    end
    return "llega"
  end

  -- Anda hasta una casilla. Con near basta con una de al lado, y se queda mirando a la buena.
  local function learn(p)
    for map, q in pairs(V.MAPS) do if q.grp == p[2] and q.num == p[3] then walls[#walls + 1] = { map, p[4], p[5] } end end
    local w = F.r32(S.gBackupMapLayout)
    F.L(string.format("  ocupada %d.%d %d,%d desde %s (suelo %04x)", p[2], p[3], p[4], p[5], place(),
      F.r16(F.r32(S.gBackupMapLayout + 8) + 2 * ((p[5] + 7) * w + p[4] + 7))))
    V.learned = V.learned + 1
    if #walls > 25 then walls = {} end
  end

  function V.go(name, x, y, near)
    local m = V.MAPS[name]
    local stuck, back = 0, {}
    local function there()
      local px, py = F.pos()
      if F.grp() ~= m.grp or F.mapn() ~= m.num then return false end
      return near and math.abs(px - x) + math.abs(py - y) == 1 or not near and px == x and py == y
    end
    if not B.unlocked() then V.attend(name) end
    for _ = 1, 80 do
      if there() then return true end
      local path = ask(name, x, y, near) or ask(name, x, y, near, true)
      if not path then
        F.L(string.format("  sin camino de %s a %s %d,%d", place(), name, x, y)); F.shot("sin-camino")
        if #walls == 0 then return false end
        walls = {}; stuck = stuck + 1
        if stuck > 3 then return false end
        F.idle(120)
      else
        local result, p = follow(path, name)
        if os.getenv("PW_TRACE") then F.L("  " .. result .. " " .. place() .. " " .. table.concat(p or {}, " ")) end
        if result == "atascado" then F.shot("atascado"); return false end
        if result == "otra vez" then
          -- Una puerta cerrada devuelve al jugador: a la segunda se busca otro camino
          local key = table.concat(p, " ")
          back[key] = (back[key] or 0) + 1
          if back[key] == 2 then learn(p) end
        elseif result == "parado" then
          -- Un árbol, una roca, el agua, o alguien que habla
          F.face(KEYS[p[1]:sub(-1)]); F.press("A", 2); F.idle(25)
          if not B.unlocked() then
            if not V.attend(name) then F.shot("atascado"); return false end
          end
          F.idle(20)
          if not at(p) then
            local here = place()
            step(KEYS[p[1]:sub(-1)]); F.idle(10)
            if place() == here and B.unlocked() then
              learn(p)
            end
          end
        end
      end
    end
    F.L("  no llega a " .. name .. " desde " .. place()); F.shot("no-llega")
    return false
  end
  -- Unos pasos concretos, uno por letra
  function V.keys(text)
    for key in text:gmatch(".") do
      local before = place()
      step(KEYS[key]); V.steps = V.steps + 1
      if not settle(function() return place() ~= before end, 40) then F.L("  se para en " .. before); return false end
      F.idle(4)
      if not B.unlocked() and not V.attend("pasos") then return false end
    end
    return true
  end
  -- Subir a la bici del dueño de la tienda de Ciudad Vetusta, o bajar. En bici se pasan los puentes estrechos.
  function V.ride(on)
    local function riding() return F.r8(S.gPlayerAvatar) & 6 ~= 0 end
    F.w16(F.sb1() + S.SaveBlock1.registeredItem, 706)
    if riding() ~= on then F.press("Select", 2); F.idle(60) end
    return riding() == on
  end
  -- Empuja con Fuerza la roca que hay delante, n casillas. El primer empujón pide usar el movimiento.
  function V.push(key, n)
    local dir = KEYS[key]
    F.face(dir); F.press("A", 2); F.idle(20)
    if not V.attend("fuerza") then return false end
    for _ = 1, n do
      local before = place()
      for _ = 1, 3 do if place() == before then step(dir); F.idle(30) end end
      if place() == before then return false end
    end
    return true
  end
  function V.can(name, x, y, near) return ask(name, x, y, near) ~= nil end
  function V.forget() walls = {} end

  -- Va al lado de alguien, le habla y atiende hasta que acaba.
  function V.talk(name, x, y, on)
    if not V.go(name, x, y, true) then return false end
    local px, py = F.pos()
    F.idle(10)
    F.face(px < x and "Right" or px > x and "Left" or py < y and "Down" or "Up"); F.press("A", 2); F.idle(15)
    return V.attend(name, nil, on)
  end
  return V
end
