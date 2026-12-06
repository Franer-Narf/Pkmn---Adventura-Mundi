local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "HoennInternational")
local CHAMP, UNLOCK, AQUA, HIDE_BIRCH = 0xA4A, 0xDD6, 0x61, 0x2D1
local function flag(id)
  local a=F.sb1()+S.SaveBlock1.flags+id//8
  return (F.r8(a)&(1<<(id%8)))~=0
end
local function setflag(id, value)
  local a=F.sb1()+S.SaveBlock1.flags+id//8
  local m=1<<(id%8)
  F.w8(a,value and (F.r8(a)|m) or (F.r8(a)&(~m&0xFF)))
end
-- First 107 national IDs in FOREACH_SPECIES_IN_HOENN_DEX_ORDER;
-- generated from include/constants/pokedex.h, whose effective count is 214.
local caughtNational = {252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 862, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 281, 282, 475, 283, 284, 285, 286, 287, 288, 289, 63, 64, 65, 290, 291, 292, 293, 294, 295, 296, 297, 118, 119, 129, 130, 298, 183, 184, 74, 75, 76, 299, 476, 300, 301, 41, 42, 169, 72, 73, 302, 303, 304, 305, 306, 66, 67, 68, 307, 308, 309, 310, 311, 312, 81, 82, 462, 100, 101, 313, 314, 43, 44, 45, 182, 84, 85, 406, 315, 407, 316, 317, 318, 319, 320, 321, 322}
local function setCaught(n)
  local base=F.sb1()
  for i=0,128 do
    F.w8(base+S.SaveBlock1.dexCaught+i,0)
    F.w8(base+S.SaveBlock1.dexSeen+i,0)
  end
  for i=1,n do
    local bit=caughtNational[i]-1
    local byte=bit//8
    local mask=1<<(bit%8)
    F.w8(base+S.SaveBlock1.dexCaught+byte,F.r8(base+S.SaveBlock1.dexCaught+byte)|mask)
    F.w8(base+S.SaveBlock1.dexSeen+byte,F.r8(base+S.SaveBlock1.dexSeen+byte)|mask)
  end
end
local function countSeededCaught()
  local n=0
  local base=F.sb1()+S.SaveBlock1.dexCaught
  for _,national in ipairs(caughtNational) do
    local bit=national-1
    if F.r8(base+bit//8)&(1<<(bit%8))~=0 then n=n+1 end
  end
  return n
end
local function state(tag)
  local x,y=F.pos()
  F.L(string.format("STATE %s map=%d/%d pos=%d,%d lock=%d champ=%s unlock=%s birchHidden=%s dexFirst=%02X dexLast=%02X result=%d",
    tag,F.grp(),F.mapn(),x,y,F.r8(S.sLockFieldControls),tostring(flag(CHAMP)),tostring(flag(UNLOCK)),
    tostring(flag(HIDE_BIRCH)),F.r8(F.sb1()+S.SaveBlock1.dexCaught),
    F.r8(F.sb1()+S.SaveBlock1.dexCaught+50),F.r16(S.gSpecialVar_Result)))
  for _,o in ipairs(F.objdump()) do F.L(string.format(" OBJECT slot=%d x=%d y=%d",o.i,o.x,o.y)) end
end
local function talkBirch()
  if not F.leg(6,5) then return false end
  F.face("Up"); F.press("A",2); F.idle(90)
  for _=1,80 do
    if F.r8(S.sLockFieldControls)==0 then return true end
    F.press("A",2); F.idle(30)
  end
  return false
end
local function menuYes()
  for _=1,65 do
    for i=0,S.Task.count-1 do
      local a=S.gTasks+i*S.Task.stride
      local fn=F.r32(a+S.Task.func)&0xFFFFFFFE
      if F.r8(a+S.Task.isActive)~=0 and
         (fn==S.Task_HandleYesNoInput or fn==S.Task_HandleMultichoiceInput or fn==S.Task_CallYesOrNoCallback) then
        for _=1,8 do
          if F.mcur()==0 then F.press("A",2);F.idle(45);return true end
          F.press("Up",2);F.idle(12)
        end
      end
    end
    F.press("A",2);F.idle(25)
  end
  return false
end
local function partyBytes()
  local t={}
  for i=0,99 do t[#t+1]=string.char(F.r8(S.gParties+i)) end
  return table.concat(t)
end
-- Secure substructures are shuffled by personality. Compare every bit outside
-- the regional ID and the checksum, and validate both checksums independently.
local function partyExceptIdentity(raw)
  local pid, ot = string.unpack("<I4I4", raw)
  local masks = {}
  local function at(sub)
    return F.r8(S.sSubstructOffsets + sub * 24 + pid % 24) * 3
  end
  local growth = at(0)
  masks[growth], masks[growth + 1], masks[growth + 2] = 0xFC000000, 0xE0000000, 0xC0000000
  masks[at(1) + 1], masks[at(3) + 2] = 0x3800F800, 0x10000000
  local masked, checksum, hasIdentity = {}, 0, false
  for word = 0, 11 do
    local value = string.unpack("<I4", raw, 33 + word * 4) ~ pid ~ ot
    local mask = masks[word] or 0
    hasIdentity = hasIdentity or value & mask ~= 0
    checksum = (checksum + (value & 65535) + (value >> 16)) & 65535
    masked[#masked + 1] = string.pack("<I4", value & ~mask)
  end
  return raw:sub(1, 28) .. table.concat(masked) .. raw:sub(81),
    checksum == string.unpack("<I2", raw, 29), hasIdentity
end
local function giveOnePartyMon()
  F.dbg();F.idle(50);F.sel(2);F.idle(50)
  for _=1,9 do F.press("Down",3);F.idle(16) end
  F.press("A",3);F.idle(180)
  return F.dismiss(30) and F.r8(S.gPartiesCount)==1
end
local function saveAndContinue(group,map)
  F.press("Start",2);F.idle(60)
  if not F.selectStartIcon(7) then return false end
  for _=1,8 do F.press("A",2);F.idle(90) end
  F.idle(300)
  client.reboot_core();F.idle(240)
  return F.boot(group,true) and F.grp()==group and F.mapn()==map
end
local function lockedFerry(tag)
  setflag(AQUA,true)
  F.check(tag.." harbor fixture reached",
    F.warpTo(0,0,9,0,0,9,0,0,0,9,9,tag.."_harbor"))
  F.check(tag.." attendant approached",F.leg(8,11))
  F.face("Up");F.press("A",2);F.idle(90)
  for _=1,28 do F.press("A",2);F.idle(25) end
  F.check(tag.." ferry refuses international hub",F.grp()==9 and F.mapn()==9 and not flag(UNLOCK))
  F.check(tag.." returns to Birch lab fixture",
    F.warpTo(0,0,1,0,0,4,0,0,0,1,4,tag.."_lab"))
end
F.run(function()
  F.check("own new game starts in Hoenn",F.boot(25,true))
  F.idle(1100)
  setflag(HIDE_BIRCH,false)
  F.check("debug fixture reaches Birch lab",F.warpTo(0,0,1,0,0,4,0,0,0,1,4,"birch_lab"))
  state("birch_before"); F.shot("birch_before")
  F.check("Birch interaction before requirements",talkBirch())
  F.check("Birch does not unlock early",not flag(UNLOCK))
  state("after_early_talk")
  setCaught(107)
  state("caught_107_without_league")
  F.check("Birch interaction with 107 caught but no league",talkBirch())
  F.check("107 caught without league stays locked",not flag(UNLOCK))
  lockedFerry("no_league")
  setflag(CHAMP,true)
  setCaught(106)
  state("league_with_106_caught")
  F.check("Birch interaction with league but 106 caught",talkBirch())
  F.check("league plus 106 caught stays locked",not flag(UNLOCK))
  lockedFerry("only_106_caught")
  setCaught(107)
  state("requirements_seeded")
  F.check("Birch interaction after requirements",talkBirch())
  state("birch_after"); F.shot("birch_after")
  F.check("Birch grants persistent international authorization",flag(UNLOCK))
  F.check("controlled global party created",giveOnePartyMon())
  local before=partyBytes()
  F.check("Continue loads after Birch authorization",saveAndContinue(1,4))
  F.check("international authorization survives save and Continue",flag(UNLOCK) and flag(CHAMP))
  F.check("107 caught entries survive save and Continue",countSeededCaught()==107)
  F.check("global party survives save and Continue",
    F.r8(S.gPartiesCount)==1 and partyBytes()==before)
  setflag(AQUA,true)
  F.check("debug fixture reaches Slateport ferry",
    F.warpTo(0,0,9,0,0,9,0,0,0,9,9,"slateport_harbor"))
  state("ferry_before"); F.shot("ferry_before")
  F.check("ferry attendant approached",F.leg(8,11))
  F.face("Up"); F.idle(90)
  local atFerry=partyBytes()
  F.press("A",2); F.idle(90)
  state("ferry_dialogue"); F.shot("ferry_dialogue")
  F.check("ferry offers international hub",menuYes())
  for _=1,30 do F.press("A",2);F.idle(25); if F.grp()==100 then break end end
  F.check("ferry reaches international hub",F.grp()==100,
    "map="..F.grp().."/"..F.mapn())
  local after=partyBytes()
  local diff={}
  for i=1,100 do if atFerry:byte(i)~=after:byte(i) then diff[#diff+1]=string.format("%d:%02X>%02X",i-1,atFerry:byte(i),after:byte(i)) end end
  F.L("ferry party count="..F.r8(S.gPartiesCount).." changed="..table.concat(diff,","))
  local beforeMasked, beforeValid, beforeIdentity = partyExceptIdentity(atFerry)
  local afterMasked, afterValid, afterIdentity = partyExceptIdentity(after)
  F.check("first ferry only initializes mon identity and checksum", F.r8(S.gPartiesCount) == 1
    and beforeValid and afterValid and not beforeIdentity and afterIdentity and beforeMasked == afterMasked)
  F.check("hub arrival keeps international authorization",flag(UNLOCK) and countSeededCaught()==107)
  F.check("hub arrival remains Hoenn active campaign",F.r8(F.sb2()+S.SaveBlock2.currentRegion)==3)
  local hubParty=partyBytes()
  F.check("hub intro releases player for save",F.dismiss(70))
  F.check("Continue loads after international ferry",saveAndContinue(100,0))
  F.check("Continue preserves unlock and global party",
    flag(UNLOCK) and F.r8(S.gPartiesCount)==1 and partyBytes()==hubParty)
  F.finish()
end)
