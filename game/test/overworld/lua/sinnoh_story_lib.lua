-- Lo que comparten las pruebas de la historia de Sinnoh: variables y marcas de la región, avanzar mensajes y
-- acabar combates.
return function(F, S, B)
  local L = {}
  local HOENN_CHAMPION, SAVE = 0xA4A, 14752
  local MAPS = {}
  for _, m in ipairs(require("sinnoh_recorrido").maps) do MAPS[m.name] = m end
  L.MAPS, L.SAVE = MAPS, SAVE

  function L.script(...) F.runBytes({ ... }); F.idle(6) end
  function L.setvar(id, value) L.script(0x16, id & 255, id >> 8, value & 255, value >> 8, 2) end
  function L.var(i) return F.r16(F.sb1() + SAVE + 4 + 2 * i) end
  function L.story() return L.var(0) end
  function L.setStory(value) L.setvar(0xA180, value) end
  function L.mark(i) return F.r8(F.sb1() + SAVE + 132 + i // 8) >> i % 8 & 1 == 1 end
  function L.setMark(i, on) L.script(on == false and 0x2A or 0x29, 0x6780 + i & 255, 0x6780 + i >> 8, 2) end
  function L.join(species, level)
    local f = S.ScrCmd_createmon | 1
    L.script(0x23, f & 255, f >> 8 & 255, f >> 16 & 255, f >> 24, 0, 6, species & 255, species >> 8, level, 0, 0, 0, 0, 0, 2)
  end
  function L.at(name, x, y)
    local m, px, py = MAPS[name], F.pos()
    return F.grp() == m.grp and F.mapn() == m.num and (not x or px == x and py == y)
  end
  function L.go(name, x, y) return B.warp(MAPS[name].grp, MAPS[name].num, x, y) or L.at(name) end
  function L.battle() return F.cb2() == (S.BattleMainCB2 & ~1) end
  function L.party() return F.r8(S.gPartiesCount) end

  local shots, MAX_SHOTS = {}, tonumber(os.getenv("PW_SHOTS") or "40")
  function L.shot(tag)
    shots[tag] = (shots[tag] or 0) + 1
    if shots[tag] <= MAX_SHOTS then F.shot(string.format("%s-%02d", tag, shots[tag])) end
  end
  -- Pasa mensajes con una tecla hasta que se cumple algo, con una captura por página.
  function L.read(tag, done, key, budget)
    for i = 1, budget or 9000 do
      if done() then return true end
      if i % 40 == 30 then L.shot(tag) end
      if i % 40 == 39 then F.press(key or "A", 2) else F.idle(1) end
    end
    F.L(string.format("  %s: historia %d, mapa %d.%d, control %s", tag, L.story(), F.grp(), F.mapn(), tostring(B.unlocked())))
    return done()
  end
  function L.free(tag, story) return L.read(tag, function() return L.story() == story and B.unlocked() end) end

  -- Elige a tres Pokémon en la pantalla del equipo y confirma.
  function L.pick()
    for i = 1, 3 do
      B.tap("A", 30); B.tap("A", 30)
      if i < 3 then B.tap("Down", 20) end
    end
    F.shot("equipo"); B.tap("Start", 30)
  end
  -- Espera a que empiece un combate y lo da por ganado o perdido.
  function L.fight(tag, win, count)
    local started = L.read(tag, L.battle, "A", 5000)
    F.check(tag .. ": empieza el combate", started)
    F.idle(500); L.shot(tag .. "-combate")
    if count then
      F.idle(500); F.check(tag .. ": son cuatro", F.r8(S.gBattlersCount) == count)
      local size, ok = {}, true -- player, rival A, partner and rival B
      for t = 0, 3 do
        size[t + 1] = 0
        for i = 0, 5 do if F.r8(S.gParties + 100 * (6 * t + i) + 0x54) > 0 then size[t + 1] = size[t + 1] + 1 end end
        ok = ok and size[t + 1] >= 1 and size[t + 1] <= 3
      end
      F.check(tag .. ": tres Pokémon por entrenador (" .. table.concat(size, " ") .. ")", ok)
    end
    F.w8(S.gBattleOutcome, win == false and 2 or 1)
    B.await(function() return not L.battle() end, "A", 3000)
    return started
  end
  function L.walk(...) for _, key in ipairs({ ... }) do F.step(key) end end
  function L.talk(key) F.face(key); F.press("A", 2) end

  function L.start()
    if not F.boot(100) then return false end
    F.noWildPokemon()
    F.setFlag(HOENN_CHAMPION); F.grantInternational()
    L.join(6, 60); L.join(9, 60); L.join(3, 60)
    L.setvar(0xA18A, 2)
    return true
  end
  return L
end
