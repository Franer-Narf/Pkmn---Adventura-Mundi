#!/usr/bin/env python3
"""Check the staged, one-way 6.3 island against the published 6.2 map registries."""
from collections import deque
import json
from pathlib import Path
import struct
import subprocess

from ValidateBorderTerrain import World


ROOT = Path(__file__).resolve().parents[2]
BASE = "adventura-6.2-stable"
NAME = "PrivateIsland_Exterior"
MAP = "MAP_PRIVATE_ISLAND_EXTERIOR"
LAYOUT = "LAYOUT_PRIVATE_ISLAND_EXTERIOR"
SECTION = "MAPSEC_PRIVATE_ISLAND"


def registries(file):
    old = subprocess.check_output(["git", "show", f"{BASE}:game/{file}"], cwd=ROOT)
    return json.loads(old), json.loads((ROOT / file).read_bytes())


def reachable(start, width, height, blocks):
    seen = {start}
    pending = deque((start,))
    while pending:
        x, y = pending.popleft()
        for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            cell = (nx, ny)
            if cell in seen or not (0 <= nx < width and 0 <= ny < height):
                continue
            if (blocks[ny * width + nx] >> 10) != (3 << 2):
                continue
            seen.add(cell)
            pending.append(cell)
    return seen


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
    assert dims == (40, 32)
    assert (layout["primary_tileset"], layout["secondary_tileset"]) == ("gTileset_GeneralNight", "gTileset_Rustboro")
    tilemap = (ROOT / layout["blockdata_filepath"]).read_bytes()
    border = (ROOT / layout["border_filepath"]).read_bytes()
    width, height = dims
    assert len(tilemap) == width * height * 2
    assert len(border) == layout["border_width"] * layout["border_height"] * 2
    blocks = [word for word, in struct.iter_unpack("<H", tilemap)]
    assert all(word & 0xC00 for word, in struct.iter_unpack("<H", border))
    assert all(blocks[y * width + x] & 0xC00 for y in range(height) for x in range(width)
               if x in (0, width - 1) or y in (0, height - 1))
    seen = reachable((19, 26), width, height, blocks)
    assert {(19, 23), (20, 13), (11, 13), (32, 23), (19, 26)} <= seen
    assert all((x, y) in seen for x in range(18, 26) for y in range(7, 13))
    assert world.behaviour(layout, blocks[23 * width + 33]) in world.surfable
    print("PASS: 40x32, safe perimeter, reachable dock, beach, rock garden, meadow and clear 8x6 site")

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
