-- Actual A/Bag, watering animation, harvest and Save/Continue on disposable saves.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateGardenCrops")
local B = require("bank_pc_lib")(F, S)
local visuals = require("follower_interaction_lib")(F, S, B.unlocked)
local group, garden, chalet = 101, 3, 1
local CHERI, LUM, PAIL = 514, 522, 720
local marker = 0x34445247
local rows = {{5,8,3}, {22,9,3}, {4,14,4}, {22,14,4}}
local WIDTH, FIRST_X, LAST_X, FIRST_Y, LAST_Y = 30, 3, 26, 4, 17
local plots = {}
for _, bed in ipairs(rows) do
  for dy = 0,1 do
    for dx = 0,bed[3]-1 do plots[#plots+1] = {bed[1]+dx, bed[2]+dy, dy==0} end
  end
end

local function bytes(addr, n)
  local result = {}
  for i = 0,n-1 do result[i+1] = string.char(F.r8(addr+i)) end
  return table.concat(result)
end
local function crop(i)
  if i <= 3 then return F.sb1() + S.SaveBlock1.berryTrees + (124+i)*8 end
  return F.sb1() + S.SaveBlock1.privateGardenTrees + (i-4)*8
end
local function stage(i) return F.r8(crop(i)+1)&7 end
local function berry(i) return F.r8(crop(i))&127 end
local function timer(i) return F.r16(crop(i)+2)&0x3FFF end
local function yield(i) return F.r8(crop(i)+4)&31 end
local function water(i) return F.r8(crop(i)+5)>>4 end
local function signature(skip)
  local result = {}
  for i = 1,#plots do if i ~= skip then result[#result+1] = bytes(crop(i),8) end end
  return table.concat(result)
end
local function countsExcept(skip)
  local result = {}
  for i = 1,#plots do
    if i ~= skip then result[#result+1] = string.char(berry(i),stage(i),yield(i),water(i)) end
  end
  return table.concat(result)
end
local function stages(value)
  local count = 0
  for i = 1,#plots do if stage(i)==value then count = count+1 end end
  return count
end
local function at(map, x, y)
  local px,py = F.pos()
  return F.grp()==group and F.mapn()==map and B.unlocked() and (not x or (x==px and y==py))
end
local function fieldScript(code)
  local buffer, ctx = S.gStringVar4+960, S.sGlobalScriptContext
  for i=1,#code do F.w8(buffer+i-1,code:byte(i)) end
  F.w8(ctx,0); F.w8(ctx+1,1); F.w32(ctx+4,0)
  F.w32(ctx+S.ScriptCtx.scriptPtr,buffer)
  F.w8(S.sGlobalScriptContextStatus,0)
  F.idle(25)
  return B.unlocked()
end
local function minutes()
  return (F.r32(F.sb2()+0x98)*378+F.r16(F.sb2()+14))*60 + F.r8(F.sb2()+16)
end
local function clock(atMinute, syncDay)
  local hours = atMinute//60
  local rollovers = math.max(0, (hours-620)//378)
  F.w32(F.sb2()+0x98,rollovers)
  F.w32(F.sb2()+0x9C,0)
  F.w16(F.sb2()+14, hours-rollovers*378)
  F.w8(F.sb2()+16, atMinute%60)
  F.w8(F.sb2()+17,0)
  F.w8(F.sb2()+18,0)
  if syncDay then F.w32(F.sb2()+0xA4, atMinute//30) end
  return fieldScript(string.char(0x2D,2))
end
local function givePail()
  return fieldScript(string.pack("<BI2I2B",0x44,PAIL,1,2))
end

local function bagAddress(i)
  return F.r32(S.gBagPockets+3*S.BagPocket.stride) + 4*i
end
local function bagSlot(i, item, quantity)
  local addr = bagAddress(i)
  local key = F.r16(F.sb2()+S.SaveBlock2.encryptionKey)
  F.w16(addr,item)
  F.w16(addr+2,quantity~key)
end
local function quantity(item)
  for i=0,F.pocketCap(3)-1 do
    local addr = bagAddress(i)
    if F.r16(addr)==item then return F.r16(addr+2)~F.r16(F.sb2()+S.SaveBlock2.encryptionKey) end
  end
  return 0
end
local function stock(cheri, lum)
  for i=0,F.pocketCap(3)-1 do bagSlot(i,0,0) end
  if cheri>0 then bagSlot(0,CHERI,cheri) end
  if lum>0 then bagSlot(cheri>0 and 1 or 0,LUM,lum) end
end
local directions = {{0,-1,"Up"},{0,1,"Down"},{-1,0,"Left"},{1,0,"Right"}}
local function routeTo(goalX, goalY)
  local grid = F.r32(S.gBackupMapLayout+S.BackupMapLayout.map)
  local width = F.r32(S.gBackupMapLayout+S.BackupMapLayout.width)
  for _=1,240 do
    local x,y=F.pos()
    if x==goalX and y==goalY then return true end
    local occupied={}
    for i=0,15 do
      local obj=S.gObjectEvents+i*S.ObjectEvent.stride
      if F.r8(obj)&1~=0 and F.r8(obj+S.ObjectEvent.localId)~=255 then
        local ox,oy=F.rs16(obj+S.ObjectEvent.x)-7,F.rs16(obj+S.ObjectEvent.y)-7
        occupied[oy*WIDTH+ox]=true
      end
    end
    local queue, seen, first={{x,y}}, {[y*WIDTH+x]=true}, nil
    local pos=1
    while pos<=#queue do
      local node=queue[pos]
      if node[1]==goalX and node[2]==goalY then first=node[3]; break end
      for _,d in ipairs(directions) do
        local nx,ny=node[1]+d[1],node[2]+d[2]
        local index=ny*WIDTH+nx
        if nx>=FIRST_X and nx<=LAST_X and ny>=FIRST_Y and ny<=LAST_Y and not (seen[index] or occupied[index])
          and F.r16(grid+2*((ny+7)*width+nx+7))&0x0C00==0 then
          seen[index]=true
          queue[#queue+1]={nx,ny,node[3] or d[3]}
        end
      end
      pos=pos+1
    end
    if first then F.step(first) else F.idle(30) end
  end
  F.L(string.format("could not approach (%d,%d), currently (%d,%d)",goalX,goalY,F.pos()))
  return false
end

local function approach(i)
  local x,y,upper=table.unpack(plots[i])
  local targetY=upper and y-1 or y+1
  if not routeTo(x,targetY) then return false end
  F.face(upper and "Down" or "Up")
  return at(garden,x,targetY)
end
local function choiceReady() return F.taskLive(S.Task_HandleYesNoInput) end
local function choice(i)
  if not approach(i) or not B.await(choiceReady,"A",500) then return false end
  F.idle(30)
  return choiceReady()
end
local function readText(fragment)
  return B.await(function()return visuals.rawString(S.gStringVar4):find(fragment,1,true)~=nil end,nil,300)
end
local function dismiss() return B.await(B.unlocked,"B",900) end
local function openSeeds(i)
  -- Start at the top of the Berry pocket, then choose the item with real input.
  F.w16(S.gBagPosition+14,0); F.w16(S.gBagPosition+24,0)
  if not choice(i) then F.L("seed prompt did not open"); return false end
  if not B.choose(0) then F.L("seed prompt did not accept Yes"); return false end
  local opened = B.await(function()return F.cb2()==(S.CB2_BagMenuRun&~1)end,nil,550)
  if not opened then
    F.L(string.format("seed menu cb2=%08x expected=%08x item=%d unlocked=%s text=%s",
      F.cb2(),S.CB2_BagMenuRun,F.r16(S.gSpecialVar_ItemId),tostring(B.unlocked()),visuals.rawString(S.gStringVar4)))
    F.shot("seed-menu-not-open")
  end
  F.idle(30)
  return opened
end
local function plant(i,item)
  if not openSeeds(i) then return false end
  if item==LUM and quantity(CHERI)>0 then B.tap("Down",20) end
  B.tap("A",20)
  local planted = B.await(function()return stage(i)==1 end,nil,600)
  if not planted or F.r16(S.gSpecialVar_ItemId)~=item then
    F.L(string.format("planting cb2=%08x stage=%d item=%d expected item=%d text=%s",
      F.cb2(),stage(i),F.r16(S.gSpecialVar_ItemId),item,visuals.rawString(S.gStringVar4)))
    F.shot("plant-not-confirmed")
    return false
  end
  return dismiss()
end
local function pick(i, accept)
  return choice(i) and B.choose(accept and 0 or 1) and dismiss()
end
local function leave()
  if not routeTo(14,4) then return false end
  F.press("Up",18)
  return B.await(function()return at(chalet,10,2)end,nil,800)
end
local function enter()
  local x,y=F.pos()
  if (x~=10 or y~=2) and not B.warp(group,chalet,10,2) then return false end
  F.press("Up",18)
  return B.await(function()return at(garden,14,4)end,nil,800)
end

local function plottedTiles()
  local pointer=F.r32(S.gOverworldTilemapBuffer_Bg1)
  local tiles=0
  for i=0,1023 do
    local entry=F.r16(pointer+2*i)
    if entry>>12==12 and entry&1023>=836 and entry&1023<=875 then tiles=tiles+1 end
  end
  return tiles
end

-- Keep the actual input separate from text inspection to avoid swallowing a message.
local function readTextAfterA(fragment)
  F.press("A",2)
  return readText(fragment)
end

local function lifecycle()
  if not F.check("the garden opens with 28 empty plots and the garden marker",
    F.mapn()==garden and stages(0)==28 and F.r32(F.sb1()+S.SaveBlock1.privateGardenMarker)==marker) then return end
  local legacyPattern=os.getenv("PW_GARDEN_RESIDUE")
  if legacyPattern then
    F.check("migration clears both crop allocations but leaves the final eight bytes intact",
      signature()==string.rep("\0",224) and bytes(F.sb1()+S.SaveBlock1.reservedAfterPrivateGarden,8)==string.rep("\x6E",8))
    F.check("migration preserves data in all five non-garden slots without map plots",
      (function()
        for _,id in ipairs({0,57,101,104,122}) do
          if bytes(F.sb1()+S.SaveBlock1.berryTrees+8*id,8)~=string.char(0,0,0,0,0,0,0,id) then return false end
        end
        return true
      end)())
  end
  if not routeTo(9,9) then return end
  F.shot("empty")
  stock(0,0)
  F.w8(S.gStringVar4,255)
  F.check("empty soil with no seeds replies and leaves the plot empty",
    approach(1) and readTextAfterA("no BERRIES") and dismiss() and stage(1)==0)
end

local function allPlots()
  lifecycle()
  if not at(garden) then return end
  stock(35,35)
  F.check("No at the planting prompt leaves the seed and soil untouched",
    choice(1) and B.choose(1) and dismiss() and stage(1)==0 and quantity(CHERI)==35)
  F.check("B in the Berry pocket leaves the same seed and soil untouched",
    openSeeds(1) and B.await(B.unlocked,"B",850) and stage(1)==0 and quantity(CHERI)==35)
  if not F.check("plants the first plot through the original Berry pocket",
    plant(1,CHERI) and berry(1)==1 and quantity(CHERI)==34) then return end
  F.shot("planted")
  if not F.check("Wailmer Pail waters the planted stage from the plot dialogue",
    givePail() and choice(1) and B.choose(0) and dismiss() and (water(1)&1)==1) then return end
  local growthTime=minutes()+timer(1)
  F.check("the centralized clock advances the seed to the sprout",
    clock(growthTime) and stage(1)==2 and plottedTiles()>0 and (water(1)&1)==1)
  F.shot("growth")
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,PAIL)
  F.check("the registered original Wailmer Pail waters the sprout",
    approach(1) and (function() B.tap("Select",30); return B.await(function()return (water(1)&2)==2 end,nil,500) end)()
    and dismiss())
  local plantedCount=1
  for i=2,#plots do
    local item=i%2==0 and LUM or CHERI
    local before, count = countsExcept(i), quantity(item)
    local result=plant(i,item)
    if result then plantedCount=plantedCount+1 end
    -- Other planted crops may legitimately lose a whole minute during the run.
    F.check(string.format("plot %02d at (%d,%d) accepts its own seed",i,plots[i][1],plots[i][2]),
      result and countsExcept(i)==before and quantity(item)==count-1 and berry(i)==(item==LUM and 9 or 1))
    if not result then F.shot("plant-failed-"..i); return end
  end
  F.check("all 28 physical approaches worked with the original scenery and collision",plantedCount==28)
  if routeTo(9,9) then F.idle(25); F.shot("all-planted") end
  F.check("Cheri and Lum show different growth stages at the same time",
    clock(minutes()+400) and stage(1)>=3 and stage(2)==1 and stages(1)==14)
  if routeTo(9,9) then F.idle(25); F.shot("mixed-growth") end
  local before=signature()
  local now=minutes()
  F.check("repeat tick and minute rollback cannot advance or erase the planted crops",
    clock(now) and (function() before=signature(); return clock(now-1,true) end)()
    and signature()==before and F.r32(F.sb2()+0xA0)==now
    and clock(now,true) and signature()==before)
  F.check("long play-time advance matures every crop with its native berry yield",
    clock(now+120000) and stages(5)==28 and (function()
      for i=1,#plots do
        local min, max = 2, 3
        if berry(i)==9 then min,max=1,2 end
        if yield(i)<min or yield(i)>max then return false end
      end
      return true
    end)())
  local ripe=signature()
  F.check("a second long advance retains all ripe crops and their original yields",
    clock(minutes()+120000) and signature()==ripe)
  F.check("declining harvest preserves the ripe crop and bag",
    pick(1,false) and signature()==ripe and quantity(CHERI)==21)
  bagSlot(0,CHERI,999)
  F.check("a full Berry stack leaves the ripe crop and the bag untouched",
    pick(1,true) and signature()==ripe and quantity(CHERI)==999)
  for i=0,F.pocketCap(3)-1 do bagSlot(i,515+i,999) end
  F.check("a full Berry pocket without the harvested item retains the crop",
    pick(1,true) and signature()==ripe and quantity(CHERI)==0
    and quantity(515)==999 and quantity(515+F.pocketCap(3)-1)==999)
  stock(21,21)
  local count=yield(1)
  F.check("harvest deposits the exact yield once and empties one plot",
    pick(1,true) and stage(1)==0 and quantity(CHERI)==21+count and stages(5)==27)
  F.check("a harvested plot accepts a new seed with the previous water flags cleared",
    plant(1,CHERI) and water(1)==0 and quantity(CHERI)==20+count)
  F.check("all 28 crops mature again and survive a real door round trip",
    clock(minutes()+2000) and stages(5)==28 and leave() and enter() and stages(5)==28)
  if routeTo(9,10) then F.shot("mature-west") end
  if routeTo(20,10) then F.shot("mature-east") end
  F.check("mature crops remain after saving in the chalet and continuing",
    leave() and B.saveContinue() and at(chalet,10,2) and stages(5)==28)
end

local function generation(phase)
  if not F.check("fixture boots in the garden", F.mapn()==garden) then return end
  if phase=="plant" then
    stock(6,0)
    F.check("before-plant slot saves both empty plots and six berries",
      stage(1)==0 and stage(28)==0 and B.saveContinue() and quantity(CHERI)==6)
    F.check("after-plant slot saves both storage ranges and exactly four berries",
      plant(1,CHERI) and plant(28,CHERI) and B.saveContinue()
      and stage(1)==1 and stage(28)==1 and quantity(CHERI)==4)
  elseif phase=="harvest" then
    F.check("before-harvest slot contains two mature crops and four berries",
      clock(minutes()+2000) and stages(5)==2 and B.saveContinue()
      and stage(1)==5 and stage(28)==5 and quantity(CHERI)==4)
    local count=yield(1)+yield(28)
    F.check("after-harvest slot contains both yields and empty plots",
      pick(1,true) and pick(28,true) and B.saveContinue()
      and stage(1)==0 and stage(28)==0 and quantity(CHERI)==4+count)
  elseif phase=="recover-plant" then
    F.check("Continue recovers both empty plots and all six berries from the preceding slot",
      stage(1)==0 and stage(28)==0 and quantity(CHERI)==6
      and F.r32(F.sb1()+S.SaveBlock1.privateGardenMarker)==marker)
  elseif phase=="recover-harvest" then
    F.check("Continue recovers both mature crops and the bag from before harvesting",
      stage(1)==5 and stage(28)==5 and yield(1)>0 and yield(28)>0 and quantity(CHERI)==4
      and F.r32(F.sb1()+S.SaveBlock1.privateGardenMarker)==marker)
  end
end

local function phase7Growth()
  if not F.check("the 6.9 descendant opens all 28 empty plots with the initialized marker",
    at(chalet,2,8) and enter() and stages(0)==28 and F.r32(F.sb1()+S.SaveBlock1.privateGardenMarker)==marker) then return end
  stock(30,2)
  for i=1,#plots do
    if not F.check("actual planting succeeds on plot "..i, plant(i,CHERI) and berry(i)==1) then return end
  end
  if not F.check("the 28 plots consumed exactly 28 seeds", stages(1)==28 and quantity(CHERI)==2) then return end
  local nextStage = 0
  for i=1,#plots do nextStage=math.max(nextStage,timer(i)) end
  if not F.check("the shared clock sprouts all 28 Cheri plants",clock(minutes()+nextStage) and stages(2)==28) then return end
  F.shot("parcel-growth")
  if not F.check("the same clock matures all 28 plots",clock(minutes()+720) and stages(5)==28) then return end
  local count, amount = quantity(CHERI),yield(1)
  if not F.check("harvesting one ripe plant credits exactly its yield and clears only its soil",
    amount>0 and pick(1,true) and quantity(CHERI)==count+amount and stage(1)==0 and stages(5)==27) then return end
  if not F.check("the harvested plot accepts Lum and matures with the other 27 plants",
    plant(1,LUM) and clock(minutes()+4*timer(1)) and stages(5)==28 and berry(1)==9) then return end
  F.check("the 28 plants still have their mature fruit after saving inside the chalet",
    leave() and F.route({{10,3},{9,3},{9,10},{3,10}},"chalet-PC") and B.saveContinue() and stages(5)==28 and berry(1)==9)
end

local function phase7Upgrade77()
  local function protected()
    return signature()..bytes(F.sb2()+S.SaveBlock2.bankAccount,12)
      ..bytes(S.gParties,F.r8(S.gPartiesCount)*S.Pokemon.size)
  end
  local initial=protected()
  F.check("a 7.7 file keeps the mature crops, opted-out account, money and initialized egg migration",
    at(chalet,2,8) and F.money()==5002 and B.word()==0xC0000000|1041 and stages(5)==28
      and F.r8(F.sb2()+S.SaveBlock2.currentRegion+2)&8~=0)
  F.check("saving and continuing the migrated 7.7 file preserves the tested records",
    B.saveContinue() and at(chalet,2,8) and protected()==initial and F.money()==5002)
end

local function travel()
  if not F.check("all 28 ripe crops load for the regional round trip",
    at(chalet,2,8) and stages(5)==28) then return end
  local function setFlag(id)
    local addr = F.sb1()+S.SaveBlock1.flags+id//8
    F.w8(addr,F.r8(addr)|(1<<(id%8)))
  end
  setFlag(0xDD6)
  setFlag(0xA4A)
  if os.getenv("PW_PHASE7_CHAIN")=="1" then
    setFlag(0xDCF)
    setFlag(0xA4B)
    local johto = F.sb3()+S.SaveBlock3.johtoFlags+0x3F8//8
    F.w8(johto,F.r8(johto)|1)
    local introductions = F.sb2()+S.SaveBlock2.currentRegion+2
    F.w8(introductions,F.r8(introductions)|7)
  end
  for bit=251,379 do
    local addr=F.sb1()+S.SaveBlock1.dexCaught+bit//8
    F.w8(addr,F.r8(addr)|1<<(bit%8))
  end
  local hub, pass = 100, 893
  if F.itemCount(pass)==0 then fieldScript(string.pack("<BI2I2B",0x44,pass,1,2)) end
  local function partyBoxes(ignoreIdentity, walking)
    local count=F.r8(S.gPartiesCount)
    local team={}
    for i=0,count-1 do
      local addr=S.gParties+i*S.Pokemon.size
      if not ignoreIdentity and not walking then
        team[i+1]=bytes(addr,S.BoxPokemon.size)
      else
        -- World travel can assign IDs to the legacy members on first departure.
        -- Compare every other bit, allowing the corresponding checksum update.
        local key=F.r32(addr)~F.r32(addr+4)
        local personality=F.r32(addr)%24
        local masks=ignoreIdentity and {{0xFC000000,0xE0000000,0xC0000000},{0,0x3800F800,0},{0,0,0},{0,0,1<<28}}
          or {{0,0,0xFF00},{0,0,0},{0,0,0},{0,0,0}}
        local data={bytes(addr,28),bytes(addr+30,2)}
        for sub=0,3 do
          local offset=F.r8(S.sSubstructOffsets+sub*24+personality)
          for word=0,2 do
            local raw=F.r32(addr+32+offset*12+word*4)~key
            data[#data+1]=string.pack("<I4",raw&~masks[sub+1][word+1])
          end
        end
        team[i+1]=table.concat(data)
      end
    end
    return table.concat(team)
  end
  local checkParty=os.getenv("PW_GARDEN_TRAVEL_PARTY")=="1"
  local beforeHub=checkParty and partyBoxes(true)
  local checkBank=os.getenv("PW_GARDEN_TRAVEL_BANK")=="1"
  local function bankState()
    return bytes(F.sb2()+S.SaveBlock2.bankAccount,4)..bytes(F.sb2()+S.SaveBlock2.bankInterestDay,8)
  end
  local beforeBank=checkBank and bankState()
  local checkDaycare=os.getenv("PW_GARDEN_TRAVEL_DAYCARE")=="1"
  local function daycareState()
    local shared=F.sb1()+S.SaveBlock1.daycare
    local single=F.sb3()+S.SaveBlock3.route5DayCareMon
    local pending=F.r32(shared+280)
    local flag=F.r8(F.sb1()+S.SaveBlock1.flags+0x86//8)&(1<<(0x86%8))
    return bytes(shared,136)..bytes(shared+140,136)..bytes(single,136)..string.pack("<I4B",pending,flag),
      { F.r32(shared+136), F.r32(shared+276), F.r32(single+136) }, pending~=0 and flag~=0
      and F.r32(shared)~=0 and F.r32(shared+140)~=0 and F.r32(single)~=0
  end
  local beforeDaycare, stepsBefore, pending=daycareState()
  local function checkDaycareAfter(label)
    if not checkDaycare then return end
    local records, steps = daycareState()
    F.check(label.." preserves both daycare banks and the same pending egg",
      records==beforeDaycare and steps[1]>=stepsBefore[1] and steps[2]>=stepsBefore[2] and steps[3]>=stepsBefore[3])
    stepsBefore=steps
  end
  if checkDaycare and not F.check("both daycare banks are occupied and an egg is pending before travel",pending) then return end
  local original = signature()
  local function toHub()
    F.w16(F.sb1()+S.SaveBlock1.registeredItem,pass)
    B.tap("Select",65)
    -- This is a paginated field-item prompt, separate from script Yes/No.
    for _=1,24 do
      local cursor=F.mcur()
      B.tap("Up",12)
      if F.mcur()~=cursor then
        return B.choose(0) and B.await(function()return F.grp()==hub and B.unlocked()end,"A",1600)
      end
      B.tap("A",35)
    end
    F.shot("hub-pass-failed")
    return false
  end
  local function gate(x,region)
    if not F.route({{16,4},{x,4},{x,3}},"travel-gate") then return false end
    F.face("Up")
    local function gateMenu() return B.main() or choiceReady() end
    if not B.await(gateMenu,"A",900) then
      F.shot("gate-no-prompt-"..region)
      return false
    end
    F.idle(22)
    if not B.choose(0) then return false end
    local ready=function()return F.grp()~=hub and B.unlocked()end
    for _=1,100 do
      if ready() then break end
      if gateMenu() then F.idle(18); B.choose(0) else B.tap("A",20) end
    end
    F.shot("gate-"..region)
    return ready() and F.r8(S.gCurrentRegion)==region and signature()==original
  end
  if not F.check("actual Hub Pass opens the transit hub with the same crops", toHub() and signature()==original) then return end
  checkDaycareAfter("Hub Pass")
  if checkParty then F.check("first departure changes only legacy identities and their checksums",partyBoxes(true)==beforeHub) end
  local beforeTeam=checkParty and partyBoxes()
  -- The longer route back into the garden can award ordinary walking friendship.
  local beforeWalk=checkParty and partyBoxes(false,true)
  if not F.check("real Johto gate and return preserve every crop byte", gate(16,2) and toHub() and signature()==original) then return end
  checkDaycareAfter("Johto trip")
  if checkBank then F.check("Johto departure and return retain bank balance and interest day",bankState()==beforeBank) end
  if checkParty then F.check("Johto trip preserves the original and edited boxed Pokémon records",partyBoxes()==beforeTeam) end
  if not F.check("real Kanto gate and return preserve every crop byte", gate(11,1) and toHub() and signature()==original) then return end
  checkDaycareAfter("Kanto trip")
  if checkBank then F.check("Kanto departure and return retain bank balance and interest day",bankState()==beforeBank) end
  if checkParty then F.check("Kanto trip preserves the original and edited boxed Pokémon records",partyBoxes()==beforeTeam) end
  F.check("real Hoenn gate and the garden door preserve all mature crops",
    gate(21,3) and B.warp(group,chalet,3,10) and enter() and signature()==original)
  checkDaycareAfter("Hoenn return")
  if checkBank then
    F.check("after Hoenn return the chalet bank shows the same balance and keeps the interest day",
      leave() and F.route({{10,3},{9,3},{9,10},{3,10}},"chalet-PC") and B.openBank(false,"Down") and B.await(B.bank) and bankState()==beforeBank)
  end
  if checkParty then
    local current=partyBoxes(false,true)
    if current~=beforeWalk then
      for i=1,#current do
        if current:byte(i)~=beforeWalk:byte(i) then
          F.L(string.format("party byte %d: %02X -> %02X",i,beforeWalk:byte(i),current:byte(i)))
        end
      end
    end
    F.check("Hoenn return preserves the original and edited Pokémon records aside from walking friendship",
      partyBoxes()==beforeTeam or os.getenv("PW_PHASE7_CHAIN")=="1" and current==beforeWalk)
  end
  if os.getenv("PW_PHASE7_CHAIN")=="1" then
    F.check("Save/Continue keeps the traveled party, plants, bank and pending nursery records",
      B.leaveBank(false) and at(chalet,2,8) and B.saveContinue() and signature()==original
        and daycareState()==beforeDaycare and bankState()==beforeBank and partyBoxes(false,true)==beforeWalk)
  end
end

local function regionalCrops()
  -- The warp only sets up the approach tile. The original BerryTreeScript
  -- handles both A prompts, inventory operations and the next planted stage.
  local targets = {
    {0,17,24,3,2,"Hoenn"},
    {75,3,23,39,100,"Johto"},
    {37,29,13,7,108,"Kanto"},
  }
  for _,target in ipairs(targets) do
    local mapGroup,map,x,y,id,name = table.unpack(target)
    local reached=B.warp(mapGroup,map,x,y)
    if not F.check(name.." reaches an original berry tree approach",reached) then return end
    stock(6,0)
    local function address() return F.sb1()+S.SaveBlock1.berryTrees+8*id end
    F.w32(address(),1 | (0x85<<8) | (180<<16))
    F.w32(address()+4,2)
    local before=signature()
    F.face("Up")
    local prompted=B.await(choiceReady,"A",600)
    F.idle(30)
    F.check(name.." original harvest gives its yield and leaves private crops intact",
      prompted and B.choose(0) and dismiss() and F.r8(address())&127==0
      and quantity(CHERI)==8 and signature()==before)
    -- Let the original post-harvest sparkle finish before opening the soil.
    F.idle(120)
    F.face("Up")
    F.w16(S.gBagPosition+14,0); F.w16(S.gBagPosition+24,0)
    local plantPrompt=B.await(choiceReady,"A",600)
    F.idle(30)
    local opened=plantPrompt and B.choose(0)
      and B.await(function()return F.cb2()==(S.CB2_BagMenuRun&~1)end,nil,550)
    F.idle(30)
    if opened then B.tap("A",20) end
    local replanted=opened and B.await(function()return F.r8(address()+1)&7==1 end,nil,800)
      and dismiss() and quantity(CHERI)==7 and signature()==before
    F.check(name.." original soil replants from the Berry pocket",replanted,
      string.format("prompt=%s menu=%s stage=%d bag=%d cb2=%08x text=%s", tostring(plantPrompt),
        tostring(opened), F.r8(address()+1)&7, quantity(CHERI), F.cb2(), visuals.rawString(S.gStringVar4)))
    if not replanted then F.shot(name.."-replant") end
  end
end

F.run(function()
  local mode=os.getenv("PW_GARDEN_CROPS_CASE") or "fresh"
  if mode=="fresh" then
    -- The default case needs no save: a new game with the island owned, in the enlarged garden.
    if F.check("a fresh game reaches the field", F.boot(100)) then
      for _,flag in ipairs({0xA4A,0xDD8,0xDD9}) do F.setFlag(flag) end
      F.setLocalTime(11,30,5)
      if F.check("the garden opens", B.warp(group,garden,14,4) and at(garden,14,4)) then allPlots() end
    end
  elseif F.check("boots through actual Continue", F.boot(nil,true)) then
    if mode=="plots" then allPlots()
    elseif mode=="phase7-growth" then phase7Growth()
    elseif mode=="phase7-upgrade-77" then phase7Upgrade77()
    elseif mode=="travel" then travel()
    elseif mode=="regional" then regionalCrops()
    else generation(mode) end
  end
  F.finish()
end)
