#!/usr/bin/env python3
"""Trae a Adventura Mundi una zona de la base de Sinnoh.

  import_zone.py --base RUTA --zone ZONA            trae los mapas de una zona de zonas.json
  import_zone.py --base RUTA --zone ZONA --dry-run  solo dice qué falta para poder traerla
  import_zone.py --base RUTA --refresh              repite lo generado: gráficos, enlaces y listas

Qué hace con cada mapa:
  - Cambia sus marcas, variables, entrenadores y árboles por los propios de Sinnoh (ids.py).
  - Quita la historia del Equipo Galaxia (guion.py).
  - Copia el diseño, los tilesets, las puertas y los personajes que usa.
  - Enlaza las puertas y los bordes con los mapas que ya están. Lo que lleva a un mapa que aún no
    ha llegado queda apuntado en importado.json y se enlaza solo cuando se trae su zona. Mientras,
    esa puerta devuelve al mismo sitio y ese borde está cerrado.
  - Quita las puertas hacia los mapas que no entran.
  - Pone los textos preparados, en inglés y en español (textos.py).

Un mapa ya traído no se vuelve a escribir, porque después se edita a mano. Con --force sí.
"""
import argparse
import csv
import json
import re
import shutil
import subprocess
import sys

import guion
import ids as ids_tool
import paseantes
import recursos
import textos
from base import (BORDER_FIXES, CODE_PEOPLE, GAME, HEAL_FIXES, HERE, KEY_ITEMS, LEVEL_FIXES, ONE_COPY, OPEN_FIXES, PENDING_SPECIES,
                  SCRIPT_FIXES, STRING_OR_COMMENT, TOKEN, ZONES, Base, dump_json, is_excluded, load_json)

STATE = HERE / "importado.json"
CONST = re.compile(r"\b(?:FLAG|VAR|TRAINER|BERRY_TREE|ITEM|MUS|SE|OBJ_EVENT_GFX|MOVEMENT_TYPE|WEATHER|"
                   r"SPECIES|MOVE|HEAL_LOCATION|INGAME_TRADE|PARTNER|LOCALID|METATILE|SN)_\w+")


# Líneas de la base que no caben en la ventana.
TEXT_FIXES = {
    'Your Loto Ticket number is {STR_VAR_1}.': 'Your Loto Ticket is {STR_VAR_1}.',
    '{STR_VAR_2}! They said there’s a whole': '{STR_VAR_2}! There’s a whole',
}


def tidy(text):
    """Puntos suspensivos y anchos de un texto como los del resto del juego."""
    for old, new in TEXT_FIXES.items():
        text = text.replace(old, new)
    return re.sub(r"\.{3,}", lambda d: "…" * max(1, len(d[0]) // 3), text)


def tidy_scripts(text):
    return re.sub(r'^\s*\.string ".*$', lambda m: tidy(m[0]), text, flags=re.M)


def game_json(path):
    return load_json(GAME / path)


def write_game_json(path, data):
    (GAME / path).write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")


def rename(text, ids):
    def one(match):
        new = ids_tool.new_name(ids, match[0])
        if new is None:
            raise SystemExit(f"{match[0]} no está en ids.json. Hay que pasar ids.py antes")
        return new
    return TOKEN.sub(one, text)


def rename_scripts(text, ids):
    """Cambia los identificadores del código sin tocar los textos ni los comentarios."""
    out, last = [], 0
    for quoted in STRING_OR_COMMENT.finditer(text):
        out += [rename(text[last:quoted.start()], ids), quoted[0]]
        last = quoted.end()
    return "".join(out + [rename(text[last:], ids)])


def key_items(text, ids):
    """Los objetos clave que son una marca: dar, mirar y quitar pasan a las macros sn_*key."""
    def one(match):
        flag = ids_tool.new_name(ids, ids_tool.key_flag(match[3]))
        name = f", Sinnoh_Text_Key{KEY_ITEMS[match[3]]}" if match[2] in ("giveitem", "finditem") else ""
        order = {"giveitem": "sn_givekey", "finditem": "sn_givekey", "checkitem": "sn_checkkey", "removeitem": "sn_takekey"}
        return f"{match[1]}{order[match[2]]} {flag}{name}"
    return re.sub(rf"^(\s*)(\w+) ({'|'.join(KEY_ITEMS)})\b", one, text, flags=re.M)


def fix_blocks(path, layout):
    data, width = bytearray(path.read_bytes()), layout["width"]
    for x, y in OPEN_FIXES.get(layout["id"], []):
        data[2 * (y * width + x) + 1] &= 0xF3  # los dos bits de choque
    for x, y, level in LEVEL_FIXES.get(layout["id"], []):
        data[2 * (y * width + x) + 1] = data[2 * (y * width + x) + 1] & 0x0F | level << 4
    path.write_bytes(data)


def without_pending(text):
    """Comenta entera la escena de una especie que aún no está activa: hasta entonces no hace nada."""
    def one(match):
        task = next((task for name, task in PENDING_SPECIES.items() if re.search(rf"\b{name}\b", match[2])), None)
        if task is None:
            return match[0]
        return f"{match[1]}\t@ PENDIENTE {task}: activar la especie\n\tend\n" + re.sub(r"^\t", "\t@ ", match[2], flags=re.M)
    return re.sub(r"^(\w+::?\n)((?:\t.*\n)+)", one, text, flags=re.M)


def item_swaps():
    """Objetos de la base que aquí no existen y el que va en su lugar (objetos.tsv)."""
    with (GAME.parent / "docs/personal-edition/sinnoh/objetos.tsv").open(encoding="utf-8", newline="") as file:
        return {row["entrega"]: row["propuesta"] for row in csv.DictReader(file, delimiter="\t")
                if row["propuesta"].startswith("ITEM_")}


def rename_json(value, ids):
    if isinstance(value, dict):
        return {k: rename_json(v, ids) for k, v in value.items()}
    if isinstance(value, list):
        return [rename_json(v, ids) for v in value]
    return rename(value, ids) if isinstance(value, str) else value


def without_shared(text):
    """Quita lo que la base deja en un mapa cualquiera y aquí está en data/scripts/sinnoh.inc."""
    script = guion.Script(text)
    shared = guion.Script((GAME / "data/scripts/sinnoh.inc").read_text(encoding="utf-8")).blocks
    return script.text([label for label in script.order if label not in shared]) if shared.keys() & script.blocks.keys() else text


class Importer:
    def __init__(self, base, state):
        self.base, self.state, self.ids = base, state, ids_tool.load()
        self.zones = load_json(ZONES)
        self.known = None
        self.swaps = item_swaps()
        self.swap = re.compile(rf"\b(?:{'|'.join(self.swaps)})\b")

    # --- Puertas y bordes ---

    def kept_warps(self, name):
        """Números de las puertas que se conservan: todas menos las que van a mapas que no entran."""
        warps = self.base.map_json(name).get("warp_events") or []
        return [i for i, w in enumerate(warps)
                if w["dest_map"] == "MAP_DYNAMIC" or not is_excluded(self.base.map_by_id.get(w["dest_map"], ""))]

    def link(self, name, data):
        """Pone en un mapa ya escrito las puertas y los bordes según lo que haya llegado."""
        source = self.base.map_json(name)
        imported = {self.base.map_json(m)["id"] for m in self.state["maps"]}
        kept = self.kept_warps(name)
        pending = []
        for new, old in enumerate(kept):
            warp = source["warp_events"][old]
            target = warp["dest_map"]
            entry = data["warp_events"][new]
            if entry.get("dest_map") != source["id"] and entry.get("dest_map") not in (None, target):
                continue  # Cambiada a mano después de traerla
            if target == "MAP_DYNAMIC" or target in imported:
                entry["dest_map"] = target
                number = warp["dest_warp_id"]
                if target != "MAP_DYNAMIC" and number.isdigit():
                    number = str(self.kept_warps(self.base.map_by_id[target]).index(int(number)))
                entry["dest_warp_id"] = number
            else:
                entry["dest_map"], entry["dest_warp_id"] = source["id"], str(new)
                pending.append(f"puerta {new}: {target}")
        connections = []
        for edge in source.get("connections") or []:
            if edge["map"] in imported:
                connections.append(edge)
            elif not is_excluded(self.base.map_by_id.get(edge["map"], "")):
                pending.append(f"borde {edge['direction']}: {edge['map']}")
        data["connections"] = connections or 0
        if pending:
            self.state["pending"][name] = pending
        else:
            self.state["pending"].pop(name, None)
        return data

    # --- Mapas ---

    def write_map(self, name):
        source = self.base.map_json(name)
        kept = self.kept_warps(name)
        data = rename_json(json.loads(self.swap_items(json.dumps(source))), self.ids)
        data["warp_events"] = [dict(data["warp_events"][i], dest_map=None) for i in kept]
        data["region"] = "REGION_SINNOH"
        if "_Gym" in name:
            data["battle_scene"] = "MAP_BATTLE_SCENE_GYM"
        data["region_map_section"] = recursos.section(self.base, name, source)
        target = GAME / "data/maps" / name
        target.mkdir(parents=True, exist_ok=True)
        write_game_json(f"data/maps/{name}/map.json", self.link(name, data))
        text = key_items(rename_scripts(self.swap_items(without_shared(self.base.scripts(name))), self.ids), self.ids)
        text = without_pending(re.sub(rf"^\tgiveitem ({ONE_COPY.pattern})$", r"\tgivekeyitem \1", text, flags=re.M))
        for old, new in SCRIPT_FIXES.get(name, []):
            text = text.replace(old, new)
        (target / "scripts.inc").write_text(tidy_scripts(self.without_missing(name, text)), encoding="utf-8")

    def swap_items(self, text):
        return self.swap.sub(lambda m: self.swaps[m[0]], text)

    def without_missing(self, name, text):
        """Quita lo de la segunda planta de los Centros Pokémon y marca los «special» que faltan."""
        text = re.sub(r"^.*\bCableClub_On\w+\n", "", text, flags=re.M)
        have = set(re.findall(r"def_special (\w+)", (GAME / "data/specials.inc").read_text(encoding="utf-8")))
        lost = []
        # Aquí no hay acompañantes que sigan al jugador: en las escenas nuevas se usa otro sistema.
        text = re.sub(r"^\t((?:set|destroy)followernpc\b.*)$", r"\t@ PENDIENTE \1", text, flags=re.M)
        # El Lago Valor sin agua es una escena del Equipo Galaxia: no se trae.
        text = re.sub(r"^\t(setdynamicwarp MAP_LAKE_VALOR_DRAINED\b.*)$", r"\t@ PENDIENTE CL-7: \1", text, flags=re.M)
        # Aquí estas dos órdenes llevan la posición de la ventana, como al abrirla.
        text = re.sub(r"^\t(hide|update)coinsbox$", r"\t\1coinsbox 0, 5", text, flags=re.M)

        def one(match):
            if match[2] in have:
                return match[0]
            lost.append(match[2])
            return f"\t@ PENDIENTE {match[0].strip()}"

        text = re.sub(r"^\s*(special|specialvar \w+,) +(\w+).*$", one, text, flags=re.M)
        if lost:
            self.state["specials"][name] = sorted(set(lost))
        return text

    def write_layouts(self):
        layouts = game_json("data/layouts/layouts.json")
        have = {l["id"]: l for l in layouts["layouts"]}
        for name in self.state["maps"]:
            old = self.base.layouts[self.base.map_json(name)["layout"]]
            if old["id"] in have:
                continue
            for key in ("border_filepath", "blockdata_filepath"):
                (GAME / old[key]).parent.mkdir(parents=True, exist_ok=True)
                source = self.base.layouts[BORDER_FIXES.get(old["id"], old["id"])] if key == "border_filepath" else old
                shutil.copyfile(self.base.root / source[key], GAME / old[key])
            blocks = GAME / old["blockdata_filepath"]
            fix_blocks(blocks, old)
            new = {"id": old["id"], "name": old["name"], "width": old["width"], "height": old["height"],
                   "border_width": 0, "border_height": 0,
                   "primary_tileset": recursos.tileset_name(old["primary_tileset"]),
                   "secondary_tileset": recursos.tileset_name(old["secondary_tileset"]),
                   "border_filepath": old["border_filepath"], "blockdata_filepath": old["blockdata_filepath"],
                   "layout_version": "emerald"}
            layouts["layouts"].append(new)
            have[new["id"]] = new
        write_game_json("data/layouts/layouts.json", layouts)

    def write_groups(self):
        groups = game_json("data/maps/map_groups.json")
        for zone in self.zones.values():
            for group, maps in zone.items():
                for name in maps:
                    if name not in self.state["maps"]:
                        continue
                    if group not in groups["group_order"]:
                        groups["group_order"].append(group)
                        groups[group] = []
                    if name not in groups[group]:
                        groups[group].append(name)
        order = groups.pop("connections_include_order", None)
        if order is not None:
            groups["connections_include_order"] = order
        write_game_json("data/maps/map_groups.json", groups)

    def write_resources(self):
        maps = [self.base.map_json(m) for m in self.state["maps"]]
        layouts = [self.base.layouts[m["layout"]] for m in maps]
        used = dict.fromkeys(l["primary_tileset"] for l in layouts)
        used.update(dict.fromkeys(l["secondary_tileset"] for l in layouts))
        recursos.tilesets(self.base, list(used))
        people = []
        for name in self.state["maps"]:
            text = json.dumps(self.base.map_json(name))
            people += re.findall(r"OBJ_EVENT_GFX_SINNOH_\w+", text + self.base.scripts(name))
        people = [p for p in dict.fromkeys(people) if p not in CODE_PEOPLE] + CODE_PEOPLE
        recursos.sprites(self.base, people)
        self.state["pics"] = recursos.trainers(self.base, self.ids)
        recursos.block("data/event_scripts.s", "mapas",
                       [f'\t.include "data/maps/{m}/scripts.inc"' for m in self.state["maps"]], comment="@",
                       before='\t.include "data/maps/RegionHub_2F/scripts.inc"\n')

    def write_heal_locations(self):
        ours = game_json("src/data/heal_locations.json")
        have = {h["id"] for h in ours["heal_locations"]}
        imported = {self.base.map_json(m)["id"] for m in self.state["maps"]}
        for place in load_json(self.base.root / "src/data/heal_locations.json")["heal_locations"]:
            if "NURSE" not in place.get("respawn_npc", ""):
                continue  # La casa de Pueblo Hojaverde: aquí el jugador no vive en Sinnoh
            if place["map"] in imported and place.get("respawn_map", place["map"]) in imported and place["id"] not in have:
                if place["id"] in HEAL_FIXES:
                    place["x"], place["y"] = HEAL_FIXES[place["id"]]
                ours["heal_locations"].append(place)
        write_game_json("src/data/heal_locations.json", ours)

    def number_trainers(self, maps):
        """Da número a los entrenadores de los mapas nuevos, detrás de los que ya lo tienen."""
        table = self.ids["trainers"]
        following = max((t["id"] for t in table.values() if t["id"] is not None), default=-1) + 1
        for name in maps:
            for token in self.base.tokens(name):
                if token in table and table[token]["id"] is None:
                    table[token]["id"] = following
                    following += 1
        ids_tool.save(self.ids)

    # --- Qué falta ---

    def missing(self, maps):
        """Constantes que usan estos mapas y que nadie define en Adventura Mundi."""
        if self.known is None:
            self.known = set()
            for folder in ("include", "src/data", "asm/macros", "data/scripts"):
                for path in (GAME / folder).rglob("*"):
                    if path.suffix in (".h", ".inc", ".json", ".txt"):
                        self.known |= set(re.findall(r"\b[A-Za-z_]\w+", path.read_text(encoding="utf-8", errors="ignore")))
        out = {}
        for name in maps:
            data = self.base.map_json(name)
            local = {o.get("local_id") for o in data.get("object_events") or []}
            text = json.dumps(self.base.map_json(name))
            text += STRING_OR_COMMENT.sub("", self.base.scripts(name))
            for token in CONST.findall(text):
                if (TOKEN.match(token) or token in self.known or token in local or token in KEY_ITEMS or token in self.swaps
                        or token.startswith("OBJ_EVENT_GFX_SINNOH_")):
                    continue
                out.setdefault(token, set()).add(name)
        # Una etiqueta de un mapa que llega ahora o que ya está no es una constante que falte.
        labels = {l for m in {*maps, *self.state["maps"]} for l in re.findall(r"^(\w+)::?", self.base.scripts(m), re.M)}
        # Y una etiqueta de un mapa que no viene sí falta: hay que pasarla a data/scripts/sinnoh.inc.
        common = set(guion.Script((GAME / "data/scripts/sinnoh.inc").read_text(encoding="utf-8")).blocks)
        others = {l for m in self.base.maps for l in re.findall(r"^(\w+)::?", self.base.scripts(m), re.M)} - labels - common
        for name in maps:
            text = json.dumps(self.base.map_json(name)) + STRING_OR_COMMENT.sub("", self.base.scripts(name))
            for label in others & set(re.findall(r"\b[A-Za-z_]\w+", text)):
                out.setdefault(label, set()).add(name)
        places = labels | {h["id"] for h in load_json(self.base.root / "src/data/heal_locations.json")["heal_locations"]}
        return {k: sorted(v) for k, v in sorted(out.items()) if k not in places}

    def run(self, maps, force):
        new = [m for m in maps if m not in self.state["maps"]]
        recursos.sections(self.base)
        self.number_trainers(new)
        self.state["maps"] += new
        for name in maps if force else new:
            self.write_map(name)
        for name in self.state["maps"]:
            path = f"data/maps/{name}/map.json"
            write_game_json(path, self.link(name, game_json(path)))
        self.write_layouts()
        self.write_groups()
        self.write_resources()
        self.write_heal_locations()
        paseantes.limit(new)
        self.state["texts"] = textos.apply(self.state["maps"], tidy)
        subprocess.run([sys.executable, str(GAME / "tools/mapjson/GenObstacleTable.py")], check=True)
        dump_json(STATE, self.state)
        for name in maps:
            for label in self.base.review.get(name, []):
                print(f"REVISAR {name}: {label} nombra a alguien que ya no está")
        print(f"{len(new)} mapas nuevos, {len(self.state['maps'])} en total, "
              f"{sum(map(len, self.state['pending'].values()))} enlaces pendientes")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--base", required=True)
    parser.add_argument("--zone")
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--force", action="store_true")
    parser.add_argument("--refresh", action="store_true")
    args = parser.parse_args()
    state = load_json(STATE) if STATE.exists() else {"maps": [], "pending": {}, "specials": {}, "pics": [], "texts": {}}
    importer = Importer(Base(args.base, clean=True), state)
    if args.refresh:
        importer.run([], False)
        return
    if args.zone not in importer.zones:
        raise SystemExit(f"Zonas: {', '.join(importer.zones)}")
    maps = [m for group in importer.zones[args.zone].values() for m in group]
    wrong = [m for m in maps if m not in importer.base.maps]
    if wrong:
        raise SystemExit(f"No entran o no existen: {wrong}")
    missing = importer.missing(maps)
    if missing:
        print("\n".join(f"FALTA {k}: {', '.join(v)}" for k, v in missing.items()))
        if not args.dry_run:
            raise SystemExit("No se ha traído nada")
    elif args.dry_run:
        print("No falta nada")
    if not args.dry_run:
        importer.run(maps, args.force)


if __name__ == "__main__":
    main()
