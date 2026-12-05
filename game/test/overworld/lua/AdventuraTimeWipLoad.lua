local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraTimeWipLoad")
local function sb2()return F.sb2()end
local function day()
 local b=sb2()
 return (F.r32(b+0x98)*378+F.r16(b+14))*2+(F.r8(b+16)>=30 and 1 or 0)
end
F.run(function()
 F.check("authentic WIP own save boots",F.boot())
 local b=sb2()
 F.check("WIP marker upgraded",F.r16(b+0x96)==0x4D42)
 F.check("WIP rollover retained",F.r32(b+0x98)==1)
 F.check("WIP daily seed not replayed on migration",F.r32(F.sb1()+0xCE8)==0x5F83A70E)
 F.check("untrusted reserved day initialized",F.r32(b+0xA4)==day(),
  string.format("stored=%d logical=%d",F.r32(b+0xA4),day()))
 local party=F.r8(S.gPartiesCount)
 local identity={}
 for i=0,13 do identity[i]=F.r8(b+i) end
 F.press("Start",2);F.idle(60)
 F.check("save icon selected",F.selectStartIcon(7))
 for _=1,8 do F.press("A",2);F.idle(90) end
 F.idle(300)
 client.reboot_core();F.idle(240)
 F.check("Continue loads upgraded WIP save",F.boot())
 b=sb2()
 F.check("marker, rollover and processed day survive",F.r16(b+0x96)==0x4D42 and F.r32(b+0x98)==1 and F.r32(b+0xA4)==day())
 local same=true
 for i=0,13 do if F.r8(b+i)~=identity[i] then same=false end end
 F.check("identity and party survive",same and F.r8(S.gPartiesCount)==party)
 F.finish()
end)
