local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraWeatherDistribution")
local function clock(day,minute)
 local total=day*30+minute
 local b=F.sb2();F.w16(b+14,total//60);F.w8(b+16,total%60);F.w8(b+17,0);F.w8(b+18,0)
end
local function weather()return F.r8(F.sb1()+0x2E)end
local function countsString(t)return string.format("normal=%d sun=%d rain=%d snow=%d",t[0],t[12],t[3],t[4])end
F.run(function()
 F.check("own save boots",F.boot())
 clock(0,10)
 F.check("Johto eligible route reached",F.warpTo(0,8,3,0,0,3,0,0,0,83,3,"distribution_route"))
 local day,night={[0]=0,[12]=0,[3]=0,[4]=0},{[0]=0,[12]=0,[3]=0,[4]=0}
 local valid=true
 for d=0,999 do
  clock(d,10);F.idle(2)
  local w=weather();if day[w]==nil then valid=false;break end;day[w]=day[w]+1
  clock(d,25);F.idle(2)
  w=weather();if night[w]==nil then valid=false;break end;night[w]=night[w]+1
 end
 F.check("all sampled weather states recognized",valid)
 F.check("1000 Johto days match deterministic distribution",day[0]==593 and day[12]==161 and day[3]==148 and day[4]==98,countsString(day))
 F.check("1000 Johto nights match deterministic distribution",night[0]==712 and night[12]==0 and night[3]==195 and night[4]==93,countsString(night))
 F.check("sun never selected at night",night[12]==0)
 F.finish()
end)