#!/usr/bin/env python3
"""Read the linked retail plantel and produce a reproducible collection census.

A static acquisition path is a chain of reviewed game sources, not an emulator
playthrough. Unresolved event gates and unsupported evolution conditions are
reported separately from absent paths. Run from game/ with the ARM tools active.
"""
import argparse
from collections import defaultdict
import csv
import hashlib
import json
from pathlib import Path
import re
from struct import unpack_from
import subprocess

from NativeRunner import arm_tool
from ValidateEvoRoutes import item_sources, world

ROM_BASE = 0x08000000
SPECIES_SIZE = 264
# Retail ARM layout, also used by GenLuaSymbols and VerifyBattleNetTemplates.
NAT, DESC, FLAGS, EVOS, FORMS, FORM_CHANGES = 60, 76, 140, 160, 164, 168
LEVEL_UP_LEARNSET = 148
MYTHICAL, FORCE_REQUIRED = 1 << 2, 1 << 19
MEGA, REGIONAL = 1 << 6, 0x7800
ENCOUNTER_AREAS = (("land", 12), ("surf", 5), ("rock/tree", 5), ("rod", 10), ("dexnav", 3), ("headbutt", 0))
# Linked scripts with ordinary entry points; the literal operands for the
# prize counters are chosen in their preceding selection branches.
SPECIAL_SOURCES = {
    "Mamá y su TV tras la Liga, selección de errante": ["LATIOS", "LATIAS"],
    "BurnedTower_B1F, liberación de errantes": ["RAIKOU", "ENTEI"],
    "Route119, seis casillas de pesca de Feebas": ["FEEBAS"],
    "GoldenrodCity_BillsHouse, regalo de Bill": ["EEVEE"],
    "CianwoodHouse3, préstamo de Shuckie": ["SHUCKLE"],
    "Gate_GoldenrodCity_Route35, préstamo de Kenya": ["SPEAROW"],
    "Route34_DayCare, Odd Egg": ["PICHU", "CLEFFA", "IGGLYBUFF", "TYROGUE", "SMOOCHUM", "ELEKID", "MAGBY"],
    "src/special_pokemon.c, regalos y capturas temáticas": [
        "PIKACHU_CLASSIC_CAP", "PIKACHU_SURFBOARD", "PIKACHU_BALLOONS", "SQUIRTLE_SQUAD",
        "SQUIRTLE_FIREFIGHTER", "EEVEE_FLOWER_CROWN", "TOTODILE_PIRATE",
    ],
}
EVENT_TICKETS = {
    "MEW": "ITEM_OLD_SEA_MAP", "DEOXYS_NORMAL": "ITEM_AURORA_TICKET",
    "DEOXYS": "ITEM_AURORA_TICKET",
}
MAP_EXCLUSIONS = re.compile(r"Prototype|Unused|BattlePyramidSquare|^BattlePikeRoom")
SCRIPT_GRANTS = re.compile(r"^\s*(givemon|giveegg|setwildbattle|seteventmon)\s+(SPECIES_\w+)")
CHOICE_GIFTS = {"GoldenrodCity_GameCorner", "CeladonCity_GameCorner_PrizeRoom_Frlg", "SaffronCity_Dojo_Frlg"}


def explicit_numbers(path, prefix):
    values = {}
    for name, value in re.findall(rf"^\s*({prefix}\w+)\s*=\s*(\w+),", Path(path).read_text(), re.M):
        if value.isdecimal():
            values[name] = int(value)
        elif value in values:
            values[name] = values[value]
    return values


def enum_order(path, enum, prefix):
    body = Path(path).read_text().split(f"enum {enum} {{", 1)[1].split("};", 1)[0]
    return re.findall(rf"^\s*({prefix}\w+)\s*,?", body, re.M)


class Cartridge:
    def __init__(self, rom_path, elf_path):
        self.rom = rom_path.read_bytes()
        self.symbols = {}
        for line in subprocess.check_output([arm_tool("nm"), "-S", str(elf_path)], text=True).splitlines():
            fields = line.split()
            if len(fields) == 4:
                address, size, _, name = fields
                self.symbols[name] = (int(address, 16) - ROM_BASE, int(size, 16))
            elif len(fields) == 3:
                address, _, name = fields
                self.symbols[name] = (int(address, 16) - ROM_BASE, 0)
        # Compare the linked species table to the cartridge before using symbol offsets.
        address, size = self.symbols["gSpeciesInfo"]
        dumped = subprocess.check_output([arm_tool("objdump"), "-s", "--start-address",
                                         hex(address + ROM_BASE), "--stop-address",
                                         hex(address + ROM_BASE + 16), str(elf_path)], text=True)
        for line in dumped.splitlines():
            if line.lstrip().startswith(f"{address + ROM_BASE:x} "):
                assert self.rom[address:address + 16] == bytes.fromhex("".join(line.split()[1:5]))
                break
        else:
            raise ValueError("could not compare ELF and ROM")
        assert size % SPECIES_SIZE == 0

    def records(self, name, stride):
        base, length = self.symbols[name]
        assert length and length % stride == 0 and base >= 0 and base + length <= len(self.rom), name
        return range(base, base + length, stride)

    def half(self, at):
        return unpack_from("<H", self.rom, at)[0]

    def word(self, at):
        return unpack_from("<I", self.rom, at)[0]

    def pointer(self, at):
        value = self.word(at)
        if value == 0:
            return None
        assert ROM_BASE <= value < ROM_BASE + len(self.rom), hex(value)
        return value - ROM_BASE

    def sequence(self, start, stride, stop=0xFFFF):
        if start is not None:
            for at in range(start, min(len(self.rom), start + stride * 1024), stride):
                if self.half(at) == stop:
                    return
                yield at
            raise ValueError(f"unterminated array at {start:#x}")

    def text(self, start, maxlen):
        if start is None:
            return ""
        chars = self.rom[start:start+maxlen].split(b"\xff", 1)[0]
        return "".join(
            chr(65+c-187) if 187 <= c <= 212 else
            chr(97+c-213) if 213 <= c <= 238 else
            chr(48+c-161) if 161 <= c <= 170 else
            {0:" ", 27:"é", 171:"!", 172:"?", 173:".", 174:"-", 176:"…",
             180:"'", 181:"♂", 182:"♀", 184:",", 186:"/", 250:" ", 251:" ", 254:" "}.get(c, " ")
            for c in chars).strip()


def encounter_sites(cart, maps, playable):
    seen = set()
    encounters = defaultdict(set)
    for header in cart.records("gWildMonHeaders", 100):
        group, number = cart.rom[header:header+2]
        if (group, number) in seen or (group, number) == (255, 255):
            continue
        seen.add((group, number))
        map_name = maps[group, number]
        if map_name not in playable:
            continue
        for time in range(4):
            table = header + 4 + 24*time
            for i, (method, count) in enumerate(ENCOUNTER_AREAS):
                info = cart.pointer(table + 4*i)
                if info is None or (i != 4 and cart.rom[info] == 0):
                    continue
                members = cart.pointer(info + 4)
                for slot in range(count):
                    species = cart.half(members + slot*4 + 2)
                    label = (("old rod" if slot < 2 else "good rod" if slot < 5 else "super rod")
                             if method == "rod" else ("dexnav water" if cart.rom[info] else "dexnav land")
                             if method == "dexnav" else method)
                    if species:
                        encounters[species].add((group, map_name, label))
    sinnoh_sites(cart, maps, playable, encounters)
    return encounters


def sinnoh_sites(cart, maps, playable, encounters):
    """Include the daily and time-based tables actually linked into the ROM."""
    land = {(g, place) for sites in encounters.values() for g, place, kind in sites if kind == "land"}

    def add(group, place, species, method):
        assert place in playable and (group, place) in land, (place, method)
        encounters[species].add((group, place, method))

    for name, place in (("sMarshMons", "GreatMarsh"), ("sTrophyGardenMons", "TrophyGarden")):
        group, = (g for (g, n), m in maps.items() if m == place)
        for at in cart.records(name, 2):
            add(group, place, cart.half(at), "daily")

    # ARM pads the two time pairs and map ID to a twelve-byte record.
    for name, stride, kinds in (("sSinnohLandTimes", 12, ("day", "day", "night", "night")),
                                ("sSinnohSwarms", 4, ("swarm",))):
        for at in cart.records(name, stride):
            number, group = cart.rom[at:at+2]
            place = maps[group, number]
            for i, method in enumerate(kinds, 1):
                species = cart.half(at + 2*i)
                add(group, place, species, method)
                if place == "Route217" and method != "swarm":
                    add(group, "AcuityLakefront", species, method)


def script_grants(cart, playable, species_ids, items):
    grants = defaultdict(set)
    active_trades = set()
    for path in sorted(Path("data/maps").glob("*/scripts.inc")):
        if path.parent.name not in playable:
            continue
        label = ""
        for line in path.read_text().splitlines():
            if re.match(r"^\w+::?\s*$", line):
                label = line.split(":")[0]
            if label not in cart.symbols:
                continue
            if line.strip() == "special SinnohHoneyTreeMon":
                honey, = (name for name in cart.symbols if name.split(".")[0] == "sHoneyMons")
                for at in cart.records(honey, 2):
                    grants[cart.half(at)].add(f"{path.parent.name} [honey tree]")
            found = SCRIPT_GRANTS.match(line)
            if found:
                command, species = found.groups()
                sp = species.removeprefix("SPECIES_")
                ticket = EVENT_TICKETS.get(sp)
                if ticket and not items[ticket]:
                    continue
                # Ghost of Marowak cannot be caught in Pokémon Tower.
                if sp == "MAROWAK" and path.parent.name == "PokemonTower_6F_Frlg":
                    continue
                grants[species_ids[species]].add(f"{path.parent.name} [{command}]")
            elif found := re.match(r"^\s*(?:setvar\s+\w+,\s*|ingame_trade\s+)(INGAME_TRADE_\w+)", line):
                active_trades.add(found[1])
            elif path.parent.name in CHOICE_GIFTS:
                if found := re.match(r"^\s*setvar\s+VAR_TEMP_1,\s*(SPECIES_\w+)", line):
                    grants[species_ids[found[1]]].add(f"{path.parent.name} [premio a elegir]")
    for site, names in SPECIAL_SOURCES.items():
        for name in names:
            grants[species_ids["SPECIES_" + name]].add(site)
    # Each regional starter is an exclusive choice. Count the free choices
    # as a reference only; the fixed point must obtain them from other routes.
    assert cart.half(cart.symbols["gWildFeebas"][0]+2) == species_ids["SPECIES_FEEBAS"]
    for row in cart.records("sPokeOutbreakSpeciesList", 12):
        grants[cart.half(row)].add(f"TV, brote de Hoenn en mapa 0/{cart.rom[row + 11]}")
    return grants, active_trades


def linked_evolutions(cart, species):
    descriptors = {}
    conditions = enum_order("include/constants/pokemon.h", "EvolutionConditions", "IF_") + ["CONDITIONS_END"]
    methods = enum_order("include/constants/pokemon.h", "EvolutionMethods", "EVO_")
    for sp, offset in species.items():
        for row in cart.sequence(cart.pointer(offset + EVOS), 12):
            method, param, target = unpack_from("<3H", cart.rom, row)
            params = [unpack_from("<4H", cart.rom, p) for p in
                      cart.sequence(cart.pointer(row + 8), 8, len(conditions) - 1)]
            descriptors.setdefault(sp, []).append((methods[method], param, target,
                                                    [(conditions[n], a, b, c) for n, a, b, c in params]))
    return descriptors


def linked_trades(cart, active_trades):
    with Path("include/constants/trade.h").open() as stream:
        ids = re.findall(r"^\s*(INGAME_TRADE_\w+),", stream.read(), re.M)
    trades = []
    for name, row in zip(ids, cart.records("sIngameTrades", 60), strict=True):
        if name in active_trades:
            trades.append((name, cart.half(row + 56), cart.half(row + 14), cart.half(row + 40)))
    assert any(gift == 122 for _, _, gift, _ in trades), "trade layout or source drifted"
    return trades


def solve(cart, enabled, encounters, grants, trades, evolutions, sources, item_names, flags):
    available = defaultdict(set)
    obstacles = defaultdict(set)
    held = defaultdict(set)
    for sp, sites in encounters.items():
        if sp not in enabled or cart.rom[enabled[sp]+8] == 0:
            continue
        available[sp].add("encounter")
        for field in (14, 16):
            item = cart.half(enabled[sp] + field)
            if item:
                held[item].add(sp)
    for sp, paths in grants.items():
        if sp in enabled:
            available[sp].update(paths)

    def item_available(item):
        return bool(sources[item_names.get(item)] or held[item])

    everstone = next(item for item, name in item_names.items() if name == "ITEM_EVERSTONE")
    item_table = cart.records("gItemsInfo", 48)
    item_evo = cart.symbols["ItemUseOutOfBattle_EvolutionStone"][0] + ROM_BASE
    pre = {}
    for sp, routes in sorted(evolutions.items()):
        for _, _, target, _ in routes:
            if target in enabled:
                pre.setdefault(target, sp)

    def egg_species(sp):
        seen = {sp}
        for _ in range(5):
            next_sp = pre.get(sp)
            if next_sp is None:
                return sp
            if next_sp in seen:
                obstacles[sp].add("ciclo de preevoluciones")
                return None
            seen.add(next_sp)
            sp = next_sp
        return sp

    # Optional sources did not replace the ordinary Dex routes.
    estate = set(available)
    never_or_external = {"EVO_NONE", "EVO_TRADE"}
    place_regions = {1, 2, 3}
    for _ in range(len(enabled)):
        for name, request, gift, item in trades:
            if request in available and gift in enabled:
                available[gift].add(f"NPC {name} <- {request}")
                if item:
                    held[item].add(gift)
        if 132 in available:  # Ditto; the other egg groups are read from the compiled record.
            for sp in list(available):
                at = enabled[sp]
                groups = set(cart.rom[at+22:at+24])
                # DetermineEggSpeciesAndParentSlots substitutes Phione for Manaphy.
                if sp == 490 and 489 in enabled and not groups.intersection({13, 15}):
                    available[489].add("breeding <- 490 + Ditto")
                elif not groups.intersection({13, 15}) and not flags[sp] & 7:
                    egg = egg_species(sp)
                    if egg in enabled:
                        if flags[egg] & REGIONAL and not item_available(everstone):
                            continue
                        if egg != sp:
                            available[egg].add(f"breeding <- {sp}")
        for sp, routes in evolutions.items():
            for method, param, target, conditions in routes:
                if target not in enabled:
                    continue
                blockers = []
                if sp not in available:
                    blockers.append(f"predecessor {sp} unreachable")
                if method in never_or_external:
                    blockers.append(method)
                elif method == "EVO_ITEM":
                    if not item_available(param):
                        blockers.append(f"{item_names.get(param, param)} no item source")
                    if param >= len(item_table) or cart.word(item_table[param] + 8) & ~1 != item_evo:
                        blockers.append(f"{item_names.get(param, param)} has no Bag evolution handler")
                elif method == "EVO_BATTLE_END" and any(c[0] == "IF_CRITICAL_HITS_GE" for c in conditions):
                    # The battle engine counts critical hits per active party slot.
                    pass
                elif method not in {"EVO_LEVEL", "EVO_ITEM", "EVO_SPLIT_FROM_EVO"}:
                    blockers.append(f"review method {method}")
                for condition, a, _, _ in conditions:
                    if condition == "IF_REGION" and a not in place_regions:
                        blockers.append(f"region {a} not enabled")
                    elif condition in {"IF_HOLD_ITEM", "IF_BAG_ITEM_COUNT"} and not item_available(a):
                        blockers.append(f"{item_names.get(a, a)} no item source")
                    elif condition == "IF_SPECIES_IN_PARTY" and a not in available:
                        blockers.append(f"party requirement {a} unreachable")
                    elif condition == "IF_TRADE_PARTNER_SPECIES":
                        blockers.append("requires external trade partner")
                    elif condition == "IF_KNOWS_MOVE":
                        learned = cart.sequence(cart.pointer(enabled[sp] + LEVEL_UP_LEARNSET), 4)
                        if not any(cart.half(at) == a and cart.half(at + 2) < 100 for at in learned):
                            blockers.append(f"review condition {condition}({a})")
                    elif condition in {"IF_IN_MAP", "IF_IN_MAPSEC", "IF_WEATHER", "IF_KNOWS_MOVE_TYPE"}:
                        blockers.append(f"review condition {condition}({a})")
                reason = " / ".join(blockers)
                if blockers:
                    obstacles[target].add(f"{sp} {method}: {reason}")
                else:
                    item = f" {item_names.get(param,param)}" if method == "EVO_ITEM" else ""
                    detail = " ".join(f"{key}({a})" for key, a, _, _ in conditions)
                    available[target].add(f"evolution <- {sp} {method}{item} {detail}".strip())
        if estate == available.keys():
            break
        estate = set(available)
    else:
        raise ValueError("acquisition closure did not converge")
    return available, obstacles, held


def form_catalog(cart, enabled, available, flags, sources, held, item_names):
    path = Path("include/constants/form_change_types.h")
    methods = re.findall(r"^\s*(FORM_CHANGE_\w+),", path.read_text(), re.M)
    assert methods[0] == "FORM_CHANGE_TERMINATOR"
    origins = defaultdict(set)
    mega = set()
    stones = set(re.findall(r"\bITEM_\w+ITE(?:_[XY])?\b",
                            Path("src/battle_net.c").read_text()))
    for sp, offset in enabled.items():
        for at in cart.sequence(cart.pointer(offset + FORM_CHANGES), 12, 0):
            method, to, p1, p2, p3, p4 = unpack_from("<6H", cart.rom, at)
            if sp not in available or to not in enabled or to == sp:
                continue
            trigger = methods[method]
            origins[to].add(f"{sp} {trigger}({p1},{p2},{p3},{p4})")
            if flags[to] & MEGA:
                stone = item_names.get(p1)
                if trigger == "FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM" and (
                    stone in stones or sources[stone] or held[p1]):
                    mega.add(to)
                elif trigger == "FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE":
                    # The enabled move-based case is Rayquaza with accessible Dragon Ascent.
                    if sp == 384 and p1 == 620:
                        mega.add(to)
    return origins, mega


def component_cycles(edges):
    def reachable(start):
        seen, pending = {start}, [start]
        while pending:
            for other in edges[pending.pop()] - seen:
                seen.add(other)
                pending.append(other)
        return seen
    remaining = set(edges)
    while remaining:
        start = min(remaining)
        part = {node for node in reachable(start) if start in reachable(node)}
        if len(part) > 1:
            yield sorted(part)
        remaining -= part


def write_census(args, cart, offsets, nat, flags, enabled, required, names,
                 hoenn, encounters, evolutions, available, obstacles,
                 origins, mega, trades, sources, held, item_names):
    def named(s):
        return names.get(s, str(s))

    owned_nat = {nat[sp] for sp in available}
    hoenn_direct = {
        nat[sp] for sp in available if nat[sp] in hoenn and any(
            group < 34 and group not in (25, 26, 27) and
            not re.search(r"ArtisanCave|AlteringCave|MarineCave|TerraCave|SouthernIsland|FarawayIsland|BirthIsland|NavelRock", place) and
            not method.startswith("dexnav") for group, place, method in encounters.get(sp, ()))
    }
    late = {nat[sp] for sp in enabled}
    missing = defaultdict(set)
    for sp in enabled:
        if nat[sp] not in owned_nat:
            missing[nat[sp]].add(sp)
    edges = defaultdict(set)
    for sp, rules in evolutions.items():
        for method, _, to, conditions in rules:
            if to not in enabled or method == "EVO_NONE" or to in available:
                continue
            edges[to].update(d for d in [sp] + [a for k, a, _, _ in conditions
                                                if k == "IF_SPECIES_IN_PARTY"] if d not in available)
    for _, donor, target, _ in trades:
        if target not in available and donor not in available:
            edges[target].add(donor)
    cycles = [[named(sp) for sp in cycle] for cycle in component_cycles(edges)]
    dexnav_only = defaultdict(set)
    for sp, sites in encounters.items():
        ordinary = {place for _, place, method in sites if not method.startswith("dexnav")}
        for _, place, method in sites:
            if method.startswith("dexnav") and place not in ordinary:
                dexnav_only[sp].add(place)
    with (args.out/"habitats-dexnav.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t")
        writer.writerow(["id", "especie", "mapa_con_dexnav_pero_sin_encuentro_normal"])
        for sp, sites in sorted(dexnav_only.items()):
            writer.writerows((sp, named(sp), site) for site in sorted(sites))
    with (args.out/"plantel.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t")
        writer.writerow(["id", "especie", "dex_nacional", "registro_enlazado", "habilitada", "tipo",
                         "entrada_nacional_requerida", "entrada_hoenn", "obtencion", "origenes",
                         "encuentros", "evoluciones", "bloqueos", "cambios_de_forma", "descripcion"])
        for sp, offset in offsets.items():
            no = nat[sp]
            defined = any(cart.rom[offset:offset + SPECIES_SIZE])
            if flags[sp] & MEGA:
                kind = "mega"
            elif flags[sp] & REGIONAL:
                kind = "regional"
            elif sp in enabled and sp != no:
                kind = "forma"
            else:
                kind = "base" if no else "-"
            result = ("via_estatica" if sp in available else "mega_temporal" if sp in mega
                      else "cambio_por_revisar" if sp in origins else "sin_via_acreditada"
                      if sp in enabled else "-")
            routes = []
            for method, param, target, params in evolutions.get(sp, []):
                p = item_names.get(param, param) if method == "EVO_ITEM" else param
                conds = ", ".join(f"{key}({a},{b},{c})" for key, a, b, c in params)
                routes.append(f"{method}({p}) -> {named(target)} {conds}".strip())
            writer.writerow([sp, named(sp), no, int(defined), int(sp in enabled), kind, int(no in required),
                             int(no in hoenn), result, "; ".join(sorted(available.get(sp, ()))),
                             "; ".join(f"{place} [{method}]" for _, place, method in sorted(encounters.get(sp, ()))),
                             "; ".join(routes), "; ".join(sorted(obstacles.get(sp, ()))) if sp not in available else "",
                             "; ".join(sorted(origins.get(sp, ()))),
                             cart.text(cart.pointer(offset + DESC), 320) if sp in enabled else ""])
    with (args.out/"carencias.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t")
        writer.writerow(["dex_nacional", "especie", "requerida", "hoenn", "detalle"])
        for dex, ids in sorted(missing.items()):
            reasons = {reason for sp in ids for reason in obstacles[sp]}
            writer.writerow([dex, "/".join(named(s) for s in sorted(ids)), int(dex in required), int(dex in hoenn),
                             "; ".join(sorted(reasons)) or "Sin fuente directa o cadena de adquisición localizada"])
    with (args.out/"objetos.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t")
        writer.writerow(["item", "fuentes", "portadores"])
        evo_items = {p for rows in evolutions.values() for method, p, _, _ in rows if method == "EVO_ITEM"}
        evo_items |= {a for rows in evolutions.values() for _, _, _, conds in rows
                      for key, a, _, _ in conds if key in {"IF_HOLD_ITEM", "IF_BAG_ITEM_COUNT"}}
        for item in sorted(evo_items):
            name = item_names.get(item, str(item))
            writer.writerow([name, "; ".join(sorted({f"{kind} {site}" for kind, _, site in sources[name]})),
                             "; ".join(named(s) for s in sorted(held[item]))])
    summary = {
        "slots": len(offsets), "inhabited_data": sum(any(cart.rom[o:o+SPECIES_SIZE]) for o in offsets.values()),
        "enabled": len(enabled), "dex_numbers": len(late), "required": len(required),
        "owned_ids": len(available), "owned_dex_numbers": len(owned_nat),
        "required_reachable": len(required & owned_nat), "optional": sorted(late - required),
        "hoenn_denominator": len(hoenn), "hoenn_threshold": (len(hoenn)+1)//2, "hoenn_direct": len(hoenn_direct),
        "hoenn_ordinary_direct_ids": sorted(hoenn_direct),
        "hoenn_missing": sorted(hoenn - owned_nat), "mega_enabled": sum(bool(flags[sp] & MEGA) for sp in enabled),
        "mega_routes": sorted(named(sp) for sp in mega),
        "mega_unverified": sorted(named(sp) for sp in enabled if flags[sp] & MEGA and sp not in mega),
        "dexnav_only_sites": sum(map(len, dexnav_only.values())),
        "wild_species_ids": len(encounters),
        "form_routes_for_review": sorted(named(sp) for sp in origins if sp not in available and sp not in mega),
        "regional_enabled": sum(bool(flags[sp] & REGIONAL) for sp in enabled),
        "regional_reachable": sorted(named(sp) for sp in available if flags[sp] & REGIONAL),
        "empty_description": sorted(named(sp) for sp, offset in enabled.items()
                                    if not cart.text(cart.pointer(offset+DESC), 320)),
        "npc_trades": {name: [named(request), named(gift)] for name, request, gift, _ in trades},
        "cyclic_missing_dependencies": cycles,
    }
    (args.out/"resumen.json").write_text(json.dumps(summary, indent=2, ensure_ascii=False)+"\n")
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=Path("adventuramundi.gba"))
    parser.add_argument("--elf", type=Path, default=Path("adventuramundi.elf"))
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--require-complete", action="store_true", help="require the approved 9.2 collection")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    cart = Cartridge(args.rom, args.elf)
    species_ids = explicit_numbers("include/constants/species.h", "SPECIES_")
    names = {}
    for name, sp in species_ids.items():
        names.setdefault(sp, name.removeprefix("SPECIES_"))
    offsets = dict(enumerate(cart.records("gSpeciesInfo", SPECIES_SIZE)))
    nat = {sp: cart.half(at + NAT) for sp, at in offsets.items()}
    flags = {sp: cart.word(at + FLAGS) for sp, at in offsets.items()}
    enabled = {sp: at for sp, at in offsets.items() if sp and nat[sp] and cart.rom[at]}
    # Known representative ABI values deliberately fail if a new build shifts the layout.
    assert nat[1] == 1 and nat[species_ids["SPECIES_LATIOS"]] == 381
    assert flags[species_ids["SPECIES_MEW"]] & MYTHICAL
    # HasAllMons also skips the three non-mythical optional Sinnoh legends.
    required = {nat[sp] for sp in enabled if not flags[sp] & MYTHICAL or flags[sp] & FORCE_REQUIRED}
    required.difference_update({485, 486, 488})
    hoenn = {cart.word(at) for at in cart.records("sHoennToNationalOrder", 4)}
    assert len(hoenn) == len(cart.records("sHoennToNationalOrder", 4)) and 0 not in hoenn
    group_data = json.loads(Path("data/maps/map_groups.json").read_text())
    maps = {(group, index): name for group, key in enumerate(group_data["group_order"])
            for index, name in enumerate(group_data[key])}
    playable = {name for name in maps.values() if not MAP_EXCLUSIONS.search(name)}
    encounters = encounter_sites(cart, maps, playable)
    item_ids = explicit_numbers("include/constants/items.h", "ITEM_")
    item_names = {}
    for name, number in item_ids.items():
        item_names.setdefault(number, name)
    _, _, _, regions = world()
    sources = item_sources(set(item_ids), set(), regions)  # Wild held sources are read from the ROM below.
    sources = defaultdict(list, {key: [row for row in rows
                                      if "data/scripts/gift_" not in row[2] and
                                      not MAP_EXCLUSIONS.search(row[2])]
                                 for key, rows in sources.items()})
    grants, active_trades = script_grants(cart, playable, species_ids, sources)
    evolutions = linked_evolutions(cart, enabled)
    trades = linked_trades(cart, active_trades)
    available, obstacles, held = solve(cart, enabled, encounters, grants, trades, evolutions,
                                       sources, item_names, flags)
    origins, mega = form_catalog(cart, enabled, available, flags, sources, held, item_names)
    result = write_census(args, cart, offsets, nat, flags, enabled, required, names, hoenn,
                           encounters, evolutions, available, obstacles, origins,
                           mega, trades, sources, held, item_names)
    owned_nat = {nat[sp] for sp in available}
    print(f"ROM SHA-256 {hashlib.sha256(cart.rom).hexdigest()}")
    print(f"{len(offsets)} slots, {len(enabled)} enabled with Dex, {len(set(nat[s] for s in enabled))} Dex numbers,"
          f" {len(required)} required, Hoenn denominator {len(hoenn)} / threshold {(len(hoenn)+1)//2}")
    print(f"{len(encounters)} wild species, {len(grants)} script targets,"
          f" {len(active_trades)} NPC trade references, {sum(map(len,evolutions.values()))} evolution routes")
    print("description control:", cart.text(cart.pointer(offsets[1] + DESC), 180))
    print(f"closure: {len(available)} IDs, {len(owned_nat)} Dex numbers, "
          f"{len(required & owned_nat)}/{len(required)} required. Missing Hoenn IDs: {sorted(hoenn - owned_nat)}")
    for missing in sorted(set(nat[s] for s in enabled) - owned_nat):
        sp = next(s for s in enabled if nat[s] == missing)
        print(missing, names.get(sp), sorted(obstacles[sp]))
    for key in ("inhabited_data", "mega_enabled", "regional_enabled", "hoenn_direct", "optional",
                "empty_description", "cyclic_missing_dependencies", "dexnav_only_sites"):
        print(f"{key}: {result[key]}")
    hoenn_direct = set(result["hoenn_ordinary_direct_ids"])
    for cocoon, adult in ((266, 267), (268, 269)):
        assert cocoon in hoenn_direct and adult in hoenn - hoenn_direct
        assert ("EVO_LEVEL", 10, adult, []) in evolutions[cocoon]
    assert len(hoenn_direct) + 2 >= (len(hoenn) + 1) // 2
    assert len(set(encounters) - enabled.keys()) == 0
    for arceus in [493, *range(1073, 1090)]:
        assert not nat[arceus] and arceus not in enabled
    if args.require_complete:
        # Count actual routes, not just the final total. A misplaced starter or
        # an accidental wild Phione could otherwise mask a broken script.
        for sp, place in ((387, "LakeVerity"), (390, "LakeValor"), (393, "LakeAcuity")):
            assert any(m == place and method == "land" for _, m, method in encounters[sp]), (sp, place)
        static = {485: "StarkMountain_Room3", 486: "SnowpointTemple_B5F", 488: "FullmoonIsland_Forest",
                  490: "Route223", 491: "NewmoonIsland_Forest", 492: "Route224"}
        for sp, place in static.items():
            assert grants[sp] == {place + " [setwildbattle]"} and not encounters[sp], (sp, grants[sp])
        assert available[489] == {"breeding <- 490 + Ditto"} and not encounters[489]
        assert len(required) == 475 and len(owned_nat) == len({nat[sp] for sp in enabled}) == 486
        assert set(result["optional"]) == {151, 251, 385, 386, 485, 486, 488, 489, 490, 491, 492}
        assert not result["cyclic_missing_dependencies"] and not result["hoenn_missing"]
        assert len(hoenn) == 211


if __name__ == "__main__":
    main()
