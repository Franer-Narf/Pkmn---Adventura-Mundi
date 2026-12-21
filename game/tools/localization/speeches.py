"""Frases en español hechas con palabras de la charla fácil.

Los discursos de los entrenadores del Frente Batalla, de las Tiendas y de la Colina son listas de
seis palabras en el orden del inglés; sus traducciones, unidas igual, no forman frases. En la ROM
española `frases/frontera.tsv` da la frase entera de cada lista y FrontierSpeechToString (CopyTranslatedSpeech) la usa.
Las frases que el jugador compone con sus palabras se siguen mostrando palabra por palabra.

Donde el juego solo admite palabras (cartas, preguntas, saludo inicial) `frases/palabras.tsv`
sustituye la lista inglesa por otra que se lee bien en español.
"""
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import texts  # noqa: E402

FOLDER = texts.TRANSLATIONS / "frases"
SPEECHES, WORDS = FOLDER / "frontera.tsv", FOLDER / "palabras.tsv"
HEADER = "src/data/battle_frontier/speeches_es.h"
SOURCES = ("src/battle_pike.c",) + tuple(
    f"src/data/battle_frontier/{name}.h" for name in ("battle_frontier_trainers", "battle_tent", "trainer_hill", "apprentice"))
WORD_COUNT = 6  # EASY_CHAT_BATTLE_WORDS_COUNT
WIDTH, ROWS, ARROW = 204, 2, 8  # límite de FrontierSpeechToString; la flecha tapa el final de la última fila
TOKEN = r"EC_(?:WORD_\w+|EMPTY_WORD|MOVE2?\(\w+\)|POKEMON\w*\(\w+\))|-1"
LIST = re.compile(rf"\{{\s*((?:{TOKEN})(?:\s*,\s*(?:{TOKEN}))*)\s*,?\s*\}}")


def rows(path):
    return [line.split("\t") for line in path.read_text(encoding="utf-8").splitlines()[1:] if line]


def constant(word):
    if word == "-":
        return "EC_EMPTY_WORD"
    return f"EC_{word}" if "(" in word else f"EC_WORD_{word}"


def constants(words):
    return [constant(word) for word in words.split()]


def missing(read):
    """Discursos de las fuentes que no tienen frase en español."""
    known = {tuple(constants(words)) for words, _, _ in rows(SPEECHES)}
    for path in SOURCES:
        for match in LIST.finditer(read(path)):
            words = ["EC_EMPTY_WORD" if word == "-1" else word for word in re.findall(TOKEN, match[1])]
            if tuple(words + ["EC_EMPTY_WORD"] * (WORD_COUNT - len(words))) not in known:
                yield path, " ".join(words)


def wrap(text, width_of):
    """Reparte la frase en las filas del cuadro; a partir de la tercera, con desplazamiento."""
    lines = [""]
    for word in text.split(" "):
        longer = f"{lines[-1]} {word}".strip()
        limit = WIDTH - (ARROW if len(lines) >= ROWS else 0)
        if lines[-1] and width_of(longer) > limit:
            lines.append(word)
        else:
            lines[-1] = longer
    return "\\n".join(lines[:ROWS]) + "".join("\\l" + line for line in lines[ROWS:])


def header(width_of):
    entries = "".join(f'    {{{{{", ".join(constants(words))}}}, COMPOUND_STRING("{wrap(text, width_of)}")}},\n'
                      for words, _, text in rows(SPEECHES))
    return ("// Generado por tools/localization/speeches.py a partir de localization/es/frases/frontera.tsv.\n"
            "static const struct TranslatedSpeech sTranslatedSpeeches[] =\n{\n" + entries + "};\n")


def replace_words(path, body):
    """Cambia en un archivo las listas de palabras de `palabras.tsv`."""
    for name, old, new in rows(WORDS):
        if name != path:
            continue
        pattern = r"(\s*,\s*)".join(map(re.escape, constants(old)))
        words = constants(new)
        body, count = re.subn(rf"(?<!\w){pattern}(?!\w)",
                              lambda m: "".join(w + s for w, s in zip(words, (*m.groups(), ""))), body)
        if count != 1:
            raise ValueError(f"{path}: «{old}» aparece {count} veces y debe aparecer una")
    return body


def replaced_files():
    return {name for name, _, _ in rows(WORDS)}
