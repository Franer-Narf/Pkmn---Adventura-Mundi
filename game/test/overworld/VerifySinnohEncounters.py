#!/usr/bin/env python3
"""Compare the five encounter methods and time replacements with the Platinum census.

Run from game/. The census lists species and their level envelopes, not slot
multiplicities. Check the extra slots approved in CX-13 separately.
"""
import csv
import json
from pathlib import Path
import re

CENSUS = Path("../docs/personal-edition/sinnoh/encuentros.tsv")
TABLES = Path("src/data/wild_encounters.json")
TIMES = Path("src/data/sinnoh_land.h")
METHODS = {"T": ("land_mons", 0, 12), "S": ("water_mons", 0, 5),
           "V": ("fishing_mons", 0, 2), "B": ("fishing_mons", 2, 5), "M": ("fishing_mons", 5, 10)}
ADDITIONS = {
    "MAP_LAKE_VERITY": (4, "TURTWIG", 3),
    "MAP_LAKE_VALOR": (4, "CHIMCHAR", 40),
    "MAP_LAKE_ACUITY": (4, "PIPLUP", 40),
    "MAP_ROUTE206": (6, "STUNKY", 18),
    "MAP_ROUTE218": (6, "GLAMEOW", 30),
}


def census_ranges(cell):
    result = {}
    for part in cell.split(" / "):
        method, pairs = part.split(" ", 1)
        result[method] = {}
        for pair in pairs.split(","):
            species, levels = pair.split()
            ends = levels.split("-")
            result[method][species] = (int(ends[0]), int(ends[-1]))
    return result


def compare(name, table, row, times):
    expected = census_ranges(row["platino_por_método_y_nivel"] if row["tablas_platino"] != "—"
                              else row["base_por_método_y_nivel"])
    if name in ADDITIONS:
        index, species, level = ADDITIONS[name]
        slot = table["land_mons"]["mons"][index]
        assert slot == dict(species="SPECIES_" + species, min_level=level, max_level=level), name
        expected["T"][species] = (level, level)
        # At Valor and Acuity the replaced slot was the only Lv40 Golduck.
        if name in ("MAP_LAKE_VALOR", "MAP_LAKE_ACUITY"):
            remaining = 41 if name == "MAP_LAKE_VALOR" else 39
            expected["T"]["GOLDUCK"] = (remaining, remaining)
    actual = {}
    for method, (field, start, stop) in METHODS.items():
        if field not in table:
            continue
        data = table[field]
        assert 0 < data["encounter_rate"] <= 100, (name, field)
        assert len(data["mons"]) == {"land_mons": 12, "water_mons": 5, "fishing_mons": 10}[field], name
        ranges = actual[method] = {}
        for mon in data["mons"][start:stop]:
            sp = mon["species"].removeprefix("SPECIES_")
            lo, hi = mon["min_level"], mon["max_level"]
            assert 1 <= lo <= hi <= 100, (name, mon)
            a, b = ranges.get(sp, (lo, hi))
            ranges[sp] = min(a, lo), max(b, hi)
    assert actual == expected, (name, {m: (expected.get(m), actual.get(m)) for m in METHODS
                                       if expected.get(m) != actual.get(m)})
    if row["relevos_platino"] != "—":
        morning = [x["species"][8:] for x in table["land_mons"]["mons"][2:4]]
        shifts = times.get(name, morning * 2)
        assert len(shifts) == 4, name
        for phase in row["relevos_platino"].split(" / "):
            label, species = phase.split(" ", 1)
            want = set(species.split(","))
            # The six marsh areas are merged. Morning and day use area 1, night uses area 3.
            if name == "MAP_GREAT_MARSH" and label == "día":
                assert "TROPIUS" in want
                want = {"TROPIUS"}
            got = set(shifts[:2] if label == "día" else shifts[2:])
            assert got == want, (name, label, want, got)


def main():
    with CENSUS.open(encoding="utf-8") as f:
        rows = {r["mapa"]: r for r in csv.DictReader(f, delimiter="\t")}
    maps = {json.loads(p.read_text())["id"] for p in Path("data/maps").glob("*/map.json")}
    assert len(rows) == 130
    rows["MAP_ACUITY_LAKEFRONT"] = rows["MAP_ROUTE217"]
    group = json.loads(TABLES.read_text())["wild_encounter_groups"][0]
    rates = next(f["encounter_rates"] for f in group["fields"] if f["type"] == "land_mons")
    assert rates[4] == 10 and rates[6] == 5
    tables = [t for t in group["encounters"] if t["base_label"].startswith("gSinnoh_")]
    names = {t["map"] for t in tables}
    assert len(names) == len(tables) and names == maps & rows.keys(), names ^ (maps & rows.keys())
    times = {}
    for line in TIMES.read_text().splitlines():
        if match := re.search(r"{\s*(MAP_\w+),", line):
            name = match[1]
            assert name in names and name not in times, name
            times[name] = re.findall(r"SPECIES_(\w+)", line)
    assert "map == MAP_ACUITY_LAKEFRONT ? MAP_ROUTE217 : map" in Path("src/sinnoh_specials.c").read_text()
    times["MAP_ACUITY_LAKEFRONT"] = times["MAP_ROUTE217"]
    for table in tables:
        name = table["map"]
        compare(name, table, rows[name], times)
    print(f"PASS: {len(tables)} Sinnoh maps, {len(times)} timed rotations, {len(rows) - len(names)} absent maps")


if __name__ == "__main__":
    main()
