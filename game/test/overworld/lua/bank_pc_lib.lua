-- Shared input helpers for the conventional PC and the bank on the release ROM.
return function(F, S)
  local function tap(key, settle)
    F.press(key, 2)
    F.idle(settle or 12)
  end

  local function await(fn, key, budget)
    for i = 1, budget or 420 do
      if fn() then return true end
      if key and i % 45 == 1 then F.press(key, 2) else F.idle(1) end
    end
    return fn()
  end

  local function live(addr) return F.taskLive(addr) end
  local function unlocked() return F.ow() and F.r8(S.sLockFieldControls) == 0 and F.r8(S.sGlobalScriptContextStatus) == 2 end
  local function main() return live(S.Task_HandleMultichoiceInput) end
  local function personal() return live(S.PlayerPCProcessMenuInput) end
  local function bank() return live(S.BankMenu_ProcessInput) end
  local function selecting() return live(S.BankMenu_SelectAmount) end
  local function choosing() return live(S.BankMenu_ChooseAmount) end
  local function choose(row)
    for _ = 1, 10 do
      if F.mcur() == row then tap("A"); return true end
      tap(F.mcur() < row and "Down" or "Up")
    end
    return false
  end

  local function warp(g, m, x, y)
    local data = {0x39, g, m, 255, x & 255, x >> 8, y & 255, y >> 8, 0x27, 2}
    local buffer, script = S.gStringVar4 + 960, S.sGlobalScriptContext
    for i, b in ipairs(data) do F.w8(buffer + i - 1, b) end
    F.w8(script, 0); F.w8(script + 1, 1); F.w32(script + 4, 0)
    F.w32(script + S.ScriptCtx.scriptPtr, buffer)
    F.w8(S.sGlobalScriptContextStatus, 0)
    F.idle(140)
    return await(function() return F.grp() == g and F.mapn() == m and unlocked() end, "B", 900)
  end

  local function openPersonal(bedroom)
    F.face("Up")
    if bedroom then return await(personal, "A") end
    return await(main, "A") and choose(1) and await(personal, "A")
  end

  local function openBank(bedroom, dir)
    if bedroom then return openPersonal(true) and choose(F.r8(S.sMenu + S.Menu.maxCursorPos) - 1) end
    -- Every other PC lists the bank in its first menu, after the storage and the player's PC.
    F.face(dir or "Up")
    return await(main, "A") and choose(2)
  end

  -- Deposit is row 0 and withdraw is row 1. The amount rows are all (or the maximum), half, other and back.
  local function openAmounts(row, key, budget)
    return choose(row) and await(choosing, key, budget)
  end
  -- The digit selector opens on the highest digit; this moves it to the units.
  local function openUnits(row, key, budget)
    if not (openAmounts(row, key, budget) and choose(2) and await(selecting, nil, budget)) then return false end
    for _ = 1, 6 do tap("Right") end
    return true
  end

  local function leaveBank(bedroom)
    if not await(bedroom and personal or main, "B") then return false end
    return await(unlocked, "B")
  end

  local function saveContinue()
    F.w16(S.gSaveAttemptStatus, 0xFFFF)
    tap("Start", 55)
    if not F.selectStartIcon(7) then return false end
    if not await(function() return F.r16(S.gSaveAttemptStatus) == 1 end, "A", 1250) then return false end
    F.idle(130); client.reboot_core(); F.idle(245)
    return F.boot(nil, true)
  end

  local function word() return F.r32(F.sb2() + S.SaveBlock2.bankAccount) end
  local function put(cash, balance)
    F.w32(F.sb1() + S.SaveBlock1.money, cash ~ F.r32(F.sb2() + S.SaveBlock2.encryptionKey))
    if balance ~= nil then F.w32(F.sb2() + S.SaveBlock2.bankAccount, 0x80000000 | balance) end
  end
  local function amounts(cash, balance) return F.money() == cash and word() == (0x80000000 | balance) end

  return {
    tap=tap, await=await, choose=choose, warp=warp, unlocked=unlocked, main=main, personal=personal,
    bank=bank, selecting=selecting, choosing=choosing, openAmounts=openAmounts, openUnits=openUnits, openBank=openBank,
    openPersonal=openPersonal, leaveBank=leaveBank, saveContinue=saveContinue, word=word, put=put, amounts=amounts,
  }
end
