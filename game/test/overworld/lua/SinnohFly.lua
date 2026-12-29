-- Los lugares de Sinnoh a los que se puede volar quedan visitados al llegar, a pie o por una puerta, pero no
-- desde dentro de una casa. La casilla donde se aterriza está libre y deja andar.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "SinnohFly")
local B = require("bank_pc_lib")(F, S)
local L = require("sinnoh_story_lib")(F, S, B)

local FIRST = 0x3EB -- FLAG_SINNOH_VISITED_TWINLEAF_TOWN; las demás van detrás, en el mismo orden
local PLACES = { -- mapa y casilla donde se aterriza, y el Centro del lugar (o el más cercano)
  { "TwinleafTown", 16, 19, "SandgemTown_PokemonCenter_1F" },
  { "SandgemTown", 17, 9, "SandgemTown_PokemonCenter_1F" },
  { "JubilifeCity", 55, 37, "JubilifeCity_PokemonCenter_1F" },
  { "OreburghCity", 51, 23, "OreburghCity_PokemonCenter_1F" },
  { "FloaromaTown", 18, 29, "FloaromaTown_PokemonCenter_1F" },
  { "EternaCity", 16, 18, "EternaCity_PokemonCenter_F1" },
  { "HearthomeCity", 14, 20, "HearthomeCity_PokemonCenter_1F" },
  { "SolaceonTown", 24, 25, "SolaceonTown_PokemonCenter_1F" },
  { "VeilstoneCity", 41, 37, "VeilstoneCity_PokemonCenter_1F" },
  { "PastoriaCity", 26, 15, "PastoriaCity_PokemonCenter_1F" },
  { "CelesticTown", 27, 28, "CelesticTown_PokemonCenter_1F" },
  { "CanalaveCity", 28, 23, "CanalaveCity_PokemonCenter_1F" },
  { "SnowpointCity", 29, 46, "SnowpointCity_PokemonCenter_1F" },
  { "SunyshoreCity", 32, 43, "SunyshoreCity_PokemonCenter_1F" },
  { "PokmonLeague", 11, 59, "PokemonLeague_SouthPokemonCenter_1F" },
  { "FightArea", 39, 15, "FightArea_PokemonCenter_1F" },
  { "SurvivalArea", 17, 19, "SurvivalArea_PokemonCenter_1F" },
  { "ResortArea", 4, 18, "ResortArea_PokemonCenter_1F" },
}

local function count()
  local n = 0
  for i = 1, #PLACES do if L.mark(FIRST + i - 1) then n = n + 1 end end
  return n
end

F.run(function()
  if not L.start() then return F.finish() end
  L.setStory(40)
  F.check("al empezar no hay ningún lugar visitado", count() == 0, count())
  for i = 2, #PLACES do L.go(PLACES[i][4], 7, 7) end
  F.check("los Centros por dentro no cuentan", count() == 0, count())

  L.go("Route201", 14, 20)
  F.check("la Ruta 201 no cuenta", count() == 0 and L.at("Route201"))
  for _ = 1, 4 do F.step("Down") end
  F.check("se entra andando en el primer pueblo y queda visitado", L.at("TwinleafTown") and L.mark(FIRST) and count() == 1, count())

  for i, p in ipairs(PLACES) do
    L.go(p[1], p[2], p[3]); F.idle(30)
    F.check(p[1] .. ": queda visitado", L.at(p[1]) and L.mark(FIRST + i - 1) and count() == i, count())
    F.shot(p[1])
    local x, y = F.pos()
    F.step("Down")
    local nx, ny = F.pos()
    if nx == x and ny == y then F.step("Left"); nx, ny = F.pos() end
    F.check(p[1] .. ": se puede andar desde ahí", nx ~= x or ny ~= y)
  end
  return F.finish()
end)
