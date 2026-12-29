#!/usr/bin/env python3
"""Check the complete Center inventory and each authored arrival/exit tile."""
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def check_site_actors(maps, centers):
    # Occupation can place combatants inside four optional buildings. The only
    # actors it may show in Centers are informants, who never guard an exit.
    sites = {"MAP_VALLEY_WINDOWORKS_INDOOR", "MAP_ETERNA_CITY_GALACTIC_BUILDING_1F",
             "MAP_VEILSTONE_CITY_GALACTIC_WAREHOUSE", "MAP_GALACTIC_HQ_1F"}
    informants = set()
    for name, data in maps.items():
        for obj in data.get("object_events", []):
            flag = obj.get("flag", "")
            if flag == "FLAG_SINNOH_HIDE_SITE_INFORMANT":
                informants.add(name)
            elif flag.startswith("FLAG_SINNOH_HIDE_SITE_"):
                assert name in sites, f"{name}: contested site actor outside a facility"
    assert informants == centers, f"Informant inventory: {informants ^ centers}"


def check_counter(data, tiles, width, height, start, nurse):
    # These are single-floor interiors. Check the tile in front of the counter
    # with every object present, including the postgame informant.
    objects = data["object_events"]
    blocked = {(e["x"], e["y"]) for e in objects + data["warp_events"]}
    npc, = (e for e in objects if e.get("local_id") == nurse)
    seen = {start}
    todo = [start]
    while todo:
        x, y = todo.pop()
        for a, b in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if not (0 <= a < width and 0 <= b < height) or (a, b) in seen or (a, b) in blocked:
                continue
            if (tiles[b * width + a] >> 10) & 3 == 0:
                seen.add((a, b))
                todo.append((a, b))
    assert (npc["x"], npc["y"] + 2) in seen, f"{data['id']}: cannot reach nurse with informant present"


def validate():
    source = (ROOT / "src/regional_centers.c").read_text()
    rows = re.findall(
        r'CENTER\((\d+), (MAP_\w+), (REGION_\w+), (\d+), (\d+), '
        r'(HEAL_LOCATION_\w+), (\w+), COMPOUND_STRING\("([^"]+)"\)\)', source)
    maps = {}
    for path in (ROOT / "data/maps").glob("*/map.json"):
        data = json.loads(path.read_text())
        maps[data["id"]] = data
    layouts = {data["id"]: data for data in json.loads(
        (ROOT / "data/layouts/layouts.json").read_text())["layouts"]}
    heals = {data["id"]: data for data in json.loads(
        (ROOT / "src/data/heal_locations.json").read_text())["heal_locations"]}
    exclusions = {
        "MAP_REGION_HUB": "Neutral transit. The regional recovery point remains authoritative.",
        "MAP_BATTLE_FRONTIER_POKEMON_CENTER_1F": "Neutral battle facility, not a campaign checkpoint.",
    }
    expected = {data["respawn_map"] for data in heals.values()
                if "NURSE" in data.get("respawn_npc", "")
                and data["respawn_map"] not in exclusions}
    named_centers = {key for key, data in maps.items()
                     if ("POKEMON_CENTER" in key or "POKECENTER" in key)
                     and "2F" not in key and "B1F" not in key
                     and key not in exclusions}
    actual = {row[1] for row in rows}
    assert expected == actual, f"Recovery inventory mismatch: {expected ^ actual}"
    assert named_centers <= actual, f"Unlisted Center interiors: {named_centers - actual}"
    assert len(rows) == len(actual), "A Center map has multiple checkpoint IDs"
    assert [int(row[0]) for row in rows] == list(range(1, len(rows) + 1)), "IDs have holes or duplicates"
    check_site_actors(maps, {row[1] for row in rows if row[2] == "REGION_SINNOH"})
    counts = {}
    rules = set()
    for ident, map_id, region, x, y, heal_id, rule, label in rows:
        x, y = int(x), int(y)
        data = maps[map_id]
        layout = layouts[data["layout"]]
        width, height = layout["width"], layout["height"]
        assert 0 <= x < width and 0 <= y < height, f"{map_id}: arrival outside layout"
        tiles = struct.unpack("<" + "H" * (width * height),
                              (ROOT / layout["blockdata_filepath"]).read_bytes())
        assert (tiles[y * width + x] >> 10) & 3 == 0, f"{map_id}: blocked arrival tile"
        assert not any(event["x"] == x and event["y"] == y
                       for key in ("warp_events", "coord_events", "object_events")
                       for event in data.get(key, [])), f"{map_id}: arrival overlaps an event"
        exits = [event for event in data.get("warp_events", [])
                 if event["x"] == x and event["y"] == y + 1]
        assert exits, f"{map_id}: arrival has no adjacent south exit"
        assert all(maps[event["dest_map"]]["map_type"] in
                   ("MAP_TYPE_TOWN", "MAP_TYPE_CITY", "MAP_TYPE_ROUTE") for event in exits), \
            f"{map_id}: exit does not reach ordinary outdoors"
        assert heals[heal_id]["respawn_map"] == map_id, f"{map_id}: wrong recovery location"
        assert "NURSE" in heals[heal_id]["respawn_npc"], f"{map_id}: recovery has no nurse"
        version = layout["layout_version"]
        expected_region = {"emerald": "REGION_HOENN", "frlg": "REGION_KANTO", "johto": "REGION_JOHTO"}[version]
        if data.get("region") == "REGION_SINNOH":  # its layouts use Emerald's format
            expected_region = "REGION_SINNOH"
            check_counter(data, tiles, width, height, (x, y), heals[heal_id]["respawn_npc"])
            assert all(event["dest_map"] == heals[heal_id]["map"] for event in exits), \
                f"{map_id}: return door and outdoor recovery are in different places"
        assert region == expected_region, f"{map_id}: wrong campaign ownership"
        assert len(label) <= 24, f"{map_id}: name does not fit preview"
        counts[region] = counts.get(region, 0) + 1
        rules.add(rule)
    # IDs are persistent. Fly uses the same outdoor destinations except for
    # Twinleaf (no Center) and the northern entrance to the League.
    sinnoh = {int(r[0]): r[5] for r in rows if r[2] == "REGION_SINNOH"}
    assert set(sinnoh) == set(range(49, 67)), "Sinnoh checkpoint range changed"
    assert sinnoh[62] == "HEAL_LOCATION_POKEMON_LEAGUE_SOUTH_POKEMON_CENTER_1F"
    assert sinnoh[63] == "HEAL_LOCATION_POKEMON_LEAGUE_NORTH"
    fly = re.findall(r"\{(MAPSEC_\w+),\s*(FLAG_SINNOH_VISITED_\w+),\s*(HEAL_LOCATION_\w+)\}",
                     (ROOT / "src/sinnoh_fly.c").read_text())
    assert len(fly) == 18 and all(len(set(column)) == 18 for column in zip(*fly)), "duplicate or missing destination"
    assert {h for _, _, h in fly} == (set(sinnoh.values()) - {sinnoh[63]}) | {"HEAL_LOCATION_TWINLEAF_TOWN"}
    for section, _, heal_id in fly:
        outdoor = maps[heals[heal_id]["map"]]
        assert outdoor["region"] == "REGION_SINNOH" and outdoor["region_map_section"] == section, heal_id
    print(f"Regional Centers: {len(rows)} arrival/exit/recovery entries passed; {counts}; {len(rules)} access rules")
    for map_id, reason in exclusions.items():
        print(f"Excluded {map_id}: {reason}")
    print("Upstairs link rooms, home recovery points, ships, and temporary healers are not Center checkpoints.")


if __name__ == "__main__":
    validate()
