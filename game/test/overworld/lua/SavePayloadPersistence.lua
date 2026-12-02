-- Disposable v16 fixture with populated item, mail, party and PC records.
local here = (debug.getinfo(1, "S").source:sub(2)):match("^(.*[/\\])") or ""
package.path = here .. "?.lua;" .. package.path
local S = require("symbols")
local F = require("lib").new(S, os.getenv("PW_CASE_NAME") or "SavePayloadPersistence")

local function bytes(addr, len)
  local out = {}
  for i = 0, len - 1 do out[#out + 1] = string.char(F.r8(addr + i)) end
  return table.concat(out)
end

local function identity(addr)
  local pid = F.r32(addr)
  local key = pid ~ F.r32(addr + 4)
  local w = {}
  for i = 0, 11 do w[i] = F.r32(addr + 32 + i * 4) ~ key end
  local order = {}
  for i = 0, 3 do order[i] = F.r8(S.sSubstructOffsets + i * 24 + pid % 24) * 3 end
  local a, b, c = w[order[0]], w[order[0] + 1], w[order[0] + 2]
  local d, e = w[order[1] + 1], w[order[3] + 2]
  return ((a >> 26) & 63) | (((b >> 29) & 7) << 6) | (((c >> 30) & 3) << 9)
       | (((d >> 11) & 31) << 11) | (((d >> 27) & 7) << 16) | (((e >> 28) & 1) << 19)
end

local function identities()
  local out, nonzero = {}, 0
  local party = F.r8(S.gPartiesCount)
  for i = 0, party - 1 do
    local id = identity(S.gParties + i * S.Pokemon.size)
    out[#out + 1] = id
    if id ~= 0 then nonzero = nonzero + 1 end
  end
  local storage = F.r32(S.gPokemonStoragePtr)
  for i = 0, 14 * 30 - 1 do
    local addr = storage + 4 + i * 80
    if F.r8(addr + 19) & 2 ~= 0 then
      local id = identity(addr)
      out[#out + 1] = id
      if id ~= 0 then nonzero = nonzero + 1 end
    end
  end
  return table.concat(out, ","), nonzero
end

local function snapshot()
  local sb1, sb2 = F.sb1(), F.sb2()
  local ids, nonzero = identities()
  return {
    pc = bytes(sb1 + 0x4A0, 4), -- compiler-pinned SaveBlock1.pcItems[0]
    bag = bytes(sb1 + 0x6F8, 4), -- compiler-pinned SaveBlock1.bag.items[0]
    mail = bytes(sb1 + S.SaveBlock1.mail, 34),
    party = bytes(S.gParties, F.r8(S.gPartiesCount) * S.Pokemon.size),
    ids = ids, nonzero = nonzero,
    key = F.r32(sb2 + S.SaveBlock2.encryptionKey),
  }
end

local function quantity(s)
  return ((s.bag:byte(3) | (s.bag:byte(4) << 8)) ~ (s.key & 0xFFFF)) & 0xFFFF
end

F.run(function()
  if not F.check("own fixture loads", F.boot(37)) then F.finish(); return end
  local before = snapshot()
  F.check("PC Potion x7 populated", before.pc:byte(1) == 28 and before.pc:byte(3) == 7)
  F.check("bag Potion x9 populated", before.bag:byte(1) == 28 and quantity(before) == 9)
  F.check("mail record populated", before.mail:byte(1) == 1 and before.mail:byte(33) == 200)
  F.check("regional identities nonzero", before.nonzero > 0, "count=" .. before.nonzero)
  local oldCounter = F.r32(S.gSaveCounter)
  F.tap("Start")
  if not F.check("Save icon available", F.selectStartIcon(7)) then F.finish(); return end
  F.w16(S.gSaveAttemptStatus, 0xFFFF)
  local done = false
  for frame = 1, 3000 do
    joypad.set(frame % 20 == 1 and { A = true } or {})
    emu.frameadvance()
    if F.r16(S.gSaveAttemptStatus) ~= 0xFFFF then done = true; break end
  end
  F.idle(60)
  F.check("save wrote alternate slot", done and F.r32(S.gSaveCounter) ~= oldCounter)
  client.reboot_core(); F.idle(240)
  if not F.check("Continue loads after reset", F.boot(37)) then F.finish(); return end
  local after = snapshot()
  F.check("PC items preserved", before.pc == after.pc)
  F.check("bag items preserved", before.bag:byte(1) == after.bag:byte(1) and
    quantity(before) == quantity(after),
    string.format("qty %d -> %d, key %08X -> %08X", quantity(before), quantity(after), before.key, after.key))
  F.check("mail preserved", before.mail == after.mail)
  F.check("party preserved", before.party == after.party)
  F.check("regional identities preserved", before.ids == after.ids and after.nonzero > 0,
    "before=" .. before.nonzero .. " after=" .. after.nonzero)
  F.finish()
end)
