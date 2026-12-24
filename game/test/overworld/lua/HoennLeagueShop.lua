-- The Hoenn League shop charges 1.15 times the usual price and stocks the Max Revive.
--
-- With real input the player talks to the clerk, checks the cost of every item in the list and buys
-- one Max Revive. As a control, the first item of a Lilycove counter still costs its usual 200.
--
-- Instrumented: the warps and the cash.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HoennLeagueShop")
local B = require("bank_pc_lib")(F, S)

local MART_ITEMLIST, MART_ITEMCOUNT = 8, 12
local ITEM_MAX_REVIVE = 34
-- Usual prices in src/data/items.h.
local PRICES = {
  { name = "Ultra Ball", price = 800 }, { name = "Hyper Potion", price = 1500 },
  { name = "Max Potion", price = 2500 }, { name = "Full Restore", price = 3000 },
  { name = "Full Heal", price = 400 }, { name = "Revive", price = 2000 },
  { name = "Max Revive", price = 4000 }, { name = "Max Repel", price = 900 },
}

local function items()
  local list, count, t = F.r32(S.sMartInfo + MART_ITEMLIST), F.r16(S.sMartInfo + MART_ITEMCOUNT), {}
  if list ~= 0 and count < 128 then
    for i = 0, count - 1 do t[#t + 1] = F.r16(list + i * 2) end
  end
  return t
end

local function openShop(tag, group, map, tiles, face)
  for _, tile in ipairs(tiles) do
    F.w16(S.sMartInfo + MART_ITEMCOUNT, 0)
    if B.warp(group, map, tile[1], tile[2]) then
      F.face(face); F.idle(20)
      if B.await(function() return F.taskLive(S.Task_ShopMenu) end, "A", 700) then
        F.idle(30); B.tap("A", 25)
        if B.await(function() return F.taskLive(S.Task_BuyMenu) end) then F.idle(60); return true end
      end
      F.dismiss(20)
    end
  end
  F.shot(tag .. "_noopen")
  return false
end

local function cost() return F.r32(F.r32(S.sShopData) + S.ShopData.totalCost) end
local function howMany() return F.taskLive(S.Task_BuyHowManyDialogueHandleInput) end
local function buying() return F.taskLive(S.Task_BuyMenu) end

F.run(function()
  if not F.boot(100) then F.check("boot to the hub", false); F.finish(); return end
  B.put(500000)
  F.check("League shop opens", openShop("league", 16, 10, { { 16, 4 }, { 16, 3 }, { 15, 2 }, { 17, 2 } }, "Up"))
  F.shot("league_list_top")
  local stock = items()
  F.check("League shop sells eight items", #stock == #PRICES, "count=" .. #stock)
  for i, want in ipairs(PRICES) do
    B.tap("A", 25)
    local asked = B.await(howMany, "A", 650)
    local expected = want.price * 115 // 100
    F.check(string.format("%s costs %d", want.name, expected), asked and cost() == expected, "cost=" .. cost())
    if want.name == "Max Revive" then
      F.check("the Max Revive is in the list", stock[i] == ITEM_MAX_REVIVE, "item=" .. tostring(stock[i]))
      B.tap("Up", 20)
      F.check("two cost twice as much", cost() == expected * 2, "cost=" .. cost())
      F.shot("league_max_revive")
      B.tap("Down", 20)
      local cash, count = F.money(), F.itemCount(ITEM_MAX_REVIVE)
      B.tap("A", 20)
      F.check("buys one Max Revive", B.await(buying, "A", 900) and F.itemCount(ITEM_MAX_REVIVE) == count + 1
        and F.money() == cash - expected, string.format("count=%d cash=%d", F.itemCount(ITEM_MAX_REVIVE), F.money()))
    else
      B.tap("B", 25)
      B.await(buying, "B", 400)
    end
    F.idle(30)
    if i < #PRICES then B.tap("Down", 20) end
  end
  F.shot("league_list_end")
  B.await(function() return F.ow() end, "B", 900); F.dismiss(40)

  F.check("control: Lilycove shop opens", openShop("lilycove", 13, 17, { { 7, 4 }, { 7, 5 } }, "Down"))
  B.tap("A", 25)
  F.check("control: Lilycove charges the usual price", B.await(howMany, "A", 650) and cost() == 200, "cost=" .. cost())
  F.check("no crash", not F.crashScreen())
  F.finish()
end)
