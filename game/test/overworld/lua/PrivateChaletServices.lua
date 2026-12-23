-- Bed, PC, storage and bank of the enlarged house. Without PW_CHALET_SERVICES it starts a new game and
-- instruments ownership, money, bank and six Pokémon; "egg" does the same with an egg in the lead.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateChaletServices")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)
local mode = os.getenv("PW_CHALET_SERVICES")
local BED, PC = {9,4}, {3,9} -- where the player stands; the bed is to the right, the PC above
local function bytes(addr, n)
  local out = {}
  for i = 0, n-1 do out[#out+1] = string.char(F.r8(addr+i)) end
  return table.concat(out)
end

local function mon(i) return S.gParties + i*S.Pokemon.size end
local function party() return bytes(mon(0), 6*S.Pokemon.size) end
local function box() return F.r32(S.gPokemonStoragePtr) end
local function wordAddress(p, sub, word)
  local offset = F.r8(S.sSubstructOffsets + sub*24 + F.r32(p)%24)
  return p + 32 + offset*12 + word*4
end

local function changeWord(p, address, value)
  local key = F.r32(p) ~ F.r32(p+4)
  F.w32(address, value ~ key)
  local sum = 0
  for i=0,11 do
    local entry = F.r32(p+32+4*i) ~ key
    sum = (sum + (entry & 65535) + (entry >> 16)) & 65535
  end
  F.w16(p+28,sum)
end

local function scene(floor,x,y)
  local px,py = F.pos()
  return F.grp()==101 and F.mapn()==floor and x==px and y==py and B.unlocked()
end

local function restPrompt()
  F.face("Right")
  B.tap("A")
  return B.await(function()return F.taskLive(S.Task_HandleYesNoInput)end)
end

local function clock()
  local t = S.gLocalTime
  return (((F.r16(t)*24+F.r8(t+2))*60+F.r8(t+3))*60+F.r8(t+4))
end

local function protected()
  return F.r8(F.sb1()+S.SaveBlock1.flags+0xDD8//8)&3==3
    and F.r8(F.sb2()+S.SaveBlock2.saveVersion)==16 and F.r32(F.sb2()+0xF2C)==0x444E4D41
end

local function bed()
  if not F.check("six Pokémon in the bedroom", scene(2,BED[1],BED[2]) and F.r8(S.gPartiesCount)==6 and protected()) then return false end
  local original = party()
  -- Use the original PP values as the expected result and lower current PP without touching moves.
  for i=0,5 do
    local p=mon(i)
    F.w16(p+S.Pokemon.hp, i==5 and 0 or 1)
    F.w32(p+S.Pokemon.status, i==5 and 0 or 0x40)
    local pp = wordAddress(p,1,2)
    changeWord(p, pp, (F.r32(pp) ~ F.r32(p) ~ F.r32(p+4)) & 0x80808080)
  end
  if mode=="egg" then
    local p=mon(0)
    local address=wordAddress(p,3,1)
    changeWord(p,address,(F.r32(address) ~ F.r32(p) ~ F.r32(p+4)) | 1<<30)
    F.w8(p+19,F.r8(p+19)|4)
  end
  -- Park a non-empty copy in the global PC with depleted PP to detect accidental box healing.
  local parked = box()+4+29*S.BoxPokemon.size
  for off=0,76,4 do F.w32(parked+off,F.r32(mon(1)+off)) end
  local before = party()
  local savedBox = bytes(box(),34144)
  local teams = bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)
  local respawn = bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)
  if not F.check("walk around the bedroom to the bed", F.leg(7,4) and F.leg(9,4)) then return false end
  local function played()
    local sb2=F.sb2()
    return (F.r16(sb2+0x0E)*60+F.r8(sb2+0x10))*60+F.r8(sb2+0x11)
  end
  local start, playedStart=clock(), played()
  if not F.check("A opens the bed confirmation",restPrompt()) then return false end
  F.shot("bed-confirmation")
  B.tap("B")
  F.check("cancel preserves the depleted party and box",B.await(B.unlocked) and party()==before and bytes(box(),34144)==savedBox)
  if not F.check("A opens the confirmation again",restPrompt()) then return false end
  B.tap("A")
  if not F.check("rest restores HP and status including the fainted follower",
      B.await(function()return F.r16(mon(5)+S.Pokemon.hp)>0 end)) then return false end
  F.idle(240)
  F.shot("bed-recovered")
  local returned=B.await(B.unlocked,"A")
  local elapsed, advanced = played()-playedStart, clock()-start
  F.check("rest advances the clock only by ordinary play time",
    returned and elapsed>=0 and elapsed<20 and math.abs(advanced-48*elapsed)<=48
    and start//86400==clock()//86400, "played=" .. elapsed .. ", virtual=" .. advanced)
  if mode=="egg" then
    F.check("the egg retains its identity and both egg markers",
      bytes(mon(0),8)==original:sub(1,8) and F.r8(mon(0)+19)&4~=0
      and (F.r32(wordAddress(mon(0),3,1)) ~ F.r32(mon(0)) ~ F.r32(mon(0)+4)) & (1<<30)~=0)
  else
    F.check("all six Pokémon match their original bytes after HP, PP and status recovery",party()==original)
  end
  F.check("boxes, regional teams, respawn point and money are unchanged",
    bytes(box(),34144)==savedBox and bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)==teams
    and bytes(F.sb1()+S.SaveBlock1.lastHealLocation,8)==respawn and protected() and B.amounts(5000,899999999))
  F.check("the follower is out after moving",F.leg(7,4) and F.leg(9,4) and (mode=="egg" or follower.visibleCount()==1))
  local healed=party()
  F.check("a second rest on a healthy party is free and idempotent",restPrompt()
    and (function()B.tap("A"); return B.await(B.unlocked,"A",600)end)()
    and party()==healed and B.amounts(5000,899999999))
  return F.check("Save/Continue persists the recovered party in the bedroom",
    B.saveContinue() and scene(2,BED[1],BED[2]) and party()==healed and protected())
end

-- Down the stairs of the upper floor and across the living room.
local function walkToPC()
  if not (F.leg(8,4) and F.leg(8,6) and F.leg(16,6) and F.leg(16,5) and F.leg(19,5) and F.leg(19,2)) then return false end
  F.press("Up",18)
  return B.await(function()return F.mapn()==1 and B.unlocked()end,nil,1200) and F.leg(13,3) and F.leg(13,4)
    and F.leg(10,4) and F.leg(10,5) and F.leg(9,5) and F.leg(9,9) and F.leg(PC[1],PC[2])
end

local function pcTile()
  local grid=F.r32(S.gBackupMapLayout+S.BackupMapLayout.map)
  local width=F.r32(S.gBackupMapLayout+S.BackupMapLayout.width)
  return F.r16(grid+2*((PC[2]-1+7)*width+PC[1]+7)) & 1023
end

local function storage()
  return F.taskLive(S.Task_PCMainMenu)
end

local function pc()
  if not F.check("walk from the bedroom to the PC, including the aisle with a follower",
      walkToPC() and follower.visibleCount()==1) then return end
  F.face("Up")
  local off=pcTile()
  F.shot("pc-approach")
  if not F.check("A starts the conventional PC and lights its screen",
      B.await(B.main,"A") and pcTile()==off+1) then return end
  F.idle(25)
  F.shot("pc-main-menu")
  follower.resources("chalet PC menu")
  if not F.check("storage opens with the original options",B.choose(0) and B.await(storage,"A")) then return end
  F.shot("pc-storage")
  local first = bytes(mon(0),8)
  local original = {}
  for i=0,5 do original[bytes(mon(i),8)] = bytes(mon(i),S.Pokemon.size) end
  local function firstBoxSlot() return box()+4+F.r8(box())*30*S.BoxPokemon.size end
  if not F.check("deposit the lead into the original box picker",
      B.choose(1) and B.await(function()return not F.ow() end)) then return end
  F.idle(125)
  B.tap("A",40)  -- Open the selected party member's actions.
  B.tap("A",40)  -- Deposit.
  B.tap("A",110) -- Confirm the highlighted destination box.
  if not F.check("global storage contains the deposited identity",
      B.await(function()return bytes(firstBoxSlot(),8)==first end)) then
    F.shot("deposit-state"); return
  end
  F.shot("pc-deposit")
  if not F.check("the party updates after depositing at the chalet",
      B.await(storage,"B") and F.r8(S.gPartiesCount)==5 and bytes(mon(0),8)~=first) then return end
  if not F.check("withdraw the same Pokémon from the global box",
      B.choose(2) and B.await(function()return not F.ow()end)) then return end
  F.idle(125)
  B.tap("A",40)
  B.tap("A",120)
  F.shot("pc-withdrawal")
  F.check("the withdrawn Pokémon reappears in the party only",
    B.await(storage,"B") and F.r8(S.gPartiesCount)==6 and bytes(mon(5),8)==first
    and bytes(firstBoxSlot(),8)~=first)
  for i=0,5 do
    local entry = bytes(mon(i),S.Pokemon.size)
    if entry ~= original[entry:sub(1,8)] then
      F.check("storage round trip preserves complete Pokémon records",false, "slot=" .. i)
      break
    elseif i==5 then
      F.check("storage round trip preserves complete Pokémon records",true)
    end
  end
  if not F.check("exit storage into the conventional PC menu",B.await(B.main,"B")) then return end
  if not F.check("personal PC is accessible",B.choose(1) and B.await(B.personal,"A")) then return end
  F.idle(25)
  F.shot("pc-personal")
  local items = B.choose(0) and B.await(function()return F.taskLive(S.ItemStorageMenuProcessInput)end)
  F.shot("pc-items")
  F.check("item storage opens",items)
  F.check("item storage returns to the personal PC",B.await(B.personal,"B"))
  F.check("mailbox opens and returns to the personal PC",B.choose(1)
    and B.await(function()
      return F.taskLive(S.Task_ContinueTaskAfterMessagePrints) or F.taskLive(S.Mailbox_ProcessInput)
    end) and B.await(B.personal,"B"))
  if not F.check("bank opens with the same global balance and wallet",
      B.choose(F.r8(S.sMenu+S.Menu.maxCursorPos)-1) and B.await(B.bank) and B.amounts(5000,899999999)) then return end
  F.shot("bank-balance")
  follower.resources("chalet bank menu")
  F.check("canceling the amount leaves both balances alone",B.choose(0) and B.await(B.selecting)
    and B.await(B.bank,"B") and B.amounts(5000,899999999))
  local function transfer(row)
    if not B.choose(row) or not B.await(B.selecting) then return false end
    B.tap("Up")
    B.tap("A")
    return B.await(B.confirming) and B.choose(0) and B.await(B.bank)
  end
  F.check("deposit one unit into the global account",transfer(0) and B.amounts(4999,900000000))
  F.check("withdraw one unit back into the wallet",transfer(1) and B.amounts(5000,899999999))
  F.check("a final withdrawal distinguishes the saved generation",transfer(1) and B.amounts(5001,899999998))
  F.check("bank returns to both PC menus and the monitor turns off",B.leaveBank(false)
    and pcTile()==off and scene(1,PC[1],PC[2]))
  F.check("a follower walks out again after the storage visit",
    F.leg(5,9) and F.leg(PC[1],PC[2]) and follower.visibleCount()==1)
  F.check("Save/Continue retains PC changes, ownership and the off monitor",
    B.saveContinue() and scene(1,PC[1],PC[2]) and pcTile()==off and B.amounts(5001,899999998) and protected())
  -- Exercise the vanilla post-League menu gate without modifying the saved generations.
  local clearFlag = 0x94C
  local address = F.sb1()+S.SaveBlock1.flags+clearFlag//8
  F.w8(address,F.r8(address) | 1<<(clearFlag%8))
  F.face("Up")
  F.check("Hall of Fame is available from the chalet under the existing game-clear flag",
    B.await(B.main,"A") and F.r8(S.sMenu+S.Menu.maxCursorPos)==3 and B.choose(2)
    and B.await(function()return F.cb2() == (S.CB2_DoHallOfFamePC & ~1) end))
end

local function newOwner()
  if not F.boot(100) then return false end
  for i=0,6*S.Pokemon.size-1 do F.w8(S.gParties+i,0) end
  F.w8(S.gPartiesCount,0)
  local create, buffer, context = S.ScrCmd_createmon|1, S.gStringVar4+960, S.sGlobalScriptContext
  for n,species in ipairs({131,25,123,1,4,7}) do
    local code=string.pack("<BI4BBI2I2I4B",0x23,create,0,6,species,50,0,2)
    for i=1,#code do F.w8(buffer+i-1,code:byte(i)) end
    F.w8(context,0); F.w8(context+1,1); F.w32(context+4,0)
    F.w32(context+S.ScriptCtx.scriptPtr,buffer); F.w8(S.sGlobalScriptContextStatus,0)
    if not (B.await(B.unlocked) and F.r8(S.gPartiesCount)==n) then return false end
  end
  for _,flag in ipairs({0xA4A,0xDD8,0xDD9}) do F.setFlag(flag) end
  B.put(5000,899999999)
  F.w32(F.sb2()+S.SaveBlock2.bankInterestDay,0) -- the clock jump below must not pay interest
  F.w32(F.sb2()+S.SaveBlock2.bankInterestDay+4,0)
  F.setLocalTime(11,30,5)
  return B.warp(101,2,BED[1],BED[2]) and scene(2,BED[1],BED[2])
end

F.run(function()
  if F.check("a fresh game reaches the bedroom",newOwner()) then
    local options = F.sb2()+S.SaveBlock2.optionsU16
    F.w16(options,(F.r16(options)&~7)|3)
    if bed() and mode~="egg" then pc() end
  end
  F.finish()
end)
