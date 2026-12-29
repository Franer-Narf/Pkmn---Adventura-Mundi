-- Primer acto de Sinnoh: la salida de Pueblo Arena espera al laboratorio, la elección del inicial, los cuadernos
-- de Ciudad Jubileo (perdiendo y ganando, con León y con Maya) y la despedida de Israel. Se preparan el equipo y la
-- entrada a la región. Lo demás se hace con los botones; los combates se dan por acabados al empezar.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohStory")
local B = require("bank_pc_lib")(F, S)
local PARTNER = tonumber(os.getenv("PW_PARTNER") or "0") -- 0 León, 1 Maya
local PART = os.getenv("PW_PART") or "123" -- 1 Pueblo Arena, 2 perder en Ciudad Jubileo, 3 ganar y seguir
if emu.framelimit then emu.framelimit(1100000) end

local HOENN_CHAMPION, SAVE = 0xA4A, 14752
local STORY, STARTER, ACCESS = 0x0, 0x3, 0xA
local MET_ASSISTANTS = 0x3B7
local MAPS = {}
for _, m in ipairs(require("sinnoh_recorrido").maps) do MAPS[m.name] = m end
local LAB = { grp = 104, num = S.MAP_SANDGEM_TOWN_LAB and S.MAP_SANDGEM_TOWN_LAB & 255 or 92 }

local function script(...) F.runBytes({ ... }); F.idle(6) end
local function setvar(id, value) script(0x16, id & 255, id >> 8, value & 255, value >> 8, 2) end
local function sinnohVar(i) return F.r16(F.sb1() + SAVE + 4 + 2 * i) end
local function story() return sinnohVar(STORY) end
local function mark(i) return F.r8(F.sb1() + SAVE + 132 + i // 8) >> i % 8 & 1 == 1 end
local function join(species, level)
  local f = S.ScrCmd_createmon | 1
  script(0x23, f & 255, f >> 8 & 255, f >> 16 & 255, f >> 24, 0, 6, species & 255, species >> 8, level, 0, 0, 0, 0, 0, 2)
end
local function at(grp, num, x, y)
  local px, py = F.pos()
  return F.grp() == grp and F.mapn() == num and (not x or px == x and py == y)
end
local function go(grp, num, x, y) return B.warp(grp, num, x, y) or at(grp, num) end
local function battle() return F.cb2() == (S.BattleMainCB2 & ~1) end
local function party() return F.r8(S.gPartiesCount) end
local shots, MAX_SHOTS = {}, tonumber(os.getenv("PW_SHOTS") or "40")
local function shot(tag)
  shots[tag] = (shots[tag] or 0) + 1
  if shots[tag] <= MAX_SHOTS then F.shot(string.format("%s-%02d", tag, shots[tag])) end
end
-- Pasa mensajes con una tecla hasta que se cumple algo, con una captura por página.
local function read(tag, done, key, budget)
  for i = 1, budget or 9000 do
    if done() then return true end
    if i % 40 == 30 then shot(tag) end
    if i % 40 == 39 then F.press(key or "A", 2) else F.idle(1) end
  end
  F.L(string.format("  %s: historia %d, mapa %d.%d, control %s", tag, story(), F.grp(), F.mapn(), tostring(B.unlocked())))
  return done()
end

local function sandgem()
  local m = MAPS.SandgemTown
  F.check("se llega a Pueblo Arena", go(m.grp, m.num, 22, 9))
  for _ = 1, 3 do F.step("Up") end
  F.check("sin pasar por el laboratorio no se sale al norte", read("salida", B.unlocked) and at(m.grp, m.num, 22, 7), select(2, F.pos()))
  F.check("se entra en el laboratorio por su puerta", go(m.grp, m.num, 9, 9) and (F.step("Up") or true)
    and B.await(function() return at(LAB.grp, LAB.num) end, nil, 400))
  F.check("León, Maya y Serbal se presentan", read("laboratorio", function() return story() == 11 and B.unlocked() end))
  F.check("queda la marca de haberlos conocido", mark(MET_ASSISTANTS))
end

local function starter()
  local before = party()
  F.check("se llega a la mesa", go(LAB.grp, LAB.num, 9, 5))
  F.face("Up"); F.press("A", 2)
  -- «Sí» a llevárselo y «No» al mote.
  read("elige", function() return party() > before end)
  F.check("se recibe el inicial elegido", party() == before + 1 and read("despues", function() return story() == 12 and B.unlocked() end, "B"))
  F.check("Chimchar queda apuntado", sinnohVar(STARTER) == 1, sinnohVar(STARTER))
  F.shot("laboratorio-despues")
  F.check("se vuelve al laboratorio y Serbal no está", go(LAB.grp, LAB.num, 7, 8)); F.idle(30); F.shot("laboratorio-vacio")
  local m = MAPS.SandgemTown
  go(m.grp, m.num, 22, 9)
  for _ = 1, 4 do F.step("Up") end
  F.check("ahora sí se sale al norte", select(2, F.pos()) == 5, select(2, F.pos()))
end

-- Elige a tres Pokémon en la pantalla del equipo y confirma.
local function pick()
  for i = 1, 3 do
    B.tap("A", 30); B.tap("A", 30)
    if i < 3 then B.tap("Down", 20) end
  end
  F.shot("equipo"); B.tap("Start", 30)
end

local function square(win)
  local m = MAPS.JubilifeCity
  local tag = win and "plaza" or "plaza-perdida"
  F.check("se entra en Ciudad Jubileo por el sur", go(m.grp, m.num, 49, 56))
  for _ = 1, 3 do F.step("Up") end
  local list = function() return F.taskLive(S.Task_HandleScrollingMultichoiceInput) end
  F.check("los esbirros cortan el paso", read(tag, list))
  F.idle(20); F.shot(tag .. "-elige")
  if PARTNER == 1 then B.tap("Down", 10) end
  F.press("A", 2)
  F.check("se elige equipo", read(tag .. "-llega", function() return not F.ow() and not battle() end, "A", 3000))
  local x, y = F.pos()
  F.check("el jugador sigue en su sitio cuando llega Israel", x == 50 and y == 53, x .. "," .. y)
  F.idle(60); pick()
  F.check("empieza el combate a dobles", B.await(battle, "A", 1500))
  F.idle(900); F.shot(tag .. "-combate-1"); B.await(function() return false end, "A", 500); F.shot(tag .. "-combate-2")
  F.check("León o Maya a la altura del equipo", F.r8(S.gBattlersCount) == 4)
  F.w8(S.gBattleOutcome, win and 1 or 2)
  if win then
    F.check("Diego, Serbal, Aquiles y Magno hablan", read("despues", function() return story() == 16 and B.unlocked() end, "A", 14000))
    F.shot("plaza-vacia")
  else
    F.check("perder lleva al último Centro y no avanza", read("perder", function() return B.unlocked() and not at(m.grp, m.num) end, "A", 4000) and story() == 12)
  end
end

local function farewell()
  local m = MAPS.JubilifeCity
  F.check("se llega a la salida del este", go(m.grp, m.num, 62, 20))
  F.idle(20); F.shot("salida-este")
  F.step("Right"); F.step("Right")
  F.check("Israel se despide", read("israel", function() return story() == 17 and B.unlocked() end))
  F.idle(30); F.shot("israel-se-fue")
end

F.run(function()
  if not F.boot(100) then return F.finish() end
  F.noWildPokemon()
  F.setFlag(HOENN_CHAMPION); F.grantInternational()
  join(6, 60); join(9, 60); join(3, 60)
  setvar(0xA180 + ACCESS, 2)
  if PART:find("1") then sandgem(); starter() else setvar(0xA180 + STORY, 12) end
  if PART:find("2") then square(false) end
  if PART:find("3") then square(true); farewell() end
  return F.finish()
end)
