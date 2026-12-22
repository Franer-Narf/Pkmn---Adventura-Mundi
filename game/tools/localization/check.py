#!/usr/bin/env python3
"""Comprobaciones de las traducciones de localization/es frente al inglés de las fuentes.

  check.py                     informa de todos los bloques
  check.py --require 10.2      falla si a esa subtarea le quedan textos pendientes (repetible)
  check.py --list REGLA        muestra los casos de una regla

Reglas que siempre fallan:
  códigos      la traducción pierde o inventa un {CÓDIGO} que altera el contenido
  caracteres   un carácter no existe en charmap.txt
  final        un texto de script pierde su «$»
  longitud     un nombre no cabe en su límite de datos
  líneas       más líneas o más anchura que la habitual del mismo campo en inglés
  inglés       una traducción sigue redactada en inglés
  signos       «?» o «!» sin su signo de apertura
  estilo       tildes que la norma actual no usa, dobles espacios o un nombre distinto del glosario
  arceus       menciones excluidas por RF-02
  obsoleto     el texto inglés ya no existe o cambió después de traducirse
  frases       un discurso hecho con palabras sueltas no tiene frase en español o no cabe
Los diálogos se miden aparte con test/overworld/ValidateTextWidth.py.
"""
from collections import Counter, defaultdict
from dataclasses import replace
from pathlib import Path
import argparse
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import inventory  # noqa: E402
import speeches  # noqa: E402
import texts  # noqa: E402

sys.path.insert(0, str(texts.ROOT / "test/overworld"))
from ValidateTextWidth import Charmap, Renderer  # noqa: E402

GLOSSARY = Path(__file__).with_name("glossary.tsv")
RULES = ("códigos", "caracteres", "final", "longitud", "líneas", "inglés", "signos", "estilo", "arceus", "obsoleto", "frases")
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
    r"moves_info\.h::.*\.description",
    r"species_info/.*(?:\.description|PokedexText)",
)
# La categoría se escribe «Pokémon X» y CopyMonCategoryText estrecha la fuente hasta que cabe.
CATEGORY, CATEGORY_WIDTH = re.compile(r"\.categoryName$"), 116
# Descripciones cuya ventana mide lo mismo en ambos idiomas: fuentes, anchura y líneas.
ABILITY = re.compile(r"abilities\.h::.*\.description")
ABILITY_WINDOWS = (("FONT_SHORT_NARROW", 144), ("FONT_SMALL", 139))  # ficha y Pokédex
# Tienda, PC y Pirámide eligen la fuente más ancha que cabe (ITEM_DESCRIPTION_FONT).
ITEM = re.compile(r"(?:items|decoration/header)\.h::.*\.description")
ITEM_FONTS, ITEM_WIDTH, ITEM_LINES = ("FONT_NORMAL", "FONT_NARROW", "FONT_NARROWER"), 104, 3
# La mochila rehace los saltos de línea a 141 px y solo enseña dos (FormatDescriptionByWidth).
BAG_FONT, BAG_WIDTH, BAG_LINES = "FONT_SHORT_NARROWER", 141, 2
# Concursos: descripciones y mensajes, con el nombre de especie más largo.
CONTEST = ((re.compile(r"contest_moves\.h::.*\.description"), 144), (re.compile(r"contest_text_tables\.h::sAppealResultTexts"), 136))
LONGEST_SPECIES = "Crabominable"
# Botones del combate: su fuente solo tiene mayúsculas, sin más tilde que la de É.
BATTLE_BUTTON = re.compile(r"bw_battle_ui\.h::sBWBattleUI_ActionBoxFields")
BATTLE_BUTTON_GLYPHS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZÉ¡! ")
FORMATTING = re.compile(r"\{(?:PAUSE|PLAY_SE|PLAY_BGM|WAIT_SE|PAUSE_MUSIC|RESUME_MUSIC|CLEAR|SHIFT|FONT|SPEAKER|SUPER)[^}]*\}")


# El español puede omitir el nombre del interlocutor o su tratamiento, o escribir la palabra entera.
OPTIONAL = {"{PLAYER}", "{KUN}", "{RIVAL}", "{PKMN}", "{POKEBLOCK}"}


def limits():
    body = (texts.ROOT / "include/constants/global.h").read_text(encoding="utf-8")
    return [(re.compile(p), int(re.search(rf"#define {c} (\d+)", body)[1])) for p, c in LIMITS]


def codes(text):
    """Códigos cuyo cambio altera el contenido; el orden y los de ritmo son libres."""
    # Las variantes _PREFIX2 y _TEAM2 solo cambian la mayúscula inicial de _PREFIX y _TEAM1.
    return {c.replace("PREFIX2}", "PREFIX}").replace("TEAM2}", "TEAM1}") for c in re.findall(r"\{[^}]*\}", FORMATTING.sub("", text))}


def length(text):
    return len(re.sub(r"\{[^}]*\}", "x", text).replace("$", ""))


def field(text):
    return next((p for p in FIELDS if re.search(p, text.id)), None)


def typical(values):
    """Mayor valor habitual: deja fuera el 0,5 % de textos ingleses que ya desbordaban."""
    values = sorted(values)
    return values[int((len(values) - 1) * 0.995)]


def text_width(font="FONT_NORMAL"):
    """Función que mide una línea como la dibuja el juego."""
    charmap, renderer = Charmap(), Renderer()

    def width_of(text):
        return max((line.width for line in renderer.lines([(s, b, 0) for s, b in charmap.tokens(text)], font,
                                                          lambda *_: [b""])), default=0)
    return width_of


# Segunda línea de una frase cuyo signo de apertura está en otro texto.
SECOND_HALF = re.compile(r"_Intro2$|CHECK_PAGE_INTRO_2\]|gText_ChallengeQuestionMark$")


# Criterios de la revisión de 10.6. En los menús el espacio alinea columnas y «¥» abre la cifra.
STYLE = (
    (r"\b(?:sólo|ést[aeo]s?|és[aeo]s?|aquél(?:l[ao]s?)?)\b", "tilde que la norma actual no usa"),
    (r"\d ó \d", "«o» entre cifras va sin tilde"),
    (r"\bfrente batalla\b|\borbe (?:rojo|azul)\b|\bacro bici\b|\bsúper caña\b|\bsuperball\b|\bsuperrepel\b"
     r"|\bcubo wailmer\b|\bcueva origen\b|\bllave (?:sótano|almacén)\b", "nombre distinto del glosario"),
)
SCRIPT_STYLE = ((r"(?<=[^\s}])  +(?=[^\s{])", "doble espacio"), (r"¥[\d{]", "«¥» va detrás de la cifra"))


class Checker:
    def __init__(self, english, spanish):
        self.english, self.spanish = english, spanish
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

    def rows(self, text, font="FONT_NORMAL"):
        tokens = [(s, b, 0) for s, b in self.charmap.tokens(re.sub(r"<\w+>", "2 a 5", text))]
        return [line.width for line in self.renderer.lines(tokens, font, lambda *_: [b""])] or [0]

    def wrapped(self, text):
        """Líneas que ocupa una descripción en la mochila."""
        lines, line = 1, ""
        for word in re.split(r"\\n|\s+", text):
            longer = f"{line} {word}".strip()
            if line and max(self.rows(longer, BAG_FONT)) > BAG_WIDTH:
                lines, line = lines + 1, word
            else:
                line = longer
        return lines

    def window(self, t):
        """Desbordamiento de una descripción con ventana conocida."""
        if ABILITY.search(t.id):
            for font, limit in ABILITY_WINDOWS:
                rows = self.rows(t.text, font)
                if len(rows) > 1 or rows[0] > limit:
                    yield "líneas", f"{len(rows)} líneas y {max(rows)} px en {font}; máximo 1 y {limit}"
        elif ITEM.search(t.id):
            rows = [self.rows(t.text, font) for font in ITEM_FONTS]
            if len(rows[0]) > ITEM_LINES or min(map(max, rows)) > ITEM_WIDTH:
                yield "líneas", f"{len(rows[0])} líneas y {min(map(max, rows))} px; máximo {ITEM_LINES} y {ITEM_WIDTH}"
            if "items.h::" in t.id and self.wrapped(t.text) > BAG_LINES:
                yield "líneas", f"{self.wrapped(t.text)} líneas en la mochila; máximo {BAG_LINES}"
        elif CATEGORY.search(t.id):
            width = max(self.rows("Pokémon " + t.text, "FONT_NARROWER"))
            if width > CATEGORY_WIDTH:
                yield "líneas", f"{width} px; máximo {CATEGORY_WIDTH}"

        if BATTLE_BUTTON.search(t.id):
            missing = set(re.sub(r"\{[^}]*\}", "", t.text)) - BATTLE_BUTTON_GLYPHS
            if missing:
                yield "caracteres", f"la fuente de los botones no tiene {''.join(sorted(missing))}"

        for pattern, limit in CONTEST:
            if pattern.search(t.id):
                width = max(self.rows(t.text.replace("{STR_VAR_1}", LONGEST_SPECIES)))
                if width > limit:
                    yield "líneas", f"{width} px; máximo {limit}"

    def problems(self, t, old):
        try:
            self.charmap.encode(re.sub(r"\{[^}]*\}|<\w+>", "", t.text))
        except KeyError as error:
            yield "caracteres", str(error)
            return
        if t.kind == "braille" and re.search(r"[À-ÿ]", t.text):
            yield "caracteres", "el braille del juego no tiene tildes ni Ñ"
        limit = next((n for p, n in self.limits if p.search(t.id)), None)
        # Los movimientos Z ya superan el límite en inglés y no se guardan en búferes de ese tamaño.
        if limit and length(t.text) > limit and not (old and length(old.text) > limit):
            yield "longitud", f"{length(t.text)} > {limit}"
        yield from self.window(t)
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
            if old.text.endswith("\\p") != t.text.endswith("\\p"):
                yield "final", "la pausa final no coincide"
        if inventory.looks_english(t.text):
            yield "inglés", ""
        body = texts.visible(t.text)
        for close, begin in (("?", "¿"), ("!", "¡")):
            if re.search(rf"[A-Za-zÀ-ÿ]\{close}", body) and begin not in body and not SECOND_HALF.search(t.id):
                yield "signos", close
        for pattern, detail in STYLE + (SCRIPT_STYLE if t.path.startswith("data/") else ()):
            if re.search(pattern, re.sub(r"\\\\[nlp]", " ", t.text), re.I):
                yield "estilo", detail
        if re.search(r"arceus", body, re.I):
            yield "arceus", ""

    def run(self):
        same, species = unchanged_terms(), translated_species()
        pending, found = defaultdict(list), defaultdict(list)
        totals = Counter()
        for t in self.english.values():
            if not texts.has_words(t.text):
                continue
            task = inventory.subtask(inventory.block(t, self.regions))
            if task == "excluido":
                continue
            totals[task] += 1
            old, new = self.spanish.get(t.id, (None, None))
            if new is None:
                if t.text not in same and not (re.search(r"\.speciesName(#\d+)?$", t.key) and t.text not in species):
                    pending[task].append(t)
            elif old != t.text:
                found["obsoleto"].append((t, f"traducido desde: {old}"))
            elif new != t.text:
                for rule, detail in self.problems(replace(t, text=new), t):
                    found[rule].append((replace(t, text=new), detail))
        for key in self.spanish.keys() - self.english.keys():
            found["obsoleto"].append((texts.Text(*key.split("::")[:1], 0, key.split("::", 1)[1], "", ""), "ya no existe"))
        for path, words in speeches.missing(lambda name: (texts.ROOT / name).read_text(encoding="utf-8")):
            found["frases"].append((texts.Text(path, 0, words, "", ""), "sin frase"))
        width_of = text_width()
        for words, _, text in speeches.rows(speeches.SPEECHES):
            lines = re.split(r"\\[nl]", speeches.wrap(text, width_of))
            if len(lines) > speeches.ROWS + 1 or max(map(width_of, lines)) > speeches.WIDTH:
                found["frases"].append((texts.Text(speeches.SPEECHES.name, 0, words, text, ""), "no cabe"))
        return totals, pending, found


def rows(path):
    return [line.split("\t") for line in path.read_text(encoding="utf-8").splitlines()[1:] if line]


def unchanged_terms():
    """Términos del glosario que se escriben igual en español."""
    return {r[1] for r in rows(GLOSSARY) if r[1] == r[2]}


def translated_species():
    """Las demás especies conservan su nombre en español."""
    return {r[1] for r in rows(GLOSSARY) if r[0] == "especie"}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--require", action="append", default=[])
    ap.add_argument("--list", choices=(*RULES, "pendientes"))
    opts = ap.parse_args()
    totals, pending, found = Checker(texts.load(), texts.load_translations()).run()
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
