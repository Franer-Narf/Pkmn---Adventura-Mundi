#!/usr/bin/env python3
"""Check the approved island, map registries and sole incoming ferry route."""
from collections import deque
import io
import json
import re
from pathlib import Path
import struct
import subprocess

from PIL import Image

from RenderPrivateIsland import chalet_overlay, tiles
from ValidateBorderTerrain import World, behaviour_values


ROOT = Path(__file__).resolve().parents[2]
BASE = "adventura-6.2-stable"
APPROVED = "adventura-6.3-redisenio-stable"
APPROVED_CHALET = "adventura-6.5-stable"
PHASE6 = "adventura-6.9-stable"
GARDEN = "PrivateIsland_Garden"
GARDEN_MAP = "MAP_PRIVATE_ISLAND_GARDEN"
GARDEN_LAYOUT = "LAYOUT_PRIVATE_ISLAND_GARDEN"
APPROVED_INTERIORS = "adventura-6.6-stable"
REDESIGN = "33c4d6da44e2e9e607a8abd592520cc61dfbbc7a"
NORTH_STRIP = "fd61689bf317c40f33aa626563320c2208a570d8"
DECORATIVE_CAVE = 0x383
TALL_GRASS = 0xD
# The hedge behind the house and three rock faces, which could be entered until the island review.
CLOSED = {(x, 25) for x in range(34, 48)} | {(28, 33), (28, 34), (54, 33)}
# Clearings between trees that could only be entered across those cells.
POCKETS = {(29, 32), (29, 33), (30, 32), (37, 26)}
NAME = "PrivateIsland_Exterior"
FLOORS = ("PrivateIsland_Chalet1F", "PrivateIsland_Chalet2F")
GROUND_SCRIPT, UPPER_SCRIPT = (f"{floor}_EventScript_" for floor in FLOORS)
# Furniture that answers the player, per floor. FREE_STANDING pieces answer from every side.
FURNITURE = (
    {GROUND_SCRIPT + "Fridge": {(1, 1)}, GROUND_SCRIPT + "Sink": {(2, 1), (3, 1)}, GROUND_SCRIPT + "Stove": {(4, 1)},
     GROUND_SCRIPT + "Cupboard": {(5, 1)}, GROUND_SCRIPT + "Fireplace": {(11, 2), (12, 2)},
     GROUND_SCRIPT + "Painting": {(13, 1)}, "EventScript_BookShelf": {(9, 1), (2, 8), (15, 9)},
     "EventScript_TV": {(14, 6)}, GROUND_SCRIPT + "Table": {(4, 5), (5, 5), (4, 6), (5, 6)},
     GROUND_SCRIPT + "Sofa": {(10, 6), (10, 7)}},
    {UPPER_SCRIPT + "Rest": {(10, 4), (11, 4), (10, 5), (11, 5)}, UPPER_SCRIPT + "StatConsole": {(15, 4)},
     UPPER_SCRIPT + "Wardrobe": {(6, 1), (7, 1)}, "EventScript_PictureBookShelf": {(8, 1)},
     GROUND_SCRIPT + "Painting": {(11, 1), (18, 1)}, UPPER_SCRIPT + "Desk": {(6, 7), (7, 7)},
     UPPER_SCRIPT + "Dresser": {(10, 9), (11, 9)}, "EventScript_BookShelf": {(15, 1), (16, 1), (18, 9), (20, 9)},
     UPPER_SCRIPT + "Washbasin": {(1, 1), (2, 1)}, UPPER_SCRIPT + "Toilet": {(4, 2)},
     UPPER_SCRIPT + "Bathtub": {(1, 6), (2, 6), (2, 7), (1, 8), (2, 8)}},
)
FREE_STANDING = (
    {(14, 6), (4, 5), (5, 5), (4, 6), (5, 6), (10, 6), (10, 7), (2, 8), (15, 9)},
    {(10, 4), (11, 4), (10, 5), (11, 5), (6, 7), (7, 7), (10, 9), (11, 9), (18, 9), (20, 9), (4, 2)}
    | {(1, 6), (2, 6), (2, 7), (1, 8), (2, 8)},
)
ROOM_SIZES = ((17, 11), (22, 11))
PC = (3, 8)
STAIRS = ({(14, 2), (15, 2)}, {(19, 2), (20, 2)})
MAP = "MAP_PRIVATE_ISLAND_EXTERIOR"
LAYOUT = "LAYOUT_PRIVATE_ISLAND_EXTERIOR"
SECTION = "MAPSEC_PRIVATE_ISLAND"


def snapshot(revision, file):
    return subprocess.check_output(["git", "show", f"{revision}:game/{file}"], cwd=ROOT)


def registries(file):
    return json.loads(snapshot(BASE, file)), json.loads((ROOT / file).read_bytes())


def neighbors(cell):
    x, y = cell
    return ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1))


def reachable(start, cells):
    assert start in cells, start
    seen = {start}
    pending = deque([start])
    while pending:
        for cell in neighbors(pending.popleft()):
            if cell in cells and cell not in seen:
                seen.add(cell)
                pending.append(cell)
    return seen


def check_corrections(approved, blocks, width):
    """The island review keeps every graphic and only closes CLOSED or opens tall grass."""
    opened = set()
    for i, (a, b) in enumerate(zip(approved, blocks)):
        cell = i % width, i // width
        assert a & 0x3FF == b & 0x3FF, cell
        if cell in CLOSED:
            assert not a & 0xC00 and b == a | 0xC00, cell
        elif a != b:
            assert a & 0x3FF == TALL_GRASS and a & 0xC00 and not b & 0xC00, cell
            opened.add(cell)
    walkable = {(i % width, i // width) for i, b in enumerate(blocks) if not b & 0xC00}
    for i, b in enumerate(blocks):
        cell = i % width, i // width
        if b & 0x3FF == TALL_GRASS and cell not in walkable:
            assert not any(n in walkable and blocks[n[1] * width + n[0]] >> 12 in (3, 4) for n in neighbors(cell)), cell
    print(f"PASS: every island graphic is unchanged; {len(CLOSED)} cells closed, {len(opened)} tall grass cells opened")


def check_transitions(world, layout, blocks):
    """The visual pass cannot move a collision, change a route or retile another map."""
    path = "data/tilesets/secondary/rustboro"
    primary = (ROOT / "data/tilesets/primary/general/night_metatiles.bin").read_bytes()
    secondary = snapshot(APPROVED, f"{path}/metatiles.bin")
    attrs = snapshot(APPROVED, f"{path}/metatile_attributes.bin")
    original = snapshot(BASE, f"{path}/metatiles.bin")
    previous_secondary = snapshot(NORTH_STRIP, f"{path}/metatiles.bin")
    previous_attrs = snapshot(NORTH_STRIP, f"{path}/metatile_attributes.bin")
    assert secondary.startswith(previous_secondary) and len(secondary) == len(previous_secondary) + 16
    assert attrs == previous_attrs + b"\0\0"
    assert len(secondary) == len(attrs) * 8 <= 512 * 16
    # Ignore the horizontal and vertical flip bits only. Keep the original palette.
    refs = {ref & ~0xC00 for ref, in struct.iter_unpack("<H", primary + original)}
    assert all(ref & ~0xC00 in refs for ref, in struct.iter_unpack("<H", secondary[len(original):]))
    first = (len(primary) + len(original)) // 16
    definitions = list(struct.iter_unpack("<8H", primary + secondary))
    assert set(range(first, len(definitions))) <= {b & 0x3FF for b in blocks}
    for other in world.layouts.values():
        if other["secondary_tileset"] == "gTileset_Rustboro" and other["id"] not in (LAYOUT, GARDEN_LAYOUT):
            assert all(b & 0x3FF < first for b in world.blocks(other)[2]), other["id"]

    # Compare against the original 92x80 design, before the edge corrections.
    prev = snapshot(REDESIGN, layout["blockdata_filepath"])
    before = struct.unpack(f"<{len(blocks)}H", prev)
    dark = set(definitions[0x171][:4])
    light = set(definitions[0x170][:4])
    ocean = set()
    trees = 0
    for i, (a, b) in enumerate(zip(before, blocks)):
        cell = i % layout["width"], i // layout["width"]
        assert (a ^ b) & 0xFC00 == 0, cell
        if not b & 0xC00:
            assert world.behaviour(layout, a) == world.behaviour(layout, b), cell
        tile = b & 0x3FF
        # Only one corner of a boundary cell can switch water tones. The pier
        # can use the same graphic as deep water, but has a different behavior.
        deep = (a & 0x3FF) == 0x171
        parts = definitions[tile]
        if deep or ((a & 0x3FF) == 0x170 and not any(parts[4:])):
            assert not any(parts[4:]) and set(parts[:4]) <= dark | light, cell
            assert sum(ref in (dark if deep else light) for ref in parts[:4]) >= 3, cell
            if deep:
                assert b & 0xC00 and world.behaviour(layout, a) == world.behaviour(layout, b), cell
                ocean.add(cell)
        if tile in (0x1D4, 0x1D5, 0x1D6, 0x1D7, 0x1E4, 0x1E5, 0x1E6, 0x1E7):
            lower = tile >= 0x1E4
            trees += not lower and tile % 2 == 0
            base = (tile & ~1) - 16 * lower
            top = i - (tile & 1) - layout["width"] * lower
            assert top >= 0 and top % layout["width"] < layout["width"] - 1, cell
            for dy in range(2):
                for dx in range(2):
                    assert blocks[top + dy * layout["width"] + dx] & 0x3FF == base + 16 * dy + dx, cell
    assert trees == 70
    # The mixed tree row and decorative cave are the only map changes here.
    width = layout["width"]
    previous_art = snapshot(NORTH_STRIP, layout["blockdata_filepath"])
    previous_blocks = struct.unpack(f"<{len(blocks)}H", previous_art)
    blue_row = {(x, 25) for x in range(34, 50)}
    cave = blocks[21 * width + 31]
    assert cave & 0x3FF == DECORATIVE_CAVE and cave & 0xC00
    assert blocks[20 * width + 31] & 0x3FF == 0x64
    assert definitions[DECORATIVE_CAVE] == definitions[0xA7]
    assert world.behaviour(layout, cave) == behaviour_values(str(ROOT))["MB_NORMAL"]
    assert all(blocks[y * width + x] & 0x3FF == 0x375 for x, y in blue_row)
    tiles = [block & 0x3FF for block in blocks]
    assert not {0x135, 0xCE}.intersection(tiles)
    assert tiles.count(0xE) == tiles.count(0x16) == 37
    for i, tile in enumerate(tiles):
        current, previous = blocks[i], previous_blocks[i]
        if current != previous:
            y, x = divmod(i, width)
            assert 17 <= x <= 76 and 20 <= y <= 26, (x, y)
            assert previous >> 12 > 1 and (previous & 0xC00 or (x, y) in blue_row), (x, y)
            assert (current ^ previous) & 0xFC00 == 0, (x, y)
        if tile == 0xE:
            roots = i + width
            if tiles[roots] == 0xC6:
                roots += width
            assert tiles[roots] == 0x16, divmod(i, width)
    print(f"PASS: {len(blocks)} approved cells keep the original terrain, {trees} complete trees, "
          f"{len(definitions) - first} island-only compositions using original tiles and palettes")
    return ocean


def check_chalet(world, layout, blocks, empty_land):
    path = "data/tilesets/secondary/rustboro"
    width = layout["width"]
    built = chalet_overlay(blocks, width)
    changed = {divmod(i, width) for i, (a, b) in enumerate(zip(blocks, built)) if a != b}
    assert changed and all(26 <= y <= 33 and 42 <= x <= 54 for y, x in changed)
    assert all((a ^ b) & 0xF000 == 0 for a, b in zip(blocks, built))
    doorway = (33, 48)
    assert all(bool(built[y * width + x] & 0xC00) == ((y, x) != doorway) for y, x in changed)
    assert (33, 48) in changed and (34, 48) not in changed
    land = empty_land - {(x, y) for y, x in changed - {doorway}}
    assert (48, 34) in reachable((45, 68), land) == land
    behavior = behaviour_values(str(ROOT))
    for y, x in changed:
        expected = "MB_ANIMATED_DOOR" if (y, x) == doorway else "MB_NORMAL"
        assert world.behaviour(layout, built[y * width + x]) == behavior[expected], (x, y)

    original = snapshot(APPROVED, f"{path}/metatiles.bin")
    current = snapshot(PHASE6, f"{path}/metatiles.bin")
    attrs = snapshot(PHASE6, f"{path}/metatile_attributes.bin")
    first, end = 512 + len(original)//16, 512 + len(current)//16
    assert current.startswith(original) and end <= 1024
    approved_attrs = bytearray(snapshot(APPROVED_CHALET, f"{path}/metatile_attributes.bin"))
    door_id = built[33 * width + 48] & 0x3FF
    struct.pack_into("<H", approved_attrs, (door_id - 512)*2, behavior["MB_NON_ANIMATED_DOOR"])
    assert attrs == approved_attrs
    for file in ("metatiles.bin", "tiles.png"):
        assert snapshot(PHASE6, f"{path}/{file}") == snapshot(APPROVED_CHALET, f"{path}/{file}")
    assert {built[y * width + x] & 0x3FF for y, x in changed} == set(range(first, end))

    old_graphics = list(tiles(io.BytesIO(snapshot(APPROVED, f"{path}/tiles.png"))))
    new_graphics = list(tiles(io.BytesIO(snapshot(PHASE6, f"{path}/tiles.png"))))
    assert len(old_graphics) == len(new_graphics) == 512
    changed_tiles = {512 + i for i, (a, b) in enumerate(zip(old_graphics, new_graphics))
                     if a.tobytes() != b.tobytes()}
    animated = set(range(640, 672)) | set(range(960, 964))
    assert changed_tiles and max(changed_tiles) < min(512 + 498, 1024 - 16)
    assert changed_tiles.isdisjoint(animated)
    for other in world.layouts.values():
        if other["secondary_tileset"] != "gTileset_Rustboro" or other["id"] == GARDEN_LAYOUT:
            continue
        assert other["primary_tileset"] == "gTileset_GeneralNight"
        assert all((b & 0x3FF) < first for b in world.blocks(other)[2]), other["id"]
    primary = (ROOT / "data/tilesets/primary/general/night_metatiles.bin").read_bytes()
    refs = {ref for ref, in struct.iter_unpack("<H", primary + original)}
    assert changed_tiles.isdisjoint({ref & 0x3FF for ref in refs})
    assert 6 not in {ref >> 12 for ref in refs}
    for i in range(16):
        pal = f"{path}/palettes/{i:02}.pal"
        if i not in (6, 15):
            assert (ROOT / pal).read_text().splitlines() == snapshot(APPROVED, pal).decode().splitlines()
    # Bank 6 takes 15.pal at night: the same art with three lit window colours.
    day, night = ((ROOT / f"{path}/palettes/{i:02}.pal").read_text().splitlines() for i in (6, 15))
    assert day[:-3] == night[:-3] and not set(day[-3:]) & set(night[-3:])
    for i in (6, 15):
        assert (ROOT / f"{path}/palettes/{i:02}.pla").read_text().split() == ["13", "14", "15"]
    print(f"PASS: {len(changed)} chalet cells, access through a single-tile doorway, unchanged elevation and remaining routes")
    print(f"PASS: {end-first} appended metatiles; {len(changed_tiles)} unused art slots and one unused palette")


def check_terrain(world, layout, blocks):
    approved = struct.unpack(f"<{len(blocks)}H", snapshot(APPROVED, layout["blockdata_filepath"]))
    check_corrections(approved, blocks, layout["width"])
    width, height = layout["width"], layout["height"]
    # src/fieldmap.c expands the layout by MAP_OFFSET_W and MAP_OFFSET_H.
    assert (width + 15) * (height + 14) <= 10240
    behavior = behaviour_values(str(ROOT))
    land, water, falls = set(), set(), set()
    heights = {}
    ocean = check_transitions(world, layout, approved)
    for index, block in enumerate(blocks):
        cell = x, y = index % width, index // width
        tile = block & 0x3FF
        if min(x, y, width - x - 1, height - y - 1) == 0:
            assert block == 0x1571, cell
        if block & 0xC00:
            continue
        elevation = heights[cell] = block >> 12
        terrain = world.behaviour(layout, block)
        if elevation == 1:
            assert terrain in (behavior["MB_OCEAN_WATER"], behavior["MB_WATERFALL"]), cell
            if terrain == behavior["MB_WATERFALL"]:
                falls.add(cell)
            else:
                water.add(cell)
        else:
            assert elevation in (0, 3, 4) and y >= 24, cell
            assert terrain in (behavior["MB_NORMAL"], behavior["MB_SAND"], behavior["MB_TALL_GRASS"]), cell
            assert (terrain == behavior["MB_TALL_GRASS"]) == (tile == TALL_GRASS), cell
            if elevation == 0:
                assert tile in (0xAF, 0xCF), cell
            land.add(cell)

    # Exclude the two fixed actors even if their underlying tiles are passable.
    land.remove((45, 69))
    assert (45, 72) not in water
    assert reachable((45, 68), land) == land - POCKETS and POCKETS < land
    land -= POCKETS
    assert {(47, 56), (40, 45), (45, 26), (24, 42), (56, 46), (45, 38)} <= land
    assert all((x, y) in land and heights[x, y] == 4 for x in range(42, 55) for y in range(26, 34)
               if (x, y) not in CLOSED)
    for cell in land:
        for other in neighbors(cell):
            if other in land:
                assert heights[cell] == heights[other] or 0 in (heights[cell], heights[other]), (cell, other)
    stairs = {cell for cell in land if blocks[cell[1]*width + cell[0]] & 0x3FF in (0xAF, 0xCF)}
    for x, y, depth in ((25, 49, 2), (47, 53, 2), (66, 50, 2), (45, 40, 3), (62, 37, 3)):
        for i in (x, x+1):
            assert (i, y-1) in land and (i, y+depth) in land
            for j in range(y, y+depth):
                stairs.remove((i, j))
    assert not stairs
    print(f"PASS: {len(land)} connected land cells, five stairways, clear elevated 13x8 site")

    # The upper basin has a forced downhill exit. Test both sides without treating
    # the falls as a normal channel that could be crossed horizontally.
    assert falls == {(x, y) for x in range(19, 22) for y in range(36, 40)}
    sea = reachable((36, 66), water)
    lake = reachable((65, 45), water)
    river = reachable((20, 40), water)
    spring = reachable((20, 35), water)
    areas = (sea, lake, river, spring)
    assert sum(map(len, areas)) == len(water) and set.union(*areas) == water
    for x, y in falls:
        assert (x, 35) in spring and (x, 40) in river
        assert not ({(x-1, y), (x+1, y)} & (land | water))
    # Only the two cells below the pier are separate from the outer ocean.
    assert reachable((0, 0), ocean) == ocean - {(45, 72), (46, 72)}
    for area in areas:
        shore = {n for cell in area for n in neighbors(cell) if n in land}
        assert all(heights[n] == 3 for n in shore)
        if area is spring:
            assert not shore
        else:
            assert len(shore) >= 2
        boundary = {cell for cell in area if not set(neighbors(cell)) <= area}
        print(f"PASS: {len(area)} water cells, {len(boundary)} boundary cells, {len(shore)} safe landings")
    return land


def check_interiors(world):
    maps = ["MAP_PRIVATE_ISLAND_CHALET1F", "MAP_PRIVATE_ISLAND_CHALET2F"]
    expected_warps = [
        [(8, 10, MAP, "0"), (14, 2, maps[1], "0"), (8, 1, GARDEN_MAP, "0"), (15, 2, maps[1], "1")],
        [(19, 2, maps[0], "1"), (20, 2, maps[0], "3")],
    ]
    behavior = behaviour_values(str(ROOT))
    asset_dir = Path("data/tilesets/secondary/private_chalet")
    # The enlarged rooms append their stairs, fireplace, tiled floors, partitions and bathroom. The
    # approved furniture keeps its tiles and metatiles.
    for file in ("metatiles.bin", "metatile_attributes.bin"):
        approved = snapshot(APPROVED_INTERIORS, asset_dir / file)
        assert (ROOT / asset_dir / file).read_bytes().startswith(approved), file
    original_sheet = Image.open(io.BytesIO(snapshot(APPROVED_INTERIORS, asset_dir / "tiles.png")))
    updated_sheet = Image.open(ROOT / asset_dir / "tiles.png")
    assert original_sheet.getpalette() == updated_sheet.getpalette()
    sheet = [tile.tobytes() for tile in tiles(ROOT / asset_dir / "tiles.png")]
    assert len(sheet) <= 512
    for i in range(195):
        x, y = (i % 16) * 8, (i // 16) * 8
        assert sheet[i] == original_sheet.crop((x, y, x + 8, y + 8)).tobytes()
    fire = [[tile.tobytes() for tile in tiles(ROOT / asset_dir / f"anim/fireplace/{frame}.png")] for frame in range(3)]
    slot = int(re.search(r"PrivateChalet_Fireplace\[i\].*NUM_TILES_IN_PRIMARY \+ (\d+)", (ROOT / "src/tileset_anims.c").read_text())[1])
    assert sheet[slot:slot + 4] == fire[0] and fire[0] != fire[1] != fire[2] != fire[0]
    for floor, map_id in enumerate(maps):
        room = world.maps[map_id]
        assert room["region"] == "REGION_HOENN" and room["map_type"] == "MAP_TYPE_INDOOR"
        assert not any(room[key] for key in ("connections", "object_events", "coord_events"))
        actual = [(w["x"], w["y"], w["dest_map"], w["dest_warp_id"]) for w in room["warp_events"]]
        assert actual == expected_warps[floor]
        layout = world.layouts[room["layout"]]
        width, height, blocks = world.blocks(layout)
        assert (width, height) == ROOM_SIZES[floor]
        approved_room = json.loads(snapshot(APPROVED_INTERIORS, f"data/maps/{FLOORS[floor]}/map.json"))
        assert dict(room, bg_events=[], warp_events=approved_room["warp_events"]) == approved_room
        # Each sign covers a whole piece of furniture.
        signs = {(sign["x"], sign["y"]): sign["script"] for sign in room["bg_events"]}
        assert len(signs) == len(room["bg_events"])
        assert signs == {cell: script for script, cells in FURNITURE[floor].items() for cell in cells}
        for sign in room["bg_events"]:
            facing = "ANY" if (sign["x"], sign["y"]) in FREE_STANDING[floor] else "NORTH"
            assert sign["type"] == "sign" and sign["elevation"] == 0
            assert sign["player_facing_dir"] == f"BG_EVENT_PLAYER_FACING_{facing}", sign
        assert layout["primary_tileset"] == "gTileset_Building"
        assert layout["secondary_tileset"] == "gTileset_PrivateChalet"
        land = {(i % width, i // width) for i, block in enumerate(blocks) if not block & 0xC00}
        assert all(block >> 12 == (0 if block & 0xC00 else 3) for block in blocks)
        assert STAIRS[floor] <= land and reachable(min(STAIRS[floor]), land) == land
        assert all(cell not in land for cell in signs)
        for script, cells in FURNITURE[floor].items():
            for x, y in cells:
                assert ({(x, y + 1)} if (x, y) not in FREE_STANDING[floor] else set(neighbors((x, y)))) & land, (script, x, y)
        for i, block in enumerate(blocks):
            cell = i % width, i // width
            expected = "MB_NORMAL"
            if floor == 0 and cell == PC:
                expected = "MB_PC"
                assert world.behaviour(layout, block + 1) == behavior[expected]
                assert cell not in land and (PC[0], PC[1] + 1) in land
            elif cell in STAIRS[floor]:
                expected = "MB_NORTH_ARROW_WARP"
            elif floor == 0 and cell == (8, 10):
                expected = "MB_SOUTH_ARROW_WARP"
                assert cell in land
            assert world.behaviour(layout, block) == behavior[expected], (floor, cell)
        if floor == 0:
            assert (8, 1) not in land and (8, 2) in land  # Closed until the owner's OnLoad opens it.

    for map_id, room in world.maps.items():
        for warp in room.get("warp_events", []):
            if warp["dest_map"] in maps:
                assert map_id in {MAP, *maps, GARDEN_MAP}
    print("PASS: both furnished interiors are connected, service approaches are accessible, and all doors have valid destinations")
    print("PASS: the enlarged rooms keep the approved furniture graphics and append their own")


def main():
    old, new = registries("data/maps/map_groups.json")
    assert new["group_order"] == old["group_order"] + ["gMapGroup_PrivateIsland"]
    for group in old["group_order"]:
        assert old[group] == new[group], group
    assert new["gMapGroup_PrivateIsland"] == [NAME, *FLOORS, GARDEN]
    names = [name for group in new["group_order"] for name in new[group]]
    assert len(set(names)) == len(names)
    old, new = registries("data/layouts/layouts.json")
    assert new["layouts"][:-4] == old["layouts"]
    assert [row["id"] for row in new["layouts"][-4:]] == [LAYOUT, "LAYOUT_PRIVATE_ISLAND_CHALET1F", "LAYOUT_PRIVATE_ISLAND_CHALET2F", GARDEN_LAYOUT]
    ids = [row["id"] for row in new["layouts"] if row]
    assert len(set(ids)) == len(ids)
    old, new = registries("src/data/region_map/region_map_sections.json")
    assert new["map_sections"][:-2] == old["map_sections"]
    assert [row["id"] for row in new["map_sections"][-2:]] == ["MAPSEC_NONE", SECTION]
    assert new["map_sections"][-1]["width"] == new["map_sections"][-1]["height"] == 0
    print("PASS: existing map, layout and section numbering (including MAPSEC_NONE) is preserved")

    world = World(str(ROOT))
    entry = world.maps[MAP]
    layout = world.layouts[LAYOUT]
    assert entry["region"] == "REGION_HOENN" and entry["region_map_section"] == SECTION
    assert entry["map_type"] == "MAP_TYPE_ROUTE" and entry["weather"] == "WEATHER_NONE"
    assert not any(entry[key] for key in ("connections", "coord_events", "bg_events"))
    assert entry["warp_events"] == [{"x": 48, "y": 33, "elevation": 4,
                                    "dest_map": "MAP_PRIVATE_ISLAND_CHALET1F", "dest_warp_id": "0"}]
    sailor, ferry_object, jirachi = entry["object_events"]
    assert all(obj["trainer_type"] == "TRAINER_TYPE_NONE" for obj in (sailor, ferry_object, jirachi))
    assert [obj["graphics_id"] for obj in (sailor, ferry_object)] == ["OBJ_EVENT_GFX_SAILOR", "OBJ_EVENT_GFX_SS_TIDAL"]
    assert jirachi["graphics_id"] == "OBJ_EVENT_GFX_SPECIES(JIRACHI)"
    assert jirachi["flag"] == "FLAG_HIDE_PRIVATE_ISLAND_JIRACHI"
    dims = layout["width"], layout["height"]
    assert dims == (92, 80)
    assert (layout["primary_tileset"], layout["secondary_tileset"]) == ("gTileset_GeneralNight", "gTileset_Rustboro")
    tilemap = (ROOT / layout["blockdata_filepath"]).read_bytes()
    border = (ROOT / layout["border_filepath"]).read_bytes()
    width, height = dims
    assert len(tilemap) == width * height * 2
    assert len(border) == layout["border_width"] * layout["border_height"] * 2
    blocks = [word for word, in struct.iter_unpack("<H", tilemap)]
    assert all(word == 0x1571 for word, in struct.iter_unpack("<H", border))
    assert [(obj["x"], obj["y"]) for obj in (sailor, ferry_object)] == [(45, 69), (45, 72)]
    land = check_terrain(world, layout, blocks)
    location = jirachi["x"], jirachi["y"]
    assert location == (63, 33) and location in land
    assert (63, 34) in land
    assert jirachi["elevation"] == blocks[location[1] * width + location[0]] >> 12
    assert reachable((45, 68), land - {location}) == land - {location}
    check_chalet(world, layout, blocks, land)
    check_interiors(world)

    for path in (ROOT / "data/maps").glob("*/map.json"):
        if path.parent.name not in (NAME, FLOORS[0]):
            assert MAP not in path.read_text(), path
    harbor = ROOT / "data/maps/LilycoveCity_Harbor/scripts.inc"
    chalet_return = ROOT / "data/maps" / FLOORS[0] / "events.inc"
    for path in (ROOT / "data").rglob("*.inc"):
        if path.parent.name != NAME and path not in (harbor, chalet_return):
            assert MAP not in path.read_text(), path
    ferry = harbor.read_text()
    assert ferry.count(MAP) == 1
    assert ("callnative PrivateIsland_ScrCanTravel\n"
            "\tgoto_if_ne VAR_RESULT, TRUE, LilycoveCity_Harbor_EventScript_FerryUnavailable\n"
            "\tcall LilycoveCity_Harbor_EventScript_PlayBoarding\n"
            f"\twarp {MAP}, 45, 68") in ferry
    assert MAP not in (ROOT / "data/event_scripts.s").read_text()
    assert MAP not in (ROOT / "src/data/heal_locations.h").read_text()
    assert SECTION not in (ROOT / "src/region_map.c").read_text()
    encounters = json.loads((ROOT / "src/data/wild_encounters.json").read_text())
    tables = [row for group in encounters["wild_encounter_groups"] for row in group["encounters"] if row.get("map") == MAP]
    assert len(tables) == 1 and {key for key in tables[0] if key.endswith("_mons")} == {"fishing_mons"}
    assert 'warp MAP_LILYCOVE_CITY_HARBOR, 8, 11' in (ROOT / f"data/maps/{NAME}/scripts.inc").read_text()
    path = f"data/maps/{NAME}/map.json"
    expected = json.loads(snapshot(APPROVED, path))
    assert {**entry, "warp_events": [], "object_events": [sailor, ferry_object]} == expected, path
    path = f"data/maps/{NAME}/scripts.inc"
    assert (ROOT / path).read_text().split("PrivateIsland_Exterior_EventScript_Sailor::", 1)[1] == (
        snapshot(APPROVED, path).decode().split("PrivateIsland_Exterior_EventScript_Sailor::", 1)[1])
    assert border == snapshot(APPROVED, layout["border_filepath"])
    print("PASS: single guarded incoming ferry and one fixed Lilycove return")
    print("PASS: only the connected residential doorway is new; no Fly or heal point, and only fishing encounters")


if __name__ == "__main__":
    main()
