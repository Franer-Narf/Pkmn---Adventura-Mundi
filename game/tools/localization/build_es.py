#!/usr/bin/env python3
"""Prepara en build/es una copia de las fuentes con los textos en español.

  build_es.py              actualiza la copia, la compila y deja adventuramundi-es.gba junto a la inglesa
  build_es.py --no-make    solo actualiza la copia
  build_es.py --play       ROM para jugar, sin los menús de pruebas: adventuramundi-es-play.gba
  build_es.py --identity   reescribe los textos ingleses con el mismo mecanismo, en build/identity;
                           su ROM debe ser idéntica a la inglesa

La fuente inglesa no se modifica. Los archivos sin cambios no se vuelven a copiar para que make solo
recompile lo necesario. Los recursos propios del español (gráficos) están en localization/es/files,
con la misma ruta que el original al que sustituyen.
"""
from pathlib import Path
import argparse
import json
import os
import shutil
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check  # noqa: E402
import easy_chat  # noqa: E402
import speeches  # noqa: E402
import texts  # noqa: E402

FILES = texts.TRANSLATIONS / "files"
SKIP = ("localization/", "tools/localization/", "docs/")


def sources():
    out = subprocess.run(["git", "ls-files", "-co", "--exclude-standard", "-z"], cwd=texts.ROOT,
                         capture_output=True, text=True, check=True).stdout
    names = {n for n in out.split("\0") if n and not n.startswith(SKIP)}
    # Herramienta ignorada por Git que la compilación necesita (ver BUILD.md).
    smol = texts.ROOT / "tools/compresSmol"
    names |= {str(p.relative_to(texts.ROOT)) for p in smol.rglob("*") if p.is_file()}
    return sorted(n for n in names if (texts.ROOT / n).is_file())


def put(source, target, stamps):
    """Copia si el original ha cambiado; con fecha nueva, para que make recompile lo que depende de él."""
    stat, name = source.stat(), str(target)
    stamp = [str(source.relative_to(texts.ROOT)), stat.st_size, stat.st_mtime_ns]
    if stamps.get(name) == stamp and target.exists():
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy(source, target)
    stamps[name] = stamp


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--identity", action="store_true")
    ap.add_argument("--no-make", action="store_true")
    ap.add_argument("--play", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count())
    opts = ap.parse_args()
    out = texts.ROOT / "build" / ("identity" if opts.identity else "es")
    out.mkdir(parents=True, exist_ok=True)
    english = texts.load()
    if opts.identity:
        spanish = {t.id: t.text for t in english.values()}
    else:
        spanish = {}
        for key, (old, new) in texts.load_translations().items():
            if key not in english or english[key].text != old:
                sys.exit(f"{key}: la traducción no corresponde al inglés actual; ejecuta check.py")
            spanish[key] = new
    changed = {key.split("::")[0] for key in spanish}
    names = sources()

    def translated(name):
        body = (texts.ROOT / name).read_text(encoding="utf-8")
        try:
            body = texts.translate(name, body, spanish)
            return body if opts.identity else speeches.replace_words(name, body)
        except ValueError as error:
            if not opts.identity:
                raise
            print(f"sin reescribir: {error}")
            return body

    ordered = {} if opts.identity else easy_chat.reorder(translated, spanish, english)
    if not opts.identity:
        ordered[speeches.HEADER] = speeches.header(check.text_width())
        names = sorted({*names, speeches.HEADER})
        changed |= {*ordered, *speeches.replaced_files()}
    overlay = {} if opts.identity else {str(p.relative_to(FILES)): p for p in FILES.rglob("*") if p.is_file()}
    unknown = sorted(set(overlay) - set(names))
    if unknown:
        sys.exit(f"localization/es/files contiene rutas sin original: {', '.join(unknown)}")
    manifest = out / ".sources.json"
    previous = json.loads(manifest.read_text()) if manifest.exists() else {"names": [], "stamps": {}}
    stamps = previous["stamps"]
    for name in names:
        source, target = texts.ROOT / name, out / name
        if name in overlay:
            put(overlay[name], target, stamps)
        elif name in changed:
            body = ordered[name] if name in ordered else translated(name)
            if not target.exists() or target.read_text(encoding="utf-8") != body:
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_text(body, encoding="utf-8")
            stamps.pop(str(target), None)
        else:
            put(source, target, stamps)
    for name in set(previous["names"]) - set(names):
        (out / name).unlink(missing_ok=True)
    manifest.write_text(json.dumps({"names": names, "stamps": stamps}))
    print(f"{len(spanish)} textos en {len(changed)} archivos y {len(overlay)} recursos propios -> {os.path.relpath(out)}")
    if opts.no_make:
        return
    name = ("adventuramundi" if opts.identity else "adventuramundi-es") + ("-play" if opts.play else "")
    subprocess.run(["make", "modern", f"-j{opts.jobs}", f"FILE_NAME={name}", f"SPANISH={int(not opts.identity)}",
                    f"DEBUG_MENUS={int(not opts.play)}"],
                   cwd=out, check=True)
    if not opts.identity:
        shutil.copy2(out / f"{name}.gba", texts.ROOT / f"{name}.gba")


if __name__ == "__main__":
    main()
