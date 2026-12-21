#!/usr/bin/env python3
"""Incorpora a localization/es los textos de Pokeemerald Base Hispana que faltan en una subtarea.

  import_hispana.py HISPANA EXPANSION_1_15_0 10.2

Solo toma los que allí traducen exactamente nuestra misma frase inglesa y pasan check.py. El resto
queda pendiente para redactarlo. No modifica las traducciones que ya existen.
"""
from collections import defaultdict
from dataclasses import replace
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check  # noqa: E402
import inventory  # noqa: E402
import texts  # noqa: E402

# Grafías de Base Hispana que este juego escribe como el resto de sus textos.
SPELLING = (("POKéMON", "Pokémon"), ("POKéDEX", "Pokédex"), ("POKé BALL", "Poké Ball"), ("Poké ball", "Poké Ball"),
            ("...", "…"), ("previnó", "previno"))


def slug(block):
    return block.lower().translate(str.maketrans("áéíóú ", "aeiou_"))


def main():
    hispana, original, task = texts.load(sys.argv[1]), texts.load(sys.argv[2]), sys.argv[3]
    english, spanish = texts.load(), texts.load_translations()
    checker, regions = check.Checker(english, spanish), inventory.map_regions()
    blocks, count = defaultdict(list), [0, 0]
    for t in english.values():
        block = inventory.block(t, regions)
        if inventory.subtask(block) != task:
            continue
        if t.id in spanish:
            blocks[block].append((t.id, *spanish[t.id]))
            continue
        old, new = original.get(t.id), hispana.get(t.id)
        if not (texts.has_words(t.text) and old and new and old.text == t.text != new.text):
            continue
        text = new.text
        for a, b in SPELLING:
            text = text.replace(a, b)
        text = re.sub(r"(?<=\S)  +(?=\S)", " ", text)
        good = not list(checker.problems(replace(t, text=text), t))
        count[good] += 1
        if good:
            blocks[block].append((t.id, t.text, text))
    for block, rows in blocks.items():
        texts.save_translations(slug(block), rows)
    print(f"{count[1]} incorporados; {count[0]} descartados por check.py")


if __name__ == "__main__":
    main()
