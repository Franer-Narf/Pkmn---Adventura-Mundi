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
REDESIGN = "33939bc030c89f195c5de29505bde018dd2f2ca0"
NORTH_STRIP = "4cfb023c04855ce1a339e77142c273cf9d82fd74"
HOUSE = "85cd9785d979dc79bccbd47003a62df1c8c6afcc"  # The island before the route and the new mountain edges.
UNDERWATER, CAVERNS = "PrivateIsland_Underwater", "PrivateIsland_Caverns"
WEDDING, WEDDING_LAYOUT = "PrivateIsland_Wedding", "LAYOUT_PRIVATE_ISLAND_WEDDING"
ROUTE_MAPS = ("MAP_PRIVATE_ISLAND_UNDERWATER", "MAP_PRIVATE_ISLAND_CAVERNS")
ROUTE_LAYOUTS = ("LAYOUT_PRIVATE_ISLAND_UNDERWATER", "LAYOUT_PRIVATE_ISLAND_CAVERNS")
DECORATIVE_CAVE = 0x383
TALL_GRASS = 0xD
# The hedge behind the house and three rock faces, which could be entered until the island review.
CLOSED = {(x, 25) for x in range(34, 48)} | {(28, 33), (28, 34), (54, 33)}
# Clearings between trees that could only be entered across those cells.
POCKETS = {(29, 32), (29, 33), (30, 32), (37, 26)}
INNER_SHORE = {(x, 22) for x in range(28, 33)} | {(28, 23), (28, 24), (31, 21)}
SUMMIT = {(x, y) for x in range(44, 52) for y in range(8, 11)} | {(x, 7) for x in range(45, 51)}
CUT_TREE = (41, 25)
MEADOW_CAVE = {CUT_TREE, (41, 22), (41, 23), (42, 23), (41, 24), (42, 24)}
ROUTE_LAND = INNER_SHORE | SUMMIT | MEADOW_CAVE
# The foot of three redrawn outcrops and the end of a cliff, which became grass.
CLEARED = {(x, 35) for x in range(68, 74)} | {(x, 37) for x in range(54, 59)} | {(x, 40) for x in range(31, 34)} | {(76, 37)}
ROUTE_DOORS = {(31, 21), (41, 22), (45, 8)}
NAME = "PrivateIsland_Exterior"
FLOORS = ("PrivateIsland_Chalet1F", "PrivateIsland_Chalet2F")
GROUND_SCRIPT, UPPER_SCRIPT = (f"{floor}_EventScript_" for floor in FLOORS)
# Furniture that answers the player, per floor. FREE_STANDING pieces answer from every side.
FURNITURE = (
    {GROUND_SCRIPT + "Fridge": {(1, 1)}, GROUND_SCRIPT + "Sink": {(2, 1), (3, 1)}, GROUND_SCRIPT + "Stove": {(4, 1)},
     GROUND_SCRIPT + "Cupboard": {(5, 1)}, GROUND_SCRIPT + "Fireplace": {(11, 2), (12, 2)},
     GROUND_SCRIPT + "Painting": {(13, 1)}, "EventScript_BookShelf": {(6, 1), (7, 1), (1, 8), (2, 8)},
     "EventScript_TV": {(14, 6)}, GROUND_SCRIPT + "Table": {(4, 5), (5, 5), (4, 6), (5, 6)},
     GROUND_SCRIPT + "Sofa": {(10, 6), (10, 7)}},
    {UPPER_SCRIPT + "Rest": {(10, 4), (11, 4), (10, 5), (11, 5)}, UPPER_SCRIPT + "StatConsole": {(15, 4)},
     UPPER_SCRIPT + "Wardrobe": {(6, 1), (7, 1)}, "EventScript_PictureBookShelf": {(8, 1)},
     GROUND_SCRIPT + "Painting": {(12, 1), (18, 1)}, UPPER_SCRIPT + "Desk": {(6, 7), (7, 7)},
     UPPER_SCRIPT + "Dresser": {(10, 9), (11, 9)}, "EventScript_BookShelf": {(15, 1), (16, 1)},
     UPPER_SCRIPT + "Washbasin": {(1, 1), (2, 1)}, UPPER_SCRIPT + "Toilet": {(4, 2)},
     UPPER_SCRIPT + "Bathtub": {(1, 6), (2, 6), (2, 7), (1, 8), (2, 8)}},
)
FREE_STANDING = (
    {(14, 6), (4, 5), (5, 5), (4, 6), (5, 6), (10, 6), (10, 7), (1, 8), (2, 8)},
    {(10, 4), (11, 4), (10, 5), (11, 5), (6, 7), (7, 7), (10, 9), (11, 9), (4, 2)}
    | {(1, 6), (2, 6), (2, 7), (1, 8), (2, 8)},
)
POTS = ({(10, 2), (7, 9), (9, 9), (15, 9)}, {(13, 2), (6, 9), (13, 9), (15, 9), (20, 9)})
ROOM_SIZES = ((17, 11), (22, 11))
PC = (3, 8)
STAIRS = ({(14, 2), (15, 2)}, {(19, 2), (20, 2)})
MAP = "MAP_PRIVATE_ISLAND_EXTERIOR"
STARTERS = ("TURTWIG", "CHIMCHAR", "PIPLUP")
WATER_DRAGONS = {"DRATINI", "DRAGONAIR", "KINGDRA", "DRAGONITE"}
CAVE_SPECIES = {"BELDUM", "METANG", "BAGON", "SHELGON", "SALAMENCE", "GIBLE", "GABITE", "GARCHOMP",
                "VIBRAVA", "FLYGON", "ALTARIA"}
LAYOUT = "LAYOUT_PRIVATE_ISLAND_EXTERIOR"
SECTION = "MAPSEC_PRIVATE_ISLAND"


def snapshot(revision, file):
    return subprocess.check_output(["git", "show", f"{revision}:game/{file}"], cwd=ROOT)


def registries(file):
    return json.loads(snapshot(BASE, file)), json.loads((ROOT / file).read_bytes())


def before_headbutt(attrs):
    """Attributes as they were before Headbutt marked the trees, which had no behaviour."""
    tree = behaviour_values(str(ROOT))["MB_HEADBUTT_TREE"]
    return b"".join(struct.pack("<H", a & ~0xFF if a & 0xFF == tree else a) for a, in struct.iter_unpack("<H", attrs))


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
        if other["secondary_tileset"] == "gTileset_Rustboro" and other["id"] != LAYOUT:
            assert all(b & 0x3FF < first for b in world.blocks(other)[2]), other["id"]

    # Compare against the original 92x80 design, before the edge corrections.
    prev = snapshot(REDESIGN, layout["blockdata_filepath"])
    before = struct.unpack(f"<{len(blocks)}H", prev)
    dark = set(definitions[0x171][:4])
    light = set(definitions[0x170][:4])
    normal, tree = (behaviour_values(str(ROOT))[name] for name in ("MB_NORMAL", "MB_HEADBUTT_TREE"))
    ocean = set()
    trees = 0
    for i, (a, b) in enumerate(zip(before, blocks)):
        cell = i % layout["width"], i // layout["width"]
        assert (a ^ b) & 0xFC00 == 0, cell
        if not b & 0xC00:
            behaviours = {world.behaviour(layout, a), world.behaviour(layout, b)}
            assert len(behaviours - {tree} | ({normal} if tree in behaviours else set())) == 1, cell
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
        if other["secondary_tileset"] != "gTileset_Rustboro":
            continue
        assert other["primary_tileset"] == "gTileset_GeneralNight"
        # Only the island uses the metatiles of the route, which check_route verifies.
        route = 512 + len(snapshot(HOUSE, f"{path}/metatiles.bin")) // 16 if other["id"] == LAYOUT else 1024
        assert all((b & 0x3FF) < first or (b & 0x3FF) >= route for b in world.blocks(other)[2]), other["id"]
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
    previous = struct.unpack(f"<{len(blocks)}H", snapshot(HOUSE, layout["blockdata_filepath"]))
    check_corrections(approved, previous, layout["width"])
    width, height = layout["width"], layout["height"]
    # src/fieldmap.c expands the layout by MAP_OFFSET_W and MAP_OFFSET_H.
    assert (width + 15) * (height + 14) <= 10240
    behavior = behaviour_values(str(ROOT))
    land, water, falls, deep = set(), set(), set(), set()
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
            assert terrain in (behavior["MB_OCEAN_WATER"], behavior["MB_WATERFALL"], behavior["MB_DEEP_WATER"]), cell
            if terrain == behavior["MB_DEEP_WATER"]:
                deep.add(cell)
            if terrain == behavior["MB_WATERFALL"]:
                falls.add(cell)
            else:
                water.add(cell)
        else:
            assert elevation in (0, 3, 4) and (y >= 24 or cell in ROUTE_LAND), cell
            if cell in ROUTE_DOORS:
                assert terrain == behavior["MB_NON_ANIMATED_DOOR"], cell
            elif cell in SUMMIT:
                assert terrain == behavior["MB_MOUNTAIN_TOP"], cell
            else:
                assert terrain in (behavior["MB_NORMAL"], behavior["MB_SAND"], behavior["MB_TALL_GRASS"]), cell
            assert (terrain == behavior["MB_TALL_GRASS"]) == (tile == TALL_GRASS), cell
            if elevation == 0:
                assert tile in (0xAF, 0xCF), cell
            land.add(cell)

    # Exclude the two fixed actors even if their underlying tiles are passable.
    land.remove((45, 69))
    assert (45, 72) not in water
    # The inner shore and the summit are only reached through the caverns.
    for area in (INNER_SHORE, SUMMIT):
        assert reachable(min(area), land) == area
        land -= area
    assert reachable((45, 68), land) == land - POCKETS and POCKETS < land
    land -= POCKETS
    assert reachable((45, 68), land - {CUT_TREE}) == land - MEADOW_CAVE
    assert {(47, 56), (40, 45), (45, 26), (24, 42), (56, 46), (45, 38)} <= land
    assert all((x, y) in land and heights[x, y] == 4 for x in range(42, 55) for y in range(26, 34)
               if (x, y) not in CLOSED)
    for cell in land:
        for other in neighbors(cell):
            if other in land:
                assert heights[cell] == heights[other] or 0 in (heights[cell], heights[other]), (cell, other)
    walkable = land | INNER_SHORE | SUMMIT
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
    cove = reachable((25, 22), water)
    areas = (sea, lake, river, spring, cove)
    assert sum(map(len, areas)) == len(water) and set.union(*areas) == water
    for x, y in falls:
        assert (x, 35) in spring and (x, 40) in river
        assert not ({(x-1, y), (x+1, y)} & (land | water))
    # Only the two cells below the pier are separate from the outer ocean.
    assert reachable((0, 0), ocean) == ocean - {(45, 72), (46, 72)}
    for area in areas:
        shore = {n for cell in area for n in neighbors(cell) if n in walkable}
        assert all(heights[n] == 3 for n in shore)
        if area is spring:
            assert not shore
        else:
            assert len(shore) >= 2
        boundary = {cell for cell in area if not set(neighbors(cell)) <= area}
        print(f"PASS: {len(area)} water cells, {len(boundary)} boundary cells, {len(shore)} safe landings")
    check_route(world, layout, previous, blocks, (spring & deep, cove & deep))
    assert deep <= spring | cove
    return land


def check_rocks(cells, width):
    """Every boulder stands on its own ground, no rock face hangs and the river has no sand."""
    rock = set(range(0x68, 0x76)) | {0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x88, 0x89, 0x8A, 0x90, 0x91, 0x92, 0xA9, 0xE1}
    route = {cell for x, y in ROUTE_LAND for cell in ((x, y), *neighbors((x, y)))}
    for i, tile in enumerate(cells):
        y, x = divmod(i, width)
        if not 25 <= y < 79 or (x, y) in route:
            continue
        around = {cells[i + step] for step in (-1, 1, -width, width)}
        if tile == 0xE1:
            assert around <= rock, (x, y)
        elif tile in (0xE0, 0xE2):
            assert not around & {0x71}, (x, y)
        elif tile == 0x91:
            assert cells[i - width] in rock, (x, y)
    assert cells[40 * width + 19:40 * width + 22] == [0x190, 0x170, 0x192]


def check_route(world, layout, previous, blocks, clearings):
    """The route adds land and water but takes none away, so that no older save is inside a rock."""
    width = layout["width"]
    path = ROOT / "data/tilesets/secondary/rustboro"
    old, new = snapshot(HOUSE, path.relative_to(ROOT) / "metatiles.bin"), (path / "metatiles.bin").read_bytes()
    first, end = 512 + len(old) // 16, 512 + len(new) // 16
    assert new.startswith(old) and end <= 1024
    attrs = snapshot(HOUSE, path.relative_to(ROOT) / "metatile_attributes.bin")
    assert before_headbutt((path / "metatile_attributes.bin").read_bytes()).startswith(attrs)
    added = {ref & 0x3FF for ref, in struct.iter_unpack("<H", new[len(old):])}
    before = list(tiles(io.BytesIO(snapshot(HOUSE, path.relative_to(ROOT) / "tiles.png"))))
    changed = {512 + i for i, (a, b) in enumerate(zip(before, tiles(path / "tiles.png"))) if a.tobytes() != b.tobytes()}
    primary = (ROOT / "data/tilesets/primary/general/night_metatiles.bin").read_bytes()
    assert changed <= added and changed.isdisjoint(ref & 0x3FF for ref, in struct.iter_unpack("<H", primary + old))
    assert {block & 0x3FF for block in blocks if block & 0x3FF >= first} == set(range(first, end))

    opened = set()
    for i, (a, b) in enumerate(zip(previous, blocks)):
        cell = i % width, i // width
        if not a & 0xC00:
            assert not b & 0xC00 and a >> 12 == b >> 12, cell
        elif not b & 0xC00:
            opened.add(cell)
    # The new land is the route and the foot of the outcrops; the other opened cells are the cove and one more of the lake.
    assert {cell for cell in opened if blocks[cell[1] * width + cell[0]] >> 12 != 1} == ROUTE_LAND | CLEARED
    assert ROUTE_DOORS == {(x, y) for x, y in ROUTE_DOORS if not blocks[y * width + x] & 0xC00}
    check_rocks([block & 0x3FF for block in blocks], width)
    broken = [i for i, b in enumerate(blocks) if b & 0x3FF in range(0x1D4, 0x1D8)
              and blocks[i + width] & 0x3FF != (b & 0x3FF) + 16]
    assert not broken, [divmod(i, width) for i in broken]

    behavior = behaviour_values(str(ROOT))
    lake_bed, caverns = (world.maps[map_id] for map_id in ROUTE_MAPS)
    assert (lake_bed["map_type"], caverns["map_type"]) == ("MAP_TYPE_UNDERWATER", "MAP_TYPE_UNDERGROUND")
    for room in (lake_bed, caverns):
        assert room["region"] == "REGION_HOENN" and room["region_map_section"] == SECTION
        assert not any(room[key] for key in ("connections", "object_events", "coord_events", "bg_events"))
    assert not lake_bed["warp_events"]

    def area(room):
        room = world.layouts[room["layout"]]
        w, _, cells = world.blocks(room)
        free = {(i % w, i // w): world.behaviour(room, b) for i, b in enumerate(cells) if not b & 0xC00}
        assert all(cells[y * w + x] >> 12 == 3 for x, y in free)
        return free

    # Each clearing of the lake bed rises to deep water of its own lake, and each lake dives to it.
    bed = area(lake_bed)
    seaweed = {p for p, tile in bed.items() if tile in (behavior["MB_SEAWEED"], behavior["MB_SEAWEED_NO_SURFACING"])}
    assert len(seaweed) == 8, seaweed
    # Water OWE samples both axes outside the close-distance exclusion.
    for x, y in seaweed:
        assert any(3 <= abs(x - px) <= 7 and 3 <= abs(y - py) <= 4 for px, py in bed), (x, y)
    script = (ROOT / f"data/maps/{UNDERWATER}/scripts.inc").read_text()
    exits = [tuple(map(int, cell)) for cell in re.findall(rf"setdivewarp {MAP}, (\d+), (\d+)", script)]
    script = (ROOT / f"data/maps/{NAME}/scripts.inc").read_text()
    arrivals = [tuple(map(int, cell)) for cell in re.findall(rf"setdivewarp {ROUTE_MAPS[0]}, (\d+), (\d+)", script)]
    assert reachable(arrivals[0], bed) == set(bed)
    assert len(exits) == len(arrivals) == 2
    rising = {cell for cell in bed if bed[cell] == behavior["MB_DEEP_WATER"]}
    for exit_, arrival, clearing in zip(exits, arrivals, clearings):
        assert exit_ in clearing and arrival in rising
        assert (exit_[1] > 27) == (arrival[0] < 12) == (clearing == clearings[0])
    assert all((y > 27) == (clearing == clearings[0]) for clearing in clearings for x, y in clearing)
    west, east = (reachable(cell, rising) for cell in arrivals)
    assert west | east == rising and max(x for x, _ in west) < 12 <= min(x for x, _ in east)

    # The ledge splits the caverns: it can be jumped from the upper part and not climbed.
    floor = area(caverns)
    inner, meadow, stairs = ((warp["x"], warp["y"]) for warp in caverns["warp_events"])
    upper, lower = reachable(inner, floor), reachable(meadow, floor)
    assert stairs in upper and upper.isdisjoint(lower) and upper | lower == set(floor)
    cave = world.layouts[caverns["layout"]]
    w, _, cells = world.blocks(cave)
    jumps = {(i % w, i // w) for i, b in enumerate(cells) if world.behaviour(cave, b) == behavior["MB_JUMP_SOUTH"]}
    assert jumps and all((x, y + 1) in lower for x, y in jumps if (x, y - 1) in upper)
    assert any((x, y - 1) in upper for x, y in jumps)
    print(f"PASS: the route opens {len(opened)} island cells and closes none, on {end - first} appended metatiles")
    print(f"PASS: {len(bed)} lake bed cells join both lakes; {len(upper)} cavern cells above the ledge and {len(lower)} below")


def check_cut_tree():
    """load_save.c keeps the cleared trees of older saves, which needs an unchanged table before the island."""
    def keys(text):
        return re.findall(r"^    (0x\w+), // group", text, re.M)

    table, constants = "src/data/cleared_obstacles.h", "include/constants/cleared_obstacles.h"
    # Map group 101, map 0, object 4.
    assert keys((ROOT / table).read_text()) == [*keys(snapshot(HOUSE, table).decode()), "0x650004"]
    old_hash = re.search(r"TABLE_HASH (0x\w+)", snapshot(HOUSE, constants).decode())[1]
    assert f"OBSTACLE_TABLE_HASH_BEFORE_PRIVATE_ISLAND {old_hash}\n" in (ROOT / "src/load_save.c").read_text()
    print("PASS: the island's tree is the last entry of the obstacle table; older saves keep their cleared obstacles")


def companion_spots():
    table = re.search(r"sIslandSpots\[\] =\n\{(.*?)\n\};", (ROOT / "src/companions.c").read_text(), re.S)[1]
    return [(spot_map, local_id, int(x), int(y), int(elevation))
            for spot_map, local_id, x, y, elevation in re.findall(r"\{(\w+), (\w+), (\d+), (\d+), (\d+)\}", table)]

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
        assert not any(room[key] for key in ("connections", "coord_events"))
        actual = [(w["x"], w["y"], w["dest_map"], w["dest_warp_id"]) for w in room["warp_events"]]
        assert actual == expected_warps[floor]
        layout = world.layouts[room["layout"]]
        width, height, blocks = world.blocks(layout)
        assert (width, height) == ROOM_SIZES[floor]
        approved_room = json.loads(snapshot(APPROVED_INTERIORS, f"data/maps/{FLOORS[floor]}/map.json"))
        assert dict(room, bg_events=[], object_events=[], warp_events=approved_room["warp_events"]) == approved_room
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
        # The player's partner, hidden except on the days Companions_OnMapLoad picks a spot in this room.
        companion, = room["object_events"]
        assert (companion["graphics_id"], companion["script"], companion["flag"], companion["trainer_type"]) == (
            "OBJ_EVENT_GFX_VAR_B", "Companion_EventScript_Talk", "FLAG_HIDE_COMPANION", "TRAINER_TYPE_NONE")
        spots = [(x, y) for spot_map, local_id, x, y, elevation in companion_spots()
                 if spot_map == map_id and local_id == companion["local_id"] and elevation == 3]
        assert len(spots) == (2, 1)[floor] and spots[0] == (companion["x"], companion["y"])
        for x, y in spots:
            assert (x, y + 1) in land and reachable(min(STAIRS[floor]), land - {(x, y)}) == land - {(x, y)}
        for script, cells in FURNITURE[floor].items():
            for x, y in cells:
                assert ({(x, y + 1)} if (x, y) not in FREE_STANDING[floor] else set(neighbors((x, y)))) & land, (script, x, y)
        # Every plant stands on the floor, and every bookcase has its upper and lower halves.
        definitions = list(struct.iter_unpack("<8H", (ROOT / asset_dir / "metatiles.bin").read_bytes()))
        furniture = {(i % width, i // width): definitions[(block & 0x3FF) - 512][4:] for i, block in enumerate(blocks)}
        plant = furniture[min(POTS[floor])]
        assert {cell for cell, over in furniture.items() if over == plant} == POTS[floor] and not POTS[floor] & land
        assert all(set(neighbors(cell)) & land for cell in POTS[floor])
        shelves = {cell for script, cells in FURNITURE[floor].items() if "BookShelf" in script for cell in cells}
        assert all(any(furniture[x, y - 1]) and (x, y - 1) not in land for x, y in shelves)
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
        # Maps may only be appended: saves hold the number of the map inside its group.
        assert old[group] == new[group][:len(old[group])], group
    assert new["gMapGroup_PrivateIsland"] == [NAME, *FLOORS, GARDEN, UNDERWATER, CAVERNS, WEDDING]
    names = [name for group in new["group_order"] for name in new[group]]
    assert len(set(names)) == len(names)
    old, new = registries("data/layouts/layouts.json")
    count = len(old["layouts"])
    assert new["layouts"][:count] == old["layouts"]
    assert [row["id"] for row in new["layouts"][count:count + 7]] == [
        LAYOUT, "LAYOUT_PRIVATE_ISLAND_CHALET1F", "LAYOUT_PRIVATE_ISLAND_CHALET2F", GARDEN_LAYOUT, *ROUTE_LAYOUTS,
        WEDDING_LAYOUT]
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
    assert [(w["x"], w["y"], w["elevation"], w["dest_map"], w["dest_warp_id"]) for w in entry["warp_events"]] == [
        (48, 33, 4, "MAP_PRIVATE_ISLAND_CHALET1F", "0"), (31, 21, 3, ROUTE_MAPS[1], "0"),
        (41, 22, 4, ROUTE_MAPS[1], "1"), (45, 8, 4, ROUTE_MAPS[1], "2")]
    assert [(w["dest_map"], w["dest_warp_id"]) for w in world.maps[ROUTE_MAPS[1]]["warp_events"]] == [
        (MAP, "1"), (MAP, "2"), (MAP, "3")]
    sailor, ferry_object, jirachi, tree, companion = entry["object_events"]
    assert all(obj["trainer_type"] == "TRAINER_TYPE_NONE" for obj in entry["object_events"])
    assert (tree["graphics_id"], tree["x"], tree["y"]) == ("OBJ_EVENT_GFX_CUTTABLE_TREE", *CUT_TREE)
    assert [obj["graphics_id"] for obj in (sailor, ferry_object)] == ["OBJ_EVENT_GFX_SAILOR", "OBJ_EVENT_GFX_SS_TIDAL"]
    assert jirachi["graphics_id"] == "OBJ_EVENT_GFX_SPECIES(JIRACHI)"
    assert jirachi["flag"] == "FLAG_HIDE_PRIVATE_ISLAND_JIRACHI"
    assert (companion["graphics_id"], companion["flag"]) == ("OBJ_EVENT_GFX_VAR_B", "FLAG_HIDE_COMPANION")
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
    assert location == (49, 9) and location in SUMMIT
    assert jirachi["elevation"] == blocks[location[1] * width + location[0]] >> 12
    assert reachable((45, 9), SUMMIT - {location}) == SUMMIT - {location}
    assert len(companion_spots()) == 6
    spots = [spot[2:] for spot in companion_spots() if spot[:2] == (MAP, companion["local_id"])]
    assert spots[0] == (companion["x"], companion["y"], companion["elevation"]) and len(spots) == 3
    for x, y, elevation in spots:
        word = blocks[y * width + x]
        assert word >> 12 == elevation and not word >> 10 & 3
    check_chalet(world, layout, blocks, land)
    check_interiors(world)
    check_cut_tree()

    for path in (ROOT / "data/maps").glob("*/map.json"):
        if path.parent.name not in (NAME, FLOORS[0], CAVERNS):
            assert MAP not in path.read_text(), path
    harbor = ROOT / "data/maps/LilycoveCity_Harbor/scripts.inc"
    returns = [ROOT / "data/maps" / FLOORS[0] / "events.inc", ROOT / "data/maps" / CAVERNS / "events.inc",
               ROOT / "data/maps" / UNDERWATER / "scripts.inc"]
    for path in (ROOT / "data").rglob("*.inc"):
        if path.parent.name != NAME and path not in (harbor, *returns):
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
    tables = {row["map"]: {key: [mon["species"].removeprefix("SPECIES_") for mon in value["mons"]]
                           for key, value in row.items() if key.endswith("_mons")}
              for row in encounters["wild_encounter_groups"][0]["encounters"] if row["map"].startswith("MAP_PRIVATE_ISLAND")}
    assert set(tables) == {MAP, *ROUTE_MAPS}
    assert set(tables[ROUTE_MAPS[0]]) == {"water_mons"}
    assert set(tables[ROUTE_MAPS[0]]["water_mons"]) == {"DRATINI", "DRAGONAIR", "KINGDRA", "BELDUM"}
    assert set(tables[MAP]) == {"land_mons", "water_mons", "fishing_mons"}
    assert tables[MAP]["land_mons"] == list(STARTERS) * 4  # Last three slots reserved until CX-13.
    assert set(tables[MAP]["water_mons"]) == WATER_DRAGONS
    assert set(tables["MAP_PRIVATE_ISLAND_CAVERNS"]) == {"land_mons"}
    assert set(tables["MAP_PRIVATE_ISLAND_CAVERNS"]["land_mons"]) == CAVE_SPECIES
    assert 'warp MAP_LILYCOVE_CITY_HARBOR, 8, 11' in (ROOT / f"data/maps/{NAME}/scripts.inc").read_text()
    path = f"data/maps/{NAME}/map.json"
    expected = json.loads(snapshot(APPROVED, path))
    assert {**entry, "warp_events": [], "object_events": [sailor, ferry_object]} == expected, path
    path = f"data/maps/{NAME}/scripts.inc"
    assert (ROOT / path).read_text().split("PrivateIsland_Exterior_EventScript_Sailor::", 1)[1] == (
        snapshot(APPROVED, path).decode().split("PrivateIsland_Exterior_EventScript_Sailor::", 1)[1])
    assert border == snapshot(APPROVED, layout["border_filepath"])
    print("PASS: single guarded incoming ferry and one fixed Lilycove return")
    print("PASS: only the residential doorway and the caverns lead back; no Fly or heal point")
    print("PASS: Sinnoh starters, cavern families, surface dragons and four species in reachable seaweed")


if __name__ == "__main__":
    main()
