-- Isolated field fixtures. Use the same map numbers as SinnohWalk.
return function(F, S)
  local maps = {}
  for _, m in ipairs(require("sinnoh_recorrido").maps) do maps[m.name] = m end
  local B = require("bank_pc_lib")(F, S)
  local function at(name, x, y)
    local px, py = F.pos()
    return F.grp() == maps[name].grp and F.mapn() == maps[name].num and px == x and py == y
  end
  local function warp(name, x, y)
    local m = maps[name]
    F.runBytes({0x39, m.grp, m.num, 255, x, 0, y, 0, 0x27, 2})
    F.idle(65)
    return F.check(name .. " llegada", B.await(function() return at(name, x, y) and B.unlocked() end, nil, 700))
  end
  local function flag(id)
    F.runBytes({0x29, id & 255, id >> 8, 2})
    F.idle(8)
  end
  local function boot()
    if not F.boot(100) then return false end
    F.noWildPokemon()
    F.w8(F.sb2() + S.SaveBlock2.currentRegion, 4)
    F.w32(S.gCurrentRegion, 4)
    local opt = F.sb2() + S.SaveBlock2.optionsU16
    F.w16(opt, F.r16(opt) & 0xFFF8 | 7)
    -- Mew with Surf, Cut, Rock Smash and Waterfall.
    local f = S.ScrCmd_createmon | 1
    F.runBytes({0x23, f & 255, f >> 8 & 255, f >> 16 & 255, f >> 24,
                0, 6, 151, 0, 100, 0, 0, 0, 30, 0, 57, 0, 15, 0, 249, 0, 127, 0, 2})
    F.idle(20)
    flag(0x948) -- FLAG_SYS_POKEMON_GET
    for i = 0, 7 do flag(0x6780 + 0x4F8 + i) end
    return F.check("equipo preparado", F.r8(S.gPartiesCount) == 1)
  end
  local function interact()
    F.face("Up")
    F.press("A", 2)
    F.idle(18)
    return B.await(B.unlocked, "A", 1800)
  end
  return {boot=boot, warp=warp, at=at, interact=interact, unlocked=B.unlocked, await=B.await}
end
