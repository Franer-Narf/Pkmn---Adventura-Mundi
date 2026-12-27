local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, "AdventuraOwnSaveNoEgg")
F.run(function()
  local reached=F.boot()
  F.check("previous own save continues",reached)
  if not reached then F.finish();return end
  local n=F.r8(S.gPartiesCount)
  F.L("previous save party count="..n)
  F.check("previous own save has no retroactive egg",n==0 or (F.r8(S.gParties+19)&4)==0)
  F.check("previous own save keeps AMND v16",F.r8(F.sb2()+S.SaveBlock2.saveVersion) == S.SAVE_FORMAT_VERSION
    and F.r8(F.sb2()+0xF2C)==65 and F.r8(F.sb2()+0xF2D)==77
    and F.r8(F.sb2()+0xF2E)==78 and F.r8(F.sb2()+0xF2F)==68)
  F.finish()
end)
