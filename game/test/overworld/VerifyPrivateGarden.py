#!/usr/bin/env python3
"""Verify the guarded garden route, its geometry, its own tileset and Rustboro isolation."""
from functools import cache
import io
import re
import struct

from PIL import Image

from RenderPrivateIsland import constants, tiles
from ValidateBorderTerrain import World, behaviour_values
from VerifyPrivateIsland import (
    FLOORS, GARDEN, GARDEN_LAYOUT, GARDEN_MAP, HOUSE, LAYOUT, PHASE6, ROOT, before_headbutt, neighbors, reachable,
    snapshot,
)


RUSTBORO = "data/tilesets/secondary/rustboro"
PRIVATE_GARDEN = "data/tilesets/secondary/private_garden"
WINDOW_COLOURS = {13, 14, 15}  # lit at night in palette 6
CROP_TILES = 836  # CROP_FIRST_BG_TILE, 40 tiles
# Planters of the front facade that pointed at pieces of another colour: (metatile, quadrant): new reference.
PLANTERS = {(0x3AF, 6): 0x637E, (0x3B3, 7): 0x2376, (0x3B4, 6): 0x2378, (0x3B4, 7): 0x637D}
FRONT_DOOR = 0x3B2
SIZE = (30, 24)
DOOR = (14, 3)
WELL = {(x, y) for x in (22, 23) for y in (5, 6)}
BEDS = [(5, 8, 3), (22, 9, 3), (4, 14, 4), (22, 14, 4)]
# The oratory of Our Lady of Mount Carmel: its cross stands before the wall and its three lowest rows on the grass.
ORATORY = {(x, y) for x in (5, 6, 7) for y in (4, 5, 6)}
ORATORY_TOP = {(x, 3) for x in (5, 6, 7)}
IMAGE_PALETTE = 7
TREES = [(9, 6), (25, 4), (10, 15), (19, 13)]
HOUSE_X, HOUSE_WIDTH = 8, 13
# The wall stands on these cells. The posts of the south side also show in the two cells above them.
WALL = ({(x, 3) for x in (*range(2, HOUSE_X), *range(HOUSE_X + HOUSE_WIDTH, 28))} | {(x, 18) for x in range(2, 28)}
        | {(x, y) for x in (2, 27) for y in range(3, 19)})
POST_TOPS = {(2, 2), (27, 2), (9, 17), (20, 17)}


def bed_perimeter(x, y, width):
    return ({(col, row) for col in range(x - 1, x + width + 1) for row in (y - 1, y + 2)}
            | {(col, row) for col in (x - 1, x + width) for row in (y, y + 1)})


def artwork(metatiles, sheet):
    """Return a function that draws a metatile as 16x16 (palette, colour) pairs, one set per layer."""
    primary = (ROOT / "data/tilesets/primary/general/night_metatiles.bin").read_bytes()
    graphics = list(tiles(ROOT / "data/tilesets/primary/general/tiles.png"))
    graphics += [Image.new("P", (8, 8))] * (512 - len(graphics)) + list(tiles(io.BytesIO(sheet)))

    @cache
    def draw(tile):
        layers = {}, {}
        data = primary if tile < 512 else metatiles
        for i, ref in enumerate(struct.unpack_from("<8H", data, tile % 512 * 16)):
            for y in range(8):
                for x in range(8):
                    colour = graphics[ref & 1023].getpixel((7 - x if ref & 0x400 else x, 7 - y if ref & 0x800 else y))
                    if colour or i < 4:
                        layers[i // 4][i % 2 * 8 + x, i % 4 // 2 * 8 + y] = ref >> 12, colour
        return layers
    return draw


def check_art(layout, cells, fields):
    """The house joins its roof and its wall; the well and the soil are the approved ones."""
    path = ROOT / PRIVATE_GARDEN
    metatiles, attrs = (path / "metatiles.bin").read_bytes(), (path / "metatile_attributes.bin").read_bytes()
    sheet = (path / "tiles.png").read_bytes()
    count = len(attrs) // 2
    assert len(metatiles) == count * 16 and 512 + len(list(tiles(io.BytesIO(sheet)))) <= CROP_TILES
    used = {ref & 1023 for ref, in struct.iter_unpack("<H", metatiles)}
    assert max(used) < CROP_TILES
    new = artwork(metatiles, sheet)
    old = artwork(snapshot(HOUSE, f"{RUSTBORO}/metatiles.bin"), snapshot(HOUSE, f"{RUSTBORO}/tiles.png"))
    old_attrs = snapshot(HOUSE, f"{RUSTBORO}/metatile_attributes.bin")
    previous = struct.unpack("<320H", snapshot(HOUSE, layout["blockdata_filepath"]))
    grass = new(1)

    def attribute(data, tile):
        return struct.unpack_from("<H", data, (tile - 512) * 2)[0]

    def same(cell, source):
        tile, before = cells[cell] & 1023, previous[source[1] * 20 + source[0]] & 1023
        assert new(tile) == old(before), cell
        assert tile < 512 or attribute(attrs, tile) == attribute(old_attrs, before), cell

    for x, y in WELL:
        same((x, y), (x - 6, y - 3))
    soil = {}
    for (x, y, width), (px, py) in zip(BEDS, ((3, 5), (14, 5), (2, 9), (14, 9))):
        for dx in range(width):
            for dy in (0, 1):
                same((x + dx, y + dy), (px + dx, py + dy))
                soil[cells[x + dx, y + dy] & 1023] = True
    assert len(soil) == 6 and {cell for cell, block in cells.items() if block & 1023 in soil} == fields
    for tile in soil:
        assert not new(tile)[1], tile  # crops are drawn on the empty top layer

    # The wall only adds palette 6 pixels, none of them lit at night, over grass.
    for cell in WALL - ORATORY_TOP | POST_TOPS:
        below, wall = new(cells[cell] & 1023)
        assert below == grass[0] and wall, cell
        assert all(palette == 6 and colour not in WINDOW_COLOURS for palette, colour in wall.values()), cell
        assert attribute(attrs, cells[cell] & 1023) == 0x1000, cell  # covered: the player walks in front

    rows = 2
    roof = struct.unpack(f"<{rows * HOUSE_WIDTH}H", (ROOT / "data/layouts/PrivateIsland_Garden/roof.bin").read_bytes())
    assert all(value & 0xFC00 == 0x3C00 for value in roof)
    assert constants("GARDEN_ROOF") == {"X": HOUSE_X, "WIDTH": HOUSE_WIDTH, "ROWS": rows}
    front = {(x, y) for x in range(HOUSE_X, HOUSE_X + HOUSE_WIDTH) for y in range(4)}
    # The house only uses its own palette and the one of the grass and the trees behind it.
    assert all(cells[cell] & 1023 >= 512 for cell in front)
    assert {palette for cell in front for palette, _ in new(cells[cell] & 1023)[1].values()} <= {2, 6}
    check_oratory(new, cells)
    in_map = {block & 1023 for block in (*cells.values(), *roof) if block & 1023 >= 512}
    # The pieces of the previous, narrower house are still in the tileset.
    assert in_map <= set(range(512, 512 + count))

    door = cells[DOOR] & 1023
    labels = (ROOT / "include/constants/metatile_labels.h").read_text()
    assert int(re.search(r"METATILE_PrivateGarden_Door\s+(0x\w+)", labels)[1], 16) == door
    assert "{METATILE_PrivateGarden_Door,                           &gTileset_PrivateGarden," in (
        ROOT / "src/field_door.c").read_text()
    still = Image.new("P", (16, 32))
    for row in (2, 3):
        for (x, y), (palette, colour) in new(cells[DOOR[0], row] & 1023)[1].items():
            assert palette == 6
            still.putpixel((x, y + 16 * (row - 2)), colour)
    with Image.open(ROOT / "graphics/door_anims/private_garden.png") as animation:
        assert animation.size == (16, 96)
        assert animation.crop((0, 0, 16, 32)).tobytes() == still.tobytes()
        assert len({animation.crop((0, y, 16, y + 32)).tobytes() for y in (0, 32, 64)}) == 3
    print(f"PASS: well and soil keep their approved graphics; {len(WALL)} wall cells; {len(in_map)} of {count} metatiles in use")


def check_oratory(new, cells):
    """The image has its own palette, a copy of Rustboro's otherwise, and its figures and candles stay lit at night."""
    for cell in ORATORY | ORATORY_TOP:
        assert cells[cell] & 0xC00 == 0xC00, cell
        below, above = new(cells[cell] & 1023)
        palettes = {palette for palette, _ in (*below.values(), *above.values())}
        assert palettes <= ({2, 6} if cell in ORATORY_TOP else {2, 6, IMAGE_PALETTE}), (cell, palettes)
    users = {cell for cell, block in cells.items()
             if IMAGE_PALETTE in {palette for layer in new(block & 1023) for palette, _ in layer.values()}}
    assert users and users <= ORATORY
    own, shared = ROOT / PRIVATE_GARDEN / "palettes", ROOT / RUSTBORO / "palettes"
    for file in shared.iterdir():
        if file.stem != f"{IMAGE_PALETTE:02}":
            assert (own / file.name).read_text().split() == file.read_text().split(), file.name
    assert (own / f"{IMAGE_PALETTE:02}.pla").read_text().split() == [str(i) for i in range(5, 12)]
    assert len(list(own.glob("*.pal"))) == 16


def check_graphics(world):
    path = ROOT / RUSTBORO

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
    assert before_headbutt(attrs).startswith(corrected_attrs) and len(defs) == 8 * len(attrs)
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
    for file in (path / "palettes").glob("*.pal"):
        if file.name == "15.pal":  # bank 6 at night, checked by VerifyPrivateIsland
            continue
        assert file.read_text().splitlines() == previous(file.relative_to(path)).decode().splitlines()
    route = 512 + len(snapshot(HOUSE, path.relative_to(ROOT) / "metatiles.bin")) // 16
    for layout in world.layouts.values():
        if layout["secondary_tileset"] == "gTileset_Rustboro":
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
    assert not any(room[key] for key in ("connections", "coord_events"))
    signs = {(sign["x"], sign["y"]): (sign["script"].rsplit("_", 1)[1], sign["player_facing_dir"]) for sign in room["bg_events"]}
    assert len(signs) == len(room["bg_events"])
    assert signs == {cell: ("Well", "BG_EVENT_PLAYER_FACING_ANY") for cell in WELL} | {
        (x, 6): ("Oratory", "BG_EVENT_PLAYER_FACING_NORTH") for x in (5, 6, 7)}
    assert room["warp_events"] == [{"x": DOOR[0], "y": DOOR[1], "elevation": 3, "dest_map": ground["id"], "dest_warp_id": "2"}]
    assert ground["warp_events"][2] == {"x": 10, "y": 1, "elevation": 0, "dest_map": GARDEN_MAP, "dest_warp_id": "0"}
    for map_id, area in world.maps.items():
        assert sum(warp["dest_map"] == GARDEN_MAP for warp in area.get("warp_events", [])) == (map_id == ground["id"])
    for file in ("src/data/heal_locations.h", "src/data/wild_encounters.json", "data/event_scripts.s"):
        assert GARDEN_MAP not in (ROOT / file).read_text()
    script = (ROOT / f"data/maps/{FLOORS[0]}/scripts.inc").read_text()
    assert "callnative PrivateIsland_ScrHasChalet\n\tgoto_if_eq VAR_RESULT, FALSE," in script
    assert "setmetatile 10, 1, METATILE_PrivateChalet_Door, FALSE" in script
    assert "PrivateIsland_HasChalet();" in (ROOT / "src/private_island.c").read_text()
    print("PASS: one bidirectional, guarded warp; no direct access, encounters, connections, or heal point")

    layout = world.layouts[GARDEN_LAYOUT]
    assert room["layout"] == GARDEN_LAYOUT
    assert (layout["primary_tileset"], layout["secondary_tileset"]) == ("gTileset_GeneralNight", "gTileset_PrivateGarden")
    width, height, blocks = world.blocks(layout)
    assert (width, height) == SIZE
    cells = {(x, y): blocks[y * width + x] for y in range(height) for x in range(width)}
    behaviour = behaviour_values(str(ROOT))
    walk = {cell for cell, block in cells.items() if not block & 0xC00}
    path = (DOOR[0], DOOR[1] + 1)
    assert all(block >> 12 == 3 for block in blocks)
    assert reachable(path, walk - {DOOR}) == walk - {DOOR}
    for cell in walk:
        name = "MB_ANIMATED_DOOR" if cell == DOOR else "MB_NORMAL"
        assert world.behaviour(layout, cells[cell]) == behaviour[name], cell
    assert DOOR in walk and set(neighbors(DOOR)) & walk == {path}

    fields = {(x + dx, y + dy) for x, y, size in BEDS for dx in range(size) for dy in (0, 1)}
    trees = {(x + dx, y + dy) for x, y in TREES for dx in (0, 1) for dy in (0, 1)}
    inside = {(x, y) for x in range(3, 27) for y in range(4, 18)}
    # Everything inside the wall is open except the beds, the trees, the well and the oratory.
    assert walk - {DOOR} == inside - fields - trees - WELL - ORATORY
    assert {(x, 7) for x in (5, 6, 7)} <= walk
    assert len(fields) == 28 and len(trees) == 16
    for x, y in TREES:
        assert [cells[x + dx, y + dy] & 1023 for dy in (0, 1) for dx in (0, 1)] == [0x1D4, 0x1D5, 0x1E4, 0x1E5]
    check_art(layout, cells, fields)
    perimeter = set().union(*(bed_perimeter(*bed) for bed in BEDS))
    assert perimeter <= walk and all(cells[cell] & 1023 == 1 for cell in perimeter)
    assert all(set(neighbors(cell)) & walk for cell in fields | WELL)
    crops = (ROOT / "src/private_garden_crops.c").read_text()
    table = re.search(r"sCropBeds\[\] =\n\{\n(.*?)\n\};", crops, re.S)[1]
    assert [tuple(map(int, bed)) for bed in re.findall(r"\{(\d+), (\d+), (\d+)\}", table)] == BEDS
    assert f"CROP_FIRST_BG_TILE {CROP_TILES}\n" in crops
    print("PASS: all four beds have a connected, plant-free perimeter one tile wide on every side")

    header = (ROOT / "include/private_garden.h").read_text()
    left, right, top, bottom = (int(re.search(rf"PRIVATE_GARDEN_MEADOW_{side} (\d+)", header)[1])
                                for side in ("LEFT", "RIGHT", "TOP", "BOTTOM"))
    meadow = {(x, y) for x in range(left, right + 1) for y in range(top, bottom + 1)} & walk
    residents = (ROOT / "src/private_garden.c").read_text()
    table = re.search(r"sStartingPositions\[PARTY_SIZE\] =\n\{\n(.*?)\n\};", residents, re.S)[1]
    starts = {tuple(map(int, cell)) for cell in re.findall(r"\{(\d+), (\d+)\}", table)}
    assert len(starts) == 6 and starts <= meadow and meadow.isdisjoint(perimeter)
    # The partner waits by a bed, out of the residents' way.
    companion, = room["object_events"]
    spot = companion["x"], companion["y"]
    assert (companion["graphics_id"], companion["script"], companion["flag"], companion["elevation"]) == (
        "OBJ_EVENT_GFX_VAR_B", "Companion_EventScript_Talk", "FLAG_HIDE_COMPANION", 3)
    assert f"{{{GARDEN_MAP}, {companion['local_id']}, {spot[0]}, {spot[1]}, 3, " in (ROOT / "src/companions.c").read_text()
    assert spot in perimeter - meadow and reachable(path, walk - {DOOR, spot}) == walk - {DOOR, spot}
    print(f"PASS: {len(walk) - 1} connected land cells inside the wall, {len(fields)} reachable occupied plots, "
          f"{len(meadow)} meadow cells, accessible well")
    check_graphics(world)


if __name__ == "__main__":
    main()
