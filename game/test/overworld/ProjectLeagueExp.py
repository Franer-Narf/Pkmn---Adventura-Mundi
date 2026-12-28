"""Estimate league levels from a modern build. Run from game/ with ARM tools on PATH."""
import argparse
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path
import json
import random
import re
from statistics import mean

from AuditPokedex import Cartridge, SPECIES_SIZE, explicit_numbers, linked_evolutions

REGIONS = ("HOENN", "KANTO", "JOHTO")
CONFIG = Path("include/config/battle.h").read_text()
WILD, NORMAL, KEY = (int(re.search(rf"#define B_{kind}_EXP_PERCENT\s+(\d+)", CONFIG)[1])
                     for kind in ("WILD", "TRAINER", "KEY_TRAINER"))
IDS = explicit_numbers("include/constants/species.h", "SPECIES_")
KEY_SOURCE = Path("src/battle_script_commands.c").read_text().split("static bool32 IsKeyTrainer(u16 trainerId)\n{")[-1].split("u32 GetBaseExpPercent")[0]
KEY_CASES = set(re.findall(r"case (TRAINER_\w+):", KEY_SOURCE))
EXCLUDE = re.compile(r"BattleFrontier|BattlePyramid|TrainerHill|BattleTent|BattleTower|"
                     r"^(?:One|Two|Three|Four|Five|Six|Seven)Island|MtSilver|SSTidal|TohjoFalls_GiovanniRoom|TrickHousePuzzle8|"
                     r"AlteringCave|CeruleanCave|DesertUnderpass|ArtisanCave|SafariZone|NavelRock|BirthIsland")


def rosters():
    parties = {}
    extras = dict(re.findall(r"\[(TRAINER_\w+)\] = \{([^}]+)", Path("src/data/trainer_extra_mons.h").read_text()))
    for suffix in ("", "_frlg"):
        raw = Path(f"src/data/trainers{suffix}.h").read_text()
        parts = re.split(r"\[DIFFICULTY_NORMAL\]\[(TRAINER_\w+)\]", raw)
        for name, body in zip(parts[1::2], parts[2::2]):
            body = body.split("#if !defined(TRAINERPROC_ROSTER)")[0]
            cls = re.search(r"\.trainerClass = (\w+)", body)
            mons = re.findall(r"\.species = (SPECIES_\w+),.*?\.lvl = (\d+)", body, re.S)
            if not mons:
                continue
            assert len(mons) <= 6, name
            parties[name] = (cls[1], [(IDS[s], int(l)) for s, l in mons],
                             [IDS[s] for s in re.findall(r"SPECIES_\w+", extras.get(name, ""))])
    return parties


def campaigns(parties):
    maps = {}
    groups = json.loads(Path("data/maps/map_groups.json").read_text())
    regions = {m: REGIONS[(i >= 34) + (i >= 75)] for i, g in enumerate(groups["group_order"][:100]) for m in groups[g]}
    ids = {region: set() for region in REGIONS}
    for path in sorted(Path("data/maps").glob("*/map.json")):
        data = json.loads(path.read_text())
        region = regions.get(data["name"])
        if region not in ids or EXCLUDE.search(data["name"]):
            continue
        maps[data["id"]] = region
        scripts = path.with_name("scripts.inc")
        if scripts.exists():
            ids[region].update(re.findall(r"\bTRAINER_\w+", scripts.read_text()))
    for line in Path("data/scripts/trainers_frlg.inc").read_text().splitlines():
        if line.strip().startswith("trainerbattle_") and "Island" not in line:
            ids["KANTO"].update(re.findall(r"\bTRAINER_\w+", line))
    for region, names in ids.items():
        names.intersection_update(parties)
        names.difference_update(t for t in list(names) if re.search(
            r"TRAINER_(?:ELITE_FOUR_.*_2|(?:WILL|KOGA|BRUNO|LANCE)_2|KAREN_2_JT|(?:CHUCK|JASMINE|PRYCE)_1_[23])$|"
            r"REMATCH|COMPANION|TRAINER_(?:NONE$|STEVEN$|RED_2$|WALLY_VR_2|BRENDAN_)|"
            r"TRAINER_MAY_(?!.*TREECKO)|TRAINER_(?:RIVAL|CHAMPION_FIRST)_.*(?:CHARMANDER|SQUIRTLE|TOTODILE|CYNDAQUIL)", t))
    # Both Rocket pairs share a battle. Keep Jessie as its key, but draw both teams.
    for names in ids.values():
        for james in ("TRAINER_ROCKET_JAMES", "TRAINER_ROCKET_JAMES_2"):
            if james in names:
                assert james.replace("JAMES", "JESSIE") in names
                names.remove(james)
    return ids, maps


def load_data():
    cart = Cartridge(Path("adventuramundi.gba"), Path("adventuramundi.elf"))
    records = {i: p for i, p in enumerate(cart.records("gSpeciesInfo", SPECIES_SIZE)) if cart.rom[p]}
    yields = {i: cart.half(p + 10) for i, p in records.items()}
    curves = [cart.word(p) for p in cart.records("gExperienceTables", 4)]
    factors = [cart.word(p) for p in cart.records("sExperienceScalingFactors", 4)]
    assert len(factors) == 211 and curves[100] == 1000000
    evolutions = defaultdict(list)
    for sp, entries in linked_evolutions(cart, records).items():
        for method, param, target, _ in entries:
            if method != "EVO_NONE" and target in records:
                evolutions[sp].append((target, param if method == "EVO_LEVEL" and param > 1 else None))
    evolved = {t for targets in evolutions.values() for t, _ in targets}
    growth = {}
    for sp, entries in evolutions.items():
        choices = [(level or (36 if sp in evolved else 30), t) for t, level in entries]
        first = min(choices)[0]
        growth[sp] = first, [t for level, t in choices if level == first]
    return yields, curves[:101], factors, growth, evolved


def wild_tables(maps):
    group = json.loads(Path("src/data/wild_encounters.json").read_text())["wild_encounter_groups"][0]
    weights = next(f["encounter_rates"] for f in group["fields"] if f["type"] == "land_mons")
    tables = defaultdict(list)
    for row in group["encounters"]:
        if row["map"] in maps and "land_mons" in row:
            for mon, weight in zip(row["land_mons"]["mons"], weights, strict=True):
                if mon["species"] == "SPECIES_NONE":
                    continue
                tables[maps[row["map"]]].extend([IDS[mon["species"]]] * weight)
    return tables


def award(base, percent, foe, level, charm, factors):
    if charm:
        base = base * 150 // 100
    return max(1, base * percent // 100) * factors[foe * 2 + 10] // factors[foe + level + 10] + 1


def wild_level(rng, sp, ref, growth, evolved):
    lo, hi = (1, 100) if sp not in growth else (12, 35) if sp in evolved else (1, 15)
    if ref < 12:
        hi = max(lo, min(hi, ref + max(2, ref // 2)))
    mid = max(lo, min(hi, ref))
    if lo == hi or rng.randrange(50) == 0:
        return mid
    while True:
        rank = rng.randrange(49)
        offset = 1 + rank // 2 if rank < 38 else rank - 18
        level = mid + rng.choice((-offset, offset))
        if lo <= level <= hi:
            return level


def opponents(rng, trainer, levels, parties, growth, wild):
    if not trainer:
        sp = rng.choice(wild)
        ref = (sum(levels) + 3) // 6
        yield sp, wild_level(rng, sp, ref, growth, EVOLVED), WILD
        return
    if trainer.startswith("TRAINER_ROCKET_JESSIE"):
        yield from opponents(rng, trainer.replace("JESSIE", "JAMES"), levels, parties, growth, wild)
    cls, team, extras = parties[trainer]
    room = 3 if trainer.startswith(("TRAINER_ROCKET_JESSIE", "TRAINER_ROCKET_JAMES")) else 6
    key = cls in KEY_CASES or trainer in KEY_CASES
    boss = key or cls in GRUNTS
    strongest, second = sorted(levels, reverse=True)[:2]
    ref = max((3 * strongest + second + 2) // 4, ((95 if boss else 90) * strongest + 99) // 100)
    low = min(100, ((95 if boss else 85) * ref + 99) // 100)
    high = max(low, min(100, 110 * ref // 100))
    roll = rng.randrange(100)
    bands = ((25, 95, 105), (100, 106, 110)) if boss else (
        (5, 85, 89), (30, 90, 94), (65, 95, 105), (100, 106, 110))
    a, b = next((a, b) for end, a, b in bands if roll < end)
    floor = min(100, (a * ref + 99) // 100)
    center = rng.randint(floor, max(floor, min(100, b * ref // 100)))
    count = min(max(0, room - len(team)), len(extras), bisect_right([10, 25, 60, 90], rng.randrange(100)))
    extra = [(s, 0) for s in rng.sample(extras, count)]
    lineup = team[:-1] + extra + team[-1:]
    ace = max(range(len(lineup)), key=lambda i: (lineup[i][1], i))
    for i, (sp, authored) in enumerate(lineup):
        level = min(high, max(low, center + rng.randint(-2, 2)))
        if boss and i == ace:
            level = min(100, (113 * ref + 99) // 100)
        if "MAY_ROUTE_103" in trainer:
            level = max(1, strongest - rng.randint(1, 2))
        keep = authored and cls.startswith(("TRAINER_CLASS_LEADER", "TRAINER_CLASS_ELITE_FOUR", "TRAINER_CLASS_CHAMPION"))
        if not keep and level > authored and not (sp == 129 and any(t == 129 for t, _ in lineup[i+1:])):
            for _ in range(2):
                if sp not in growth or growth[sp][0] > level:
                    break
                sp = rng.choice(growth[sp][1])
        yield sp, level, KEY if key else NORMAL


GRUNTS = {"TRAINER_CLASS_TEAM_AQUA", "TRAINER_CLASS_TEAM_MAGMA", "TRAINER_CLASS_TEAM_ROCKET_FRLG"}


def itinerary(rng, mode, ids, parties):
    # Sort by authored level as a proxy for the order of the routes.
    for index, region in enumerate(REGIONS):
        league, required, grunts, optional = [], [], [], []
        for trainer in sorted(ids[region]):
            cls = parties[trainer][0]
            if cls.startswith(("TRAINER_CLASS_ELITE_FOUR", "TRAINER_CLASS_CHAMPION")):
                league.append(trainer)
            elif trainer in KEY_CASES or cls in KEY_CASES:
                required.append(trainer)
            elif cls in GRUNTS:
                grunts.append(trainer)
            else:
                optional.append(trainer)
        rng.shuffle(grunts)
        required.extend(grunts[:len(grunts)//2])
        optional.extend(grunts[len(grunts)//2:])
        selected = required + rng.sample(optional, round(len(optional) * (0, .30, .65, 1)[mode]))
        route = sorted(selected, key=lambda t: max(l for _, l in parties[t][1]))
        wild = ((107, 170, 250, 360) if not index else (0, 75, 160, 260))[mode]
        for _ in range(wild):
            route.insert(rng.randrange(len(route)+1), None)
        assert len(league) == 5, league
        league.sort(key=lambda t: (parties[t][0].startswith("TRAINER_CLASS_CHAMPION"), t))
        yield region, route, league


def play(seed, size, charm, mode):
    rng = random.Random(seed)
    itinerary_data = list(itinerary(rng, mode, IDS_BY_REGION, PARTIES))
    total = sum(len(route) + len(league) for _, route, league in itinerary_data)
    exp = [CURVE[5]] * 6
    progress = 0
    results = []
    for region, route, league in itinerary_data:
        for trainer in route + league:
            progress += 1
            if len(exp) < size and progress * 3 * (size - 5) >= 2 * total * (len(exp) - 5):
                catch = round(mean(bisect_right(CURVE, x) - 1 for x in exp))
                exp.append(CURVE[catch])
            team = rng.sample(range(len(exp)), 6)
            levels = [bisect_right(CURVE, exp[i]) - 1 for i in team]
            active = rng.randrange(6)
            for sp, foe, rate in opponents(rng, trainer, levels, PARTIES, GROWTH, TABLES[region]):
                base = YIELDS[sp] * foe // 5
                for pos, slot in enumerate(team):
                    share = base if pos == active else max(1, base * 3 // 4)
                    level = bisect_right(CURVE, exp[slot]) - 1
                    boost = charm and (region != "HOENN" or trainer in league)
                    exp[slot] = min(CURVE[100], exp[slot] + award(share, rate, foe, level, boost, FACTORS))
        results.append(mean(bisect_right(CURVE, x) - 1 for x in exp))
    assert len(exp) == size
    return results


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--runs", type=int, default=32)
    args = parser.parse_args()
    PARTIES = rosters()
    IDS_BY_REGION, maps = campaigns(PARTIES)
    TABLES = wild_tables(maps)
    YIELDS, CURVE, FACTORS, GROWTH, EVOLVED = load_data()
    # Independent reference points shared with test/battle/exp.c.
    for foe, expected in ((20, (22, 17)), (80, (460, 345))):
        base = YIELDS[IDS["SPECIES_SHUCKLE"]] * foe // 5
        assert tuple(award(b, WILD, foe, 50, False, FACTORS) for b in (base, base * 3 // 4)) == expected
    assert (WILD, NORMAL, KEY) == (10, 20, 30)
    assert len(set.union(*IDS_BY_REGION.values())) == 1147
    print("EXP", WILD, NORMAL, KEY, "unique encounters", len(set.union(*IDS_BY_REGION.values())))
    for region, route, league in itinerary(random.Random(0), 0, IDS_BY_REGION, PARTIES):
        print(region, len(IDS_BY_REGION[region]), "required", len(league) + sum(bool(t) for t in route))
    for charm in (True, False):
        for size in (6, 9, 12):
            cells = []
            for mode in range(4):
                runs = [play(2500 + i, size, charm, mode) for i in range(args.runs)]
                cells.append(", ".join(str(round(mean(values))) for values in zip(*runs)))
            print("|", size, "|", "Sí" if charm else "No", "|", " | ".join(cells), "|", flush=True)
