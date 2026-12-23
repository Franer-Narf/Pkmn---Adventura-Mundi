-- Lectura en inglés de los mensajes de la ROM española, para los recorridos que buscan frases inglesas.
--
-- Solo se carga con PW_TEXT_MAP, la tabla que genera EnglishTextMap.py. El juego no se toca: al leer
-- gStringVar4 o gDisplayedStringBattle se identifica el texto español en pantalla y se devuelve el
-- inglés del que procede, con los mismos nombres y cifras. Un texto que no está en la traducción se
-- devuelve tal cual.
return function(core, symbols, path)
  local map = assert(loadfile(path))()
  local EXACT, TEMPLATES = map.E, map.T

  -- Plantilla -> patrón: FD xx es una variable; el resto, literal.
  local function compile(row)
    local es, pattern, vars, i, literal, solid = row[1], { "^" }, {}, 1, 0, 0
    while i <= #es do
      local b = es:byte(i)
      if b == 0xFD then
        vars[#vars + 1] = es:byte(i + 1); pattern[#pattern + 1] = "(.-)"; i = i + 2
      else
        local c = es:sub(i, i)
        pattern[#pattern + 1] = c:match("^[%w\x80-\xFF%z]$") and c or "%" .. c
        literal = literal + 1; i = i + 1
        if b ~= 0 then solid = solid + 1 end
      end
    end
    pattern[#pattern + 1] = "$"
    return { pattern = table.concat(pattern), vars = vars, en = row[2], literal = literal, solid = solid }
  end
  -- Más texto fijo primero: es la plantilla más concreta. Hacen falta tres letras para fiarse.
  local compiled = {}
  for _, row in ipairs(TEMPLATES) do
    local t = compile(row)
    if t.literal >= 6 and #t.vars < 30 then compiled[#compiled + 1] = t end
  end
  table.sort(compiled, function(a, b)
    if a.solid ~= b.solid then return a.solid > b.solid end
    if a.literal ~= b.literal then return a.literal > b.literal end
    return a.pattern < b.pattern
  end)

  -- Un nombre dentro de una frase puede llevar saltos o espacios duros donde la traducción pone espacios.
  local function name(raw)
    return EXACT[raw] or EXACT[(raw:gsub("[\x39\xFE]", "\0"))] or raw
  end

  local function known(raw) return name(raw) ~= raw end

  local function fill(t, got)
    local values = {}
    for k, id in ipairs(t.vars) do values[id] = values[id] or name(got[k]) end
    local parts, i, en = {}, 1, t.en
    while i <= #en do
      local b = en:byte(i)
      if b == 0xFD then parts[#parts + 1] = values[en:byte(i + 1)] or ""; i = i + 2
      else parts[#parts + 1] = en:sub(i, i); i = i + 1 end
    end
    return table.concat(parts)
  end

  -- "¡Obtuvo {A} {B}!" también casa con "¡Obtuvo Llave Magnética!": entre plantillas con las mismas
  -- letras gana la que deja más nombres conocidos.
  local function whole(raw)
    local out = EXACT[raw]
    if out or #raw < 6 then return out end
    local best, bestGot, bestKnown
    for _, t in ipairs(compiled) do
      if best and t.solid < best.solid then break end
      if t.literal <= #raw then
        local got = { raw:match(t.pattern) }
        if got[1] then
          local n = 0
          for _, value in ipairs(got) do if known(value) then n = n + 1 end end
          if not best or n > bestKnown then best, bestGot, bestKnown = t, got, n end
        end
      end
    end
    return best and fill(best, bestGot)
  end

  -- Varios textos seguidos: se busca el tramo de páginas más largo que sea un texto conocido.
  local function pages(raw)
    local list, from = {}, 1
    while true do
      local at = raw:find("\xFB", from, true)
      list[#list + 1] = raw:sub(from, at and at - 1)
      if not at then break end
      from = at + 1
    end
    if #list > 24 then return end
    local out, i, found = {}, 1, false
    while i <= #list do
      local text, last = nil, i
      for j = #list, i, -1 do
        text = whole(table.concat(list, "\xFB", i, j))
        if text then last = j; break end
      end
      found = found or text ~= nil
      out[#out + 1] = text or list[i]
      i = last + 1
    end
    return found and table.concat(out, "\xFB") or nil
  end

  local cache = {}
  local function english(raw)
    if cache[raw] == nil then
      -- El combate reparte sus mensajes en líneas al vuelo; la traducción los guarda en una sola.
      cache[raw] = whole(raw) or whole((raw:gsub("[\xFA\xFB\xFE]", "\0"))) or pages(raw) or false
    end
    return cache[raw]
  end

  local buffers = {}
  for name, size in pairs({ gStringVar4 = 900, gDisplayedStringBattle = 420 }) do
    if symbols[name] then buffers[#buffers + 1] = { base = symbols[name], size = size } end
  end

  -- Una lectura por fotograma; al leer el primer byte se repite, porque la prueba puede haber escrito.
  local function view(b, first)
    local frame = core:currentFrame()
    if not first and b.frame == frame then return b.text end
    b.frame = frame
    local raw = core:readRange(b.base, b.size)
    if raw ~= b.raw then
      b.raw = raw
      local stop = raw:find("\xFF", 1, true)
      local out = stop and stop > 1 and english(raw:sub(1, stop - 1))
      b.text = out and out .. "\xFF" or nil
    end
    return b.text
  end

  return function(a)
    for _, b in ipairs(buffers) do
      if a >= b.base and a < b.base + b.size then
        local text = view(b, a == b.base)
        return text and text:byte(a - b.base + 1) or nil
      end
    end
  end
end
