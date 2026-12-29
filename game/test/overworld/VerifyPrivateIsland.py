#!/usr/bin/env python3
"""Check Regio, its house, the map registries and every way in and out of the island."""
from collections import deque
import io
import json
import re
from pathlib import Path
import struct
import subprocess

from RenderPrivateIsland import ROOMS, chalet_overlay, constants, tiles
from ValidateBorderTerrain import World, behaviour_values


ROOT = Path(__file__).resolve().parents[2]
BASE = "adventura-6.2-stable"
PHASE6 = "adventura-6.9-stable"
GARDEN = "PrivateIsland_Garden"
GARDEN_MAP = "MAP_PRIVATE_ISLAND_GARDEN"
GARDEN_LAYOUT = "LAYOUT_PRIVATE_ISLAND_GARDEN"
HOUSE = "85cd9785d979dc79bccbd47003a62df1c8c6afcc"  # The island before the route and the new mountain edges.
UNDERWATER, CAVERNS = "PrivateIsland_Underwater", "PrivateIsland_Caverns"
WEDDING, WEDDING_LAYOUT = "PrivateIsland_Wedding", "LAYOUT_PRIVATE_ISLAND_WEDDING"
ROUTE_MAPS = ("MAP_PRIVATE_ISLAND_UNDERWATER", "MAP_PRIVATE_ISLAND_CAVERNS")
ROUTE_LAYOUTS = ("LAYOUT_PRIVATE_ISLAND_UNDERWATER", "LAYOUT_PRIVATE_ISLAND_CAVERNS")
TALL_GRASS = 0xD
INNER_SHORE = {(x, 22) for x in range(28, 33)} | {(28, 23), (28, 24), (31, 21)}
SUMMIT = {(x, y) for x in range(44, 52) for y in range(8, 11)} | {(x, 7) for x in range(45, 51)}
CUT_TREE = (41, 25)
MEADOW_CAVE = {CUT_TREE, (41, 22), (41, 23), (42, 23), (41, 24), (42, 24)}
ROUTE_DOORS = {(31, 21), (41, 22), (45, 8)}
# Clearings between trees without a way in.
POCKETS = {(29, 32), (29, 33), (30, 32), (37, 26)}
NAME = "PrivateIsland_Exterior"
FLOORS = ("PrivateIsland_Chalet1F", "PrivateIsland_Chalet2F")
NEW_ROOMS = [f"PrivateIsland_{room}" for room in ("Corridor", "BoysRoom", "GirlsRoom", "GuestRoom", "Bathroom")]
MAP = "MAP_PRIVATE_ISLAND_EXTERIOR"
JETTY, BOAT = (45, 68), (49, 68)
# Open water between the buoys: the cells that ask, and the ones before them that let it ask again.
SEA_EXITS = {(x, 76) for x in range(44, 48)} | {(x, y) for x in (4, 87) for y in range(39, 43)}
SEA_RETURNS = {(x, 75) for x in range(44, 48)} | {(x, y) for x in (5, 86) for y in range(39, 43)}
FLY_LANDING = (48, 34)
PC = (3, 11)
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


def approaches(sign):
    """The cells from which the player can use a sign."""
    x, y = sign["x"], sign["y"]
    return {(x, y + 1)} if sign["player_facing_dir"] == "BG_EVENT_PLAYER_FACING_NORTH" else set(neighbors((x, y)))


def check_tileset(name, blocks):
    """Every reference of the tileset exists and every metatile placed on the map is defined."""
    path = ROOT / "data/tilesets/secondary" / name
    metatiles, attributes = (path / "metatiles.bin").read_bytes(), (path / "metatile_attributes.bin").read_bytes()
    count, sheet = len(attributes) // 2, 512 + len(list(tiles(path / "tiles.png")))
    assert len(metatiles) == count * 16 and sheet <= 1024 and count <= 512, name
    for ref, in struct.iter_unpack("<H", metatiles):
        assert ref & 0x3FF < sheet and ref >> 12 < 13, (name, hex(ref))
    assert all(block & 0x3FF < 512 + count for block in blocks), name
    return count


def check_exterior(world):
    entry, layout = world.maps[MAP], world.layouts[LAYOUT]
    width, height, blocks = world.blocks(layout)
    assert (width, height) == (92, 80)
    # src/fieldmap.c expands the layout by MAP_OFFSET_W and MAP_OFFSET_H.
    assert (width + 15) * (height + 14) <= 10240
    assert (layout["primary_tileset"], layout["secondary_tileset"]) == ("gTileset_GeneralNight", "gTileset_PrivateIsland")
    built = chalet_overlay(blocks, width)
    count = check_tileset("private_island", [*blocks, *built])
    values = behaviour_values(str(ROOT))
    names = {value: name for name, value in values.items()}

    def areas(cells):
        """Walkable and surfable cells: {cell: (elevation, behaviour)}."""
        land, water = {}, {}
        for i, block in enumerate(cells):
            cell = i % width, i // width
            if min(*cell, width - cell[0] - 1, height - cell[1] - 1) == 0:
                assert block & 0xC00, cell
            if block & 0xC00:
                continue
            elevation, behaviour = block >> 12, names[world.behaviour(layout, block)]
            surfable = behaviour in ("MB_OCEAN_WATER", "MB_WATERFALL", "MB_DEEP_WATER")
            assert surfable == (elevation == 1) and elevation in (0, 1, 3, 4), cell
            (water if surfable else land)[cell] = elevation, behaviour
        return land, water

    for owned, cells in ((False, blocks), (True, built)):
        land, water = areas(cells)
        doors = {cell for cell, (_, behaviour) in land.items() if behaviour == "MB_NON_ANIMATED_DOOR"}
        assert doors == ROUTE_DOORS
        assert {cell for cell, (_, behaviour) in land.items() if behaviour == "MB_ANIMATED_DOOR"} == ({(48, 33)} if owned else set())
        # The inner shore and the summit are only reached through the caverns.
        for area in (INNER_SHORE, SUMMIT):
            assert reachable(min(area), land) == area
        rest = set(land) - INNER_SHORE - SUMMIT
        walk = reachable(JETTY, rest)
        assert rest - walk <= POCKETS, sorted(rest - walk)
        assert reachable(JETTY, rest - {CUT_TREE}) == walk - MEADOW_CAVE
        assert {FLY_LANDING, (55, 47), (46, 35), (47, 63), (45, 26), (24, 42), (40, 45)} <= walk
        # Heights only meet on the stairs.
        for cell in land:
            for other in neighbors(cell):
                if other in land:
                    levels = land[cell][0], land[other][0]
                    assert levels[0] == levels[1] or 0 in levels, (cell, other)
        # The sea can only be entered from the beach: everywhere else the island stands above it.
        sea = reachable((36, 66), water)
        shore = {n for cell in sea for n in neighbors(cell) if n in land}
        assert shore <= walk and all(land[cell][0] == 3 and cell[1] >= 49 for cell in shore), sorted(shore)
        if owned:
            print(f"PASS: {len(walk)} connected land cells with the house; {len(shore)} ways into the sea, all on the beach")

    # Only the estate changes when the chalet is bought.
    # At night palettes 5 and 6 show the same art with lit windows.
    palettes = ROOT / "data/tilesets/secondary/private_island/palettes"
    day, night = ((palettes / f"{i:02}.pal").read_text().splitlines()[3:] for i in (6, 15))
    lights = [int(i) for i in (palettes / "06.pla").read_text().split()]
    assert (palettes / "15.pla").read_text().split() == list(map(str, lights)) and lights
    assert {i for i in range(16) if day[i] != night[i]} == set(lights)

    estate = constants("ESTATE")
    door = tuple(constants("CHALET_DOOR").values())
    assert door == (48, 33) and FLY_LANDING == (48, 34)
    changed = {(i % width, i // width) for i, (a, b) in enumerate(zip(blocks, built)) if a != b}
    assert changed <= {(x, y) for x in range(estate["X"], estate["X"] + estate["WIDTH"])
                       for y in range(estate["Y"], estate["Y"] + estate["HEIGHT"])}
    assert CUT_TREE not in changed and door in changed

    # Buoys: one line of cells asks and the line before it lets it ask again. Past them the deep sea is closed.
    events = {(event["x"], event["y"]): event for event in entry["coord_events"]}
    assert len(events) == len(entry["coord_events"]) and set(events) == SEA_EXITS | SEA_RETURNS
    for cell, event in events.items():
        leaving = cell in SEA_EXITS
        assert cell in sea and event["elevation"] == 1 and event["var"] == "VAR_TEMP_3"
        assert (event["var_value"], event["script"].rsplit("_", 1)[1]) == (("0", "SeaExit") if leaving else ("1", "LeaveSeaExit"))
        if leaving:
            assert set(neighbors(cell)) & SEA_RETURNS, cell
    boat, = entry["bg_events"]
    assert (boat["x"], boat["y"]) == BOAT and BOAT not in land and (48, 68) in land
    print(f"PASS: {len(SEA_EXITS)} cells between the buoys ask before leaving; the boat answers from the jetty; {count} metatiles")
    return land, water, blocks


def check_route(world, land, water):
    """The lakes, the caverns and the ledge that join the inner shore, the summit and the meadow."""
    values = behaviour_values(str(ROOT))
    lake_bed, caverns = (world.maps[map_id] for map_id in ROUTE_MAPS)
    assert (lake_bed["map_type"], caverns["map_type"]) == ("MAP_TYPE_UNDERWATER", "MAP_TYPE_UNDERGROUND")
    for room in (lake_bed, caverns):
        assert room["region"] == "REGION_HOENN" and room["region_map_section"] == SECTION
        assert not any(room[key] for key in ("connections", "object_events", "coord_events", "bg_events"))
    assert not lake_bed["warp_events"]
    falls = {cell for cell, (_, behaviour) in water.items() if behaviour == "MB_WATERFALL"}
    assert falls == {(x, y) for x in range(19, 22) for y in range(36, 40)}
    calm = set(water) - falls
    spring, cove = reachable((20, 35), calm), reachable((25, 22), calm)
    assert not {n for cell in spring for n in neighbors(cell)} & set(land)
    assert {n for cell in cove for n in neighbors(cell)} & set(land) <= INNER_SHORE
    deep = {cell for cell, (_, behaviour) in water.items() if behaviour == "MB_DEEP_WATER"}
    assert deep <= spring | cove
    clearings = spring & deep, cove & deep

    def area(room):
        room = world.layouts[room["layout"]]
        w, _, cells = world.blocks(room)
        free = {(i % w, i // w): world.behaviour(room, b) for i, b in enumerate(cells) if not b & 0xC00}
        assert all(cells[y * w + x] >> 12 == 3 for x, y in free)
        return free

    # Each clearing of the lake bed rises to deep water of its own lake, and each lake dives to it.
    bed = area(lake_bed)
    seaweed = {p for p, tile in bed.items() if tile in (values["MB_SEAWEED"], values["MB_SEAWEED_NO_SURFACING"])}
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
    rising = {cell for cell in bed if bed[cell] == values["MB_DEEP_WATER"]}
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
    jumps = {(i % w, i // w) for i, b in enumerate(cells) if world.behaviour(cave, b) == values["MB_JUMP_SOUTH"]}
    assert jumps and all((x, y + 1) in lower for x, y in jumps if (x, y - 1) in upper)
    assert any((x, y - 1) in upper for x, y in jumps)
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
    table = re.search(r"sIslandSpots\[SPOTS_COUNT\] =\n\{(.*?)\n\};", (ROOT / "src/companions.c").read_text(), re.S)[1]
    return [(spot_map, local_id, int(x), int(y), int(elevation))
            for spot_map, local_id, x, y, elevation in re.findall(r"\{(\w+), (\w+), (\d+), (\d+), (\d+), OPENS_\w+, \w+\}", table)]


def check_house(world):
    """Every room is open from its door, its furniture can be used and its warps come back."""
    values = behaviour_values(str(ROOT))
    maps = {room: f"MAP_PRIVATE_ISLAND_{suffix}" for room, (suffix, _) in ROOMS.items()}
    warps = {map_id: [(w["x"], w["y"], w["dest_map"], int(w["dest_warp_id"])) for w in world.maps[map_id]["warp_events"]]
             for map_id in (MAP, GARDEN_MAP, *maps.values())}
    assert warps[maps["ground"]] == [(10, 12, MAP, 0), (18, 2, maps["corridor"], 0), (10, 1, GARDEN_MAP, 0), (19, 2, maps["corridor"], 1)]
    assert warps[maps["corridor"]] == [
        (18, 2, maps["ground"], 1), (19, 2, maps["ground"], 3), (2, 1, maps["bedroom"], 0), (3, 1, maps["bedroom"], 0),
        (6, 1, maps["guests"], 0), (9, 1, maps["bathroom"], 0), (12, 1, maps["girls"], 0), (15, 1, maps["boys"], 0)]
    for map_id in maps.values():
        for index, (_, _, target, target_id) in enumerate(warps[map_id]):
            back = warps[target][target_id]
            # Both leaves of the bedroom's door share its exit.
            assert back[2] == map_id and (back[3] == index or (index, back[3]) == (3, 2)), (map_id, index)
    for map_id, room in world.maps.items():
        for warp in room.get("warp_events", []):
            if warp["dest_map"] in maps.values():
                assert map_id in {MAP, GARDEN_MAP, *maps.values()}

    for room, map_id in maps.items():
        entry, layout = world.maps[map_id], world.layouts[world.maps[map_id]["layout"]]
        assert entry["region"] == "REGION_HOENN" and entry["map_type"] == "MAP_TYPE_INDOOR"
        assert entry["region_map_section"] == SECTION and not entry["connections"] and not entry["coord_events"]
        assert layout["primary_tileset"] == "gTileset_Building"
        assert layout["secondary_tileset"] == "gTileset_" + "".join(map(str.capitalize, ROOMS[room][1].split("_")))
        width, height, blocks = world.blocks(layout)
        check_tileset(ROOMS[room][1], blocks)
        cells = {(i % width, i // width): block for i, block in enumerate(blocks)}
        land = {cell for cell, block in cells.items() if not block & 0xC00}
        doors = {(x, y): target for x, y, target, _ in warps[map_id]}
        assert all(cells[cell] >> 12 == 3 for cell in land - set(doors)), room
        start = (warps[map_id][0][0], warps[map_id][0][1] + (1 if room == "corridor" else -1))
        walk = reachable(start, land)
        # A single walled corner behind the dining chairs of the ground floor.
        assert land - walk - set(doors) <= ({(1, y) for y in range(7, 10)} if room == "ground" else set()), (room, sorted(land - walk))
        behaviours = {}
        for cell, block in cells.items():
            behaviour = world.behaviour(layout, block)
            if behaviour != values["MB_NORMAL"]:
                behaviours[cell] = next(name for name, value in values.items() if value == behaviour)
        expected = {cell: "MB_ANIMATED_DOOR" if cell[1] == 1 else "MB_NORTH_ARROW_WARP" if cell[1] == 2 else "MB_SOUTH_ARROW_WARP" for cell in doors}
        if room == "ground":
            expected[PC] = "MB_PC"
            assert world.behaviour(layout, cells[PC] + 1) == values["MB_PC"]  # its lit screen
            assert PC not in land and (PC[0], PC[1] - 1) in walk
            assert (10, 1) not in land  # Closed until the owner's OnLoad opens it.
        # The televisions keep the behaviour that turns them on.
        extra = {cell: name for cell, name in behaviours.items() if cell not in expected}
        assert {cell: behaviours.get(cell) for cell in expected} == expected and not extra, (room, behaviours)
        signs = {(sign["x"], sign["y"]): sign for sign in entry["bg_events"]}
        assert len(signs) == len(entry["bg_events"]) and signs
        for cell, sign in signs.items():
            assert sign["type"] == "sign" and sign["elevation"] == 0 and cell not in land, (room, cell)
        by_script = {}
        for cell, sign in signs.items():
            by_script.setdefault(sign["script"], []).append((cell, sign))
        for script, pieces in by_script.items():
            assert any(approaches(sign) & walk for _, sign in pieces), (room, script)
        people = entry["object_events"]
        assert len(people) == (room in ("ground", "bedroom"))
        for companion in people:  # Hidden except on the days Companions_OnMapLoad picks a spot in this room.
            assert (companion["graphics_id"], companion["script"], companion["flag"], companion["trainer_type"]) == (
                "OBJ_EVENT_GFX_VAR_B", "Companion_EventScript_Talk", "FLAG_HIDE_COMPANION", "TRAINER_TYPE_NONE")
            spots = [(x, y) for spot_map, local_id, x, y, elevation in companion_spots()
                     if spot_map == map_id and local_id == companion["local_id"] and elevation == 3]
            assert len(spots) == (4 if room == "ground" else 2) and spots[0] == (companion["x"], companion["y"])
            for spot in spots:
                assert spot in walk and set(neighbors(spot)) & walk
                assert reachable(start, walk - {spot}) == walk - {spot}, (room, spot)
    labels = (ROOT / "include/constants/metatile_labels.h").read_text()
    for label, map_id, cell in (("PrivateIsland_Door", None, None), ("PrivateRooms_Door_Left", "corridor", (2, 1)),
                                ("PrivateRooms_Door_Right", "corridor", (3, 1)), ("PrivateRooms_Door", "corridor", (6, 1))):
        value = int(re.search(rf"METATILE_{label}\s+(0x\w+)", labels)[1], 16)
        if map_id:
            width, _, blocks = world.blocks(world.layouts[world.maps[maps[map_id]]["layout"]])
            assert blocks[cell[1] * width + cell[0]] & 0x3FF == value, label
    fire = [[tile.tobytes() for tile in tiles(ROOT / f"data/tilesets/secondary/private_chalet/anim/fireplace/{frame}.png")]
            for frame in range(3)]
    slot = int(re.search(r"PrivateChalet_Fireplace\[i\].*NUM_TILES_IN_PRIMARY \+ (\d+)", (ROOT / "src/tileset_anims.c").read_text())[1])
    sheet = [tile.tobytes() for tile in tiles(ROOT / "data/tilesets/secondary/private_chalet/tiles.png")]
    assert sheet[slot:slot + 4] == fire[0] and fire[0] != fire[1] != fire[2] != fire[0]
    print(f"PASS: {len(maps)} connected rooms with two-way doors, {sum(len(world.maps[m]['bg_events']) for m in maps.values())} "
          "furniture cells that answer and free companions' spots")


def check_ports():
    """The boat and the sea exits share one list, and every region is claimed on arrival."""
    script = (ROOT / f"data/maps/{NAME}/scripts.inc").read_text()
    source = (ROOT / "src/private_island.c").read_text()
    ports = constants("PORT")
    assert list(ports.values()) == list(range(4)) and constants("PORTS") == {"COUNT": 4}
    for port in ports:
        assert f"PRIVATE_ISLAND_PORT_{port}" in script and f"case PRIVATE_ISLAND_PORT_{port}:" in source
    assert script.count("goto PrivateIsland_Exterior_EventScript_ChoosePort") == 1
    assert "goto_if_eq VAR_RESULT, YES, PrivateIsland_Exterior_EventScript_ChoosePort" in script
    for name, region in (("Slateport", 2), ("Vermilion", 0), ("Olivine", 1)):
        part = script.split(f"PrivateIsland_Exterior_EventScript_GoTo{name}:\n", 1)[1].split("\n\n", 1)[0]
        assert part.index(f"setvar VAR_RESULT, {region}") < part.index("RegionHub_ScrSetCurrentRegion") < part.index("setrespawn") < part.index("warp ")
    assert "warp MAP_LILYCOVE_CITY_HARBOR, 8, 11" in script
    harbor = (ROOT / "data/maps/LilycoveCity_Harbor/scripts.inc").read_text()
    assert harbor.count(MAP) == 1
    assert ("callnative PrivateIsland_ScrCanTravel\n"
            "\tgoto_if_ne VAR_RESULT, TRUE, LilycoveCity_Harbor_EventScript_FerryUnavailable\n"
            "\tcall LilycoveCity_Harbor_EventScript_PlayBoarding\n"
            f"\twarp {MAP}, {JETTY[0]}, {JETTY[1]}") in harbor
    # Fly: the only other way in, once the player has been there.
    heal = next(row for row in json.loads((ROOT / "src/data/heal_locations.json").read_text())["heal_locations"] if row["map"] == MAP)
    assert (heal["x"], heal["y"]) == FLY_LANDING and heal["respawn_map"] == "MAP_LILYCOVE_CITY_POKEMON_CENTER_1F"
    region_map = (ROOT / "src/region_map.c").read_text()
    assert f"[{SECTION}] = {heal['id']}," in region_map
    assert "return PrivateIsland_CanFlyTo() ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_NONE;" in region_map
    returns = {f"data/maps/{name}/{file}" for name, file in ((NAME, "scripts.inc"), (NAME, "header.inc"), (NAME, "events.inc"),
               (FLOORS[0], "events.inc"), (CAVERNS, "events.inc"), (UNDERWATER, "scripts.inc"), ("LilycoveCity_Harbor", "scripts.inc"))}
    for path in (ROOT / "data").rglob("*.inc"):
        if str(path.relative_to(ROOT)) not in returns:
            assert MAP not in path.read_text(), path
    print("PASS: one ferry and Fly lead to the island; the boat and the sea exits share four ports")


def main():
    old, new = registries("data/maps/map_groups.json")
    count = len(old["group_order"])
    assert new["group_order"][:count + 1] == old["group_order"] + ["gMapGroup_PrivateIsland"]  # Sinnoh comes after it.
    for group in old["group_order"]:
        # Maps may only be appended: saves hold the number of the map inside its group.
        assert old[group] == new[group][:len(old[group])], group
    assert new["gMapGroup_PrivateIsland"] == [NAME, *FLOORS, GARDEN, UNDERWATER, CAVERNS, WEDDING, *NEW_ROOMS]
    names = [name for group in new["group_order"] for name in new[group]]
    assert len(set(names)) == len(names)
    old, new = registries("data/layouts/layouts.json")
    count = len(old["layouts"])
    assert new["layouts"][:count] == old["layouts"]
    assert [row["id"] for row in new["layouts"][count:] if row["id"].startswith("LAYOUT_PRIVATE_ISLAND_")] == [
        LAYOUT, "LAYOUT_PRIVATE_ISLAND_CHALET1F", "LAYOUT_PRIVATE_ISLAND_CHALET2F", GARDEN_LAYOUT, *ROUTE_LAYOUTS,
        WEDDING_LAYOUT, "LAYOUT_PRIVATE_ISLAND_CORRIDOR", "LAYOUT_PRIVATE_ISLAND_BOYS_ROOM", "LAYOUT_PRIVATE_ISLAND_GIRLS_ROOM",
        "LAYOUT_PRIVATE_ISLAND_GUEST_ROOM", "LAYOUT_PRIVATE_ISLAND_BATHROOM"]
    ids = [row["id"] for row in new["layouts"] if row]
    assert len(set(ids)) == len(ids)
    old, new = registries("src/data/region_map/region_map_sections.json")
    count = len(old["map_sections"])
    assert new["map_sections"][:count] == old["map_sections"]
    assert [row["id"] for row in new["map_sections"][count:count + 2]] == ["MAPSEC_NONE", SECTION]
    place = new["map_sections"][count + 1]
    assert (place["x"], place["y"], place["width"], place["height"]) == (22, 1, 1, 1)
    # Its cell is open sea in the u8 table; region_map.c shows it after the first visit.
    table = (ROOT / "src/data/region_map/region_map_layout.h").read_text()
    rows = [re.findall(r"MAPSEC_\w+", row) for row in table.split("= {", 1)[1].split("},")]
    assert rows[1][22] == "MAPSEC_NONE" and SECTION not in table
    print("PASS: existing map, layout and section numbering (including MAPSEC_NONE) is preserved")

    world = World(str(ROOT))
    entry = world.maps[MAP]
    assert entry["region"] == "REGION_HOENN" and entry["region_map_section"] == SECTION
    assert entry["map_type"] == "MAP_TYPE_ROUTE" and entry["weather"] == "WEATHER_NONE" and not entry["connections"]
    assert [(w["x"], w["y"], w["elevation"], w["dest_map"], w["dest_warp_id"]) for w in entry["warp_events"]] == [
        (48, 33, 4, "MAP_PRIVATE_ISLAND_CHALET1F", "0"), (31, 21, 3, ROUTE_MAPS[1], "0"),
        (41, 22, 4, ROUTE_MAPS[1], "1"), (45, 8, 4, ROUTE_MAPS[1], "2")]
    assert [(w["dest_map"], w["dest_warp_id"]) for w in world.maps[ROUTE_MAPS[1]]["warp_events"]] == [
        (MAP, "1"), (MAP, "2"), (MAP, "3")]
    land, water, blocks = check_exterior(world)
    check_route(world, land, water)

    sailor, ferry_object, jirachi, tree, companion = entry["object_events"]
    assert all(obj["trainer_type"] == "TRAINER_TYPE_NONE" for obj in entry["object_events"])
    # The sailor and the ferry of before the player's boat only keep their numbers.
    assert all((obj["flag"], obj["script"]) == ("FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED", "0x0") for obj in (sailor, ferry_object))
    assert (tree["graphics_id"], tree["x"], tree["y"]) == ("OBJ_EVENT_GFX_CUTTABLE_TREE", *CUT_TREE)
    assert jirachi["graphics_id"] == "OBJ_EVENT_GFX_SPECIES(JIRACHI)" and jirachi["flag"] == "FLAG_HIDE_PRIVATE_ISLAND_JIRACHI"
    location = jirachi["x"], jirachi["y"]
    assert location == (49, 9) and jirachi["elevation"] == land[location][0]
    assert reachable((45, 9), SUMMIT - {location}) == SUMMIT - {location}
    assert (companion["graphics_id"], companion["flag"]) == ("OBJ_EVENT_GFX_VAR_B", "FLAG_HIDE_COMPANION")
    assert len(companion_spots()) == 12
    spots = [spot[2:] for spot in companion_spots() if spot[:2] == (MAP, companion["local_id"])]
    assert spots[0] == (companion["x"], companion["y"], companion["elevation"]) and len(spots) == 5
    assert all(land[x, y][0] == elevation and (x, y + 1) in land for x, y, elevation in spots)
    check_house(world)
    check_cut_tree()
    check_ports()

    encounters = json.loads((ROOT / "src/data/wild_encounters.json").read_text())
    tables = {row["map"]: {key: [mon["species"].removeprefix("SPECIES_") for mon in value["mons"]]
                           for key, value in row.items() if key.endswith("_mons")}
              for row in encounters["wild_encounter_groups"][0]["encounters"] if row["map"].startswith("MAP_PRIVATE_ISLAND")}
    assert set(tables) == {MAP, *ROUTE_MAPS}
    assert set(tables[ROUTE_MAPS[0]]) == {"water_mons"}
    assert set(tables[ROUTE_MAPS[0]]["water_mons"]) == {"DRATINI", "DRAGONAIR", "KINGDRA", "BELDUM"}
    assert set(tables[MAP]) == {"land_mons", "water_mons", "fishing_mons"}
    assert tables[MAP]["land_mons"] == tables["MAP_PRIVATE_ISLAND_CAVERNS"]["land_mons"]
    assert set(tables[MAP]["water_mons"]) == WATER_DRAGONS
    assert set(tables["MAP_PRIVATE_ISLAND_CAVERNS"]) == {"land_mons"}
    assert set(tables["MAP_PRIVATE_ISLAND_CAVERNS"]["land_mons"]) == CAVE_SPECIES
    grass = encounters["wild_encounter_groups"][0]
    weights = next(f["encounter_rates"] for f in grass["fields"] if f["type"] == "land_mons")
    lakes = {"MAP_LAKE_VERITY", "MAP_LAKE_VALOR", "MAP_LAKE_ACUITY"}
    starters = {"SPECIES_TURTWIG", "SPECIES_CHIMCHAR", "SPECIES_PIPLUP"}
    sites = {}
    for row in grass["encounters"]:
        for i, mon in enumerate(row.get("land_mons", {}).get("mons", [])):
            if mon["species"] in starters:
                assert row["map"] in lakes and row["map"] not in sites
                assert weights[i] == 10 and i not in (2, 3)  # No time-of-day replacements.
                sites[row["map"]] = mon["species"]
    assert set(sites) == lakes and set(sites.values()) == starters
    print("PASS: one distinct Sinnoh starter per lake at 10%, none on Regio")
    print("PASS: rotating families only in the meadow and caverns, surface dragons and four species in reachable seaweed")


if __name__ == "__main__":
    main()
