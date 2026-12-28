#!/usr/bin/env python3
"""Prepara el paseo de prueba por los mapas de Sinnoh que ya han llegado.

Calcula a pie, con las reglas del juego (test/overworld/ValidateReachability.py), un recorrido que
sale de la puerta de la primera casa y entra en todos los mapas a los que se llega andando. Lo
escribe en test/overworld/lua/sinnoh_recorrido.lua, y test/overworld/lua/SinnohWalk.lua lo anda en el
emulador casilla a casilla. Hay que repetirlo al traer una zona.
"""
import collections
import json
import sys
from pathlib import Path

from base import GAME, HERE

sys.path.insert(0, str(GAME / "test/overworld"))
from ValidateBorderTerrain import behaviour_values  # noqa: E402
from ValidateReachability import DIRS, FOOT, Reach, elevation_after  # noqa: E402

OUT = GAME / "test/overworld/lua/sinnoh_recorrido.lua"
KEY = {"N": "U", "S": "D", "W": "L", "E": "R"}
START = "MAP_TWINLEAF_TOWN"


def main():
    maps = json.loads((HERE / "importado.json").read_text(encoding="utf-8"))["maps"]
    data = {m: json.loads((GAME / "data/maps" / m / "map.json").read_text(encoding="utf-8")) for m in maps}
    ident = {d["id"]: m for m, d in data.items()}
    groups = json.loads((GAME / "data/maps/map_groups.json").read_text(encoding="utf-8"))
    number = {m: (g, i) for g, name in enumerate(groups["group_order"]) for i, m in enumerate(groups[name])}

    reach = Reach(str(GAME))
    reach.locked = frozenset({"surf", "waterfall", "dive"})
    reach.maps_in = set(ident)
    # Nadie se aparta en el cálculo: las casillas con alguien se rodean.
    # Los árboles de Corte y las rocas de Golpe Roca no cuentan: la prueba los marca como ya quitados.
    reach.walls = {(d["id"], o["x"], o["y"]) for d in data.values() for o in d["object_events"]
                   if o["script"] not in ("EventScript_CutTree", "EventScript_RockSmash")}
    # Al Camino de Bicis no se pasa a pie.
    reach.walls |= {(d["id"], c["x"], c["y"]) for d in data.values() for c in d["coord_events"]
                    if c.get("script", "").endswith("_SNBikeOnly")}

    ground = behaviour_values(str(GAME))
    arrow = {ground[f"MB_{n}_ARROW_WARP"]: KEY[n[0]] for n in ("NORTH", "SOUTH", "EAST", "WEST")}

    def push(mid, x, y):
        """Hacia dónde hay que empujar para usar la puerta: arriba si está delante, o según la flecha del suelo."""
        if (x, y) not in reach.warps.get(mid, {}):
            return "U"
        return arrow.get(reach.cells.base(mid, x, y)[2], "D")

    # Escaleras de lado: al cruzarlas de este a oeste se anda en diagonal (GetSidewaysStairsCollision).
    stair = {ground[f"MB_SIDEWAYS_STAIRS_{side}_SIDE{part}"]: (side, part)
             for side in ("LEFT", "RIGHT") for part in ("", "_TOP", "_BOTTOM")}

    def on_stairs(mid, x, y, d):
        """None si no hay escalera de lado, () si no deja pasar y, si no, la casilla a la que se llega."""
        there = reach.neighbour(mid, x, y, d)
        if not there:
            return None
        before, after = reach.cells.base(mid, x, y)[2], reach.cells.base(*there)[2]
        side, part = stair.get(before, (None, None))
        to_side, to_part = stair.get(after, (None, None))
        if side is None and to_side is None:
            return None
        if ((to_part == "_TOP" and d == {"LEFT": "E", "RIGHT": "W"}[to_side])
                or (to_part == "_BOTTOM" and d in ({"LEFT": "W", "RIGHT": "E"}[to_side], "S"))
                or (part == "_TOP" and d == "N") or (part != "_TOP" and to_part == "_TOP" and d == "S")
                or (part != "_BOTTOM" and to_part == "_BOTTOM" and d == "N")):
            return ()
        if d in "NS":
            return None
        if to_part in ("", "_BOTTOM"):
            kind = None if d == {"LEFT": "W", "RIGHT": "E"}[to_side] and before != after else to_side
        else:
            kind = side if side and d == {"LEFT": "W", "RIGHT": "E"}[side] and before != after else None
        if kind is None:
            return None
        return reach.neighbour(*there, {("LEFT", "E"): "N", ("LEFT", "W"): "S", ("RIGHT", "W"): "N", ("RIGHT", "E"): "S"}[kind, d]) or ()

    def steps(state):
        mid, x, y, elev, mode = state
        warps = reach.warps.get(mid, {})
        slopes = {d: on_stairs(mid, x, y, d) for d in DIRS}
        changed = {reach.neighbour(mid, x, y, d) for d, to in slopes.items() if to is not None}
        for d, to in slopes.items():
            if to and to not in reach.walls:
                yield to + (elevation_after(reach.cells.base(mid, x, y)[1], reach.cells.base(*to)[1], elev), mode), KEY[d]
        for nxt in reach.moves(state):
            if nxt[:3] in changed:
                continue
            key = next((KEY[d] for d in DIRS
                        if any(p and p == nxt[:3] for p in (reach.neighbour(mid, x, y, d),
                                                            two(reach, mid, x, y, d)))), None)
            by_warp = any(w in warps and nxt[:3] == tuple(warps[w]) for w in ((x, y), (x, y - 1)))
            yield nxt, ("W" + push(mid, x, y) if by_warp and (key is None or nxt[0] != mid) else key)

    warp = data[ident[START]]["warp_events"][0]
    here = reach.arrival(START, warp["x"], warp["y"] + 1)
    here = here[:3] + (3, FOOT) if here[3] == 0 else here
    first, tour, left = here, [], set(ident) - {START}
    while left:
        parent, queue, goal = {here: None}, collections.deque([here]), None
        while queue and goal is None:
            state = queue.popleft()
            for nxt, key in steps(state):
                if nxt in parent or nxt[4] != FOOT:
                    continue
                parent[nxt] = (state, key)
                if nxt[0] in left:
                    goal = nxt
                    break
                queue.append(nxt)
        if goal is None:
            break
        path, state = [], goal
        while parent[state]:
            state, key = parent[state]
            path.append((key, state))
        here = goal
        end = goal
        for key, before in path:
            tour.append((key, end[:3]))
            end = before
        tour[len(tour) - len(path):] = tour[len(tour) - len(path):][::-1]
        left.discard(goal[0])

    lines = ["-- NO EDITAR A MANO. Lo escribe tools/sinnoh/recorrido.py", "return {", "  maps = {"]
    index = {}
    for m in maps:
        g, n = number[m]
        index[data[m]["id"]] = len(index) + 1
        warps = data[m]["warp_events"]
        lines.append(f'    {{ name = "{m}", grp = {g}, num = {n}, warps = {len(warps)} }},')
    lines += ["  },", f"  start = {{ {index[first[0]]}, {first[1]}, {first[2]} }},",
              "  -- Tecla (W es una puerta, y detrás hacia dónde se empuja) y dónde hay que estar después: mapa, x, y", "  steps = {"]
    lines += [f'    {{ "{key}", {index[p[0]]}, {p[1]}, {p[2]} }},' for key, p in tour]
    lines += ["  },", "}", ""]
    OUT.write_text("\n".join(lines), encoding="utf-8")
    print(f"{len(maps) - len(left)} de {len(maps)} mapas a pie, {len(tour)} pasos")
    for mid in sorted(left):
        print(f"SIN CAMINO {ident[mid]}")


def two(reach, mid, x, y, d):
    """La casilla de detrás de un bordillo."""
    one = reach.neighbour(mid, x, y, d)
    return reach.neighbour(*one, d) if one else None


if __name__ == "__main__":
    main()
