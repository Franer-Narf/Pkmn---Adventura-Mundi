"""Extracción de todos los textos visibles del juego desde sus fuentes.

Cada texto recibe un identificador estable (`archivo::clave`) que permite compararlo entre
revisiones y con otros proyectos del mismo linaje. Se leen cuatro formatos: cadenas `.string` y
`.braille` de los scripts, macros de texto en C, nombres de la carta regional y equipos `.party`.

El inglés vive en esas fuentes y el español en `localization/es/*.tsv`. `translate()` devuelve el
contenido de un archivo con sus textos sustituidos, sin tocar la fuente inglesa.
"""
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
import json
import re
import subprocess

ROOT = Path(__file__).resolve().parents[2]
TRANSLATIONS = ROOT / "localization/es"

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
    span: tuple = (0, 0)  # región de la fuente que ocupa
    condition: str = ""   # línea #if cuando la región abarca una variante por configuración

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
    start = end = offset = 0
    bugfix = old = False

    def close():
        if parts and label:
            count[label] += 1
            suffix = f"#{count[label]}" if count[label] > 1 else ""
            return [Text(path, first, label + suffix, "".join(parts), kind, (start, end))]
        return []

    for n, line in enumerate(body.split("\n"), 1):
        begin, offset = offset, offset + len(line) + 1
        # El juego define BUGFIX: la rama #else es un texto antiguo que no se compila.
        if line.startswith("#ifdef BUGFIX"):
            bugfix = True
        elif bugfix and line.startswith("#else"):
            old = True
        elif bugfix and line.startswith("#endif"):
            bugfix = old = False
        if old:
            continue
        m = ASM_LABEL.match(line)
        if m:
            yield from close()
            label, parts = m[1], []
            continue
        m = ASM_STRING.match(line)
        if m:
            if not parts:
                first, kind, start = n, "braille" if m[1] == "braille" else "script", begin
            end = begin + m.end()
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
        yield Text(path, body.count("\n", 0, m.start(1)) + 1, f"define {m[1]}{suffix}", m[2], "c",
                   (m.start(2) - 1, m.end(2) + 1))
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
        inner, other, condition = body[m.end():end - 1], None, ""
        found = [f for f in LITERAL_OR_NAME.finditer(inner) if not f[2] or f[2] in defined]
        span = (m.end() + found[0].start(), m.end() + found[-1].end()) if found else (0, 0)
        directive = re.search(r"^[ \t]*(#if[^\n]*)\n", inner, re.M)
        if "#else" in inner or "#elif" in inner:  # variantes por configuración dentro del mismo macro
            other = CONDITIONAL.sub(lambda c: re.split(r"^[ \t]*#", c[2], flags=re.M)[0], inner)
            inner = CONDITIONAL.sub(r"\1", inner)
            condition, span = directive[1], (m.end(), end - 1)
        elif directive:
            condition = directive[1]
            span = (min(span[0], m.end() + directive.start()), span[1])
        parts = [f"<{m[2]}>" if m[2] else m[1] for m in LITERAL_OR_NAME.finditer(inner) if not m[2] or m[2] in defined]
        if not parts:
            continue
        before = body[begin:m.start()]
        # Un macro que agrupa textos independientes (rutas de historia) los numera.
        visible = C_MACROS[m[1]]
        if m[1] == "STORY_OBJECTIVE":
            base = inner.split(",", 1)[0].strip()
            for i, (text, f) in enumerate(zip(parts[visible], found[visible])):
                yield Text(path, body.count("\n", 0, m.start()) + 1, f"{base}.{i}", text, "c",
                           (m.end() + f.start(), m.end() + f.end()))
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
        yield Text(path, body.count("\n", 0, m.start()) + 1, key, "".join(parts), "c", span, condition)
        if other:
            yield Text(path, body.count("\n", 0, m.start()) + 1, key + "@else", "".join(LITERAL.findall(other)), "c")
            continue
        # Una rama #else que repite el cierre del macro es otra versión del mismo texto.
        branch = ELSE_BRANCH.match(body, end)
        if branch and LITERAL.findall(branch[1]) and not MACRO.search(branch[1]):
            line = body.count("\n", 0, branch.start(1)) + 1
            shared = "".join(LITERAL.findall(inner[:directive.start()])) if directive else ""
            literals = list(LITERAL.finditer(body, branch.start(1), branch.end(1)))
            yield Text(path, line, key + "@else", shared + "".join(f[1] for f in literals), "c",
                       (literals[0].start(), literals[-1].end()))


def from_party(path, body):
    trainer, count = None, Counter()
    offset = 0
    for n, line in enumerate(blank_comments(body).split("\n"), 1):
        begin, offset = offset, offset + len(line) + 1
        m = re.match(r"^=== (\w+) ===", line)
        if m:
            trainer = m[1]
            continue
        m = re.match(r"^Name:\s*(\S.*)$", line)
        if m and trainer:
            # Una segunda aparición es la variante de dificultad del mismo entrenador.
            count[trainer] += 1
            suffix = f"#{count[trainer]}" if count[trainer] > 1 else ""
            yield Text(path, n, trainer + suffix, m[1].strip(), "party",
                       (begin + m.start(1), begin + m.start(1) + len(m[1].rstrip())))


def from_region_map(path, body):
    for section in json.loads(body)["map_sections"]:
        if section.get("name"):
            at = body.index(f'"{section["id"]}"')
            name = re.compile(r'"name"\s*:\s*("(?:[^"\\]|\\.)*")').search(body, at)
            yield Text(path, body.count("\n", 0, at) + 1, section["id"], section["name"], "json", name.span(1))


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


def visible(text):
    """Texto sin códigos de control ni saltos. {POKEBLOCK} dibuja una palabra inglesa."""
    text = text.replace("{POKEBLOCK}", "POKEBLOCK")
    return re.sub(r"\s+", " ", re.sub(r"\{[^}]*\}|\\[nlp]|\$", " ", text)).strip()


def has_words(text):
    return re.search(r"[A-Za-zÀ-ÿ]{2}", visible(text)) is not None


def load(root=ROOT):
    return {t.id: t for t in extract(tree_files(root))}


def load_translations(folder=TRANSLATIONS):
    """{identificador: (inglés traducido, español)} de todos los .tsv."""
    out = {}
    for path in sorted(Path(folder).glob("*.tsv")):
        for n, line in enumerate(path.read_text(encoding="utf-8").splitlines()[1:], 2):
            key, english, spanish = line.split("\t")
            if key in out:
                raise ValueError(f"{path.name}:{n}: {key} está repetido")
            out[key] = (english, spanish)
    return out


def save_translations(name, rows, folder=TRANSLATIONS):
    """Escribe un bloque; rows: iterable de (identificador, inglés, español)."""
    Path(folder).mkdir(parents=True, exist_ok=True)
    body = "".join("\t".join(row) + "\n" for row in rows)
    (Path(folder) / f"{name}.tsv").write_text("id\tinglés\tespañol\n" + body, encoding="utf-8")


def c_literal(text):
    """Literales de C de un texto; <NOMBRE> vuelve a citar su #define."""
    pieces = re.split(r"<([A-Z][A-Z_]+)>", text)
    return " ".join(piece if i % 2 else f'"{piece}"' for i, piece in enumerate(pieces) if piece) or '""'


def asm_lines(text, directive):
    pieces = re.findall(r"(?:[^\\]|\\[^nlp])*(?:\\[nlp]|$)", text)
    return "\n".join(f'\t.{directive} "{piece}"' for piece in pieces if piece)


def translate(path, body, spanish):
    """Contenido de `path` con los textos de `spanish` ({identificador: texto}) en su sitio."""
    found = {t.id: t for t in extract([(path, body)])}
    edits = []
    for t in found.values():
        text = spanish.get(t.id)
        if text is None:
            continue
        if t.kind in ("script", "braille"):
            region = body[t.span[0]:t.span[1]]
            tail = ""
            if "\n#else @" in region and "#ifdef BUGFIX" in body[:t.span[0]].rstrip("\n").rsplit("\n", 1)[-1]:
                region, tail = re.sub(r"\n#else.*?\n#endif", "", region, flags=re.S), "\n#endif"
            region = region.split("\n")
            if not all(ASM_STRING.match(line) or not line.strip() or line.lstrip().startswith("@") for line in region):
                raise ValueError(f"{t.id}: el texto contiene otras directivas")
            new = asm_lines(text, "braille" if t.kind == "braille" else "string") + tail
        elif t.kind == "c":
            new = c_literal(text)
            if t.condition:
                new = f"{t.condition}\n{new}"
                if t.span[0] and body[t.span[0] - 1] != "\n":
                    new = "\n" + new
                other = found.get(t.id + "@else")
                if other and other.span == (0, 0):
                    new += f"\n#else\n{c_literal(spanish.get(other.id, other.text))}\n#endif\n"
        elif t.kind == "json":
            new = json.dumps(text, ensure_ascii=False)
        else:
            new = text
        if t.span != (0, 0):
            # Las aserciones del juego incluyen __LINE__: el archivo conserva su número de líneas.
            old = body[slice(*t.span)]
            blank = " \\\n" if "\\\n" in old else "\n"
            edits.append((*t.span, new + blank * (old.count("\n") - new.count("\n"))))
    for start, end, new in sorted(edits, reverse=True):
        body = body[:start] + new + body[end:]
    return body
