#!/usr/bin/env python3
"""Comprobaciones de los textos en español frente a la última revisión inglesa (9.5).

  check.py                     informa de todos los bloques
  check.py --require 10.2      falla si a esa subtarea le quedan textos pendientes (repetible)
  check.py --list REGLA        muestra los casos de una regla

Reglas que siempre fallan:
  códigos      la traducción pierde o inventa un {CÓDIGO} que altera el contenido
  caracteres   un carácter no existe en charmap.txt
  final        un texto de script pierde su «$»
  longitud     un nombre no cabe en su límite de datos
  líneas       más líneas o más anchura que la habitual del mismo campo en inglés
  inglés       un texto modificado sigue redactado en inglés
  signos       «?» o «!» sin su signo de apertura
  arceus       menciones excluidas por RF-02
Los diálogos se miden aparte con test/overworld/ValidateTextWidth.py.
"""
from collections import Counter, defaultdict
from pathlib import Path
import argparse
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import inventory  # noqa: E402
import texts  # noqa: E402

sys.path.insert(0, str(texts.ROOT / "test/overworld"))
from ValidateTextWidth import Charmap, Renderer  # noqa: E402

GLOSSARY = Path(__file__).with_name("glossary.tsv")
KEEP = Path(__file__).with_name("unchanged.tsv")
RULES = ("códigos", "caracteres", "final", "longitud", "líneas", "inglés", "signos", "arceus")
# Campos de datos con longitud máxima: patrón del identificador -> constante de global.h.
LIMITS = (
    (r"moves_info\.h::.*\.name$", "MOVE_NAME_LENGTH"),
    (r"abilities\.h::.*\.name$", "ABILITY_NAME_LENGTH"),
    (r"items\.h::.*\.name$", "ITEM_NAME_LENGTH"),
    (r"types_info\.h::.*\.name$", "TYPE_NAME_LENGTH"),
    (r"\.speciesName$", "POKEMON_NAME_LENGTH"),
    (r"\.party::", "TRAINER_NAME_LENGTH"),
)
# Campos descriptivos cuya ventana se deduce de la mayor línea inglesa del mismo campo.
FIELDS = (
    r"moves_info\.h::.*\.description", r"abilities\.h::.*\.description", r"items\.h::.*\.description",
    r"species_info/.*(?:\.description|PokedexText)", r"\.categoryName$",
)
FORMATTING = re.compile(r"\{(?:PAUSE|PLAY_SE|PLAY_BGM|WAIT_SE|PAUSE_MUSIC|RESUME_MUSIC|CLEAR|SHIFT|FONT|SPEAKER|SUPER)[^}]*\}")


# El español puede omitir el nombre del interlocutor o su tratamiento, o escribir la palabra entera.
OPTIONAL = {"{PLAYER}", "{KUN}", "{RIVAL}", "{PKMN}", "{POKEBLOCK}"}


def limits():
    body = (texts.ROOT / "include/constants/global.h").read_text(encoding="utf-8")
    return [(re.compile(p), int(re.search(rf"#define {c} (\d+)", body)[1])) for p, c in LIMITS]


def codes(text):
    """Códigos cuyo cambio altera el contenido; el orden y los de ritmo son libres."""
    # Las variantes _PREFIX2 solo cambian la mayúscula inicial de _PREFIX.
    return {c.replace("PREFIX2}", "PREFIX}") for c in re.findall(r"\{[^}]*\}", FORMATTING.sub("", text))}


def length(text):
    return len(re.sub(r"\{[^}]*\}", "x", text).replace("$", ""))


def field(text):
    return next((p for p in FIELDS if re.search(p, text.id)), None)


def typical(values):
    """Mayor valor habitual: deja fuera el 0,5 % de textos ingleses que ya desbordaban."""
    values = sorted(values)
    return values[int((len(values) - 1) * 0.995)]


class Checker:
    def __init__(self, current, english):
        self.current, self.english = current, english
        self.regions = inventory.map_regions()
        self.charmap, self.renderer = Charmap(), Renderer()
        self.limits = limits()
        measures = defaultdict(list)
        for t in english.values():
            name = field(t)
            if name:
                measures[name].append(self.rows(t.text))
        self.widest = {name: (typical(map(len, rows)), typical(map(max, rows))) for name, rows in
                       ((name, list(rows)) for name, rows in measures.items())}

    def rows(self, text):
        tokens = [(s, b, 0) for s, b in self.charmap.tokens(re.sub(r"<\w+>", "2 a 5", text))]
        return [line.width for line in self.renderer.lines(tokens, "FONT_NORMAL", lambda *_: [b""])] or [0]

    def problems(self, t, old):
        try:
            self.charmap.encode(re.sub(r"\{[^}]*\}|<\w+>", "", t.text))
        except KeyError as error:
            yield "caracteres", str(error)
            return
        limit = next((n for p, n in self.limits if p.search(t.id)), None)
        # Los movimientos Z ya superan el límite en inglés y no se guardan en búferes de ese tamaño.
        if limit and length(t.text) > limit and not (old and length(old.text) > limit):
            yield "longitud", f"{length(t.text)} > {limit}"
        name = field(t)
        if name:
            rows, (count, width) = self.rows(t.text), self.widest[name]
            if len(rows) > count or max(rows) > width:
                yield "líneas", f"{len(rows)} líneas y {max(rows)} px; máximo {count} y {width}"
        if old:
            lost, extra = codes(old.text) - codes(t.text) - OPTIONAL, codes(t.text) - codes(old.text)
            if lost or extra:
                yield "códigos", f"faltan {sorted(lost)}; sobran {sorted(extra)}"
            if old.text.endswith("$") and not t.text.endswith("$"):
                yield "final", "sin $"
        if inventory.looks_english(t.text):
            yield "inglés", ""
        body = texts.visible(t.text)
        for close, begin in (("?", "¿"), ("!", "¡")):
            if re.search(rf"[A-Za-zÀ-ÿ]\{close}", body) and begin not in body:
                yield "signos", close
        if re.search(r"arceus", body, re.I):
            yield "arceus", ""

    def run(self):
        keep, species = load_unchanged(), translated_species()
        pending, found = defaultdict(list), defaultdict(list)
        totals = Counter()
        for t in self.current.values():
            if not texts.has_words(t.text):
                continue
            task = inventory.subtask(inventory.block(t, self.regions))
            if task == "excluido":
                continue
            totals[task] += 1
            old = self.english.get(t.id)
            if old and old.text == t.text:
                same = t.key.endswith(".speciesName") and t.text not in species
                if not same and t.id not in keep and t.text not in keep:
                    pending[task].append(t)
                continue
            for rule, detail in self.problems(t, old):
                found[rule].append((t, detail))
        return totals, pending, found


def rows(path):
    return [line.split("\t") for line in path.read_text(encoding="utf-8").splitlines()[1:] if line]


def load_unchanged():
    """Textos que se escriben igual en español: los del glosario y los de unchanged.tsv."""
    return {r[1] for r in rows(GLOSSARY) if r[1] == r[2]} | {r[0] for r in rows(KEEP)}


def translated_species():
    """Las demás especies conservan su nombre en español."""
    return {r[1] for r in rows(GLOSSARY) if r[0] == "especie"}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--require", action="append", default=[])
    ap.add_argument("--list", choices=(*RULES, "pendientes"))
    opts = ap.parse_args()
    totals, pending, found = Checker(texts.load(), texts.load_revision()).run()
    for task in sorted(totals):
        print(f"{task}: {totals[task] - len(pending[task])} de {totals[task]} textos resueltos")
    for rule in RULES:
        print(f"{rule}: {len(found[rule])}")
    if opts.list == "pendientes":
        for task in sorted(pending):
            for t in pending[task]:
                print(f"{t.path}:{t.line}: {t.key}: {t.text}")
    elif opts.list:
        for t, detail in found[opts.list]:
            print(f"{t.path}:{t.line}: {t.key}: {detail}: {t.text}")
    failed = sum(map(len, found.values())) + sum(len(pending[t]) for t in opts.require)
    print("FAIL" if failed else "PASS")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
