local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraWeatherResources")
local function pop(v)local n=0;while v>0 do n=n+(v&1);v=v>>1 end;return n end
local function clock(day,minute)
 local total=day*30+minute
 local b=F.sb2();F.w16(b+14,total//60);F.w8(b+16,total%60);F.w8(b+17,0);F.w8(b+18,0)
end
local function metrics()
 local sprites,tiles,heap=0,0,0
 for i=0,S.Sprite.count-1 do if F.r8(S.gSprites+i*S.Sprite.stride+S.Sprite.inUse)&1~=0 then sprites=sprites+1 end end
 for i=0,127 do tiles=tiles+pop(F.r8(S.sSpriteTileAllocBitmap+i)) end
 local p=S.gHeap
 for _=1,1024 do
  if F.r16(p)&1~=0 then heap=heap+(F.r32(p+4)&0x3FFFF) end
  p=F.r32(p+12)
  if p==S.gHeap then break end
 end
 return sprites,F.r8(S.sOamDummyIndex),tiles,heap
end
local function sample(tag,day,w)
 clock(day,10);F.idle(900)
 local s=F.r8(F.sb1()+0x2E)
 F.check(tag.." weather selected",s==w,"weather="..s)
 local sprites,oam,tiles,heap=metrics()
 F.L(string.format("RESOURCE %s sprites=%d/64 oam=%d/128 obj_tiles=%d/1024 heap_payload=%d/115968",tag,sprites,oam,tiles,heap))
 F.check(tag.." resources within hardware pools",sprites<64 and oam<128 and tiles<=1024 and heap<115968)
 F.shot(tag)
 return sprites,oam,tiles,heap
end
F.run(function()
 F.check("own save boots",F.boot())
 clock(1,10)
 F.check("Johto route reached",F.warpTo(0,8,3,0,0,3,0,0,0,83,3,"resources_route"))
 local ns,no,nt,nh=sample("normal",1,0)
 local us,uo,ut,uh=sample("intense_sun",0,12)
 local rs,ro,rt,rh=sample("rain",16,3)
 local ss,so,st,sh=sample("snow",18,4)
 F.check("snow uses sprite capacity",ss>=ns and so>=no,"snow="..ss.."/"..so.." normal="..ns.."/"..no)
 F.check("weather effects remain bounded",math.max(ns,us,rs,ss)<64 and math.max(no,uo,ro,so)<128)
 F.check("Ecruteak eligible city reached",F.warpTo(0,8,5,0,0,0,0,0,0,85,0,"resources_ecruteak"))
 local cs,co,ct,ch=sample("ecruteak_rain",16,3)
 local ds,doam,dt,dh=sample("ecruteak_snow",18,4)
 F.check("city sprite and OAM headroom",cs<64 and ds<64 and co<128 and doam<128,
  "rain="..cs.."/"..co.." snow="..ds.."/"..doam)
 F.check("Bellchime object-dense exterior reached",F.warpTo(0,8,5,0,0,3,0,0,0,85,3,"resources_bellchime"))
 local bs,bo,bt,bh=sample("bellchime_rain",16,3)
 local es,eo,et,eh=sample("bellchime_snow",18,4)
 F.check("object-dense map headroom",bs<64 and es<64 and bo<128 and eo<128,
  "rain="..bs.."/"..bo.." snow="..es.."/"..eo)
 F.finish()
end)