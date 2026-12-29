#!/usr/bin/env python3
"""Comprueba que Sinnoh no comparte identificadores con las otras regiones.

En la base, 517 de los 526 entrenadores y muchas marcas de Sinnoh llevan el nombre de otra cosa de
Hoenn. Si uno se cuela, compila y funciona, pero vencer a alguien en Sinnoh cambia la partida de
Hoenn. No hace falta tener la base: se mira solo lo que hay en el juego.

Errores:
  * Un mapa de Sinnoh usa una marca, variable, entrenador o árbol que no es suyo ni está en la
    lista de compartidos de base.py.
  * Algo de fuera de Sinnoh usa una marca, variable, entrenador o árbol de Sinnoh.
  * Dos nombres de Sinnoh tienen el mismo número, o un número se sale de su sitio.
  * Una puerta o un borde une Sinnoh con otra región.
  * sinnoh_ids.h o sinnoh_berries.h no corresponden a ids.json.

Con --release también falla si queda algo provisional: puertas cerradas, guiones con PENDIENTE y
sustitutos de sinnoh_pending.h en uso. Sin esa opción solo se cuenta.
"""
import argparse
import json
import re
import sys
from pathlib import Path

import ids as sinnoh_ids
from base import GAME, STRING_OR_COMMENT, TOKEN, is_shared

MAPS = GAME / "data/maps"
HEADERS = ("include/constants/sinnoh_ids.h", "include/constants/region_flags.h", "include/constants/region_vars.h")
OWN = re.compile(r"(?:FLAG|VAR|TRAINER|BERRY_TREE)_SINNOH_\w+$")
# Archivos en los que el motor nombra lo de Sinnoh a propósito.
ENGINE = {"include/constants/sinnoh_ids.h", "include/constants/region_flags.h", "include/constants/region_vars.h",
          "include/constants/opponents.h", "include/constants/flags.h", "include/constants/vars.h",
          "include/global.h", "src/event_data.c", "src/battle_setup.c", "src/save.c", "src/load_save.c",
          "include/test/overworld_script.h",
          # La cuarta región y su entrada, CL-5 y CL-6.
          "include/constants/regions.h", "src/region_switch.c", "src/regional_travel.c", "src/battle_tower.c", "src/story_progress.c",
          # Los combates de práctica de Maya y León, y los combates a su lado.
          "src/companions.c", "src/battle_partner.c", "data/scripts/companions.inc", "src/trainer_scaling.c", "src/battle_script_commands.c",
          # Lo escribe la compilación a partir de trainers.party.
          "src/data/trainers.h"}

# Mapas de fuera desde los que se entra en Sinnoh.
ENTRANCE = {"BattleFrontier_BattleTowerBattleRoom", "BattleFrontier_OutsideEast", "BattleFrontier_OutsideWest"}


def used(text):
    return set(TOKEN.findall(STRING_OR_COMMENT.sub("", text)))


def map_text(folder):
    # En map.json los identificadores van entre comillas, así que no se quitan las cadenas.
    ids = set(TOKEN.findall((folder / "map.json").read_text(encoding="utf-8")))
    scripts = folder / "scripts.inc"
    return ids | (used(scripts.read_text(encoding="utf-8")) if scripts.exists() else set())


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    errors, pending = [], []

    maps = {p.parent.name: json.loads(p.read_text(encoding="utf-8")) for p in MAPS.glob("*/map.json")}
    sinnoh = {name for name, data in maps.items() if data.get("region") == "REGION_SINNOH"}
    region_of = {data["id"]: name in sinnoh for name, data in maps.items()}
    path = GAME / "tools/sinnoh/importado.json"
    state = json.loads(path.read_text(encoding="utf-8")) if path.exists() else {"maps": [], "pending": {}, "pics": [], "texts": {}}
    imported = set(state["maps"])
    for name in sorted(imported - sinnoh):
        errors.append(f"{name}: está en importado.json y no es de REGION_SINNOH")

    known = json.loads((GAME / "tools/sinnoh/ids.json").read_text(encoding="utf-8"))
    header = (GAME / HEADERS[0]).read_text(encoding="utf-8")
    errors += [f"{name} no corresponde a ids.json: hay que volver a pasar ids.py" for name in sinnoh_ids.stale(known)]
    defined = {n for path in HEADERS for n in re.findall(r"#define (\w+)", (GAME / path).read_text(encoding="utf-8"))}

    for name, data in sorted(maps.items()):
        names = map_text(MAPS / name)
        if name in sinnoh:
            for token in sorted(names):
                if OWN.match(token):
                    if token not in defined:
                        errors.append(f"{name}: {token} no está en sinnoh_ids.h")
                elif not is_shared(token):
                    errors.append(f"{name}: {token} es de otra región")
        elif name not in ENTRANCE:
            errors += [f"{name}: usa {t}, que es de Sinnoh" for t in sorted(names) if OWN.match(t)]
        targets = [("la puerta", w["dest_map"]) for w in data.get("warp_events") or []]
        targets += [("el borde", c["map"]) for c in data.get("connections") or []]
        for kind, target in targets:
            if target in region_of and region_of[target] != (name in sinnoh):
                errors.append(f"{name}: {kind} a {target} cambia de región")

    for path in [*GAME.glob("src/**/*.[ch]"), *GAME.glob("include/**/*.h"), *GAME.glob("data/scripts/*.inc")]:
        short = path.relative_to(GAME).as_posix()
        if short in ENGINE or "sinnoh" in path.name:
            continue
        names = used(path.read_text(encoding="utf-8", errors="replace"))
        errors += [f"{short}: usa {t}, que es de Sinnoh" for t in sorted(names) if OWN.match(t)]

    # Números repetidos dentro de cada banco.
    seen = {}
    for token, bank, number in re.findall(r"#define (\w+)\s+\((\w+) \+ (0x[0-9a-fA-F]+|\d+)\)", header):
        key = (bank, int(number, 0))
        if key in seen:
            errors.append(f"{token} y {seen[key]} tienen el mismo número")
        seen[key] = token

    # Lo provisional.
    for name, links in state["pending"].items():
        pending += [f"{name}: {link}" for link in links]
    pending += [f"{name}: {label} espera su texto nuevo" for name, labels in state["texts"].items() for label in labels]
    pending += [f"dibujo provisional de {pic}" for pic in state["pics"]]
    stubs = set(re.findall(r"^#define ((?:MUS|ITEM|PARTNER)_\w+)", (GAME / "include/constants/sinnoh_pending.h")
                           .read_text(encoding="utf-8"), re.M))
    for name in sorted(sinnoh):
        scripts = (MAPS / name / "scripts.inc").read_text(encoding="utf-8")
        pending += [f"{name}: {line.strip()}" for line in scripts.splitlines() if "@ PENDIENTE" in line]
        text = scripts + (MAPS / name / "map.json").read_text(encoding="utf-8")
        pending += [f"{name}: {stub} es provisional" for stub in sorted(stubs & set(re.findall(r"\w+", text)))]

    print("\n".join(errors))
    if args.release:
        print("\n".join(pending))
    failed = bool(errors or (args.release and pending))
    print(f"{'FALLO' if failed else 'PASS'}: {len(sinnoh)} mapas de Sinnoh, {len(errors)} errores, "
          f"{len(pending)} cosas provisionales")
    return failed


if __name__ == "__main__":
    sys.exit(main())
