-- Shared preparation for the Secret Base input tests on a release ROM.
return function(F, S)
  local B = require("bank_pc_lib")(F,S)
  local function setupUser(runScript)
    local p, count = S.gParties, F.r8(S.gPartiesCount)
    local slot = math.min(count, 5)
    for i=0, S.Pokemon.size-1 do F.w8(p+slot*S.Pokemon.size+i,0) end
    F.w8(S.gPartiesCount,slot)
    -- Smeargle, with four explicitly supplied ordinary moves and no Secret Power.
    local code = string.pack("<BI4BBI2I2I2I2I2I2I2I2B",0x23,S.ScrCmd_createmon|1,0,6,235,25,0,30,33,45,98,129,2)
    runScript({code:byte(1,#code)})
    return F.r8(S.gPartiesCount)==slot+1 and slot or nil
  end

  local function selectSecretPower(slot)
    B.tap("Start",55)
    if not F.selectStartIcon(1) then return false end
    B.tap("A",65)
    if F.cb2()~=S.CB2_UpdatePartyMenu then return false end
    for _=1,10 do
      local current = F.r8(S.gPartyMenu+9)
      if current==slot then break end
      B.tap(current>slot and "Up" or "Down")
    end
    if F.r8(S.gPartyMenu+9)~=slot then return false end
    B.tap("A",40)
    return F.taskLive(S.Task_HandleSelectionMenuInput) and F.selectPartyAction(40)
  end

  return {warp=B.warp, setupUser=setupUser, selectSecretPower=selectSecretPower, input=B}
end
