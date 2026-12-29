-- The TMs of Sinnoh: one from the ground, the Coin prizes, the store's TM corner and the bag.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = dofile(os.getenv("PW_SYMBOLS") or here .. "symbols.lua")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SinnohMachines")
local X = require("sinnoh_field")(F, S)
local COIN_CASE = 718
local function tm(n) return 581 + n end
local function owned(n) return F.itemCount(tm(n)) == 1 end
local function key() return F.r32(F.sb2() + S.SaveBlock2.encryptionKey) end
local function coins(set)
  local at = F.sb1() + S.SaveBlock1.coins
  if set then F.w16(at, set ~ (key() & 0xFFFF)) end
  return F.r16(at) ~ (key() & 0xFFFF)
end
local function give(item)
  F.runBytes({0x44, item & 255, item >> 8, 1, 0, 2})
  F.idle(12)
end
local function menu() return F.taskLive(S.Task_HandleMultichoiceInput) end
local function pick(row)
  for _ = 1, 8 do
    if F.mcur() == row then break end
    F.press(F.mcur() < row and "Down" or "Up", 2); F.idle(12)
  end
  F.press("A", 2); F.idle(12)
end

F.run(function()
  if not X.boot() then return F.finish() end

  -- Next to a ball with the same move as before.
  if not X.warp("Route209", 62, 25) then return F.finish() end
  F.face("Right"); F.press("A", 2); F.idle(18)
  F.check("MT61 en el suelo", X.await(X.unlocked, "A", 1800) and owned(61))

  if not X.warp("VeilstoneCity_PrizeExchange", 3, 3) then return F.finish() end
  F.check("sin Monedero no hay premios", X.interact() and not owned(58))
  give(COIN_CASE)
  coins(9000)
  F.face("Up"); F.press("A", 2)
  F.check("menú de premios", X.await(menu, "A", 900))
  F.idle(30)
  F.shot("premios")
  pick(1)
  F.check("MT75 por 4000 fichas", X.await(menu, "A", 1200) and owned(75) and coins() == 5000, coins())
  pick(1)
  F.check("ya la tiene", X.await(menu, "A", 1200) and coins() == 5000, coins())
  pick(4)
  F.check("faltan fichas", X.await(menu, "A", 1200) and not owned(68) and coins() == 5000, coins())
  pick(5)
  F.check("salir", X.await(X.unlocked, "A", 900))

  if not X.warp("VeilstoneCity_DepartmentStore_3F", 1, 6) then return F.finish() end
  F.w32(F.sb1() + S.SaveBlock1.money, 9000 ~ key())
  F.face("Up"); F.press("A", 2)
  F.check("tienda", X.await(function() return F.cb2() == S.CB2_BuyMenu & ~1 end, "A", 900))
  F.idle(60)
  F.shot("tienda")
  F.press("Down", 2); F.idle(20); F.press("Down", 2); F.idle(20)
  F.shot("tienda_mt52")
  F.check("MT52 por 5500", X.await(function()
    return owned(52) and F.r32(F.sb1() + S.SaveBlock1.money) ~ key() == 3500 end, "A", 900))
  F.check("salir de la tienda", X.await(X.unlocked, "B", 1500))

  -- The list shows each machine's own number, and not its place in the table.
  F.w8(S.gBagPosition + 5, 2)
  F.press("Start", 2); F.idle(90)
  F.selectStartIcon(2); F.press("A", 2); F.idle(180)
  F.check("mochila", F.taskLive(S.Task_BagMenu_HandleInput))
  F.shot("mochila")
  F.finish()
end)
