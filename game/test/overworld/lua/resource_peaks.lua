-- Peak use of the heap, sprites, OBJ tiles, OBJ palettes, tasks and stack during a suite (10.7).
-- lib.lua loads it only when PW_RESOURCES=1 and prints the peaks before the verdict. It samples
-- every SAMPLE frames and only reads memory, so a suite behaves the same with it on.
local SAMPLE = 20
local STACK_TOP = 0x03007E40   -- sp_sys in src/crt0.s
local HEAP_MAGIC = 0xA3A3

return function(S, r8, r16, r32)
  local peak = { heap = 0, block = 0, sprites = 0, tiles = 0, palettes = 0, tasks = 0 }
  local function raise(key, value) if value > peak[key] then peak[key] = value end end
  local frame = 0

  local function heap()
    local used, blocks, p = 0, 0, S.gHeap
    repeat
      if r16(p + 2) ~= HEAP_MAGIC then return end   -- not initialised yet
      if r16(p) & 1 ~= 0 then used = used + (r32(p + S.MemBlock.size) & S.MemBlock.sizeMask) end
      blocks, p = blocks + 1, r32(p + S.MemBlock.next)
    until p == S.gHeap or blocks > 1024
    return used, blocks
  end
  -- A frame can end inside an allocation, with the free space not split off yet, so a value counts
  -- only when the next frame still reaches it.
  local used0, blocks0

  local function sample()
    frame = frame + 1
    if frame % SAMPLE == 1 and used0 then
      local used, blocks = heap()
      if used then raise("heap", math.min(used, used0)); raise("block", math.min(blocks, blocks0)) end
    end
    if frame % SAMPLE ~= 0 then return end
    used0, blocks0 = heap()
    local n = 0
    for i = 0, S.Sprite.count - 1 do n = n + (r16(S.gSprites + i * S.Sprite.stride + S.Sprite.inUse) & 1) end
    raise("sprites", n)
    n = 0
    for i = 0, 124, 4 do
      local word = r32(S.sSpriteTileAllocBitmap + i)
      while word ~= 0 do word = word & (word - 1); n = n + 1 end
    end
    raise("tiles", n)
    n = 0
    for i = 0, S.SpritePalette.count - 1 do
      if r16(S.sSpritePaletteTags + i * 2) ~= S.SpritePalette.free then n = n + 1 end
    end
    raise("palettes", n)
    n = 0
    for i = 0, S.Task.count - 1 do n = n + r8(S.gTasks + i * S.Task.stride + S.Task.isActive) end
    raise("tasks", n)
  end

  local advance = emu.frameadvance
  emu.frameadvance = function() advance(); sample() end

  -- The free IWRAM between the variables and the stack starts at zero, so its lowest touched word
  -- is the deepest the stack has been since power-on.
  local function report()
    local low = S.__bss_end
    while low < STACK_TOP and r32(low) == 0 do low = low + 4 end
    return string.format("RESOURCES heap=%d blocks=%d sprites=%d tiles=%d palettes=%d tasks=%d stack=%d",
      peak.heap, peak.block, peak.sprites, peak.tiles, peak.palettes, peak.tasks, STACK_TOP - low)
  end
  return report
end
