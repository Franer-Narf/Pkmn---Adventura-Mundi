-- Shared measurements and actual A input for overworld follower scenarios.
return function(F, S, standing)
  local function tap(key, settle)
    F.press(key, 2); F.idle(settle)
  end
  local function visibleFollower()
    local follower, count = nil, 0
    for i = 0, 15 do
      local obj = S.gObjectEvents + i * S.ObjectEvent.stride
      if F.r8(obj) & 1 ~= 0 and F.r8(obj + S.ObjectEvent.localId) == 0xFE
        and F.r8(obj + S.ObjectEvent.flags1) & 96 == 0 then
        follower, count = obj, count + 1
      end
    end
    return follower, count
  end
  local function displayed() return (visibleFollower()) end
  local function visibleCount() return select(2, visibleFollower()) end
  local function turnToFollower()
    local obj = displayed()
    if not obj then return false end
    local x,y = F.pos()
    local dx,dy = F.rs16(obj + S.ObjectEvent.x) - 7 - x, F.rs16(obj + S.ObjectEvent.y) - 7 - y
    if math.abs(dx) + math.abs(dy) ~= 1 then return false end
    local dirs = {Up=2,Down=1,Left=3,Right=4}
    local dir = dx == 0 and (dy < 0 and "Up" or "Down") or (dx < 0 and "Left" or "Right")
    local player = S.gObjectEvents + F.r8(S.gPlayerAvatar + 5) * S.ObjectEvent.stride
    if F.r8(player + S.ObjectEvent.facing) & 15 ~= dirs[dir] then F.face(dir) end
    return displayed() ~= nil and F.pos() == x and select(2,F.pos()) == y
  end

  local function rawString(address)
    local t = {}
    for i = 0, 127 do
      local v = F.r8(address + i)
      if v == 255 then break end
      if v >= 187 and v <= 212 then t[#t + 1] = string.char(65 + v - 187)
      elseif v >= 213 and v <= 238 then t[#t + 1] = string.char(97 + v - 213)
      else t[#t + 1] = " " end
    end
    return table.concat(t)
  end
  local function resourceUsage()
    local heap, sprites, tiles, palettes, tasks = 0, 0, 0, 0, 0
    local addr = S.gHeap
    for _ = 1, 512 do
      if addr < S.gHeap or addr >= S.gHeap + 0x1C500 or F.r16(addr + 2) ~= 0xA3A3 then break end
      if F.r16(addr) & 1 ~= 0 then heap = heap + (F.r32(addr + S.MemBlock.size) & S.MemBlock.sizeMask) end
      addr = F.r32(addr + S.MemBlock.next)
      if addr == S.gHeap then break end
    end
    for i = 0, 63 do sprites = sprites + (F.r8(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1) end
    for i = 0, 15 do
      if F.r16(S.sSpritePaletteTags + 2 * i) ~= 0xFFFF then palettes = palettes + 1 end
      if F.r8(S.gTasks + S.Task.stride * i + S.Task.isActive) ~= 0 then tasks = tasks + 1 end
    end
    for i = 0, 127 do
      local bits = F.r8(S.sSpriteTileAllocBitmap + i)
      for j = 0, 7 do tiles = tiles + ((bits >> j) & 1) end
    end
    return {heap = heap, sprites = sprites, oam = F.r8(S.sOamDummyIndex), obj_tiles = tiles,
      palettes = palettes, tasks = tasks}
  end
  local function resources(label)
    local usage = resourceUsage()
    F.L(string.format("RESOURCES %s heap=%d sprites=%d oam=%d obj_tiles=%d palettes=%d tasks=%d",
      label, usage.heap, usage.sprites, usage.oam, usage.obj_tiles, usage.palettes, usage.tasks))
    return string.format("%d/%d/%d/%d/%d", usage.heap, usage.sprites, usage.obj_tiles, usage.palettes, usage.tasks)
  end
  local function talk(beforePress, sample)
    if not standing() or not turnToFollower() then return nil end
    F.w8(S.gStringVar4, 255)
    if beforePress then beforePress() end
    F.press("A", 2)
    local message, locked = "", false
    for _ = 1, 150 do
      locked = locked or not standing()
      message = rawString(S.gStringVar4)
      if message ~= "" and locked then break end
      F.idle(1)
    end
    local nickname = rawString(S.gStringVar1)
    if sample == "petting" then
      if message:find("You pet",1,true) then resources(sample) end
    elseif sample then
      resources(sample)
    end
    F.idle(70)
    for _ = 1, 20 do
      if standing() then return locked and message or nil, nickname end
      tap("B", 25)
    end
    return nil, nickname
  end

  return { displayed = displayed, visibleCount = visibleCount, turnToFollower = turnToFollower,
    resources = resources, resourceUsage = resourceUsage, rawString = rawString, talk = talk }
end
