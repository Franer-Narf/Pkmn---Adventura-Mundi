-- Real Continue after the newest sector was invalidated in a disposable copy.
local here = (debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S,os.getenv("PW_CASE_NAME") or "Phase7Recovery")
local B = require("bank_pc_lib")(F,S)

local function fingerprint(ranges)
  local hash = 0x811C9DC5
  for _, range in ipairs(ranges) do
    for i=0,range[2]-1 do
      hash = ((hash ~ F.r8(range[1]+i))*0x01000193)&0xFFFFFFFF
    end
  end
  return string.format("%08x",hash)
end

F.run(function()
  local expect = {}
  for value in (os.getenv("PW_PHASE7_ORACLE") or ""):gmatch("%S+") do expect[#expect+1]=value end
  if not F.check("Continue selects the older intact AMND generation",
    #expect==10 and F.boot(nil,true) and F.r32(S.gSaveCounter)==tonumber(expect[1])
      and F.grp()==101 and F.mapn()==1 and F.r8(F.sb2()+S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
      and F.r32(F.sb2()+0xF2C)==0x444E4D41) then F.finish(); return end
  local a,b,c = F.sb1(),F.sb2(),F.sb3()
  local x,y = F.pos()
  local deeds = F.r8(a+S.SaveBlock1.flags+0xDD8//8)&3
  F.check("wallet, account, interest day, opt-in and both deeds come from that generation",
    x==2 and y==8 and deeds==3 and F.money()==tonumber(expect[2])
      and B.word()==tonumber(expect[3]) and B.word()>>30==2
      and F.r32(b+S.SaveBlock2.bankInterestDay)==tonumber(expect[4])
      and F.r32(b+S.SaveBlock2.bankInterestDay+4)==0)
  F.check("decorated base and all decoration inventories are unchanged",
    fingerprint({{a+0x1E9C,160},{a+0x2B1C,176}})==expect[5])
  F.check("all 28 crops restore their saved records",
    fingerprint({{a+0x1E84,24},{a+0x38A0,204}})==expect[6])
  F.check("the three deposits and the still-pending ordinary egg restore coherently",
    F.r8(a+S.SaveBlock1.flags+0x86//8)&(1<<(0x86%8))~=0
      and fingerprint({{a+S.SaveBlock1.daycare,288},{c+S.SaveBlock3.route5DayCareMon,140}})==expect[7])
  F.check("the active team, all global boxes and the regional travel record agree with that slot",
    F.r8(S.gPartiesCount)==6 and fingerprint({{S.gParties,600}})==expect[8]
      and fingerprint({{F.r32(S.gPokemonStoragePtr),34144}})==expect[9]
      and fingerprint({{c+S.SaveBlock3.regionalTravel,168}})==expect[10])
  F.shot("recovered-generation")
  F.finish()
end)
