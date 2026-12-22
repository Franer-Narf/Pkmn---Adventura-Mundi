#!/usr/bin/env python3
"""Mide los diálogos españoles en su ventana y recoloca los saltos de línea que no caben.

  build_es.py --no-make && widths.py          informa; falla si algo no cabe
  build_es.py --no-make && widths.py --fix    recoloca los saltos en localization/es

Usa el medidor del juego inglés (test/overworld/ValidateTextWidth.py) sobre la copia build/es.
«--fix» conserva las pausas (\\p) y solo cambia \\n y \\l de las páginas que se salen.
"""
from collections import Counter
from pathlib import Path
import argparse
import importlib.util
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import texts  # noqa: E402

MIRROR = texts.ROOT / "build/es"
SPLIT = re.compile(r"\\[nl]| (?![^{]*\})")
# Las listas de premios (bloque 100) comparten memoria con el rótulo de las fichas (bloque 0x141, src/coins.c).
COIN_LIST_TILES = 0x141 - 100
SENTENCE = re.compile(r"[.!?…:]['»”)]*$")


def load():
    source = MIRROR / "test/overworld/ValidateTextWidth.py"
    if not source.exists():
        raise SystemExit("falta build/es: ejecuta antes build_es.py --no-make")
    # Nombre propio: check.py ya importa el medidor de las fuentes inglesas.
    spec = importlib.util.spec_from_file_location("width_checker_es", source)
    sys.path.insert(0, str(source.parent))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module, module.Checker()


class Layout:
    """Reparte palabras en líneas con las mismas medidas que RenderText."""

    def __init__(self, module, checker):
        self.module, self.checker = module, checker
        self.uses = {m.label: m.uses for m in checker.messages}
        self.cache = {}

    def slack(self, uses, words, row, end):
        """Píxeles libres de una línea; negativo si no cabe."""
        key = (id(uses), words, row, end)
        if key not in self.cache:
            tokens = [(s, b, 0) for s, b in self.checker.charmap.tokens(words + "$")]
            free = []
            for use in uses:
                window, lines = self.checker.render(self.module.Message("", "", tokens), use)
                free.append(window.limit(end, min(row, window.rows - 1))[0] - lines[0].width)
            self.cache[key] = min(free)
        return self.cache[key]

    def fits(self, uses, page, end):
        lines = re.split(r"\\[nl]", page)
        ends = re.findall(r"\\[nl]", page) + [end]
        row = 0
        for line, stop in zip(lines, ends):
            if row > 1 or self.slack(uses, line, row, stop) < 0:
                return False
            row += stop == "\\n"
        return True

    def page(self, uses, page, end):
        """Menos líneas posibles; entre esas, las que acaban frase y quedan más parejas."""
        words = [w for w in SPLIT.split(page) if w]
        if not words:
            return page
        best = {(0, 0): (0, None)}
        for row in range(len(words)):
            for a in range(len(words)):
                if (row, a) not in best:
                    continue
                cost = best[row, a][0]
                for b in range(a + 1, len(words) + 1):
                    last = b == len(words)
                    stop = end if last else "\\n" if row == 0 else "\\l"
                    free = self.slack(uses, " ".join(words[a:b]), min(row, 1), stop)
                    if free < 0:
                        if b > a + 1:
                            break
                        free = 0  # una palabra sola que no cabe no tiene arreglo aquí
                    price = cost + ((free / 10) ** 2 if not last else 0) + (400 if last and b - a == 1 and row else 0)
                    price -= 60 if not last and SENTENCE.search(words[b - 1]) else 0
                    if (row + 1, b) not in best or price < best[row + 1, b][0]:
                        best[row + 1, b] = (price, a)
            if (row + 1, len(words)) in best:
                break
        rows, b = [], len(words)
        for r in range(row + 1, 0, -1):
            a = best[r, b][1]
            rows.insert(0, " ".join(words[a:b]))
            b = a
        return "".join(line + ("" if i == len(rows) - 1 else "\\n" if i == 0 else "\\l") for i, line in enumerate(rows))

    def text(self, label, text):
        uses = self.uses.get(label)
        if not uses or any(w == "story" for w, _, _ in uses):
            return text
        tail = "$" if text.endswith("$") else ""
        pages = (text[:-1] if tail else text).split("\\p")
        out = []
        for i, page in enumerate(pages):
            end = "\\p" if i < len(pages) - 1 else "$"
            out.append(page if self.fits(uses, page, end) else self.page(uses, page, end))
        return "\\p".join(out) + tail


def wide_coin_lists(module, checker):
    """Listas de premios tan grandes que pisan el rótulo de las fichas."""
    source = (MIRROR / "src/data/script_menu.h").read_text(encoding="utf-8")
    found = []
    for name, body in re.findall(r"MenuAction (\w*GameCorner\w*)\[\] *=\s*\{(.*?)\n\};", source, re.S):
        rows = len(re.findall(r"^\s*\{\w", body, re.M))
        texts_ = re.findall(r'COMPOUND_STRING\("([^"]*)"\)', body)
        pixels = max(line.width for t in texts_ for line in checker.renderer.lines(
            [(a, b, 0) for a, b in checker.charmap.tokens(t + "$")], "FONT_NORMAL", lambda *_: b""))
        tiles = ((pixels + 9) // 8 + 1) * rows * 2  # ConvertPixelWidthToTileWidth
        if tiles > COIN_LIST_TILES:
            found.append(f"{name}: {tiles} casillas, caben {COIN_LIST_TILES}")
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--fix", action="store_true")
    args = parser.parse_args()
    module, checker = load()
    english, spanish = texts.load(), texts.load_translations()
    ids = {}
    for key in spanish:
        ids.setdefault(key.split("::")[-1], key)
    found = [f for f in checker.findings() if f.msg.label in ids]
    if args.fix:
        layout, labels = Layout(module, checker), {f.msg.label for f in found}
        changed = {ids[name]: layout.text(name, spanish[ids[name]][1]) for name in labels}
        changed = {k: v for k, v in changed.items() if v != spanish[k][1]}
        for path in sorted(texts.TRANSLATIONS.glob("*.tsv")):
            rows = [r.split("\t") for r in path.read_text(encoding="utf-8").splitlines()]
            if any(r[0] in changed for r in rows):
                path.write_text("".join("\t".join((*r[:2], changed.get(r[0], r[2]))) + "\n" for r in rows), encoding="utf-8")
        print(f"{len(changed)} textos recolocados de {len(labels)}")
        return 0
    for f in found:
        print(module.describe(f))
    lists = wide_coin_lists(module, checker)
    for line in lists:
        print(line)
    print(f"ANCHOS {'FAIL' if found or lists else 'PASS'}: {len(found)} líneas", dict(Counter(f.kind for f in found)))
    return bool(found or lists)


if __name__ == "__main__":
    sys.exit(main())
