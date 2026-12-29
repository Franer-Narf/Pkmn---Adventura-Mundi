-- El Pokéathlon de la Zona de Combate: se entra por el edificio del norte, se compite una vez al día y se cobra
-- según el puesto, se entrena gratis y se apuesta desde las gradas. No juega bien ni mal: pulsa A a su ritmo y
-- comprueba que el dinero cuadra con el puesto que salga.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "SinnohPokeathlon")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)

local GRP, GATE, LOBBY, STANDS = 109, 11, 22, 23
local FEE, PRIZE = 3000, 12500
local function at(num) return F.grp() == GRP and F.mapn() == num end
local function racing() return F.r32(S.sRace) ~= 0 end
local function money(v) F.w32(F.sb1() + S.SaveBlock1.money, v ~ F.r32(F.sb2() + S.SaveBlock2.encryptionKey)) end
local function walk(dir, num, most)
  for _ = 1, most do
    if at(num) then break end
    F.step(dir); F.idle(8)
  end
  F.idle(90)
  return at(num)
end
-- Pulsa A cada tantos fotogramas hasta que pasa algo.
local function mash(done, every, most)
  for i = 1, most do
    if done() then return true end
    if i % every == 0 then F.press("A", 2) else F.idle(1) end
  end
  return done()
end
local function talk(num, x, y)
  B.warp(GRP, num, x, y); F.idle(40); F.press("Up", 4); F.idle(20)
end
local function leave() B.await(B.unlocked, "B", 1500); F.idle(20) end
-- De la elección al final. Con A a cada rato se elige, se corre y se cierran los resultados.
local function race(tag)
  local n = 0
  local over = mash(function()
    n = n + 1
    if n == 60 or n == 700 or n == 1500 then F.shot(tag .. "-" .. n) end
    return not racing()
  end, 47, 9000)
  F.idle(90)
  return over, F.r16(S.gSpecialVar_0x8004)
end

F.run(function()
  if not L.start() then return F.finish() end
  L.setStory(40)
  L.go("FightArea", 50, 9); F.idle(30)
  F.check("se entra en el edificio del norte", walk("Up", GATE, 8))
  F.check("al fondo está el vestíbulo", walk("Up", LOBBY, 60)); F.shot("vestibulo")
  F.step("Down")
  F.check("y se vuelve a salir", walk("Down", GATE, 4))

  money(50000)
  talk(LOBBY, 5, 7); F.shot("rompelosas")
  F.check("Rompelosas: se paga la cuota y empieza", mash(racing, 40, 1600) and F.money() == 50000 - FEE, F.money())
  local over, place = race("rompelosas")
  F.check("Rompelosas: termina en un puesto", over and place <= 2, place)
  leave()
  local won = place == 0 and PRIZE + FEE or place == 1 and FEE or 0
  F.check("se cobra lo que toca por ese puesto", F.money() == 50000 - FEE + won, F.money())

  local before = F.money()
  talk(LOBBY, 17, 7); F.shot("descenso")
  mash(racing, 40, 900)
  F.check("en el Descenso Nevado ya no se compite hoy", not racing() and F.money() == before, F.money())
  leave()
  talk(LOBBY, 17, 7); F.press("A", 2); F.idle(60); F.press("A", 2); F.idle(200); F.press("A", 2); F.idle(220)
  F.press("Down", 2); F.idle(20); F.shot("entrenar")
  F.check("Descenso Nevado: entrenar es gratis", mash(racing, 40, 900) and F.money() == before, F.money())
  over, place = race("descenso")
  F.check("Descenso Nevado: termina en un puesto", over and place <= 2 and F.money() == before, place)
  leave()

  for i, name in ipairs({ "Rompelosas", "Descenso Nevado" }) do
    talk(STANDS, 4, 11); F.shot("gradas")
    F.press("A", 2); F.idle(260); F.press("A", 2); F.idle(260)
    if i == 2 then F.press("Down", 2); F.idle(20) end
    F.shot("apuesta" .. i)
    before = F.money()
    F.check(name .. ": se abre la apuesta", mash(racing, 40, 700) and F.r16(S.gSpecialVar_0x8006) == i + 1)
    F.idle(60); F.shot("cuotas" .. i); F.press("A", 2); F.idle(30); F.press("A", 2); F.idle(30)
    F.check(name .. ": se paga al empezar", F.money() == before - 1000, F.money())
    F.idle(400); F.shot("apostando" .. i)
    F.press("B", 2); F.idle(120); F.shot("resultado" .. i)
    F.press("A", 2); F.idle(120)
    local result, paid = F.r16(S.gSpecialVar_Result), F.money() - before + 1000
    F.check(name .. ": se cobra solo si gana", not racing() and (result == 0 and paid >= 1100 and paid <= 9900 or result ~= 0 and paid == 0), paid)
    leave()
  end
  F.check("desde las gradas se baja al vestíbulo", walk("Down", LOBBY, 1) or (B.warp(GRP, STANDS, 11, 14) or true) and walk("Down", LOBBY, 4))
  return F.finish()
end)
