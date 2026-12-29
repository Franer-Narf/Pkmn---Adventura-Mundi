"""Gráficos que acompañan a los mapas: tilesets, puertas y personajes.

Cada función escribe archivos o bloques enteros a partir de la lista de lo ya importado, así que se
pueden repetir sin duplicar nada. Los tilesets de la base llevan el nombre de los de Hoenn con otro
contenido. Aquí llevan nombre propio, y solo se reutiliza la parte que es idéntica byte a byte.
"""
import csv
import re
import shutil
import subprocess
import sys

from base import GAME

MARK = "tools/sinnoh"


def write(path, text):
    path = GAME / path
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def block(path, name, lines, before=None, comment="//"):
    """Pone unas líneas entre dos marcas. La primera vez las crea justo antes del texto `before`."""
    start, end = f"{comment} BEGIN {MARK} {name}", f"{comment} END {MARK} {name}"
    text = (GAME / path).read_text(encoding="utf-8")
    body = "\n".join([start, *lines, end])
    if start + "\n" in text:
        head, rest = text.split(start + "\n", 1)
        text = head + body + rest.split(end, 1)[1]
    elif before is None:
        text = text.rstrip("\n") + "\n\n" + body + "\n"
    else:
        if text.count(before) != 1:
            raise SystemExit(f"{path}: «{before.strip()}» aparece {text.count(before)} veces")
        text = text.replace(before, body + "\n" + before)
    write(path, text)


def snake(name):
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).lower()


def definition(text, symbol, where):
    found = re.search(rf"^(?:static )?const \w+(?: \w+(?:\(4\))?)? {symbol}(?:\[\w*\])+ ?=.*?;$", text, re.M | re.S)
    if not found:
        raise SystemExit(f"No encuentro {symbol} en {where}")
    return found[0]


def paths(source):
    return re.findall(r'"((?:data|graphics)/[^"]+)"', source)


def known_behaviors(path):
    """La base deja alguna casilla con un comportamiento que no existe (0xFF en Snowpoint): pasa a normal."""
    count = len(re.findall(r"^\s*MB_\w+", (GAME / "include/constants/metatile_behaviors.h").read_text(encoding="utf-8"), re.M))
    data = bytearray(path.read_bytes())
    data[::2] = bytes(b if b < count else 0 for b in data[::2])
    if "sinnoh_veilstone" in path.as_posix():
        data[0xAA * 2] = 96  # MB_NON_ANIMATED_DOOR: el almacén Galaxia no tiene dibujo de puerta que se abre.
    if "sinnoh_snowpoint" in path.as_posix():
        data[4 * 2] = 0  # Roca nevada con comportamiento de hierba: Corte la quitaría de en medio.
    path.write_bytes(data)


def copy_assets(base, source, rename):
    """Copia los archivos que cita una definición y devuelve la definición con las rutas nuevas."""
    for old in dict.fromkeys(paths(source)):
        new = rename(old)
        if new != old:
            (GAME / new).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(base.root / old, GAME / new)
            if new.endswith("metatile_attributes.bin"):
                known_behaviors(GAME / new)
            source = source.replace(f'"{old}"', f'"{new}"')
    return source


def same_assets(base, source, ours):
    a, b = paths(source), paths(ours)
    return (len(a) == len(b) and
            re.sub(r'"[^"]+"', "", source).split("=", 1)[1].split()
            == re.sub(r'"[^"]+"', "", ours).split("=", 1)[1].split() and
            all((base.root / x).read_bytes() == (GAME / y).read_bytes() for x, y in zip(a, b)))


# --- Tilesets -----------------------------------------------------------------------------------

def tileset_name(old):
    return "gTileset_Sinnoh" + old.removeprefix("gTileset_")


def tilesets(base, names):
    files = {k: base.read(f"src/data/tilesets/{k}.h") for k in ("headers", "graphics", "metatiles")}
    ours = {k: (GAME / f"src/data/tilesets/{k}.h").read_text(encoding="utf-8") for k in files}
    # Los dibujos de «General» viven en graphics.c, en la base y aquí.
    files["graphics"] += base.read("src/graphics.c")
    ours["graphics"] += (GAME / "src/graphics.c").read_text(encoding="utf-8")
    anims = (GAME / "src/tileset_anims.c").read_text(encoding="utf-8")
    graphics, metatiles, headers, done = [], [], [], {}

    def part(symbol, kind, out):
        if symbol in done:
            return done[symbol]
        source = definition(files[kind], symbol, f"{kind}.h de la base")
        # Algunos citan el archivo ya convertido, que solo existe al compilar.
        source = re.sub(r'INCBIN_U16\("([^"]+)\.gbapal"\)', r'INCGFX_U16("\1.pal", ".gbapal")', source)
        source = re.sub(r'INCBIN_U32\("([^"]+)\.4bpp\.\w+"\)', r'INCGFX_U32("\1.png", ".4bpp.fastSmol")', source)
        mine = re.search(rf"^const \w+ (?:ALIGNED\(4\) )?{symbol}(?:\[\w*\])+ ?=.*?;$", ours[kind], re.M | re.S)
        if mine and same_assets(base, source, mine[0]):
            done[symbol] = symbol
        else:
            prefix, stem = symbol.split("_", 1)
            new = f"{prefix}_Sinnoh{stem}"
            source = copy_assets(base, source, lambda p: re.sub(r"(data/tilesets/(?:primary|secondary)/)", r"\1sinnoh_", p))
            out.append(source.replace(symbol, new, 1) + "\n")
            done[symbol] = new
        return done[symbol]

    for old in names:
        found = re.search(rf"^const struct Tileset {old} =\n\{{\n(.*?)^\}};", files["headers"], re.M | re.S)
        if not found:
            raise SystemExit(f"No encuentro {old} en headers.h de la base")
        field = dict(re.findall(r"\.(\w+)\s*=\s*(.+?),\s*(?://.*)?$", found[1], re.M))
        unknown = set(field) - {"isCompressed", "isSecondary", "tiles", "palettes", "metatiles",
                                "metatileAttributes", "callback"}
        if unknown:
            raise SystemExit(f"{old}: campos que no sé traer: {sorted(unknown)}")
        callback = field.get("callback", "NULL")
        if callback != "NULL" and not re.search(rf"^void {callback}\(void\)$", anims, re.M):
            raise SystemExit(f"{old}: falta la animación {callback}")
        headers.append("\n".join([
            f"const struct Tileset {tileset_name(old)} =", "{",
            f"    .isCompressed = {field['isCompressed']},", f"    .isSecondary = {field['isSecondary']},",
            f"    .tiles = {part(field['tiles'], 'graphics', graphics)},",
            f"    .palettes = {part(field['palettes'], 'graphics', graphics)},",
            f"    TILESET_METATILES({part(field['metatiles'], 'metatiles', metatiles)}, "
            f"{part(field['metatileAttributes'], 'metatiles', metatiles)}),",
            f"    .callback = {callback},", "};", ""]))

    # Van dentro de los archivos de siempre porque las comprobaciones de tilesets solo leen esos.
    for kind, rows in (("graphics", graphics), ("metatiles", metatiles), ("headers", headers)):
        block(f"src/data/tilesets/{kind}.h", "tilesets", ["\n".join(rows).rstrip("\n")])
    block("include/tilesets.h", "tilesets", [f"extern const struct Tileset {tileset_name(n)};" for n in names],
          before="#endif")
    doors(base, names)
    grass()


def grass():
    """Hierba cortada: la deduce ValidateCutGrass.py. Como --write vuelve a colocar la de todas las
    regiones, se conserva solo lo de Sinnoh."""
    rules = GAME / "src/data/field_effects/cut_grass_metatiles.h"
    before = {p: p.read_bytes() for p in (GAME / "data/tilesets").rglob("*")
              if p.is_file() and not any(part.startswith("sinnoh_") for part in p.parts)}
    old = rules.read_text(encoding="utf-8").splitlines()
    subprocess.run([sys.executable, str(GAME / "test/overworld/ValidateCutGrass.py"), "--write"], check=True,
                   stdout=subprocess.DEVNULL)
    for path, data in before.items():
        if path.read_bytes() != data:
            path.write_bytes(data)
    mine = "{&gTileset_Sinnoh"
    rows = [r for r in old if r.startswith("{") and not r.startswith(mine)]
    rows += [r for r in rules.read_text(encoding="utf-8").splitlines() if r.startswith(mine)]
    rows.sort(key=lambda r: re.match(r"\{&(\w+), (0x\w+)", r).groups())
    rules.write_text("\n".join([r for r in old if not r.startswith("{")] + rows) + "\n", encoding="utf-8")


# --- Puertas ------------------------------------------------------------------------------------

def doors(base, names):
    source = base.read("src/field_door.c")
    mine = (GAME / "src/field_door.c").read_text(encoding="utf-8")
    table = source.split("sDoorAnimGraphicsTable[] =", 1)[1].split("\n};", 1)[0]
    assets, rows = [], []
    for entry in re.findall(r"\{\s*\n(.*?)\n\s*\}", table, re.S):
        field = dict(re.findall(r"\.(\w+)\s*=\s*(.+?),?\s*$", entry, re.M))
        old = field.get("tileset", "").lstrip("&")
        if old not in names:
            continue
        new = tileset_name(old)
        if field["size"] == "DOOR_SIZE_1x2_SN":
            symbols = []
            for symbol in (field["tiles"], field["palettes"]):
                name = symbol.replace("_Sn", "_Sinnoh")
                row = copy_assets(base, definition(source, symbol, "field_door.c de la base"), lambda p: p)
                for path in paths(row):
                    (GAME / path).parent.mkdir(parents=True, exist_ok=True)
                    shutil.copyfile(base.root / path, GAME / path)
                row = row.replace(symbol, name)
                if row not in assets:
                    assets.append(row)
                symbols.append(name)
            rows.append(f"    {{{field['metatileNum']}, &{new}, {field['sound']}, 1, {symbols[0]}, {symbols[1]}}},")
            continue
        found = re.search(rf"^    \{{{re.escape(field['metatileNum'])},\s*&{old},(.*)$", mine, re.M)
        if found:
            rows.append(f"    {{{field['metatileNum']}, &{new},{found[1]}")
        else:
            print(f"AVISO: la puerta {field['metatileNum']} de {old} no tiene equivalente aquí")
    block("src/field_door.c", "datos de puertas", assets, before="static const struct DoorGraphics sDoorAnimGraphicsTable[] =\n")
    text = (GAME / "src/field_door.c").read_text(encoding="utf-8")
    first = re.search(r"static const struct DoorGraphics sDoorAnimGraphicsTable\[\] =\n\{\n(.*\n)", text)[1]
    block("src/field_door.c", "tabla de puertas", rows, before=first)


# --- Personajes ---------------------------------------------------------------------------------

def sprites(base, names):
    folder = "src/data/object_events/"
    info = base.read(folder + "object_event_graphics_info.h")
    graphics = base.read(folder + "object_event_graphics.h")
    tables = base.read(folder + "object_event_pic_tables.h")
    pointers = base.read(folder + "object_event_graphics_info_pointers.h")
    movement = base.read("src/event_object_movement.c")
    constants = base.read("include/constants/event_objects.h")
    out = {k: [] for k in ("enum", "tag", "asset", "table", "info", "extern", "pointer", "palette")}
    seen = set()

    def once(kind, row):
        if row not in seen:
            seen.add(row)
            out[kind].append(row)

    keep = lambda p: p
    for name in names:
        symbol = re.search(rf"\[{name}\]\s*=\s*&(\w+)", pointers)[1]
        body = re.search(rf"^const struct ObjectEventGraphicsInfo {symbol} = \{{.*?^\}};", info, re.M | re.S)[0]
        table = re.search(r"\.images = (\w+)", body)[1]
        tag = re.search(r"\.paletteTag = (\w+)", body)[1]
        rows = re.search(rf"^static const struct SpriteFrameImage {table}\[\] = \{{.*?^\}};", tables, re.M | re.S)[0]
        for pic in dict.fromkeys(re.findall(r"gObjectEventPic_\w+", rows)):
            source = definition(graphics, pic, "object_event_graphics.h de la base")
            for path in paths(source):
                (GAME / path).parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(base.root / path, GAME / path)
            once("asset", copy_assets(base, source, keep))
        if "SINNOH" in tag:
            palette = re.search(rf"\{{(\w+),\s*{tag}\}}", movement)[1]
            source = definition(graphics, palette, "object_event_graphics.h de la base")
            for path in paths(source):
                (GAME / path).parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(base.root / path, GAME / path)
            once("asset", source)
            once("palette", f"    {{{palette}, {tag}}},")
            once("tag", f"#define {tag:<45} {re.search(rf'#define {tag}\s+(\w+)', constants)[1]}")
        out["enum"].append(f"    {name},")
        once("table", rows + "\n")
        once("info", body + "\n")
        once("extern", f"extern const struct ObjectEventGraphicsInfo {symbol};")
        out["pointer"].append(f"    [{name}] = &{symbol},")

    note = "// NO EDITAR A MANO. Lo escribe tools/sinnoh/import_zone.py\n\n"
    write(folder + "sinnoh_graphics.h", note + "\n".join(out["asset"]) + "\n")
    # En estas carpetas solo escribe este programa: se borra lo que ya no usa ningún personaje.
    used = {GAME / path for row in out["asset"] for path in paths(row)}
    for own in ("pics/people/sinnoh", "pics/pokemon_sinnoh", "palettes/sinnoh"):
        for path in (GAME / "graphics/object_events" / own).glob("*"):
            if path not in used and path.with_suffix(".png") not in used and path.with_suffix(".pal") not in used:
                path.unlink()
    write(folder + "sinnoh_pic_tables.h", note + "\n".join(out["table"]))
    write(folder + "sinnoh_graphics_info.h", note + "\n".join(out["info"]))
    block(folder + "object_event_graphics.h", "personajes", ['#include "sinnoh_graphics.h"'])
    block(folder + "object_event_pic_tables.h", "personajes", ['#include "sinnoh_pic_tables.h"'])
    block(folder + "object_event_graphics_info.h", "personajes", ['#include "sinnoh_graphics_info.h"'])
    pointer_table = "const struct ObjectEventGraphicsInfo *const gObjectEventGraphicsInfoPointers[NUM_OBJ_EVENT_GFX] = {\n"
    block(folder + "object_event_graphics_info_pointers.h", "personajes-extern", out["extern"], before=pointer_table)
    text = (GAME / folder / "object_event_graphics_info_pointers.h").read_text(encoding="utf-8")
    first = text.split(pointer_table, 1)[1].split("\n", 1)[0] + "\n"
    block(folder + "object_event_graphics_info_pointers.h", "personajes", out["pointer"], before=first)
    block("include/constants/event_objects.h", "personajes", out["enum"], before="    NUM_OBJ_EVENT_GFX,\n")
    block("include/constants/event_objects.h", "paletas", out["tag"],
          before="#define OBJ_EVENT_PAL_TAG_WHITE ")
    text = (GAME / "src/event_object_movement.c").read_text(encoding="utf-8")
    head = "static const struct SpritePalette sObjectEventSpritePalettes[] = {\n"
    block("src/event_object_movement.c", "paletas", out["palette"],
          before=text.split(head, 1)[1].split("\n", 1)[0] + "\n")


# --- Lugares del mapa ---------------------------------------------------------------------------

# Mapas a los que la base pone una sección compartida con otra región, o ninguna.
SECTION_OF_MAP = {
    "TwinleafTown_Haouse1": "MAPSEC_TWINLEAF_TOWN", "TwinleafTown_House2": "MAPSEC_TWINLEAF_TOWN",
    "IronIsland_House": "MAPSEC_IRON_ISLAND", "SunyshoreCity_VistaLighthouse": "MAPSEC_SUNYSHORE_CITY",
    "HearthomeCity_Flat1_F2": "MAPSEC_HEARTHOME_CITY", "HearthomeCity_Flat2_F2": "MAPSEC_HEARTHOME_CITY",
    "ResortArea_RibbonSyndicate_F2": "MAPSEC_RESORT_AREA",
}
SECTION_RENAME = {
    "MAPSEC_POKEMON_LEAGUE": "MAPSEC_SINNOH_POKEMON_LEAGUE", "MAPSEC_VICTORY_ROAD": "MAPSEC_SINNOH_VICTORY_ROAD",
    "MAPSEC_POKEMON_MANSION": "MAPSEC_SINNOH_POKEMON_MANSION", "MAPSEC_GALACTIC_HQ": "MAPSEC_SINNOH_ROCKET_HQ",
}
# Nombres en inglés que la base escribe mal o que cambian con la historia nueva.
SECTION_NAME = {
    "SUNNYSHORE CITY": "SUNYSHORE CITY", "ROUTE  219": "ROUTE 219", "FIGHT ARE": "FIGHT AREA",
    "MT CORONET": "MT. CORONET", "MT STARK": "STARK MOUNTAIN", "GALACTIC HQ": "ROCKET HQ",
}
# Los demás salen del glosario.
SECTION_SPANISH = {"LOST TOWER": "Torre Perdida", "ROCKET HQ": "Sede Rocket", "VICTORY ROAD": "Calle Victoria",
                   "POKEMON LEAGUE": "Liga Pokémon", "POKEMON MANSION": "Mansión Pokémon"}
SECTIONS = "src/data/region_map/region_map_sections.json"


def section(base, name, data):
    old = SECTION_OF_MAP.get(name, data["region_map_section"])
    return SECTION_RENAME.get(old, old)


def sections(base):
    """Añade de una vez las secciones de toda la región, para que su orden no dependa de las zonas."""
    import json
    ours = json.loads((GAME / SECTIONS).read_text(encoding="utf-8"))
    have = {s["id"] for s in ours["map_sections"]}
    theirs = {s["id"]: s for s in json.loads(base.read(SECTIONS))["map_sections"]}
    back = {v: k for k, v in SECTION_RENAME.items()}
    glossary = {}
    for line in (GAME / "tools/localization/glossary.tsv").read_text(encoding="utf-8").splitlines():
        cells = line.split("\t")
        if len(cells) > 2 and cells[0] == "lugar":
            glossary[cells[1].upper()] = cells[2]
    wanted = list(dict.fromkeys(section(base, m, base.map_json(m)) for m in base.maps))
    wanted.sort(key=lambda s: s in back)  # Las que cambian de nombre, al final: la última cierra el tramo
    if "MAPSEC_SINNOH_POKEMON_MANSION" in wanted:
        wanted.append(wanted.pop(wanted.index("MAPSEC_SINNOH_POKEMON_MANSION")))
    rows = []
    for new in wanted:
        if new in have:
            continue
        english = theirs[back.get(new, new)]["name"]
        english = SECTION_NAME.get(english, english)
        spanish = SECTION_SPANISH.get(english) or glossary.get(english.upper())
        if not spanish:
            raise SystemExit(f"Falta el nombre español de {english}")
        ours["map_sections"].append({"id": new, "name": english, "width": 0, "height": 0})
        rows.append(f"{SECTIONS}::{new}\t{english}\t{spanish}")
    if rows:
        (GAME / SECTIONS).write_text(json.dumps(ours, indent=2) + "\n", encoding="utf-8")
        path = GAME / "localization/es/carta_regional.tsv"
        path.write_text(path.read_text(encoding="utf-8").rstrip("\n") + "\n" + "\n".join(rows) + "\n", encoding="utf-8")
    return len(rows)


# --- Entrenadores -------------------------------------------------------------------------------

# Clases de la base que aquí tienen otro nombre. Las del Equipo Galaxia salen de entrenadores.tsv.
CLASSES = {"TRAINER_CLASS_ACE_TRAINER": "TRAINER_CLASS_COOLTRAINER", "TRAINER_CLASS_SCIENTIST": "TRAINER_CLASS_SCIENTIST_FRLG"}
# Dibujo de las clases que no tienen ningún entrenador en las otras regiones.
PICS = {
    ("TRAINER_CLASS_CYCLIST", "Male"): "Cycling Triathlete M",
    ("TRAINER_CLASS_ARTIST", "Male"): "Gentleman",
    ("TRAINER_CLASS_POKE_KID", "Female"): "School Kid F",
    ("TRAINER_CLASS_SOCIALITE", "Female"): "Beauty",
    ("TRAINER_CLASS_POLICEMAN", "Male"): "Officer",
    ("TRAINER_CLASS_SKIER", "Male"): "Cooltrainer M",
    ("TRAINER_CLASS_SKIER", "Female"): "Cooltrainer F",
    ("TRAINER_CLASS_WORKER", "Male"): "Engineer Frlg",
    ("TRAINER_CLASS_MAID", "Female"): "Lady",
    ("TRAINER_CLASS_BIRD_KEEPER", "Female"): "Pokemon Ranger F",
    ("TRAINER_CLASS_CHAMPION", "Female"): "Cooltrainer F",  # Cintia, hasta tener retrato con permiso.
}


def constant(prefix, value):
    """«Lass Frlg» y TRAINER_PIC_LASS_FRLG son lo mismo en un .party."""
    return value if value.startswith(prefix) else prefix + re.sub(r"\W+", "_", value).upper()


def trainers(base, ids):
    """Equipos de los entrenadores que ya tienen número. Los dibujos que faltan se cambian por el de
    su clase y sexo en Adventura Mundi."""
    source = base.read("src/data/trainers.party")
    opponents = base.read("include/constants/opponents.h")
    path = "src/data/trainers.party"
    ours = (GAME / path).read_text(encoding="utf-8")
    known = set(re.findall(r"\bTRAINER_(?:PIC|CLASS)_\w+", "".join(
        p.read_text(encoding="utf-8") for p in (GAME / "include/constants").glob("*trainer*.h"))))
    usual = {}
    for entry in re.split(r"^=== ", ours.split(f"/* BEGIN {MARK}")[0], flags=re.M)[1:]:
        field = dict(re.findall(r"^(Class|Pic|Gender): (.+?)\s*$", entry, re.M))
        if len(field) == 3:
            pics = usual.setdefault((constant("TRAINER_CLASS_", field["Class"]), field["Gender"]), {})
            pics[field["Pic"]] = pics.get(field["Pic"], 0) + 1
    with (GAME.parent / "docs/personal-edition/sinnoh/entrenadores.tsv").open(encoding="utf-8", newline="") as file:
        table = {row["entrenador"]: row for row in csv.DictReader(file, delimiter="\t")}
    rocket = {k: row["clase_rocket_propuesta"] for k, row in table.items() if row["clase_rocket_propuesta"] != "—"}
    rows, changed = [], []
    for old, entry in sorted(((k, v) for k, v in ids["trainers"].items() if v["id"] is not None), key=lambda x: x[1]["id"]):
        # La base da a algunos el nombre de otro: «#define TRAINER_ROARK_1 TRAINER_ROXANNE_1».
        party = re.search(rf"^#define {old}\s+(TRAINER_\w+)$", opponents, re.M)
        found = re.search(rf"^=== {party[1] if party else old} ===\n(.*?)(?=^=== |\Z)", source, re.M | re.S)
        if not found:
            raise SystemExit(f"{old} no tiene equipo en trainers.party de la base")
        body = re.sub(r"\n{3,}", "\n\n", found[1].strip("\n"))
        field = dict(re.findall(r"^(Class|Pic|Gender): (.+?)\s*$", body, re.M))
        kind = constant("TRAINER_CLASS_", field["Class"])
        kind = rocket.get(old, CLASSES.get(kind, kind))
        if kind not in known:
            raise SystemExit(f"{old}: falta aquí la clase {kind}")
        body = re.sub(r"^Class: .*$", f"Class: {kind}", body, flags=re.M)
        if constant("TRAINER_PIC_", field["Pic"]) not in known:
            pics = usual.get((kind, field["Gender"]))
            pic = max(pics, key=pics.get) if pics else PICS.get((kind, field["Gender"]))
            if pic is None:
                raise SystemExit(f"{old}: no hay dibujo para {kind}, {field['Gender']}")
            body = re.sub(r"^Pic: .*$", f"Pic: {pic}", body, flags=re.M)
            changed.append(f"{entry['name']}: {field['Pic']} -> {pic}")
        # Especies posteriores a la cuarta generación: «2. SPECIES_A (posterior a IV) → SPECIES_B».
        swaps = dict(re.findall(r"(SPECIES_\w+) \([^)]*\) → (SPECIES_\w+)", table[old]["sustituciones_propuestas"])) if old in table else {}
        body = re.sub(r"^SPECIES_\w+", lambda m: swaps.get(m[0], m[0]), body, flags=re.M)
        rows.append(f"=== {entry['name']} ===\n{body}\n")
    start, end = f"/* BEGIN {MARK} entrenadores */", f"/* END {MARK} entrenadores */"
    block_text = "\n".join([start, "", *rows, end]) + "\n"
    if start in ours:
        head, rest = ours.split(start, 1)
        ours = head + block_text + rest.split(end, 1)[1].lstrip("\n")
    else:
        ours = ours.rstrip("\n") + "\n\n" + block_text
    write(path, ours)
    return changed
