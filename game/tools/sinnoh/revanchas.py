"""Escribe los equipos de revancha de los entrenadores de ruta de Sinnoh.

Lee docs/personal-edition/sinnoh/revanchas.tsv, que relaciona a cada entrenador con sus equipos de la base
a partir de 3, 5 y 7 medallas, y copia esos equipos. No gastan número ni marca de entrenador.

    python3 tools/sinnoh/revanchas.py <base>
"""
import csv
import re
import sys
from pathlib import Path

import base

GAME = base.GAME
TABLE = GAME.parent / "docs/personal-edition/sinnoh/revanchas.tsv"
STEPS = ("base_3_medallas", "base_5_medallas", "base_7_medallas")
NOTICE = "NO EDITAR A MANO. Lo escribe tools/sinnoh/revanchas.py a partir de revanchas.tsv y de la base"


def trainers(path):
    text = re.sub(r"/\*.*?\*/", "", path.read_text(), flags=re.S)
    return dict(re.findall(r"^=== (\w+) ===\n(.*?)(?=^=== |\Z)", text, re.S | re.M))


def main():
    teams = trainers(Path(sys.argv[1]) / "src/data/trainers.party")
    ours = trainers(GAME / "src/data/trainers.party")
    party, names, table = [f"/* {NOTICE} */\n"], [], []
    for row in csv.DictReader(TABLE.open(), delimiter="\t"):
        trainer = row["id_actual"]
        assert row["base_campeón"] == row[STEPS[-1]], trainer
        assert re.search(r"^Name: (.*)", ours[trainer], re.M)[1] == row["nombre_EN"], trainer
        used = []
        for step in STEPS:
            if row[step] not in used:
                used.append(row[step])
        ids = {team: f"SINNOH_REMATCH_{trainer.removeprefix('TRAINER_SINNOH_')}_{i + 1}" for i, team in enumerate(used)}
        for team, name in ids.items():
            mons = teams[team].split("\n\n", 1)[1].strip()
            double = re.search(r"^Double Battle: (\w+)", teams[team], re.M)[1]
            assert double == re.search(r"^Double Battle: (\w+)", ours[trainer], re.M)[1], trainer
            party.append(f"=== {name} ===\nName:\nPic: Youngster\nGender: Male\nDouble Battle: {double}\n\n{re.sub(chr(10) * 2 + chr(10) + '*', chr(10) * 2, mons)}\n")
            names.append(name)
        table.append(f"    {{{trainer}, {{{', '.join(ids[row[step]] for step in STEPS)}}}}},")
    (GAME / "src/data/sinnoh_rematches.party").write_text("\n".join(party))
    (GAME / "src/data/sinnoh_rematch_table.h").write_text(
        f"// {NOTICE}\n\nenum SinnohRematchId\n{{\n" + "".join(f"    {n},\n" for n in names) + "    SINNOH_REMATCH_COUNT\n};\n\n"
        "// Equipos a partir de 3, 5 y 7 medallas de Sinnoh.\n"
        "static const struct SinnohRematch sSinnohRematches[] =\n{\n" + "\n".join(table) + "\n};\n")
    print(f"{len(table)} entrenadores, {len(names)} equipos")


main()
