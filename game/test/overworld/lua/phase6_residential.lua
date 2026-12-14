-- One continuous account -> purchases -> ferry -> domestic services -> ferry itinerary.
return function(F, S, B, map, restore)
  local function at(group, number, x, y)
    local px,py = F.pos()
    return map.arrived(group,number) and px==x and py==y
  end
  local function owns(island, chalet)
    return map.flag(0xDD8)==island and map.flag(0xDD9)==chalet and not map.flag(0xDD6)
  end
  local function formatOK()
    return F.r8(F.sb2()+S.SaveBlock2.saveVersion)==16 and F.r32(F.sb2()+0xF2C)==0x444E4D41
  end
  local function party()
    return map.bytes(S.gParties,F.r8(S.gPartiesCount)*S.Pokemon.size)
  end
  local function storage() return F.r32(S.gPokemonStoragePtr) end
  local function boxSlot() return storage()+4+F.r8(storage())*30*S.BoxPokemon.size end
  local function fixtureRecords()
    return map.bytes(F.sb1()+0x1E9C,160)..map.bytes(F.sb1()+0x2B1C,176)
      ..map.bytes(F.sb3()+S.SaveBlock3.regionalTravel,168)
  end
  local function companion()
    local slot=F.r8(F.sb2()+S.SaveBlock2.followerSlot)
    return slot>0 and map.bytes(S.gParties+(slot-1)*S.Pokemon.size,8)
  end
  local function played()
    local p=F.sb2()
    return (F.r16(p+14)*60+F.r8(p+16))*60+F.r8(p+17)
  end
  local function recoveryFingerprint()
    local state = fixtureRecords() .. party() .. map.bytes(storage(),34144)
      .. string.char(F.r8(F.sb2()+S.SaveBlock2.followerSlot))
    local hash=0x811C9DC5
    for i=1,#state do hash=((hash ~ state:byte(i))*0x01000193)&0xFFFFFFFF end
    return string.format("%08x",hash)
  end
  local function cleanOwnership()
    return at(13,10,8,11) and owns(false,false) and B.amounts(5000,899999999)
      and F.r8(F.sb1()+0x1E9C)==1 and F.r8(F.sb1()+0x1E9C+18)==1
      and F.r8(S.gPartiesCount)==6 and F.r16(S.gParties+S.Pokemon.hp)==1
      and F.r32(S.gSaveCounter)==15 and formatOK()
  end
  if restore then
    F.check("Continue selects the pre-purchase harbor generation, restoring the injured team, funds and decorated base",
      cleanOwnership() and F.r8(F.sb1()+0x1E9C+20)==76 and F.r8(F.sb1()+0x2B1C)==88
      and F.r8(boxSlot()+19)&2==0 and companion())
    local expected, seconds=(os.getenv("PW_PHASE6_ORACLE") or ""):match("^(%x+),(%d+)$")
    F.check("the recovered party, global boxes, regional teams, decoration and follower match the earlier Continue",
      expected~=nil and recoveryFingerprint()==expected)
    F.check("the virtual clock resumes from the earlier save generation",
      seconds~=nil and math.abs(played()-tonumber(seconds))<=3)
    F.face("Up")
    F.check("the original clerk restores the island purchase but no chalet purchase",
      B.await(B.main,"A") and map.bytes(S.sLilycoveSSTidalSelections,3)==string.char(0,7,6))
    return
  end

  if not F.check("load the 6.8 decorated base and both properties from the baseline fixture",
      at(25,0,1,3) and formatOK() and B.amounts(5001,899999998)
      and F.r8(F.sb1()+0x1E9C+20)==76 and F.r32(S.gSaveCounter)==14) then return end
  -- Prepare a post-League, pre-purchase copy. The two purchases, all services and all
  -- transitions across the ferry and house are performed below through actual inputs.
  map.flag(0xDD8,false)
  map.flag(0xDD9,false)
  map.flag(0xDD6,false)
  local options=F.sb2()+S.SaveBlock2.optionsU16
  F.w16(options,(F.r16(options)&~7)|3)
  F.w16(S.gParties+S.Pokemon.hp,1)
  local record, selected = fixtureRecords(), companion()
  local function intact() return fixtureRecords()==record and companion()==selected end
  local function transfer(row)
    if not B.choose(row) or not B.await(B.selecting) then return false end
    B.tap("Up")
    B.tap("A")
    return B.await(B.confirming) and B.choose(0) and B.await(B.bank)
  end

  if not F.check("the conventional PC opens the same account",B.warp(2,2,10,2)
      and B.openBank(false) and B.await(B.bank) and B.amounts(5001,899999998)) then return end
  F.shot("bank-conventional")
  if not F.check("deposit one unit before purchase and save at the original harbor",
      transfer(0) and B.leaveBank(false) and B.warp(13,10,8,11)
      and B.saveContinue() and cleanOwnership() and intact()) then return end
  local initialClock=played()
  F.L("RECOVERY_ORACLE="..recoveryFingerprint()..","..initialClock)

  local function harborRow(selection)
    F.face("Up")
    if not B.await(B.main,"A",1200) then return nil end
    F.idle(24)
    for row=0,F.r8(S.sMenu+S.Menu.maxCursorPos) do
      if F.r8(S.sLilycoveSSTidalSelections+row)==selection then return row end
    end
  end
  local function buy(selection,balance)
    local row=harborRow(selection)
    return row~=nil and B.choose(row) and map.confirmPrompt()
      and map.terms(S.gStringVar1,"50000000") and map.terms(S.gStringVar2,tostring(balance))
      and B.choose(0) and B.await(B.unlocked,"A") and at(13,10,8,11)
  end
  if not F.check("island ownership charges exactly 50 million from that account without international authorization",
      buy(7,899999999) and owns(true,false) and B.amounts(5000,849999999) and intact()) then return end
  if not F.check("chalet ownership charges exactly 50 million without touching cash or the secret base",
      buy(8,849999999) and owns(true,true) and B.amounts(5000,799999999) and intact()) then return end
  if not F.check("the purchase option disappears and the free ferry remains without any additional charge",
      harborRow(8)==nil and B.main() and B.await(B.unlocked,"B") and map.visitDock()
      and at(101,0,45,68) and owns(true,true) and B.amounts(5000,799999999) and intact()) then return end
  F.shot("island-arrival")
  if not F.check("walk to the chalet and enter through the built front door",
      map.travel(48,34) and (function() F.press("Up",18); return B.await(function()return at(101,1,6,9)end,nil,1200) end)()
      and intact()) then return end
  if not F.check("the original indoor door reaches the bedroom",
      F.leg(6,2) and F.leg(10,2) and (function() F.press("Up",18); return B.await(function()return at(101,2,10,2)end,nil,1200) end)()
      and intact()) then return end
  if not (F.leg(9,3) and F.leg(6,3) and F.leg(6,6) and F.leg(3,6)) then
    F.check("reach the bed on foot",false); return
  end
  F.face("Up")
  B.tap("A")
  if not F.check("rest heals the injured Pokémon without another charge or changes to the secret base",
      map.confirmPrompt() and B.choose(0) and B.await(B.unlocked,"A",900)
      and F.r16(S.gParties+S.Pokemon.hp)==F.r16(S.gParties+S.Pokemon.maxHP)
      and B.amounts(5000,799999999) and intact()) then return end
  if not F.check("return downstairs and use the physical aisle to reach the PC",
      F.leg(6,6) and F.leg(6,3) and F.leg(9,3) and F.leg(9,2) and F.leg(10,2)
      and (function() F.press("Up",18); return B.await(function()return at(101,1,10,2)end,nil,1200) end)()
      and F.leg(6,8) and F.leg(1,8) and F.leg(1,6) and F.leg(1,8) and F.leg(2,8)) then return end
  F.face("Up")
  local first=map.bytes(S.gParties,8)
  if not F.check("open global Pokémon storage at the chalet PC",
      B.await(B.main,"A") and B.choose(0) and B.await(function()return F.taskLive(S.Task_PCMainMenu)end,"A")
      and B.choose(1) and B.await(function()return not F.ow()end)) then return end
  F.idle(125)
  B.tap("A",40); B.tap("A",40); B.tap("A",110)
  if not F.check("deposit a Pokémon in the original global box",
      B.await(function()return map.bytes(boxSlot(),8)==first end)
      and B.await(B.main,"B") and F.r8(S.gPartiesCount)==5 and intact()) then return end
  F.shot("domestic-storage")
  if not F.check("withdraw one unit in the domestic PC from the account used for the purchases",
      B.choose(1) and B.await(B.personal,"A") and B.choose(F.r8(S.sMenu+S.Menu.maxCursorPos)-1)
      and B.await(B.bank) and B.amounts(5000,799999999) and transfer(1)
      and B.amounts(5001,799999998) and B.leaveBank(false) and intact()) then return end

  local savedParty, savedBoxes = party(), map.bytes(storage(),34144)
  local beforeSave=played()
  if not F.check("Continue restores the post-purchase chalet generation, party, boxes, clock and distinct balances",
      B.saveContinue() and at(101,1,2,8) and formatOK() and F.r32(S.gSaveCounter)==16
      and owns(true,true) and B.amounts(5001,799999998) and intact()
      and party()==savedParty and map.bytes(storage(),34144)==savedBoxes
      and played()>=beforeSave and played()-initialClock<180) then return end
  F.shot("domestic-continue")
  F.check("leave the chalet and return to Calagua by the free ferry",
    F.leg(6,8) and (function() F.press("Down",35); return B.await(function()return at(101,0,48,34)end,nil,1200) end)()
    and map.travel(45,68) and map.visitHarbor() and at(13,10,8,11)
    and owns(true,true) and B.amounts(5001,799999998) and intact() and map.bytes(storage(),34144)==savedBoxes)
  F.shot("harbor-return")
end
