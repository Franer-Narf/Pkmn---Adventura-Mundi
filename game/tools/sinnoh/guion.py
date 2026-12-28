"""Quita de los mapas de la base la historia del Equipo Galaxia y los guiones que nadie usa.

La historia de Adventura Mundi es otra (docs/personal-edition/SINNOH.md, parte 3), y sus escenas se
escriben a mano después. De cada mapa se quitan:

  - Los personajes de aquella historia. Los esbirros que combaten pasan a ser del Team Rocket.
  - Las escenas que saltan solas con el avance de la historia o que mueven a uno de ellos.
  - Lo que preparaba a esos personajes al entrar en el mapa.
  - Los guiones, movimientos y textos a los que ya no llega nadie.

Lo que dicen los demás según el avance se conserva: `VAR_SINNOH_STORY` sigue valiendo lo mismo.
"""
import re

from base import STRING_OR_COMMENT

PEOPLE = {"OBJ_EVENT_GFX_SINNOH_" + p for p in (
    "BARRY", "ROWAN", "DAWN", "LUCAS", "LOOKER", "CYNTHIA", "CYRUS", "MARS", "JUPITER", "SATURN", "CHARON",
    "GALAXY_GRUNT_M", "GALAXY_GRUNT_F")}
# Los esbirros que combaten o vigilan en un sitio fijo pasan a ser del Team Rocket. En los lagos no
# queda ninguno (S-20).
ROCKET = {"OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_M": "OBJ_EVENT_GFX_ROCKET_M",
          "OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_F": "OBJ_EVENT_GFX_ROCKET_F"}
STORY_VARS = {"VAR_SINNOH_STORY", "VAR_SINNOH_HAS_POKEMON", "VAR_SINNOH_LOOKER"}
LABEL = re.compile(r"^([A-Za-z_]\w*)::?(?=\s|$)")
COUNTERPART = re.compile(r"setvar (VAR_OBJ_GFX_ID_\w), OBJ_EVENT_GFX_SINNOH_(?:DAWN|LUCAS)\b")
WORD = re.compile(r"\b[A-Za-z_]\w*\b")
# Abre el menú POKéMON con el inicial de Sinnoh. Aquí el jugador llega con su equipo.
OPENS_MENU = "Sinnoh_EventScript_SetPokemonMenu"
# Escenas que hay que nombrar: la primera no mueve a nadie, y en la otra Serbal entra a mitad de un guion que se queda.
SCENES = {"TwinleafTown_MainHouse_2F_EventScript_TV", "EternaCity_GalacticBuilding_RotomsRoom_EventScript_SNRowan"}
# Tras una de estas órdenes no se sigue leyendo.
STOPS = {"end", "return", "goto", "gotostd", "step_end", "pokemartlistend", "killscript", "endram"}
# Órdenes que no cambian nada por sí solas.
HARMLESS = {"end", "return", "goto", "call", "checkplayergender", "checkitem", "getplayerxy", "switch", "case",
            "compare", ""} | {f"{a}_if_{b}" for a in ("goto", "call")
                              for b in ("eq", "ne", "lt", "le", "gt", "ge", "set", "unset", "defeated")}


def code(line):
    return STRING_OR_COMMENT.sub("", line).strip()


class Script:
    """Un scripts.inc partido por etiquetas."""

    def __init__(self, text):
        self.head, self.blocks, self.order = [], {}, []
        current = self.head
        for line in text.splitlines():
            if re.match(r"\s*\.(?:equ|set)\b", line):
                self.head.append(line)
                continue
            found = LABEL.match(line)
            if found:
                # Lo que prepara una etiqueta (alineación y comentarios) va con ella.
                carry = []
                while current is not self.head and current and (not code(current[-1]) or code(current[-1]).startswith(".align")):
                    carry.insert(0, current.pop())
                current = [*carry, line]
                self.blocks[found[1]] = current
                self.order.append(found[1])
            else:
                current.append(line)

    def stops(self, label):
        lines = [l for l in self.blocks[label] if code(l) and not LABEL.match(l)]
        if not lines:
            return False
        last, word = lines[-1], code(lines[-1]).split()[0]
        return (word in STOPS or (word == ".string" and last.rstrip().endswith('$"'))
                or bool(re.match(r"\s*\.(?:byte|2byte) (?:0|ITEM_NONE|LIST_END)\b", last)))

    def links(self):
        """Etiquetas que nombra cada una, más la siguiente si se cae en ella."""
        out = {}
        for i, label in enumerate(self.order):
            words = set(WORD.findall("\n".join(code(l) for l in self.blocks[label]))) - {label}
            if not self.stops(label) and i + 1 < len(self.order):
                words.add(self.order[i + 1])
            out[label] = words
        return out

    def text(self, keep=None):
        lines = list(self.head)
        for label in self.order:
            if keep is None or label in keep:
                lines += self.blocks[label]
        return re.sub(r"\n{3,}", "\n\n", "\n".join(lines)).strip("\n") + "\n"


def reach(links, start):
    seen, todo = set(), [s for s in start if s in links]
    while todo:
        label = todo.pop()
        if label not in seen:
            seen.add(label)
            todo += [w for w in links[label] if w in links and w not in seen]
    return seen


def strip_map(data, script):
    """Quita la historia de un mapa. Cambia `data` y `script`."""
    links = script.links()
    everything = "\n".join(code(l) for b in script.blocks.values() for l in b)
    counterpart = {f"OBJ_EVENT_GFX_VAR_{v[-1]}" for v in COUNTERPART.findall(everything)}
    objects = data.get("object_events") or []
    for o in objects:
        if (o["graphics_id"] in ROCKET and not data["name"].startswith("Lake")
                and (o["trainer_type"] == "TRAINER_TYPE_NORMAL" or o["flag"] == "0")):
            o["graphics_id"] = ROCKET[o["graphics_id"]]
    gone = [o for o in objects if o["graphics_id"] in PEOPLE | counterpart]
    left = [o for o in objects if o not in gone]
    data["object_events"] = left
    names = {o["local_id"] for o in gone if o.get("local_id")}
    flags = {o["flag"] for o in gone} - {o["flag"] for o in left} - {"0"}

    def moves_them(label):
        return any(names & links[l] for l in reach(links, [label]))

    data["coord_events"] = [e for e in data.get("coord_events") or []
                            if e.get("var") not in STORY_VARS and not moves_them(e.get("script"))]

    row = re.compile(r"\s*map_script_2 (\w+), \w+, (\w+)")
    header = re.compile(r"\s*map_script (MAP_SCRIPT_\w+), (\w+)")
    empty = set()
    for label, lines in script.blocks.items():
        rows = [l for l in lines if row.match(l)]
        if rows:
            kept = [l for l in rows if row.match(l)[1] not in STORY_VARS and row.match(l)[2] not in SCENES
                    and not moves_them(row.match(l)[2])]
            script.blocks[label] = [l for l in lines if l not in rows or l in kept]
            if not kept:
                empty.add(label)
        else:
            script.blocks[label] = [
                l for l in lines
                if not COUNTERPART.search(code(l)) and OPENS_MENU not in code(l)
                and not (code(l).startswith(("goto_if", "call_if")) and code(l).split()[-1] in SCENES)
                and not (code(l).split()[:1] in (["setflag"], ["clearflag"]) and code(l).split()[-1] in flags)]

    links = script.links()

    def useless(label):
        return all(not code(l) or LABEL.match(l) or code(l).split()[0] in HARMLESS
                   for b in reach(links, [label]) for l in script.blocks[b])

    # Llamadas de la entrada al mapa que ya no preparan nada.
    entries = [m[2] for b in script.blocks.values() for l in b
               if (m := header.match(l)) and m[1] == "MAP_SCRIPT_ON_TRANSITION" and m[2] in links]
    for label in reach(links, entries):
        script.blocks[label] = [
            l for l in script.blocks[label]
            if not (code(l).startswith("call") and code(l).split()[-1] in links and useless(code(l).split()[-1]))]

    for label, lines in script.blocks.items():
        script.blocks[label] = [
            l for l in lines if not (header.match(l) and (
                header.match(l)[2] in empty
                or header.match(l)[1] == "MAP_SCRIPT_ON_TRANSITION" and header.match(l)[2] in links
                and useless(header.match(l)[2])))]
    return names


def strip(maps):
    """`maps` es {nombre: (json, texto)} de toda la región. Devuelve lo mismo, ya limpio."""
    scripts = {name: Script(text) for name, (_, text) in maps.items()}
    names = {name: strip_map(data, scripts[name]) for name, (data, _) in maps.items()}
    links = {}
    for script in scripts.values():
        links.update(script.links())
    start = set()
    for name, (data, _) in maps.items():
        start.add(f"{name}_MapScripts")
        for kind in ("object_events", "coord_events", "bg_events"):
            start |= {e["script"] for e in data.get(kind) or [] if e.get("script")}
    keep = reach(links, start)
    out, review = {}, {}
    for name, (data, _) in maps.items():
        # Alguien que se queda todavía mueve a uno de los que se van. Esas órdenes quedan comentadas y
        # la escena, sin él: la rehace CL-7.
        broken = sorted(l for l in scripts[name].order if l in keep and names[name] & links[l])
        for label in broken:
            scripts[name].blocks[label] = [
                f"\t@ PENDIENTE CL-7: {l.strip()}" if names[name] & set(WORD.findall(code(l))) else l
                for l in scripts[name].blocks[label]]
        if broken:
            review[name] = broken
        out[name] = data, scripts[name].text(keep)
    return out, review
