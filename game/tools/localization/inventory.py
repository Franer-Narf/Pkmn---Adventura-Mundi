#!/usr/bin/env python3
"""Inventario de los textos del juego por bloque y subtarea de la Fase 10.

  inventory.py                       resumen por bloque
  inventory.py --out DIR             además escribe textos.tsv con cada entrada
  inventory.py --hispana DIR         marca lo reutilizable de Pokeemerald Base Hispana
  inventory.py --hispana DIR --original DIR
                                     cuenta aparte lo que además parte de la misma frase inglesa
                                     (DIR: pokeemerald-expansion 1.15.0, base de esa revisión)
  inventory.py --verify-rom ROM      comprueba que ningún texto de la ROM falta en el inventario
                                     (con --es, la ROM española)
"""
from collections import defaultdict
from dataclasses import replace
from pathlib import Path
import argparse
import json
import re
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import speeches  # noqa: E402
import texts  # noqa: E402

sys.path.insert(0, str(texts.ROOT / "test/overworld"))
from ValidateTextWidth import Charmap  # noqa: E402

DEBUG = re.compile(r"(^|[/_])(debug|battle_debug|pokemon_sprite_visualizer|debug_trainers|test_runner|mgba_printf)[._]"
                   r"|link_test|berry_fix_program|crash_screen|data/scripts/test_")
JOHTO_SCRIPTS = re.compile(r"bug_contest|apricorn|kurt|headbutt|johto|radio", re.I)
BLOCKS = (
    ("combate", r"src/(battle_(?!frontier|dome|factory|pike|pyramid|tent|tower)|data/(battle_(?!frontier|partners)|bw_battle|gimmicks|contest_moves))"),
    ("movimientos", r"src/data/moves_info"),
    ("objetos", r"src/data/(items|decoration|apricorns)"),
    ("habilidades", r"src/data/abilities"),
    ("pokédex", r"src/data/pokemon/"),
    ("frente batalla", r"src/(battle_(frontier|dome|factory|pike|pyramid|tent|tower)|frontier|apprentice|trainer_hill|data/(battle_frontier|battle_partners))"),
    ("carta regional", r"src/data/region_map"),
    ("charla fácil", r"src/data/easy_chat"),
)
SUBTASK = {"Hoenn": "10.3", "comunes": "10.3", "Kanto": "10.4", "Johto": "10.5", "depuración": "excluido", "japonés": "excluido"}


def map_regions(root=texts.ROOT):
    """Los mapas de Johto portados de HnS carecen del campo region."""
    names = {"REGION_HOENN": "Hoenn", "REGION_KANTO": "Kanto", "REGION_JOHTO": "Johto", "REGION_SINNOH": "Sinnoh", "REGION_NONE": "comunes"}
    out = {}
    for path in (Path(root) / "data/maps").glob("*/map.json"):
        out[path.parent.name] = names[json.loads(path.read_text(encoding="utf-8")).get("region", "REGION_JOHTO")]
    return out


def block(text, regions):
    path = text.path
    if DEBUG.search(path):
        return "depuración"
    if re.search(r"[぀-ヿ]", text.text):
        return "japonés"
    if path.startswith("data/maps/"):
        return regions.get(path.split("/")[2], "comunes")
    if "_frlg" in path:
        return "Kanto"
    if path.startswith("src/data/story_progress") or path == "src/story_progress.c":
        return next((r.capitalize() for r in ("kanto", "johto", "hoenn") if r in path or r in text.key.lower()), "comunes")
    if path.startswith("data/"):
        return "Johto" if JOHTO_SCRIPTS.search(path) else "comunes"
    if text.kind == "party":
        return "entrenadores"
    for name, pattern in BLOCKS:
        if re.match(pattern, path):
            return name
    return "menús"


def subtask(name):
    return SUBTASK.get(name, "10.2")


ENGLISH = re.compile(r"\b(the|you|your|is|are|to|of|and|it|this|that|with|for|have|was|I)\b")
SPANISH = re.compile(r"\b(el|la|los|las|una?|que|del?|para|con|tu|en|se|al|es|por|su|lo|mi|te|y)\b", re.I)


def looks_english(text):
    body = texts.visible(text)
    return len(ENGLISH.findall(body)) > len(SPANISH.findall(body))


def runs(data):
    """Cadenas con aspecto de frase en bytes del juego: letras, espacios y puntuación."""
    letter = rb"[\xBB-\xEE\x01-\x2A\x5A\x68\x6F]"
    body = rb"[\xBB-\xEE\x01-\x2A\x5A\x68\x6F\x00\xA1-\xBA\xF0\x1B\x51\x52\x2D\x5B\x5C\x5D]"
    return re.finditer(letter + body + rb"{11,}", data)


# Restos de texto en datos gráficos (gMetatiles_AzaleaTown_Gym, tal como llegó de HnS).
NOT_TEXT = ("round the corner!", "Thank you for showing m!")
LETTERS = bytes(range(0xBB, 0xEF)) + b"\xB4"


def missing_in_rom(rom, inventory):
    charmap = Charmap()
    inventory = list(inventory)
    fragments = defaultdict(list)
    for text in inventory:
        if text.key.startswith("define "):
            fragments[text.key[7:].split("#")[0]].append(text.text)
    known = set()
    for text in inventory:
        cited = re.search(r"<(\w+)>", text.text)
        for body in [text.text.replace(cited[0], v) for v in fragments[cited[1]]] if cited else [text.text]:
            try:
                code = b"\xFF" + charmap.encode(body) + b"\xFF"
                known.update(s for s in re.split(rb"[\xF7-\xFF]", code) if len(s) > 2)
                known.update(m[0] for m in runs(code))
            except (KeyError, ValueError):
                continue
    vocabulary = {w for t in inventory for w in re.findall(r"[a-z]{4,}", texts.visible(t.text).lower())
                  if not re.search(r"(.)\1\1", w)}
    decode = {}
    for char, code in charmap.chars.items():  # el juego latino va antes que el japonés
        if len(code) == 1:
            decode.setdefault(code[0], char)
    out = []
    data = Path(rom).read_bytes()
    for m in runs(data):
        end = data[m.end()] if m.end() < len(data) else 0
        # Un texto acaba en fin de cadena, salto o código; el resto son datos binarios.
        if end not in (0xFF, 0xFE, 0xFA, 0xFB, 0xFC, 0xFD) or len(m[0]) > 400 or sum(b in LETTERS for b in m[0]) * 2 < len(m[0]):
            continue
        # Los datos previos a un texto pueden parecer letras; el texto empieza tras el último ajeno.
        lead = next((i for i in range(len(m[0]) - 1) if m[0][i] in LETTERS and m[0][i + 1] in LETTERS), 0)
        lead = max(lead, next((i for i in range(len(m[0])) if sum(b in LETTERS for b in m[0][:i + 1]) > 3), 0))
        starts = [*range(lead + 1), *(i for i in range(lead + 1, len(m[0]) - 3)
                                      if m[0][i - 1] not in LETTERS + b"\0" or m[0][i - 4:i] == b"\0" * 4)]
        if any(m[0][i:] in known for i in starts):
            continue
        s = "".join(decode.get(b, "?") for b in m[0])
        # La prueba de sonido del menú de depuración genera estos nombres con el preprocesador.
        if re.match(r"(MUS|SE|PH)-", s):
            continue
        if s in NOT_TEXT:
            continue
        if any(w.lower() in vocabulary for w in re.findall(r"\b(?:[A-Z]?[a-z]{3,}|[A-Z]{4,})\b", s)):
            out.append((m.start(), s))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", type=Path)
    ap.add_argument("--hispana", type=Path)
    ap.add_argument("--original", type=Path)
    ap.add_argument("--verify-rom", type=Path)
    ap.add_argument("--es", action="store_true")
    opts = ap.parse_args()
    current, spanish = texts.load(), texts.load_translations()
    hispana = texts.load(opts.hispana) if opts.hispana else {}
    original = texts.load(opts.original) if opts.original else {}
    regions = map_regions()
    rows, total = [], defaultdict(lambda: [0] * 6)
    for t in current.values():
        if not texts.has_words(t.text) and t.kind != "braille":
            continue
        name = block(t, regions)
        words = len(texts.visible(t.text).split())
        pending = t.id not in spanish
        other = hispana.get(t.id)
        reuse = other is not None and other.text != t.text and texts.has_words(other.text) and not looks_english(other.text)
        same = reuse and t.id in original and texts.visible(original[t.id].text) == texts.visible(t.text)
        rows.append((t.id, t.line, subtask(name), name, words, "pendiente" if pending else "traducido", "directo" if same else "revisar" if reuse else "", t.text))
        for key in (name, "TOTAL"):
            row = total[key]
            row[0] += 1
            row[1] += words
            row[2] += pending
            row[3] += reuse
            row[4] += words if reuse else 0
            row[5] += words if same else 0
    print("| Subtarea | Bloque | Textos | Palabras | Sin traducir | Con versión en Base Hispana | Palabras cubiertas | De la misma frase inglesa |")
    print("|---|---|---:|---:|---:|---:|---:|---:|")
    for name in sorted(total, key=lambda n: (n == "TOTAL", subtask(n), -total[n][1])):
        cells = " | ".join(f"{v:,}".replace(",", ".") for v in total[name])
        print(f"| {'' if name == 'TOTAL' else subtask(name)} | {name} | {cells} |")
    if opts.out:
        opts.out.mkdir(parents=True, exist_ok=True)
        head = "id\tlínea\tsubtarea\tbloque\tpalabras\testado\tbase_hispana\ttexto\n"
        (opts.out / "textos.tsv").write_text(head + "".join("\t".join(map(str, r)) + "\n" for r in sorted(rows)), encoding="utf-8")
    if opts.verify_rom:
        shown = [replace(t, text=spanish[t.id][1]) if opts.es and t.id in spanish else t for t in current.values()]
        if opts.es:
            header = (texts.ROOT / "build/es" / speeches.HEADER).read_text(encoding="utf-8")
            shown += [texts.Text(speeches.HEADER, 0, "", text, "c") for text in re.findall(r'STRING\("(.*?)"\)', header)]
        missing = missing_in_rom(opts.verify_rom, shown)
        for offset, s in missing:
            print(f"0x{0x08000000 + offset:08X}: {s}")
        print(f"{'FAIL' if missing else 'PASS'}: {len(missing)} textos de la ROM fuera del inventario")
        return 1 if missing else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
