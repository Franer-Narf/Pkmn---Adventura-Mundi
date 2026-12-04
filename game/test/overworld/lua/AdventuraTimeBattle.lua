local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraTimeBattle")
F.run(function()
 F.check("own save boots",F.boot())
 F.dbg();F.idle(50);F.sel(2);F.idle(50)
 for _=1,10 do F.press("Down",3);F.idle(16) end
 F.press("A",3);F.idle(180)
 for _=1,150 do if not F.ow() then break end F.idle(8) end
 F.check("debug battle active",not F.ow() and F.battlers()>0)
 local sb=F.sb2()
 F.w16(sb+14,0);F.w8(sb+16,19);F.w8(sb+17,59);F.w8(sb+18,59)
 F.idle(180)
 F.check("play time advances through battle",F.r8(sb+16)==20 and F.r8(sb+17)>=1,
  "minute="..F.r8(sb+16).." second="..F.r8(sb+17))
 F.check("time crossing does not interrupt battle",not F.ow() and F.battlers()>0)
 F.finish()
end)
