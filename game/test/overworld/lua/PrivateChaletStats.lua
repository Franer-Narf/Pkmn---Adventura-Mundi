-- Controller-driven exercise of the chalet sign, the shared editor and the portable item.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "PrivateChaletStats")
local B = require("bank_pc_lib")(F, S)
local follower = require("follower_interaction_lib")(F, S, B.unlocked)
local mode = os.getenv("PW_CHALET_STATS_CASE") or "fresh"
local X, Y = 17, 3 -- in front of the console
local changer = 892
local order = {0, 1, 2, 4, 5, 3} -- Menu order against the stored HP/Atk/Def/Spe/SpA/SpD order.

local function bytes(addr, n)
  local result = {}
  for i = 0,n-1 do result[i+1] = string.char(F.r8(addr+i)) end
  return table.concat(result)
end

local function mon(slot) return S.gParties + slot*S.Pokemon.size end
local function crop(i)
  if i < 3 then return F.sb1()+S.SaveBlock1.berryTrees+(125+i)*8 end
  return F.sb1()+S.SaveBlock1.privateGardenTrees+(i-3)*8
end
local function crops()
  local data, mature = {}, 0
  for i=0,27 do
    data[i+1]=bytes(crop(i),8)
    if F.r8(crop(i)+1)&7==5 then mature=mature+1 end
  end
  return table.concat(data),mature
end
local function at(floor,x,y)
  local px,py=F.pos()
  return F.grp()==101 and F.mapn()==floor and x==px and y==py and B.unlocked()
end
local function wordAddress(p, sub, word)
  local offset = F.r8(S.sSubstructOffsets + sub*24 + F.r32(p)%24)
  return p + 32 + offset*12 + word*4
end
local function readWord(p, sub, word)
  return F.r32(wordAddress(p,sub,word)) ~ F.r32(p) ~ F.r32(p+4)
end
local function setWord(p, sub, word, val)
  local key = F.r32(p) ~ F.r32(p+4)
  F.w32(wordAddress(p,sub,word), val ~ key)
  local sum=0
  for i=0,11 do
    local entry = F.r32(p+32+4*i) ~ key
    sum=(sum+(entry&65535)+(entry>>16))&65535
  end
  F.w16(p+28,sum)
end
local function stat(p, iv, i)
  local index=order[i]
  if iv then return (readWord(p,3,1)>>(5*index))&31 end
  return (readWord(p,2,index//4)>>(8*(index%4)))&255
end
local function matches(p,iv,expected)
  for i,v in ipairs(expected) do if stat(p,iv,i)~=v then return false end end
  return true
end
local function stats(p,iv)
  local values={}
  for i=1,6 do values[i]=stat(p,iv,i) end
  return table.concat(values,",")
end
local function protected(p)
  -- Compare all non-editable data, including the secure substructures and HT bits.
  local data = {bytes(p,28),string.pack("<I2", F.r16(p+30)&0xF000)}
  for sub=0,3 do
    for word=0,2 do
      local value=readWord(p,sub,word)
      if sub==2 and word==0 then value=0 end
      if sub==2 and word==1 then value=value&0xFFFF0000 end
      if sub==3 and word==1 then value=value&0xC0000000 end
      data[#data+1]=string.pack("<I4",value)
    end
  end
  data[#data+1]=bytes(p+80,6) -- Status, level and mail, before HP and the derived stats.
  return table.concat(data)
end
local function prepMon(p,hp)
  setWord(p,2,0,0)
  setWord(p,2,1,readWord(p,2,1)&0xFFFF0000)
  setWord(p,3,1,(readWord(p,3,1)&0xC0000000)|0x1EF7BDEF) -- IV 15 in all six.
  F.w16(p+S.Pokemon.hp,hp)
  F.w16(p+30,(F.r16(p+30)&0xF000)|(F.r16(p+S.Pokemon.maxHP)-hp))
end
local function taskData(fn)
  for i=0,15 do
    local p=S.gTasks+i*S.Task.stride
    if F.r8(p+S.Task.isActive)~=0 and F.r32(p+S.Task.func)&~1==fn then return p+S.Task.data end
  end
end
local function editor() return taskData(S.Task_EvIvChangerHandleInput) end
local function picker() return F.taskLive(S.Task_HandleChooseMonInput) end
local function page() return editor() and F.r16(editor()+2) end
local function row() return editor() and F.r16(editor()) end
local function slot() return F.r8(S.gPartyMenu+9) end
local function draft(iv,i) return editor() and F.r16(editor()+6+2*(i-1+(iv and 6 or 0))) end
local function setTarget(i, n)
  for _=1,6 do
    if row()==i-1 then break end
    B.tap("Down",4)
  end
  if row()~=i-1 then return false end
  for _=1,35 do
    local delta=n-draft(page()==1,i)
    if delta==0 then return true end
    local dir=delta>0 and "Right" or "Left"
    if math.abs(delta)>10 then
      for _=1,300 do
        if math.abs(n-draft(page()==1,i))<=10 then break end
        F.press(dir,1)
      end
      F.idle(5)
    else B.tap(dir,3) end
  end
  return false
end
local function selectSlot(target)
  for _=1,10 do
    if slot()==target then
      B.tap("A",20)
      return true
    end
    B.tap("Down",9)
  end
  return false
end
local function moveToConsole()
  if not at(2,X,Y) and not B.warp(101,2,X,Y) then return false end
  -- The desk is solid, so facing it cannot cause a step.
  F.face("Up")
  return at(2,X,Y)
end
local function openConsole()
  return moveToConsole() and B.await(picker,"A",600) and (function() F.idle(32); return picker() end)()
end
local function closeEditor(key)
  B.tap(key,25)
  return B.await(function()return picker() and not editor()end,nil,240)
end
local function home()
  B.tap("B",35)
  return B.await(function()return at(2,X,Y)end,nil,650)
end

local function daycareExclusion()
  local shared=F.sb1()+S.SaveBlock1.daycare
  local single=F.sb3()+S.SaveBlock3.route5DayCareMon
  local deposited={ [F.r32(shared)]=true, [F.r32(shared+140)]=true, [F.r32(single)]=true }
  local function records()
    local common=F.sb1()+S.SaveBlock1.daycare
    local separate=F.sb3()+S.SaveBlock3.route5DayCareMon
    return bytes(common,136)..bytes(common+140,136)..bytes(separate,136)
  end
  local before=records()
  if not F.check("the domestic console opens with three deposits and a pending egg",
    F.r32(shared)~=0 and F.r32(shared+140)~=0 and F.r32(single)~=0 and F.r32(shared+280)~=0 and openConsole()) then return end
  local count=F.r8(S.gPartiesCount)
  for index=0,count-1 do
    local pid=F.r32(mon(index))
    if not F.check("console slot "..index.." selects only its active Pokémon",
      not deposited[pid] and selectSlot(index) and page()==0 and slot()==index
        and draft(true,1)==stat(mon(index),true,1) and closeEditor("B")) then return end
  end
  local returned=home()
  F.check("returning from the console keeps both daycare banks unchanged",
    returned and records()==before, string.format("returned=%s records unchanged=%s", tostring(returned), tostring(records()==before)))
end

local function phase7Edit()
  local p = mon(0)
  local initial = protected(p)
  local iv = stat(p,true,1)==31 and 30 or stat(p,true,1)+1
  local ev = stat(p,false,1)+1
  if not F.check("the original bedroom console opens with all 28 mature crops",
    select(2,crops())==28 and openConsole() and selectSlot(0) and page()==0) then return end
  if not F.check("the controller selects a new HP EV and a new HP IV for the same lead",
    setTarget(1,ev) and (function() B.tap("Start"); return page()==1 and setTarget(1,iv) end)()) then return end
  F.shot("domestic-iv-and-ev")
  if not F.check("the editor commits both numbers and keeps the individual's other data",
    closeEditor("A") and stat(p,true,1)==iv and stat(p,false,1)==ev and protected(p)==initial and home()) then return end
  F.check("both edits persist on the continued file beside the garden and daycare",
    B.warp(101,1,9,6) and B.saveContinue() and stat(p,true,1)==iv and stat(p,false,1)==ev
      and protected(p)==initial and select(2,crops())==28 and F.r32(F.sb1()+S.SaveBlock1.daycare+280)~=0)
end

local function runConsole()
  if not F.check("the house opens on the current save version",
    F.grp()==101 and F.r8(F.sb2()+S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION) then return end
  local initialCrops=crops()
  B.put(5000,40) -- under 50 the bank pays no interest, whatever the test clock does
  local cash, bank=F.money(),B.word()
  local count=F.r8(S.gPartiesCount)
  if not F.check("the party has at least three members to exercise the editor",count>=3) then return end
  -- Duplicate the visible details and PID/OT, preserving the second mon's individual identity.
  local masks={{0,0,0xFC000000},{0,1,0xE0000000},{0,2,0xC0000000},{1,1,0x3800F800},{3,2,1<<28}}
  local ids={}
  for i,coords in ipairs(masks) do ids[i]=readWord(mon(1),coords[1],coords[2])&coords[3] end
  for i=0,S.Pokemon.size-4,4 do F.w32(mon(1)+i,F.r32(mon(0)+i)) end
  for i,c in ipairs(masks) do setWord(mon(1),c[1],c[2],(readWord(mon(1),c[1],c[2])&~c[3])|ids[i]) end
  prepMon(mon(0),7)
  prepMon(mon(1),0)
  F.w32(mon(0)+S.Pokemon.status,0x40)
  F.w8(mon(0)+27,(F.r8(mon(0)+27)&15)|0x60) -- Seed a status without editing it through the console.
  -- Mark Sp. Def as hyper trained to verify that the raw IV can change without altering the flag.
  setWord(mon(0),1,2,readWord(mon(0),1,2)|0x80000000)
  setWord(mon(2),3,1,readWord(mon(2),3,1)|(1<<30))
  F.w8(mon(2)+19,F.r8(mon(2)+19)|4)
  local egg=bytes(mon(2),S.Pokemon.size)
  local duplicate=bytes(mon(1),S.Pokemon.size)
  local intact=protected(mon(0))
  local hoenn=F.sb1()+S.SaveBlock1.flags
  F.w8(hoenn+0x94F//8,F.r8(hoenn+0x94F//8)&0x7F)
  F.w8(hoenn+0x950//8,F.r8(hoenn+0x950//8)&0x80)
  if not F.check("walk to the original bedroom console without the portable item or Hoenn badges",
      moveToConsole() and F.itemCount(changer)==0) then F.shot("approach-failed"); return end
  F.shot("bedroom-console")
  if not F.check("save the pre-edit generation in the original bedroom",B.saveContinue() and at(2,X,Y)) then return end
  duplicate=bytes(mon(1),S.Pokemon.size)
  egg=bytes(mon(2),S.Pokemon.size)
  intact=protected(mon(0))
  -- The explanations return to the menu, which B closes.
  F.face("Up")
  local menu = B.await(B.main,"A",600)
  F.idle(30); F.shot("console-menu")
  for row,name in ipairs({"what are IVs","what are EVs","how it works"}) do
    local pages = 0
    menu = menu and B.choose(row) and B.await(function() return not B.main() end)
    while menu and pages < 20 do
      F.idle(200)
      if B.main() then break end
      pages = pages + 1
      F.shot("console-" .. row .. "-" .. pages)
      B.tap("A", 4)
    end
    menu = F.check("the console explains " .. name, menu and B.main() and pages > 0, "pages=" .. pages)
  end
  if not F.check("B leaves the console menu",menu and B.await(B.unlocked,"B",600) and at(2,X,Y)) then return end
  if not F.check("A opens the ordinary selector at the chalet without the portable item",
    openConsole() and slot()==0 and F.itemCount(changer)==0) then F.shot("open-failed"); return end
  F.check("egg cannot enter the editor and is byte-identical",selectSlot(2) and picker() and not editor()
    and bytes(mon(2),S.Pokemon.size)==egg)
  if not F.check("the first of two identical-looking entries opens the shared EV window",
    selectSlot(0) and page()==0 and F.r16(editor()+4)==1) then return end
  local before=bytes(mon(0),S.Pokemon.size)
  B.tap("Select",15)
  F.check("balanced allocation previews six 85s without writing the Pokémon",
    draft(false,1)==85 and draft(false,6)==85 and bytes(mon(0),S.Pokemon.size)==before)
  F.shot("balanced-preview")
  F.check("B discards the balanced draft",closeEditor("B") and bytes(mon(0),S.Pokemon.size)==before)
  if not F.check("selecting the same slot again starts a fresh draft",selectSlot(0) and draft(false,1)==0) then return end
  B.tap("Start")
  F.check("B also discards a pending IV change", page()==1 and setTarget(1,31)
    and closeEditor("B") and bytes(mon(0),S.Pokemon.size)==before)
  if not (selectSlot(0) and page()==0) then return end
  local evs={240,200,40,20,7,3}
  for i,value in ipairs(evs) do
    if not F.check("set EV row "..i,setTarget(i,value)) then return end
  end
  B.tap("Right")
  F.check("the overall 510 cap prevents adding another EV",draft(false,6)==3)
  if not F.check("shedding 12 EVs allows transferring them to the individual cap",
    setTarget(2,188) and setTarget(1,252)) then return end
  F.shot("ev-total-510")
  F.check("the individual cap prevents going from 252 to 253",setTarget(6,1) and setTarget(1,252)
    and (function()B.tap("Right");return draft(false,1)==252 end)())
  F.check("the individual minimum rejects negative EVs",setTarget(6,0)
    and (function()B.tap("Left");return draft(false,6)==0 end)() and setTarget(6,3))
  B.tap("Start")
  if not F.check("START changes to IV while retaining the EV draft",page()==1 and draft(false,1)==252) then return end
  local ivs={31,0,10,20,5,30}
  for i,value in ipairs(ivs) do
    if not F.check("set IV row "..i,setTarget(i,value)) then return end
  end
  F.check("IV edges clamp at 0 and 31",setTarget(2,0) and (function()B.tap("Left");return draft(true,2)==0 end)()
    and setTarget(1,31) and (function()B.tap("Right");return draft(true,1)==31 end)())
  F.shot("individual-ivs")
  F.check("all draft changes remain isolated before confirmation",bytes(mon(0),S.Pokemon.size)==before)
  local oldMax=F.r16(mon(0)+S.Pokemon.maxHP)
  F.check("A commits the twelve changes only to the selected slot",closeEditor("A")
    and matches(mon(0),true,ivs) and matches(mon(0),false,{252,188,40,20,7,3})
    and bytes(mon(1),S.Pokemon.size)==duplicate and bytes(mon(2),S.Pokemon.size)==egg,
    stats(mon(0),false) .. " / " .. stats(mon(0),true))
  F.check("non-stat data is identical, and a max-HP increase grants no current HP",
    protected(mon(0))==intact and F.r16(mon(0)+S.Pokemon.maxHP)>oldMax and F.r16(mon(0)+S.Pokemon.hp)==7)
  local first=bytes(mon(0),S.Pokemon.size)
  if not F.check("the second lookalike is independently selectable despite being fainted",selectSlot(1) and page()==0
    and draft(false,1)==0) then return end
  local second=protected(mon(1))
  B.tap("Select",15)
  F.check("confirming the balanced draft commits 510 EVs without reviving the selected mon",
    closeEditor("A") and matches(mon(1),false,{85,85,85,85,85,85}) and protected(mon(1))==second
    and F.r16(mon(1)+S.Pokemon.hp)==0 and bytes(mon(0),S.Pokemon.size)==first)
  if not F.check("leaving the selector resumes the bedroom with one companion",
    home() and F.step("Down") and F.step("Up") and follower.visibleCount()==1) then return end
  follower.resources("return to bedroom")
  -- A second edit decreases max HP. Start at the current maximum to exercise the clamp.
  oldMax=F.r16(mon(0)+S.Pokemon.maxHP)
  F.w16(mon(0)+S.Pokemon.hp,oldMax)
  F.w16(mon(0)+30,F.r16(mon(0)+30)&0xF000)
  if not F.check("the same machine can be reused without cost",openConsole() and selectSlot(0) and page()==0) then return end
  follower.resources("domestic EV IV window")
  F.check("reducing max HP clamps current HP to the new legal maximum",
    setTarget(1,0) and closeEditor("A") and F.r16(mon(0)+S.Pokemon.maxHP)<oldMax
    and F.r16(mon(0)+S.Pokemon.hp)==F.r16(mon(0)+S.Pokemon.maxHP) and protected(mon(0))==intact)
  if not home() then return end
  first=bytes(mon(0),S.Pokemon.size)
  F.check("saving and continuing the edited 7.4 file keeps both edits and all crops",
    B.saveContinue() and at(2,X,Y) and bytes(mon(0),S.Pokemon.size)==first
    and matches(mon(1),false,{85,85,85,85,85,85}) and crops()==initialCrops and F.money()==cash and B.word()==bank)
end

local function runRecovery()
  if not F.check("Continue selects the older bedroom save",
    at(2,X,Y) and matches(mon(0),false,{0,0,0,0,0,0}) and matches(mon(1),false,{0,0,0,0,0,0})
    and matches(mon(0),true,{15,15,15,15,15,15}) and F.r16(mon(0)+S.Pokemon.hp)==7 and select(2,crops())==28) then return end
  local flag=F.sb1()+S.SaveBlock1.flags+0xDD9//8
  F.w8(flag,F.r8(flag)&~(1<<(0xDD9%8)))
  F.face("Up")
  B.tap("A",35)
  F.check("the bedroom console is unavailable without the property flag",at(2,X,Y) and not picker())
end

local function runPC()
  local selected=bytes(mon(0),S.Pokemon.size)
  local cropData=crops()
  local function storage() return F.taskLive(S.Task_PCMainMenu) end
  local function target(i)
    local box=F.r32(S.gPokemonStoragePtr)
    return box+4+(F.r8(box)*30+i)*S.BoxPokemon.size
  end
  if not F.check("loads the edited mon from the newer bedroom generation",
    at(2,X,Y) and matches(mon(0),false,{0,188,40,20,7,3}) and matches(mon(0),true,{31,0,10,20,5,30})) then return end
  if not F.check("walk downstairs and open the conventional home PC",
    F.route({{17,5},{12,5},{12,6},{8,6},{8,9}},"to-corridor")
    and (function() F.press("Down",30); return B.await(function()return at(7,2,2) and B.unlocked()end)end)()
    and F.route({{2,4},{18,4},{18,3}},"to-stairs")
    and (function() F.press("Up",18); return B.await(function()return at(1,18,2) and B.unlocked()end)end)()
    and F.route({{18,3},{9,3},{9,10},{3,10}},"downstairs-PC")
    and (function() F.face("Down");return B.await(B.main,"A")end)()) then return end
  if not F.check("enter the PC deposit action through its ordinary menu",
    B.choose(0) and B.await(storage,"A") and B.choose(1)
    and B.await(function()return not F.ow()end)) then return end
  F.idle(125)
  B.tap("A",40); B.tap("A",40); B.tap("A",110)
  local deposited
  if not F.check("the box receives the edited individual and both sets of stats",
    B.await(function()
      for i=0,29 do
        if bytes(target(i),80)==selected:sub(1,80) then deposited=i; return true end
      end
      return false
    end)) then
    F.shot("deposit-failed"); return
  end
  F.shot("PC-deposit")
  if not F.check("choose withdrawal from the same global PC",B.await(storage,"B") and B.choose(2)
    and B.await(function()return not F.ow()end)) then return end
  F.idle(125)
  for _=1,deposited%6 do B.tap("Right",16) end
  for _=1,deposited//6 do B.tap("Down",16) end
  B.tap("A",40);B.tap("A",120)
  if not F.check("withdrawal preserves the edited boxed record and the recomputed stats",
    B.await(storage,"B") and (function()
      local last=mon(F.r8(S.gPartiesCount)-1)
      return bytes(last,80)==selected:sub(1,80) and bytes(last+86,14)==selected:sub(87,100)
        and bytes(target(deposited),8)~=selected:sub(1,8)
    end)()) then F.shot("withdraw-failed");return end
  F.check("end at the Home PC with the edited party and crops saved",
    B.await(function()return at(1,2,8)end,"B",900) and crops()==cropData and B.saveContinue() and at(1,2,8))
end

local function runPortable()
  if not F.check("approach the unchanged badge curator in the hub",B.warp(100,0,22,8)) then return end
  local script = {}
  for _,item in ipairs({690,691,692,693,874,893}) do
    if F.itemCount(item)==0 then script[#script+1]=string.pack("<BI2I2",0x44,item,1) end
  end
  local code=table.concat(script)..string.char(2)
  local buffer, ctx=S.gStringVar4+960,S.sGlobalScriptContext
  for i=1,#code do F.w8(buffer+i-1,code:byte(i)) end
  F.w8(ctx,0);F.w8(ctx+1,1);F.w32(ctx+4,0)
  F.w32(ctx+S.ScriptCtx.scriptPtr,buffer)
  F.w8(S.sGlobalScriptContextStatus,0)
  F.idle(30)
  local flags=F.sb1()+S.SaveBlock1.flags
  F.w8(flags+0x94F//8,F.r8(flags+0x94F//8)|0x80)
  F.w8(flags+0x950//8,F.r8(flags+0x950//8)|0x7F)
  local johto=F.sb3()+S.SaveBlock3.johtoFlags+0x3F8//8
  F.w8(johto,0xFF)
  local function kanto(last)
    for i=0,7 do
      local id=0xA4B+i
      local addr=flags+id//8
      local bit=1<<(id%8)
      F.w8(addr,(F.r8(addr)&~bit)|((i<7 or last) and bit or 0))
    end
  end
  local function talk()
    F.face("Up")
    if not B.await(B.main,"A",600) then return false end
    B.tap("B",30) -- Decline the offer to tour the hub.
    return B.await(B.unlocked,"A",1400)
  end
  kanto(false)
  if not F.check("the real curator withholds the portable item at 23 badges",talk() and F.itemCount(changer)==0) then
    F.shot("curator-23");return
  end
  kanto(true)
  if not F.check("the real curator grants the portable item at 24 badges",talk() and F.itemCount(changer)==1) then
    F.shot("curator-24");return
  end
  F.w16(F.sb1()+S.SaveBlock1.registeredItem,changer)
  B.tap("Select",65)
  if not F.check("the registered item opens the original party picker",B.await(picker,nil,850)) then return end
  F.idle(24)
  if not F.check("the portable EV window keeps its original mode",selectSlot(0) and page()==0 and F.r16(editor()+4)==0) then return end
  F.shot("portable")
  follower.resources("portable EV IV window")
  B.tap("Start")
  local initial=stat(mon(0),true,1)
  F.check("the portable START toggle and immediate one-point edit still work",page()==1
    and (function()B.tap(initial==0 and "Right" or "Left");return stat(mon(0),true,1)==(initial==0 and 1 or initial-1)end)())
  F.check("B exits the item editor and returns to the hub with the same item",
    closeEditor("B") and (function()B.tap("B");return B.await(B.unlocked,nil,800)end)() and F.itemCount(changer)==1)
  B.tap("Start",55)
  local function bagReady() return F.cb2()==S.CB2_BagMenuRun end
  if not F.check("the same item is available in the normal Bag",F.selectStartIcon(2)
    and (function()B.tap("A",65);return B.await(bagReady,nil,750)end)()) then return end
  F.idle(25)
  local pocket=4
  for _=1,5 do
    if F.r8(S.gBagPosition+5)==pocket then break end
    B.tap("Left",36)
  end
  if F.r8(S.gBagPosition+5)~=pocket then F.shot("bag-pocket");return end
  local function selectedItem()
    local cursor=F.r16(S.gBagPosition+8+pocket*2)
    local scroll=F.r16(S.gBagPosition+18+pocket*2)
    local entries=F.r32(S.gBagPockets+pocket*S.BagPocket.stride)
    return F.r16(entries+(cursor+scroll)*4)
  end
  for _=1,24 do
    if selectedItem()==changer then break end
    B.tap("Down",12)
  end
  if not F.check("Bag Use goes to the same portable editor",
    selectedItem()==changer and (function()B.tap("A",30);B.tap("A",55);return B.await(picker,nil,850)end)()
    and (function()F.idle(25);return selectSlot(0)end)() and page()==0 and F.r16(editor()+4)==0) then
    F.shot("bag-use-failed");return
  end
  F.check("leaving the Bag route returns to the Bag",closeEditor("B")
    and (function()B.tap("B",55);return B.await(bagReady,nil,750)end)() and F.itemCount(changer)==1)
end

local function newOwner()
  if not F.boot(100) then return false end
  for i=0,6*S.Pokemon.size-1 do F.w8(S.gParties+i,0) end
  F.w8(S.gPartiesCount,0)
  local create, buffer, context = S.ScrCmd_createmon|1, S.gStringVar4+960, S.sGlobalScriptContext
  for n,species in ipairs({131,25,123}) do
    local code=string.pack("<BI4BBI2I2I4B",0x23,create,0,6,species,50,0,2)
    for i=1,#code do F.w8(buffer+i-1,code:byte(i)) end
    F.w8(context,0); F.w8(context+1,1); F.w32(context+4,0)
    F.w32(context+S.ScriptCtx.scriptPtr,buffer); F.w8(S.sGlobalScriptContextStatus,0)
    if not (B.await(B.unlocked) and F.r8(S.gPartiesCount)==n) then return false end
  end
  for _,flag in ipairs({0xA4A,0xDD8,0xDD9}) do F.setFlag(flag) end
  F.setLocalTime(11,30,5)
  return B.warp(101,2,X,Y) and at(2,X,Y)
end

F.run(function()
  if mode=="fresh" then
    -- The default case needs no save: a new game with the island owned and three Pokémon.
    if F.check("a fresh game reaches the house",newOwner()) then runConsole() end
  elseif F.check("boots through actual Continue",F.boot(nil,true)) then
    if mode=="recovery" then runRecovery()
    elseif mode=="pc" then runPC()
    elseif mode=="portable" then runPortable()
    elseif mode=="daycare" then daycareExclusion()
    elseif mode=="phase7" then phase7Edit()
    else runConsole() end
  end
  F.finish()
end)
