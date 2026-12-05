local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraTimeMigration")
local function sb2() return F.sb2() end
local function marker() return F.r16(sb2()+0x96) end
local function wraps() return F.r32(sb2()+0x98) end
local function setClock(h,m,s,v)
 F.w16(sb2()+14,h);F.w8(sb2()+16,m);F.w8(sb2()+17,s);F.w8(sb2()+18,v)
end
F.run(function()
 F.check("own v16 fixture loads",F.boot())
 F.check("time marker initialized on load",marker()==0x4D42,string.format("%04X",marker()))
 F.check("legacy fixture begins at zero wraps",wraps()==0,tostring(wraps()))
 local expectedDay=(wraps()*378+F.r16(sb2()+14))*2+(F.r8(sb2()+16)>=30 and 1 or 0)
 F.check("old reserved bytes initialized as current day",F.r32(sb2()+0xA4)==expectedDay,
  string.format("stored=%d expected=%d",F.r32(sb2()+0xA4),expectedDay))
 local flagByte=F.r8(F.sb1()+S.SaveBlock1.flags+0x12B//8)
 if (flagByte & (1<<(0x12B%8)))~=0 then
  local receipt=F.r16(F.sb1()+S.SaveBlock1.vars+(0x40C2-0x4000)*2)
  F.check("old weekly reward receives current virtual day",receipt==20,"receipt="..receipt)
 end
 local name={}
 for i=0,7 do name[#name+1]=F.r8(sb2()+i) end
 local party=F.r8(S.gPartiesCount)
 setClock(0,19,59,59);F.idle(2)
 F.check("20 minute boundary advances play time",F.r8(sb2()+16)==20 and F.r8(sb2()+17)==0)
 setClock(0,29,59,59);F.idle(2)
 F.check("30 minute boundary advances play time",F.r8(sb2()+16)==30 and F.r8(sb2()+17)==0)
 setClock(997,59,59,59);F.idle(2)
 F.check("998 hour wrap lands at 620",F.r16(sb2()+14)==620 and wraps()==1,
   string.format("hour=%d wraps=%d",F.r16(sb2()+14),wraps()))
 setClock(997,59,59,59);F.idle(2)
 F.check("second wrap retains accumulated count",F.r16(sb2()+14)==620 and wraps()==2)
 F.idle(240)
 F.check("second wrap advances logical day",F.r16(S.gLocalTime)==2753,
  "local day="..F.r16(S.gLocalTime))
 local same=true
 for i=0,7 do if F.r8(sb2()+i)~=name[i+1] then same=false end end
 F.check("identity and party intact",same and F.r8(S.gPartiesCount)==party)
 F.finish()
end)
