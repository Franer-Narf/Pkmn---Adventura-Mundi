#!/usr/bin/env python3
"""Da un nombre y un número propios a cada marca, variable y árbol de bayas de Sinnoh.

  ids.py --base RUTA          reparte los números que falten y escribe ids.json y las cabeceras
  ids.py --base RUTA --check  falla si ids.json o las cabeceras no están al día

En la base, Sinnoh usa los identificadores de Hoenn. Aquí cada uno recibe otro que no existía. Un
número repartido no cambia nunca, porque las partidas guardadas lo usan: lo nuevo va al final. Los
entrenadores tienen aquí su nombre, y su número cuando import_zone.py trae la zona donde salen.

Los árboles y rocas que se quitan se reconocen por su mapa y su casilla. Con esos números,
tools/mapjson/GenObstacleTable.py escribe la tabla del juego.
"""
import argparse
import re
import sys

from base import CODE_TOKENS, GAME, IDS, KEY_ITEMS, Base, dump_json, is_shared, load_json

HEADER = GAME / "include/constants/sinnoh_ids.h"
BERRIES = GAME / "src/data/sinnoh_berries.h"
FIRST_FLAG = 32        # Las 32 primeras marcas de la región son las diarias
LAST_FLAG = 0x4F6      # A partir de 0x4F7 están el título y las medallas
MAX_VARS = 64
MAX_TREES = 110
MAX_OBSTACLES = 320
OBSTACLE_SCRIPTS = {"EventScript_CutTree", "EventScript_RockSmash"}
FIXED = {"FLAG_SYS_GAME_CLEAR": "FLAG_SINNOH_CHAMPION",
         **{f"FLAG_BADGE0{i}_GET": f"FLAG_SINNOH_BADGE_{i}" for i in range(1, 9)}}


def constant(map_id):
    return map_id.removeprefix("MAP_")


def flag_name(old, owners, count):
    """Las marcas de objeto llevan nombres de sitios de Hoenn, así que se nombran por su mapa."""
    kind = re.match(r"FLAG_(HIDDEN_ITEM|ITEM)_", old)
    if kind and len(owners) == 1:
        key = (kind[1], owners[0])
        count[key] = count.get(key, 0) + 1
        return f"FLAG_SINNOH_{kind[1]}_{owners[0]}_{count[key]}"
    return "FLAG_SINNOH_" + re.sub(r"^FLAG_(?:DAILY_SN_|SN_)?", lambda m: "DAILY_" if "DAILY" in m[0] else "", old)


def key_flag(item):
    return "FLAG_KEY_" + item.removeprefix("ITEM_")


def obstacle_key(name, event):
    return f"{name}:{event['x']},{event['y']}"


def starting_berries(base):
    """Baya que tiene cada árbol al empezar la partida, según el nombre del árbol en la base."""
    text = base.read("data/scripts/new_game.inc")
    return dict(re.findall(r"setberrytree (BERRY_TREE_\w+), (BERRY_ID_\w+), BERRY_STAGE_BERRIES", text))


def allocate(base, ids):
    owners, order = {}, []
    for name in base.maps:
        map_id = constant(base.map_json(name)["id"])
        for token in base.tokens(name):
            if token not in owners:
                order.append(token)
            owners.setdefault(token, []).append(map_id)

    order += [key_flag(item) for item in KEY_ITEMS] + CODE_TOKENS

    count = {}
    for entry in ids["flags"].values():
        found = re.match(r"FLAG_SINNOH_(HIDDEN_ITEM|ITEM)_(\w+)_(\d+)$", entry["name"])
        if found:
            key = (found[1], found[2])
            count[key] = max(count.get(key, 0), int(found[3]))

    def free(table, first):
        return max((e["id"] for e in table.values() if e["id"] is not None and e["id"] >= first), default=first - 1) + 1

    next_flag = free(ids["flags"], FIRST_FLAG)
    next_daily = max((e["id"] for e in ids["flags"].values() if e["id"] < FIRST_FLAG), default=-1) + 1
    next_var = free(ids["vars"], 0)
    for token in order:
        if is_shared(token) or token in FIXED:
            continue
        if token.startswith("FLAG_") and token not in ids["flags"]:
            if token.startswith("FLAG_DAILY_"):
                number, next_daily = next_daily, next_daily + 1
            else:
                number, next_flag = next_flag, next_flag + 1
            ids["flags"][token] = {"name": flag_name(token, owners.get(token, []), count), "id": number}
        elif token.startswith("VAR_") and token not in ids["vars"]:
            name = "VAR_SINNOH_" + re.sub(r"^VAR_(?:SINNOH_|SN_)?", "", token)
            ids["vars"][token] = {"name": name, "id": next_var}
            next_var += 1
        elif token.startswith("TRAINER_") and token not in ids["trainers"]:
            ids["trainers"][token] = {"name": "TRAINER_SINNOH_" + token.removeprefix("TRAINER_"), "id": None}
        elif token.startswith("BERRY_TREE_") and token not in ids["berry_trees"]:
            ids["berry_trees"][token] = {"name": "BERRY_TREE_SINNOH_" + token.removeprefix("BERRY_TREE_"),
                                         "id": len(ids["berry_trees"])}
    berries = starting_berries(base)
    for token, entry in ids["berry_trees"].items():
        entry["berry"] = berries.get(token, "BERRY_ID_NONE")
    obstacles = ids.setdefault("obstacles", {})
    for name in base.maps:
        for event in base.map_json(name).get("object_events") or []:
            if event.get("script") in OBSTACLE_SCRIPTS:
                obstacles.setdefault(obstacle_key(name, event), {"id": len(obstacles)})

    problems = []
    if next_daily > FIRST_FLAG:
        problems.append(f"{next_daily} marcas diarias y solo caben {FIRST_FLAG}")
    if next_flag > LAST_FLAG + 1:
        problems.append(f"las marcas llegan a {next_flag - 1:#x} y el límite es {LAST_FLAG:#x}")
    if next_var > MAX_VARS:
        problems.append(f"{next_var} variables y solo caben {MAX_VARS}")
    if len(ids["berry_trees"]) > MAX_TREES:
        problems.append(f"{len(ids['berry_trees'])} árboles y solo caben {MAX_TREES}")
    if len(obstacles) > MAX_OBSTACLES:
        problems.append(f"{len(obstacles)} obstáculos y solo caben {MAX_OBSTACLES}")
    for kind, table in ids.items():
        names = [e["name"] for e in table.values() if "name" in e]
        numbers = [e["id"] for e in table.values() if e["id"] is not None]
        for what, values in (("nombre", names), ("número", numbers)):
            for value in sorted({v for v in values if values.count(v) > 1}):
                problems.append(f"{kind}: el {what} {value} está repetido")
    if problems:
        raise SystemExit("\n".join(problems))
    return ids


def render(ids):
    lines = ["#ifndef GUARD_CONSTANTS_SINNOH_IDS_H", "#define GUARD_CONSTANTS_SINNOH_IDS_H", "",
             "//", "// NO EDITAR A MANO. Lo escribe tools/sinnoh/ids.py a partir de tools/sinnoh/ids.json", "//", "",
             "// Marcas diarias. ClearDailyFlags() las borra con las de las demás regiones.",
             "#define SINNOH_DAILY_FLAGS_START (FLAG_SINNOH_BASE)",
             f"#define SINNOH_DAILY_FLAGS_SIZE  {FIRST_FLAG // 8}", ""]

    def block(table, base):
        rows = sorted(table.values(), key=lambda e: e["id"])
        width = max(len(e["name"]) for e in rows) if rows else 0
        for e in rows:
            lines.append(f"#define {e['name']:<{width}} ({base} + {e['id']:#x})")

    block({k: v for k, v in ids["flags"].items() if v["id"] < FIRST_FLAG}, "FLAG_SINNOH_BASE")
    lines.append("")
    block({k: v for k, v in ids["flags"].items() if v["id"] >= FIRST_FLAG}, "FLAG_SINNOH_BASE")
    lines.append("")
    block(ids["vars"], "VAR_SINNOH_BASE")
    lines.append("")
    trainers = {k: v for k, v in ids["trainers"].items() if v["id"] is not None}
    block(trainers, "SINNOH_TRAINER_ID_OFFSET")
    lines += [f"#define SINNOH_TRAINERS_COUNT {len(trainers)}", ""]
    block(ids["berry_trees"], "SINNOH_BERRY_TREE_ID_OFFSET")
    lines += ["",
              "#endif // GUARD_CONSTANTS_SINNOH_IDS_H", ""]
    return "\n".join(lines)


def render_berries(ids):
    lines = ["//", "// NO EDITAR A MANO. Lo escribe tools/sinnoh/ids.py a partir de tools/sinnoh/ids.json", "//", "",
             "// Baya de cada árbol de Sinnoh al empezar la partida, o al llegar de una versión sin Sinnoh.",
             "static const u8 sSinnohStartingBerries[SINNOH_BERRY_TREES_COUNT] =", "{"]
    lines += [f"    [{e['name']} - SINNOH_BERRY_TREE_ID_OFFSET] = {e['berry']}," for e in ids["berry_trees"].values()]
    return "\n".join(lines + ["};", ""])


def load():
    if IDS.exists():
        return load_json(IDS)
    return {"flags": {}, "vars": {}, "trainers": {}, "berry_trees": {}, "obstacles": {}}


def save(ids):
    dump_json(IDS, ids)
    HEADER.write_text(render(ids), encoding="utf-8")
    BERRIES.write_text(render_berries(ids), encoding="utf-8")


def stale(ids):
    """Cabeceras que no corresponden a ids.json."""
    return [path.name for path, text in ((HEADER, render(ids)), (BERRIES, render_berries(ids)))
            if not path.exists() or path.read_text(encoding="utf-8") != text]


def new_name(ids, token):
    """Nombre propio de un identificador de la base, o None si no tiene."""
    if is_shared(token):
        return token
    if token in FIXED:
        return FIXED[token]
    for table in ids.values():
        if token in table:
            return table[token]["name"]
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--base", required=True)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    before = load()
    ids = allocate(Base(args.base), load())
    if args.check:
        if ids != before or stale(ids):
            sys.exit("FALLO: ids.json o las cabeceras no están al día")
        print("PASS")
        return
    save(ids)
    print({kind: len(table) for kind, table in ids.items()})


if __name__ == "__main__":
    main()
