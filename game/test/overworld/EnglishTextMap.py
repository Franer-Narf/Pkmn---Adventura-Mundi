#!/usr/bin/env python3
"""Tabla español -> inglés, en bytes del juego, para pasar los recorridos sobre la ROM española.

  EnglishTextMap.py SALIDA.lua
  NativeRunner.py run ... --env PW_TEXT_MAP=/ruta/absoluta/SALIDA.lua

Los recorridos buscan frases inglesas en pantalla. lua/english_view.lua usa esta tabla para
devolvérselas en inglés sin tocar el juego. Hay que regenerarla cuando cambia localization/es.
"""
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parents[1] / "tools/localization"), str(HERE)]
import texts  # noqa: E402
from ValidateTextWidth import Charmap  # noqa: E402

VARIABLE = b"\xfd"
CHUNK = 2000  # filas por función: Lua limita las constantes de cada una


def literal(data):
    return '"' + "".join(f"\\x{byte:02X}" for byte in data) + '"'


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    charmap, english = Charmap(), texts.load()

    def encode(text):
        return charmap.encode(re.sub(r"<[A-Z_]+>", "", text).rstrip("$"))

    pairs, skipped = {}, 0
    for key, (source, spanish) in texts.load_translations().items():
        if key not in english:
            continue
        try:
            shown, original = encode(spanish), encode(source)
        except KeyError:
            skipped += 1
            continue
        if shown and shown != original:
            pairs.setdefault(shown, original)

    exact = [row for row in pairs.items() if VARIABLE not in row[0]]
    templates = [row for row in pairs.items() if VARIABLE in row[0]]
    with open(sys.argv[1], "w", encoding="ascii") as out:
        out.write("local E, T = {}, {}\n")
        for rows, store in ((exact, "E[r[1]] = r[2]"), (templates, "T[#T + 1] = r")):
            for i in range(0, len(rows), CHUNK):
                body = ",".join(f"{{{literal(a)},{literal(b)}}}" for a, b in rows[i:i + CHUNK])
                out.write(f"do local t = {{{body}}}\nfor _, r in ipairs(t) do {store} end end\n")
        out.write("return { E = E, T = T }\n")
    print(f"{len(exact)} textos fijos, {len(templates)} con variables, {skipped} sin codificar")


if __name__ == "__main__":
    main()
