#!/usr/bin/env python3
"""Conservative source check for Adventura Mundi's Hoenn travel threshold."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
config = (ROOT / "include/config/species_enabled.h").read_text()
for symbol in ("P_NEW_EVOS_IN_REGIONAL_DEX", "P_REGIONAL_FORMS", "P_CROSS_GENERATION_EVOS"):
    assert re.search(r"#define\s+" + symbol + r"\s+TRUE\b", config), symbol
dex_header = (ROOT / "include/constants/pokedex.h").read_text()
order = dex_header.split("#define FOREACH_SPECIES_IN_HOENN_DEX_ORDER(F)", 1)[1].split("// Hoenn Pokédex order", 1)[0]
assert set(re.findall(r"HOENN_DEX_IF\(([^,]+),", order)) == {
    "P_GALARIAN_FORMS", "P_GEN_4_CROSS_EVOS", "P_GEN_9_CROSS_EVOS"
}
dex = set(re.findall(r"\bF\((\w+)\)", order))
assert len(dex) == 214
threshold = (len(dex) + 1) // 2

groups = (ROOT / "include/constants/map_groups.h").read_text()
map_group = {
    name: int(group)
    for name, group in re.findall(
        r"\b(MAP_[A-Z0-9_]+)\s*=\s*\(\d+\s*\|\s*\((\d+)\s*<<\s*8\)\)",
        groups,
    )
}
encounters = json.loads((ROOT / "src/data/wild_encounters.json").read_text())["wild_encounter_groups"][0]["encounters"]
direct = set()
for encounter in encounters:
    map_name = encounter["map"]
    group = map_group.get(map_name, 999)
    # Omit Safari/Battle Frontier (26), dynamic maps (25), prototypes (27),
    # and event or postgame caves. This is a conservative lower bound.
    if group >= 34 or group in (25, 26, 27):
        continue
    if any(token in map_name for token in (
        "ARTISAN_CAVE", "ALTERING_CAVE", "MARINE_CAVE", "TERRA_CAVE",
        "SOUTHERN_ISLAND", "FARAWAY_ISLAND", "BIRTH_ISLAND", "NAVEL_ROCK",
    )):
        continue
    for field in ("land_mons", "water_mons", "rock_smash_mons", "fishing_mons", "headbutt_mons"):
        table = encounter.get(field)
        if table and table.get("encounter_rate", 0) > 0:
            direct.update(
                mon["species"].removeprefix("SPECIES_")
                for mon in table["mons"]
                if mon["species"].removeprefix("SPECIES_") in dex
            )
assert len(direct) == 106, len(direct)  # Heracross joined from the Headbutt trees
assert {"SILCOON", "CASCOON"} <= direct
assert {"BEAUTIFLY", "DUSTOX"} <= dex - direct
evolutions = (ROOT / "src/data/pokemon/species_info/gen_3_families.h").read_text()
assert "{EVO_LEVEL, 10, SPECIES_BEAUTIFLY}" in evolutions
assert "{EVO_LEVEL, 10, SPECIES_DUSTOX}" in evolutions
assert len(direct) + 2 >= threshold
print(f"PASS Hoenn Dex={len(dex)} ceil(50%)={threshold}; ordinary direct={len(direct)}; "
      "Silcoon->Beautifly and Cascoon->Dustox give >=107 before international travel")
