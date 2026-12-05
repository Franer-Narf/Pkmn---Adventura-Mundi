local here=(debug.getinfo(1,"S").source:sub(2)):match("^(.*[/\\])") or ""
package.path=here.."?.lua;"..package.path
local S=require("symbols")
local F=require("lib").new(S,"AdventuraTimeDaily")
local function sb2()return F.sb2()end
local function sb1()return F.sb1()end
local function dayVar()return sb1()+S.SaveBlock1.vars+0x40*2 end
local function seed()return F.r32(sb1()+0xCE8)end
local function setFlag(id)
 local a=F.sb1()+S.SaveBlock1.flags+id//8
 F.w8(a,F.r8(a)|(1<<(id%8)))
end
local function reload(tag)return F.warpTo(1,0,0,0,0,0,0,0,0,100,0,tag)end
F.run(function()
 F.check("own save boots",F.boot())
 setFlag(0x97D);setFlag(0xDCF)
 F.check("fixture reaches non-Center hub",reload("hub_setup"))
 local b=sb2()
 F.w16(b+14,997);F.w8(b+16,59);F.w8(b+17,59);F.w8(b+18,59)
 F.w16(dayVar(),1996);F.w32(sb2()+0xA4,1996);F.w32(sb1()+0xCE8,0x12345678)
 F.idle(2)
 F.check("wrap reaches logical day 1996",F.r16(b+14)==620 and F.r32(b+0x98)==1)
 F.check("map reload after wrap",reload("same_day"))
 F.check("same logical day does not re-run daily event",F.r16(dayVar())==1996 and seed()==0x12345678,
  string.format("day=%d seed=%08X",F.r16(dayVar()),seed()))
 F.w16(dayVar(),1995);F.w32(sb2()+0xA4,1995)
 F.check("map reload with one pending day",reload("one_day"))
 F.check("one pending day processes once",F.r16(dayVar())==1996 and seed()~=0x12345678,
  string.format("day=%d last=%d seed=%08X clock=%d:%d",F.r16(dayVar()),F.r32(sb2()+0xA4),seed(),F.r16(b+14),F.r8(b+16)))
 local once=seed()
 F.check("second reload",reload("same_day_again"))
 F.check("processed day is not duplicated",F.r16(dayVar())==1996 and seed()==once)
 local b=sb2()
 F.w32(b+0x98,85);F.w32(b+0x9C,0)
 F.w16(b+14,637);F.w8(b+16,59);F.w8(b+17,59);F.w8(b+18,59)
 F.w16(dayVar(),65535);F.w32(sb2()+0xA4,65535);F.w32(sb1()+0xCE8,0x76543210)
 F.idle(2)
 F.check("16-bit day boundary simulated",F.r16(b+14)==638 and F.r32(b+0x98)==85)
 F.check("reload across 16-bit day wrap",reload("day65536"))
 F.check("logical day 65536 processed once",F.r16(dayVar())==0 and seed()~=0x76543210)
 local wrapSeed=seed()
 F.check("reload after 16-bit wrap",reload("day65536_again"))
 F.check("16-bit day wrap not duplicated",F.r16(dayVar())==0 and seed()==wrapSeed)
 F.check("full processed day persisted in RAM",F.r32(sb2()+0xA4)==65536,"last="..F.r32(sb2()+0xA4))
 F.w32(sb2()+0xA4,0);F.w16(dayVar(),0);F.w32(sb1()+0xCE8,0x11112222)
 F.w8(sb1()+0x2F,0);F.w16(sb1()+S.SaveBlock1.vars+0x49*2,0)
 F.check("reload after complete 65536-day gap",reload("full_u16_gap"))
 F.check("complete 16-bit gap processes one daily transition",F.r32(sb2()+0xA4)==65536 and seed()~=0x11112222,
  string.format("last=%d seed=%08X",F.r32(sb2()+0xA4),seed()))
 F.check("complete gap preserves weather and Birch cycles",F.r8(sb1()+0x2F)==0 and F.r16(sb1()+S.SaveBlock1.vars+0x49*2)==2)
 local fullSeed=seed()
 F.check("same full-gap day reload",reload("full_u16_gap_again"))
 F.check("complete gap not duplicated",F.r32(sb2()+0xA4)==65536 and seed()==fullSeed,
  string.format("last=%d seed=%08X",F.r32(sb2()+0xA4),seed()))
 b=sb2()
 F.w16(b+14,638);F.w8(b+16,30);F.w8(b+17,0);F.w8(b+18,0)
 F.w32(sb2()+0xA4,0);F.w16(dayVar(),1);F.w32(sb1()+0xCE8,0x33334444)
 F.w8(sb1()+0x2F,0);F.w16(sb1()+S.SaveBlock1.vars+0x49*2,0)
 F.check("reload after 65537-day gap",reload("greater_u16_gap"))
 F.check("greater 16-bit gap processes one transition",F.r32(sb2()+0xA4)==65537 and seed()~=0x33334444,
  string.format("last=%d seed=%08X",F.r32(sb2()+0xA4),seed()))
 F.check("greater gap preserves weather and Birch cycles",F.r8(sb1()+0x2F)==1 and F.r16(sb1()+S.SaveBlock1.vars+0x49*2)==3)
 local savedSeed=seed()
 F.press("Start",2);F.idle(60)
 F.check("save icon selected after long gap",F.selectStartIcon(7))
 for _=1,8 do F.press("A",2);F.idle(90) end
 F.idle(300)
 client.reboot_core();F.idle(240)
 F.check("Continue loads long-gap own save",F.boot())
 F.check("full processed day and marker survive Continue",F.r16(sb2()+0x96)==0x4D42 and F.r32(sb2()+0xA4)==65537)
 F.check("daily seed not duplicated by Continue",seed()==savedSeed)
 F.finish()
end)
