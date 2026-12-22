#!/usr/bin/env python3
"""Verify the guarded garden route, permanent geometry and Rustboro isolation."""
import io
import struct

from PIL import Image

from RenderPrivateIsland import tiles
from ValidateBorderTerrain import World, behaviour_values
from VerifyPrivateIsland import (
    FLOORS, GARDEN, GARDEN_LAYOUT, GARDEN_MAP, HOUSE, LAYOUT, PHASE6, ROOT, neighbors, reachable, snapshot,
)


ART_BASE = "6fab12510e6680e133c4cdc0857fb1ebecf90f82"  # 7.1, garden art under review
WELL = {0x3D9, 0x3DA}
WELL_WATER = {989, 990}  # the well keeps its water when the windows light up (palette 6, colours 13-15)
WINDOW_COLOURS = {13, 14, 15}
# Planters of the front facade that pointed at pieces of another colour: (metatile, quadrant): new reference.
PLANTERS = {(0x3AF, 6): 0x637E, (0x3B3, 7): 0x2376, (0x3B4, 6): 0x2378, (0x3B4, 7): 0x637D}
FRONT_DOOR = 0x3B2


def bed_perimeter(x, y, width):
    return ({(col, row) for col in range(x - 1, x + width + 1) for row in (y - 1, y + 2)}
            | {(col, row) for col in (x - 1, x + width) for row in (y, y + 1)})


def check_art(layout, blocks, fields, perimeter, grass):
    old_blocks = struct.unpack(f"<{len(blocks)}H", snapshot(ART_BASE, layout["blockdata_filepath"]))
    w = layout["width"]
    flank = {(x, y) for x in (0, 1, 18, 19) for y in range(8, 12)}
    roof_base = {(x, y) for x in range(6, 15) for y in range(2)}
    facade_edges = {(x, y) for x in (6, 14) for y in (2, 3)}
    edited = perimeter | flank | roof_base | facade_edges
    for i, (old, new) in enumerate(zip(old_blocks, blocks)):
        cell = i % w, i // w
        assert (old ^ new) & 0xF000 == 0
        if cell in flank and cell[0] in (1, 18):
            assert old & 0xC00 and new == 0x3000 | grass
        else:
            assert (old ^ new) & 0xC00 == 0
    rustboro = "data/tilesets/secondary/rustboro"
    before = snapshot(ART_BASE, f"{rustboro}/metatiles.bin")
    after = (ROOT / rustboro / "metatiles.bin").read_bytes()
    old_attrs = snapshot(ART_BASE, f"{rustboro}/metatile_attributes.bin")
    new_attrs = (ROOT / rustboro / "metatile_attributes.bin").read_bytes()
    old_tiles = list(tiles(io.BytesIO(snapshot(ART_BASE, f"{rustboro}/tiles.png"))))
    new_tiles = list(tiles(ROOT / rustboro / "tiles.png"))
    primary = (ROOT / "data/tilesets/primary/general/night_metatiles.bin").read_bytes()

    def refs(data, tile):
        return struct.unpack_from("<8H", data, (tile - 512) * 16)

    for i, block in enumerate(blocks):
        if (i % w, i // w) in edited:
            continue
        assert block == old_blocks[i]
        index = block & 1023
        if index < 512 or index in WELL:
            continue
        assert (index - 512) * 2 + 2 <= len(old_attrs)
        pos = (index - 512) * 2
        assert new_attrs[pos:pos + 2] == old_attrs[pos:pos + 2]
        assert refs(before, index) == refs(after, index)
        for ref in refs(after, index):
            tile = (ref & 1023) - 512
            if tile >= 0:
                assert old_tiles[tile].tobytes() == new_tiles[tile].tobytes()

    # Each interior of a bed uses the original Route 104 berry-soil quadrants.
    # All six pieces must use only these native soil and edge tiles, with no top layer.
    soil_refs = {ref & ~0xC00 for i in (0x14B, 0x14C, 0x14D)
                 for ref in struct.unpack_from("<4H", primary, i * 16)}
    soil_ids = {blocks[y * w + x] & 1023 for x, y in fields}
    assert len(soil_ids) == 6
    for tile in soil_ids:
        parts = refs(after, tile)
        assert not any(parts[4:]) and {ref & ~0xC00 for ref in parts[:4]} <= soil_refs
        assert struct.unpack_from("<H", new_attrs, (tile - 512) * 2)[0] == 0
    assert {(i % w, i // w) for i, block in enumerate(blocks) if (block & 1023) in soil_ids} == fields
    assert refs(after, blocks[5 * w + 4] & 1023)[:4] == struct.unpack_from("<4H", primary, 0x14C * 16)

    # The upper two graphic rows occupy the impassable margin above this
    # 20x16 map. Their four lower rows are within the original facade.
    roof_data = ROOT / "data/layouts/PrivateIsland_Garden/roof.bin"
    roof = struct.unpack("<18H", roof_data.read_bytes())
    assert all(value & 0xFC00 == 0x3C00 for value in roof)
    for row in (roof[:9], roof[9:]):
        assert any((value & 1023) >= 512 for value in row)
        for value in row:
            tile = value & 1023
            if tile >= 512:
                assert tile < 512 + len(new_attrs) // 2
                assert struct.unpack_from("<H", new_attrs, (tile - 512) * 2)[0] == 0

    door = blocks[3 * w + 10] & 1023
    assert door == old_blocks[3 * w + 10] & 1023
    still = Image.new("P", (16, 32))
    for row in (2, 3):
        for i, ref in enumerate(refs(after, blocks[row * w + 10] & 1023)[4:]):
            assert ref >> 12 == 6
            art = new_tiles[(ref & 1023) - 512]
            if ref & 0x400:
                art = art.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
            if ref & 0x800:
                art = art.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
            still.paste(art, (8 * (i % 2), 8 * (i // 2) + 16 * (row - 2)))
    with Image.open(ROOT / "graphics/door_anims/private_garden.png") as animation:
        assert animation.size == (16, 96)
        assert animation.crop((0, 0, 16, 32)).tobytes() == still.tobytes()
        assert len({animation.crop((0, y, 16, y + 32)).tobytes() for y in (0, 32, 64)}) == 3
    print("PASS: six-row facade and native soil remain isolated, the closed door matches frame zero")


def check_graphics(world):
    path = ROOT / "data/tilesets/secondary/rustboro"

    def previous(file):
        return snapshot(PHASE6, path.relative_to(ROOT) / file)

    old_defs = previous("metatiles.bin")
    defs = (path / "metatiles.bin").read_bytes()
    attrs = (path / "metatile_attributes.bin").read_bytes()
    first = 512 + len(old_defs) // 16
    end = 512 + len(defs) // 16
    corrected, corrected_attrs = bytearray(old_defs), bytearray(previous("metatile_attributes.bin"))
    for (tile, quadrant), ref in PLANTERS.items():
        struct.pack_into("<H", corrected, (tile - 512) * 16 + quadrant * 2, ref)
    behaviour = behaviour_values(str(ROOT))
    struct.pack_into("<H", corrected_attrs, (FRONT_DOOR - 512) * 2, behaviour["MB_ANIMATED_DOOR"])
    assert defs.startswith(corrected) and first < end <= 1024
    assert attrs.startswith(corrected_attrs) and len(defs) == 8 * len(attrs)
    before = io.BytesIO(previous("tiles.png"))
    after = path / "tiles.png"
    assert Image.open(before).getpalette() == Image.open(after).getpalette()
    old_tiles, new_tiles = list(tiles(before)), list(tiles(after))
    assert len(old_tiles) == len(new_tiles) == 512
    changed = {512 + i for i, (a, b) in enumerate(zip(old_tiles, new_tiles)) if a.tobytes() != b.tobytes()}
    primary = (ROOT / "data/tilesets/primary/general/night_metatiles.bin").read_bytes()
    protected = {ref & 1023 for ref, in struct.iter_unpack("<H", old_defs + primary)}
    protected |= set(range(640, 672)) | set(range(960, 964)) | set(range(1016, 1024))
    assert changed and changed.isdisjoint(protected)
    # The night palette lights colours 13-15 of bank 6, so only window panes may use them.
    lit = {512 + i for i, tile in enumerate(new_tiles) if WINDOW_COLOURS & set(tile.tobytes())}
    well = {ref for tile in WELL for ref in struct.unpack_from("<8H", defs, (tile - 512) * 16)}
    assert WELL_WATER <= {ref & 1023 for ref in well if ref >> 12 == 0}
    assert lit.isdisjoint(ref & 1023 for ref in well if ref >> 12 == 6)
    for file in (path / "palettes").glob("*.pal"):
        if file.name == "15.pal":  # bank 6 at night, checked by VerifyPrivateIsland
            continue
        assert file.read_text().splitlines() == previous(file.relative_to(path)).decode().splitlines()
    route = 512 + len(snapshot(HOUSE, path.relative_to(ROOT) / "metatiles.bin")) // 16
    for layout in world.layouts.values():
        if layout["secondary_tileset"] == "gTileset_Rustboro" and layout["id"] != GARDEN_LAYOUT:
            # The island also uses the metatiles of its route.
            assert all((cell & 1023) < first or (cell & 1023) >= route and layout["id"] == LAYOUT
                       for cell in world.blocks(layout)[2]), layout["id"]
    print(f"PASS: {end-first} append-only Rustboro metatiles, {len(changed)} unused tile slots, no daytime palette changes")


def main():
    world = World(str(ROOT))
    room = world.maps[GARDEN_MAP]
    ground = world.maps["MAP_PRIVATE_ISLAND_CHALET1F"]
    assert room["name"] == GARDEN and room["region"] == "REGION_HOENN" and room["map_type"] == "MAP_TYPE_ROUTE"
    assert room["region_map_section"] == ground["region_map_section"] == "MAPSEC_PRIVATE_ISLAND"
    assert not any(room[key] for key in ("connections", "object_events", "coord_events"))
    well = {(16, 3), (17, 3)}
    assert {(sign["x"], sign["y"]) for sign in room["bg_events"]} == well and len(room["bg_events"]) == len(well)
    assert all(sign["script"] == "PrivateIsland_Garden_EventScript_Well" for sign in room["bg_events"])
    assert room["warp_events"] == [{"x": 10, "y": 3, "elevation": 3, "dest_map": ground["id"], "dest_warp_id": "2"}]
    assert ground["warp_events"][2] == {"x": 8, "y": 1, "elevation": 0, "dest_map": GARDEN_MAP, "dest_warp_id": "0"}
    for map_id, area in world.maps.items():
        assert sum(warp["dest_map"] == GARDEN_MAP for warp in area.get("warp_events", [])) == (map_id == ground["id"])
    for file in ("src/data/heal_locations.h", "src/data/wild_encounters.json", "data/event_scripts.s"):
        assert GARDEN_MAP not in (ROOT / file).read_text()
    script = (ROOT / f"data/maps/{FLOORS[0]}/scripts.inc").read_text()
    assert "callnative PrivateIsland_ScrHasChalet\n\tgoto_if_eq VAR_RESULT, FALSE," in script
    assert "setmetatile 8, 1, METATILE_PrivateChalet_Door, FALSE" in script
    assert "PrivateIsland_HasChalet();" in (ROOT / "src/private_island.c").read_text()
    print("PASS: one bidirectional, guarded warp; no direct access, encounters, connections, or heal point")

    layout = world.layouts[GARDEN_LAYOUT]
    assert room["layout"] == GARDEN_LAYOUT
    assert (layout["primary_tileset"], layout["secondary_tileset"]) == ("gTileset_GeneralNight", "gTileset_Rustboro")
    width, height, blocks = world.blocks(layout)
    assert (width, height) == (20, 16)
    cells = {(x, y): blocks[y * width + x] for y in range(height) for x in range(width)}
    behaviour = behaviour_values(str(ROOT))
    walk = {cell for cell, block in cells.items() if not block & 0xC00}
    door = (10, 3)
    assert all(block >> 12 == 3 for block in blocks)
    assert reachable((10, 4), walk - {door}) == walk - {door}
    assert all(0 < x < width - 1 and 0 < y < 12 for x, y in walk)
    for cell, block in cells.items():
        name = "MB_ANIMATED_DOOR" if cell == door else "MB_NORMAL"
        if cell in walk:
            assert world.behaviour(layout, block) == behaviour[name], cell
    assert door in walk and set(neighbors(door)) & walk == {(10, 4)}

    plots = [(3, 5, 3), (14, 5, 3), (2, 9, 4), (14, 9, 4)]
    fields = {(x + dx, y + dy) for x, y, size in plots for dx in range(size) for dy in (0, 1)}
    assert len(fields) == 28
    perimeter = set().union(*(bed_perimeter(*plot) for plot in plots))
    grass = 1
    check_art(layout, blocks, fields, perimeter, grass)
    assert all(cell not in walk and set(neighbors(cell)) & walk for cell in fields)
    assert perimeter <= walk
    for x, y in perimeter:
        tile = cells[x, y] & 1023
        assert tile == grass or 0x3DB <= tile <= 0x3E4, (x, y, tile)
    print("PASS: all four beds have a connected, plant-free perimeter one tile wide on every side")
    assert {(x, y) for x in range(7, 13) for y in range(8, 12)} <= walk
    assert all((x, y) not in walk for x in (16, 17) for y in (2, 3))
    assert {(16, 4), (17, 4)} <= walk
    print(f"PASS: {len(walk)-1} connected land cells, {len(fields)} reachable occupied plots, 24 unobstructed meadow cells, accessible well, impassable boundaries")
    check_graphics(world)


if __name__ == "__main__":
    main()
