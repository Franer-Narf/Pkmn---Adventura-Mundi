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

Un mapa ya traído no se vuelve a escribir, porque después se edita a mano. Con --force sí.
"""
import argparse
import json
import re
import shutil

import ids as ids_tool
import recursos
from base import GAME, HERE, STRING_OR_COMMENT, TOKEN, ZONES, Base, dump_json, is_excluded, load_json

STATE = HERE / "importado.json"
CONST = re.compile(r"\b(?:FLAG|VAR|TRAINER|BERRY_TREE|ITEM|MUS|SE|OBJ_EVENT_GFX|MOVEMENT_TYPE|WEATHER|"
                   r"SPECIES|MOVE|HEAL_LOCATION|INGAME_TRADE|PARTNER|LOCALID|METATILE|SN)_\w+")


# Líneas de la base que no caben en la ventana.
TEXT_FIXES = {
    '"Your Loto Ticket number is {STR_VAR_1}.': '"Your Loto Ticket is {STR_VAR_1}.',
    '"{STR_VAR_2}! They said there’s a whole': '"{STR_VAR_2}! There’s a whole',
}


def tidy(text):
    """Puntos suspensivos y anchos como los del resto del juego."""
    for old, new in TEXT_FIXES.items():
        text = text.replace(old, new)
    return re.sub(r'^\s*\.string ".*$', lambda m: re.sub(r"\.{3,}", lambda d: "…" * max(1, len(d[0]) // 3), m[0]), text, flags=re.M)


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


def rename_json(value, ids):
    if isinstance(value, dict):
        return {k: rename_json(v, ids) for k, v in value.items()}
    if isinstance(value, list):
        return [rename_json(v, ids) for v in value]
    return rename(value, ids) if isinstance(value, str) else value


class Importer:
    def __init__(self, base, state):
        self.base, self.state, self.ids = base, state, ids_tool.load()
        self.zones = load_json(ZONES)
        self.known = None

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
        data = rename_json(source, self.ids)
        data["warp_events"] = [dict(data["warp_events"][i], dest_map=None) for i in kept]
        data["region"] = "REGION_SINNOH"
        data["region_map_section"] = recursos.section(self.base, name, source)
        target = GAME / "data/maps" / name
        target.mkdir(parents=True, exist_ok=True)
        write_game_json(f"data/maps/{name}/map.json", self.link(name, data))
        text = rename_scripts(self.base.scripts(name), self.ids)
        (target / "scripts.inc").write_text(tidy(self.without_missing(name, text)), encoding="utf-8")

    def without_missing(self, name, text):
        """Quita lo de la segunda planta de los Centros Pokémon y marca los «special» que faltan."""
        text = re.sub(r"^.*\bCableClub_On\w+\n", "", text, flags=re.M)
        have = set(re.findall(r"def_special (\w+)", (GAME / "data/specials.inc").read_text(encoding="utf-8")))
        lost = []
        # Aquí no hay acompañantes que sigan al jugador: en las escenas nuevas se usa otro sistema.
        text = re.sub(r"^\t((?:set|destroy)followernpc\b.*)$", r"\t@ PENDIENTE \1", text, flags=re.M)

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
                shutil.copyfile(self.base.root / old[key], GAME / old[key])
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
        recursos.sprites(self.base, sorted(dict.fromkeys(people), key=people.index))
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
                if (TOKEN.match(token) or token in self.known or token in local
                        or token.startswith("OBJ_EVENT_GFX_SINNOH_")):
                    continue
                out.setdefault(token, set()).add(name)
        places = {h["id"] for h in load_json(self.base.root / "src/data/heal_locations.json")["heal_locations"]}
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
    state = load_json(STATE) if STATE.exists() else {"maps": [], "pending": {}, "specials": {}, "pics": []}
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
