#!/usr/bin/env python3
"""Check the staged, one-way 6.3 island against the published 6.2 map registries."""
from collections import deque
import json
from pathlib import Path
import struct
import subprocess

from ValidateBorderTerrain import World, behaviour_values


ROOT = Path(__file__).resolve().parents[2]
BASE = "adventura-6.2-stable"
NAME = "PrivateIsland_Exterior"
MAP = "MAP_PRIVATE_ISLAND_EXTERIOR"
LAYOUT = "LAYOUT_PRIVATE_ISLAND_EXTERIOR"
SECTION = "MAPSEC_PRIVATE_ISLAND"


def registries(file):
    old = subprocess.check_output(["git", "show", f"{BASE}:game/{file}"], cwd=ROOT)
    return json.loads(old), json.loads((ROOT / file).read_bytes())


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


def check_terrain(world, layout, blocks):
    width, height = layout["width"], layout["height"]
    # src/fieldmap.c expands the layout by MAP_OFFSET_W and MAP_OFFSET_H.
    assert (width + 15) * (height + 14) <= 10240
    behavior = behaviour_values(str(ROOT))
    land, water, falls, ocean = set(), set(), set(), set()
    heights = {}
    for index, block in enumerate(blocks):
        cell = x, y = index % width, index // width
        tile = block & 0x3FF
        if min(x, y, width - x - 1, height - y - 1) == 0:
            assert block == 0x1571, cell
        if block & 0xC00:
            if tile == 0x171:
                ocean.add(cell)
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
            assert elevation in (0, 3, 4) and y >= 25, cell
            assert terrain in (behavior["MB_NORMAL"], behavior["MB_SAND"]), cell
            if elevation == 0:
                assert tile in (0xAF, 0xCF), cell
            land.add(cell)

    # Exclude the two fixed actors even if their underlying tiles are passable.
    land.remove((45, 69))
    assert (45, 72) not in water
    assert reachable((45, 68), land) == land
    assert {(47, 56), (40, 45), (45, 25), (24, 42), (56, 46), (45, 38)} <= land
    assert all((x, y) in land and heights[x, y] == 4 for x in range(42, 55) for y in range(26, 34))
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


def main():
    old, new = registries("data/maps/map_groups.json")
    assert new["group_order"] == old["group_order"] + ["gMapGroup_PrivateIsland"]
    for group in old["group_order"]:
        assert old[group] == new[group], group
    assert new["gMapGroup_PrivateIsland"] == [NAME]
    names = [name for group in new["group_order"] for name in new[group]]
    assert len(set(names)) == len(names)
    old, new = registries("data/layouts/layouts.json")
    assert new["layouts"][:-1] == old["layouts"]
    assert new["layouts"][-1]["id"] == LAYOUT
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
    assert not any(entry[key] for key in ("connections", "warp_events", "coord_events", "bg_events"))
    assert [entry["object_events"][i]["trainer_type"] for i in range(2)] == ["TRAINER_TYPE_NONE"] * 2
    assert {obj["graphics_id"] for obj in entry["object_events"]} == {"OBJ_EVENT_GFX_SAILOR", "OBJ_EVENT_GFX_SS_TIDAL"}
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
    assert [(obj["x"], obj["y"]) for obj in entry["object_events"]] == [(45, 69), (45, 72)]
    check_terrain(world, layout, blocks)

    for path in (ROOT / "data/maps").glob("*/map.json"):
        if path.parent.name != NAME:
            assert MAP not in path.read_text(), path
    for path in (ROOT / "data").rglob("*.inc"):
        if path.parent.name != NAME:
            assert MAP not in path.read_text(), path
    assert MAP not in (ROOT / "data/event_scripts.s").read_text()
    assert MAP not in (ROOT / "src/data/heal_locations.h").read_text()
    assert SECTION not in (ROOT / "src/region_map.c").read_text()
    assert MAP not in (ROOT / "src/data/wild_encounters.json").read_text()
    assert 'warp MAP_LILYCOVE_CITY_HARBOR, 8, 11' in (ROOT / f"data/maps/{NAME}/scripts.inc").read_text()
    print("PASS: no incoming field warp, connection, Fly, heal point or encounters; one fixed Lilycove return")


if __name__ == "__main__":
    main()
