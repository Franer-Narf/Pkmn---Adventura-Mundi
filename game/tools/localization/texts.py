"""Extracción de todos los textos visibles del juego desde sus fuentes.

Cada texto recibe un identificador estable (`archivo::clave`) que permite compararlo entre
revisiones y con otros proyectos del mismo linaje. Se leen cuatro formatos: cadenas `.string` y
`.braille` de los scripts, macros de texto en C, nombres de la carta regional y equipos `.party`.
"""
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
import io
import json
import re
import subprocess
import tarfile

ROOT = Path(__file__).resolve().parents[2]
# Cierre de 9.5: última revisión con todos los textos en inglés.
ENGLISH_BASE = "9004ad76"
SOURCES = ("src", "data", "include/constants/expansion.h")

# Macro -> índices de los literales visibles (None: todos).
C_MACROS = {
    "_": None, "__": None, "COMPOUND_STRING": None, "COMPOUND_STRING_SIZE_LIMIT": None,
    "ITEM_NAME": None, "ITEM_PLURAL_NAME": None, "USM_MENU_ITEM": None,
    "STORY_OBJECTIVE": slice(1, None),
}
MACRO = re.compile(r"(?<!\w)(" + "|".join(sorted(C_MACROS, key=len, reverse=True)) + r")\(")
LITERAL = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
COMMENT = re.compile(r'"(?:[^"\\\n]|\\.)*"|/\*.*?\*/|//[^\n]*', re.S)
CONDITIONAL = re.compile(r"^[ \t]*#if[^\n]*\n(.*?)^[ \t]*#(?:else|elif[^\n]*)[ \t]*\n(.*?)^[ \t]*#endif[^\n]*$", re.S | re.M)
ELSE_BRANCH = re.compile(r"[),;\s]*\n[ \t]*#(?:else|elif[^\n]*)[ \t]*\n(.*?)\n[ \t]*#endif", re.S)
LITERAL_OR_NAME = re.compile(LITERAL.pattern + r"|\b([A-Z][A-Z_]+)\b")
# Fragmentos definidos en el propio archivo e insertados en otros textos, que los citan como <NOMBRE>.
STRING_DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+"([^"\n]*[A-Za-z]{2}[^"\n]*)"[ \t]*$', re.M)
ASM_LABEL = re.compile(r"^(\w+)::?")
ASM_STRING = re.compile(r'^\s*\.(string|braille)\s+"((?:[^"\\]|\\.)*)"')
DESIGNATOR = re.compile(r"^\s*\[([^\]]+)\]\s*=")
FIELD = re.compile(r"\.(\w+)\s*=\s*$")
VARIABLE = re.compile(r"(\w+)(?:\s*\[[^\]]*\])*\s*=\s*[^;]*$")


@dataclass
class Text:
    path: str
    line: int
    key: str
    text: str
    kind: str

    @property
    def id(self):
        return f"{self.path}::{self.key}"


def blank_comments(body):
    def keep(m):
        return m[0] if m[0][0] == '"' else re.sub(r"[^\n]", " ", m[0])
    return COMMENT.sub(keep, body)


def closing(body, start):
    """Posición tras el paréntesis que cierra el abierto justo antes de `start`."""
    depth, i = 1, start
    while i < len(body):
        c = body[i]
        if c == '"':
            m = LITERAL.match(body, i)
            i = m.end() if m else i + 1
            continue
        depth += (c == "(") - (c == ")")
        i += 1
        if not depth:
            return i
    raise ValueError("paréntesis sin cerrar")


def from_asm(path, body):
    label, parts, first, kind, count = None, [], 0, "", Counter()

    def close():
        if parts and label:
            count[label] += 1
            suffix = f"#{count[label]}" if count[label] > 1 else ""
            return [Text(path, first, label + suffix, "".join(parts), kind)]
        return []

    for n, line in enumerate(body.splitlines(), 1):
        m = ASM_LABEL.match(line)
        if m:
            yield from close()
            label, parts = m[1], []
            continue
        m = ASM_STRING.match(line)
        if m:
            if not parts:
                first, kind = n, "braille" if m[1] == "braille" else "script"
            parts.append(m[2])
            if m[2].endswith("$"):
                yield from close()
                parts = []
    yield from close()


def from_c(path, body):
    body = blank_comments(body)
    count = Counter()
    lines = body.split("\n")
    offsets, total = [], 0
    for line in lines:
        offsets.append(total)
        total += len(line) + 1
    for m in STRING_DEFINE.finditer(body):
        count[m[1]] += 1
        suffix = f"#{count[m[1]]}" if count[m[1]] > 1 else ""
        yield Text(path, body.count("\n", 0, m.start(1)) + 1, f"define {m[1]}{suffix}", m[2], "c")
    defined = {name for name in count}
    designator, variable, cursor = "", "", 0
    end = 0
    for m in MACRO.finditer(body):
        if m.start() < end:
            continue
        # Las líneas de preprocesador definen macros o condiciones, no textos.
        begin = body.rfind("\n", 0, m.start()) + 1
        if body[begin:m.start()].lstrip().startswith("#"):
            continue
        end = closing(body, m.end())
        while cursor < len(offsets) and offsets[cursor] <= m.start():
            d = DESIGNATOR.match(lines[cursor])
            if d:
                designator = d[1].strip()
            if lines[cursor][:1].strip() and lines[cursor][0] not in "{}#":
                v = re.search(r"(\w+)(?:\s*\[[^\]]*\])*\s*=", lines[cursor]) or re.search(r"(\w+)\s*\(", lines[cursor])
                if v:
                    variable, designator = v[1], (d[1].strip() if d else "")
            cursor += 1
        inner, other = body[m.end():end - 1], None
        if "#else" in inner or "#elif" in inner:  # variantes por configuración dentro del mismo macro
            other = CONDITIONAL.sub(r"\2", inner)
            inner = CONDITIONAL.sub(r"\1", inner)
        parts = [f"<{m[2]}>" if m[2] else m[1] for m in LITERAL_OR_NAME.finditer(inner) if not m[2] or m[2] in defined]
        if not parts:
            continue
        before = body[begin:m.start()]
        # Un macro que agrupa textos independientes (rutas de historia) los numera.
        visible = C_MACROS[m[1]]
        if m[1] == "STORY_OBJECTIVE":
            base = inner.split(",", 1)[0].strip()
            for i, text in enumerate(parts[visible]):
                yield Text(path, body.count("\n", 0, m.start()) + 1, f"{base}.{i}", text, "c")
            continue
        local = re.search(r"(\w+)(?:\s*\[[^\]]*\])+\s*=\s*$", before)
        field = FIELD.search(before)
        key = local[1] if local else variable
        if designator and not (local and before[:1].strip()):
            key += f"[{designator}]"
        if field:
            key += f".{field[1]}"
        count[key] += 1
        if count[key] > 1:
            key += f"#{count[key]}"
        yield Text(path, body.count("\n", 0, m.start()) + 1, key, "".join(parts), "c")
        if other:
            yield Text(path, body.count("\n", 0, m.start()) + 1, key + "@else", "".join(LITERAL.findall(other)), "c")
            continue
        # Una rama #else que repite el cierre del macro es otra versión del mismo texto.
        branch = ELSE_BRANCH.match(body, end)
        if branch and LITERAL.findall(branch[1]) and not MACRO.search(branch[1]):
            line = body.count("\n", 0, branch.start(1)) + 1
            yield Text(path, line, key + "@else", "".join(LITERAL.findall(branch[1])), "c")


def from_party(path, body):
    trainer, count = None, Counter()
    for n, line in enumerate(blank_comments(body).splitlines(), 1):
        m = re.match(r"^=== (\w+) ===", line)
        if m:
            trainer = m[1]
            continue
        m = re.match(r"^Name:\s*(\S.*)$", line)
        if m and trainer:
            # Una segunda aparición es la variante de dificultad del mismo entrenador.
            count[trainer] += 1
            suffix = f"#{count[trainer]}" if count[trainer] > 1 else ""
            yield Text(path, n, trainer + suffix, m[1].strip(), "party")


def from_region_map(path, body):
    for section in json.loads(body)["map_sections"]:
        if section.get("name"):
            n = body.count("\n", 0, body.index(f'"{section["id"]}"')) + 1
            yield Text(path, n, section["id"], section["name"], "json")


def extract(files):
    """files: iterable de (ruta relativa, contenido)."""
    for path, body in files:
        if path.startswith("data/") and path.endswith((".inc", ".s")):
            yield from from_asm(path, body)
        elif path.endswith(".party"):
            yield from from_party(path, body)
        elif path.endswith("region_map_sections.json"):
            yield from from_region_map(path, body)
        elif path.startswith("src/") and path.endswith((".c", ".h", ".inc")):
            yield from from_c(path, body)


def tree_files(root):
    """Archivos con seguimiento de Git; excluye las salidas generadas."""
    names = subprocess.run(["git", "ls-files", "src", "data"], cwd=root, capture_output=True, text=True, check=True).stdout
    for name in sorted(names.splitlines()):
        if name.endswith((".inc", ".s", ".c", ".h", ".party", "region_map_sections.json")):
            yield name, (Path(root) / name).read_text(encoding="utf-8", errors="replace")


def revision_files(revision, root=ROOT):
    prefix = subprocess.run(["git", "rev-parse", "--show-prefix"], cwd=root, capture_output=True, text=True, check=True).stdout.strip()
    tar = subprocess.run(["git", "archive", revision, "src", "data"], cwd=root, capture_output=True, check=True).stdout
    with tarfile.open(fileobj=io.BytesIO(tar)) as archive:
        for member in sorted(archive.getmembers(), key=lambda m: m.name):
            name = member.name.removeprefix(prefix)
            if member.isfile() and name.endswith((".inc", ".s", ".c", ".h", ".party", "region_map_sections.json")):
                yield name, archive.extractfile(member).read().decode("utf-8", "replace")


def visible(text):
    """Texto sin códigos de control ni saltos."""
    return re.sub(r"\s+", " ", re.sub(r"\{[^}]*\}|\\[nlp]|\$", " ", text)).strip()


def has_words(text):
    return re.search(r"[A-Za-zÀ-ÿ]{2}", visible(text)) is not None


def load(root=ROOT):
    return {t.id: t for t in extract(tree_files(root))}


def load_revision(revision=ENGLISH_BASE):
    return {t.id: t for t in extract(revision_files(revision))}
