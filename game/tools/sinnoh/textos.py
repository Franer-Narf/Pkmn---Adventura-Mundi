"""Pone en los mapas traídos los textos preparados en docs/personal-edition/sinnoh/textos/.

El inglés va al guion del mapa y el español a localization/es/sinnoh.tsv. Se puede repetir sin
miedo: solo cambia los textos que siguen siendo los de la base y solo añade las traducciones que
faltan. Lo que ya se ha corregido a mano, en un sitio o en el otro, se queda como está.
"""
import csv
import re
import sys

from base import GAME

sys.path.insert(0, str(GAME / "tools/localization"))
import texts  # noqa: E402

TABLES = GAME.parent / "docs/personal-edition/sinnoh/textos"
SILENT = "…$"
BLOCK = "sinnoh"  # localization/es/sinnoh.tsv
# Los entrenadores conservan su nombre, como en las otras regiones, salvo estos.
NAMES = {
    "GRUNT": "RECLUTA", "LIV & LIZ": "LIV Y LIZ", "MIKE & NAT": "MIKE Y NAT", "BETH & BOB": "BETH Y BOB",
    "AL AND KAY": "AL Y KAY", "JO AND PAT": "JO Y PAT", "TY & SUE": "TY Y SUE", "AVA & MATT": "AVA Y MATT",
    "EMMA & LIL": "EMMA Y LIL", "ZAC & JEN": "ZAC Y JEN", "TERI & TIA": "TERI Y TIA",
    "ROARK": "ROCO", "CRASHER WAKE": "MANANTI", "WAKE": "MANANTI", "MAYLENE": "BREGA", "BYRON": "ACERÓN",
    "CANDICE": "INVERNA", "VOLKNER": "LECTRO", "AARON": "ALECRÁN", "BERTHA": "GAIA", "FLINT": "FAUSTO",
    "LUCIAN": "DELOS", "CYNTHIA": "CINTIA",
}


def load():
    """{(mapa, etiqueta): fila} de todas las zonas."""
    rows = {}
    for path in sorted(TABLES.glob("*.tsv")):
        with path.open(encoding="utf-8", newline="") as file:
            for row in csv.DictReader(file, delimiter="\t", quoting=csv.QUOTE_NONE):
                rows[row["mapa"], row["etiqueta"]] = row
    return rows


def apply(maps, tidy):
    """Devuelve, por mapa, las etiquetas de texto que siguen esperando al guion nuevo."""
    rows, waiting = load(), {}
    table = texts.TRANSLATIONS / f"{BLOCK}.tsv"
    spanish = {}
    if table.exists():
        lines = [line.split("\t") for line in table.read_text(encoding="utf-8").splitlines()[1:]]
        spanish = {key: (english, text) for key, english, text in lines}
    for name in maps:
        path = f"data/maps/{name}/scripts.inc"
        body = (GAME / path).read_text(encoding="utf-8")
        edits = []
        for text in texts.from_asm(path, body):
            row = rows.get((name, text.key))
            if row is None:
                continue
            if row["estado"] == "guion":
                if text.text == tidy(row["ingles_base"]):
                    waiting.setdefault(name, []).append(text.key)
                continue
            # Lo que hay que quitar (mitos, la explosión) no llega al juego: se queda callado hasta CL-7.
            silent = row["estado"] == "quitar"
            english = SILENT if silent else tidy(row["ingles"])
            if text.text not in (tidy(row["ingles_base"]), english):
                continue  # Cambiado a mano
            if text.text != english:
                edits.append((*text.span, texts.asm_lines(english, "string")))
            spanish.setdefault(text.id, (english, SILENT if silent else row["espanol"]))
        for start, end, new in sorted(edits, reverse=True):
            body = body[:start] + new + body[end:]
        if edits:
            (GAME / path).write_text(body, encoding="utf-8")
    party = (GAME / "src/data/trainers.party").read_text(encoding="utf-8")
    for trainer, name in re.findall(r"^=== (TRAINER_SINNOH_\w+) ===\nName: (.+?)\s*$", party, re.M):
        spanish.setdefault(f"src/data/trainers.party::{trainer}", (name, NAMES.get(name, name)))
    texts.save_translations(BLOCK, ((key, *pair) for key, pair in sorted(spanish.items())))
    return waiting
