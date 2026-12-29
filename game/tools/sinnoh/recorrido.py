#!/usr/bin/env python3
"""Prepara el paseo de prueba por los mapas de Sinnoh que ya han llegado.

Calcula a pie, con las reglas del juego (test/overworld/ValidateReachability.py), un recorrido que
sale de la puerta de la primera casa y entra en todos los mapas a los que se llega andando. Lo
escribe en test/overworld/lua/sinnoh_recorrido.lua, y test/overworld/lua/SinnohWalk.lua lo anda en el
emulador casilla a casilla. Hay que repetirlo al traer una zona.
"""
import collections
import functools
import heapq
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


# Quien corta el paso hasta que una escena lo quita: su marca de escondido y la de la escena, que la
# prueba pone antes de salir.
GONE = {"FLAG_SINNOH_HIDE_PSYDUCK": "FLAG_SINNOH_PSYDUCK_GONE"}
# Puertas que guarda alguien hasta tener permiso o llave: también se abren antes de salir.
OPEN = ("FLAG_SINNOH_TEMPLE_OPEN", "FLAG_SINNOH_KEY_GALACTIC_KEY", "FLAG_SINNOH_HIDE_VALOR_COLLECTOR")
# Casillas que devuelven atrás a quien va a pie, sin la villa, sin pagar o sin el Pokémon que piden.
PUSH_BACK = ("_SNBikeOnly", "_SNAmityCheck", "_SNCounter", "_SNVillaDoor")
FLAG_BASE = 0x6780  # FLAG_SINNOH_BASE
DETOUR = 25  # Lo que cuesta, en pasos, pisar el paseo de alguien


def main():
    maps = json.loads((HERE / "importado.json").read_text(encoding="utf-8"))["maps"]
    data = {m: json.loads((GAME / "data/maps" / m / "map.json").read_text(encoding="utf-8")) for m in maps}
    ident = {d["id"]: m for m, d in data.items()}
    flags = {f["name"]: f["id"] for f in json.loads((HERE / "ids.json").read_text(encoding="utf-8"))["flags"].values()}
    groups = json.loads((GAME / "data/maps/map_groups.json").read_text(encoding="utf-8"))
    number = {m: (g, i) for g, name in enumerate(groups["group_order"]) for i, m in enumerate(groups[name])}

    reach = Reach(str(GAME))
    reach.locked = frozenset({"surf", "waterfall", "dive"})
    reach.maps_in = set(ident)
    # Nadie se aparta en el cálculo: las casillas con alguien se rodean.
    # Los árboles de Corte y las rocas de Golpe Roca no cuentan: la prueba los marca como ya quitados.
    reach.walls = {(d["id"], o["x"], o["y"]) for d in data.values() for o in d["object_events"]
                   if o["script"] not in ("EventScript_CutTree", "EventScript_RockSmash") and o["flag"] not in GONE}
    reach.walls |= {(d["id"], c["x"], c["y"]) for d in data.values() for c in d["coord_events"]
                    if c.get("script", "").endswith(PUSH_BACK)}

    # Quien va y viene por una fila no deja pasar a quien viene de frente: su paseo solo se pisa si no hay
    # otro camino cerca.
    patrol = set()
    for d in data.values():
        for o in d["object_events"]:
            kind = o["movement_type"].removeprefix("MOVEMENT_TYPE_WALK_")
            if kind in ("LEFT_AND_RIGHT", "RIGHT_AND_LEFT"):
                patrol |= {(d["id"], o["x"] + i, o["y"]) for i in range(-o["movement_range_x"], o["movement_range_x"] + 1)}
            elif kind in ("UP_AND_DOWN", "DOWN_AND_UP"):
                patrol |= {(d["id"], o["x"], o["y"] + i) for i in range(-o["movement_range_y"], o["movement_range_y"] + 1)}

    ground = behaviour_values(str(GAME))
    # Las cuestas de barro son para la bici.
    for mid in ident:
        width, _, cells = reach.cells.grids[mid]
        reach.walls |= {(mid, i % width, i // width) for i, cell in enumerate(cells) if cell[2] == ground["MB_MUDDY_SLOPE"]}
    arrow = {ground[f"MB_{n}_ARROW_WARP"]: KEY[n[0]] for n in ("NORTH", "SOUTH", "EAST", "WEST")}

    rails = {ground["MB_" + n] for n in ("ISOLATED_VERTICAL_RAIL", "ISOLATED_HORIZONTAL_RAIL", "VERTICAL_RAIL", "HORIZONTAL_RAIL")}
    doors = {ground["MB_ANIMATED_DOOR"], ground["MB_NON_ANIMATED_DOOR"]}
    # IsWarpMetatileBehavior, src/field_control_avatar.c, sin las puertas que se abren
    portals = {ground["MB_" + n] for n in ("NON_ANIMATED_DOOR", "LADDER", "UP_ESCALATOR", "DOWN_ESCALATOR", "LAVARIDGE_GYM_B1F_WARP",
                                         "LAVARIDGE_GYM_1F_WARP", "AQUA_HIDEOUT_WARP", "MT_PYRE_HOLE", "MOSSDEEP_GYM_WARP",
                                         "UP_RIGHT_STAIR_WARP", "UP_LEFT_STAIR_WARP", "DOWN_RIGHT_STAIR_WARP", "DOWN_LEFT_STAIR_WARP")}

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
        landing = reach.neighbour(*there, {("LEFT", "E"): "N", ("LEFT", "W"): "S", ("RIGHT", "W"): "N", ("RIGHT", "E"): "S"}[kind, d])
        if not landing:
            return ()
        block, _, floor = reach.cells.base(*landing)
        return None if block or floor in reach.rules.surfable else landing

    def leave(mid, x, y, elev, mode):
        """Dónde se queda quien llega por una puerta: de las que se abren y de las bocas de cueva se sale
        andando un paso hacia abajo."""
        if reach.cells.base(mid, x, y)[2] in doors:
            y += 1
            elev = elevation_after(elev, reach.cells.base(mid, x, y)[1], elev)
        return mid, x, y, elev, mode

    def through(mid, x, y):
        """La salida de una puerta que salta sola al pisarla, o None."""
        to = reach.warps.get(mid, {}).get((x, y))
        block, _, kind = reach.cells.base(mid, x, y)
        # Sobre otro suelo no salta: llena el ancho del felpudo, o es donde cae quien viene de un agujero.
        if to and block == 0 and kind in portals:
            return reach.arrival(*to)
        return None

    def slide(state, d):
        """En el hielo se sigue hasta que algo para o hasta pisar suelo firme."""
        for _ in range(200):
            if reach.cells.base(*state[:3])[2] != ground["MB_ICE"]:
                break
            there = reach.neighbour(*state[:3], d)
            after = next((n for n in reach.moves(state) if n[:3] == there), None) if there else None
            if after is None:
                break
            state = after
        return state

    def walk(nxt, key):
        to = through(*nxt[:3])
        return (leave(*to), "W" + key) if to else (nxt, key)

    def steps(state):
        mid, x, y, elev, mode = state
        slopes = {d: on_stairs(mid, x, y, d) for d in DIRS}
        changed = {reach.neighbour(mid, x, y, d) for d, to in slopes.items() if to is not None}
        for d, to in slopes.items():
            if to and to not in reach.walls:
                yield walk(to + (elevation_after(reach.cells.base(mid, x, y)[1], reach.cells.base(*to)[1], elev), mode), KEY[d])
        beside = {}
        for d in DIRS:
            for place in (two(reach, mid, x, y, d), reach.neighbour(mid, x, y, d)):
                if place:
                    beside[place] = KEY[d]
        for nxt in reach.moves(state):
            cell = reach.cells.base(*nxt[:3])
            if cell[2] in rails and not (cell[1] == 15 and elev <= 3):
                continue  # el puente estrecho es para la bici acrobática; a pie se pasa por debajo
            if arrow.get(reach.cells.base(mid, x, y)[2]) == beside.get(nxt[:3], 0) and (x, y) in reach.warps.get(mid, {}):
                continue  # hacia donde señala la flecha se cambia de mapa
            if nxt[:3] in beside and nxt[:3] not in changed:
                key = beside[nxt[:3]]
                yield walk(slide(nxt, next(d for d in DIRS if KEY[d] == key)), key)
        warps = reach.warps.get(mid, {})
        kind = reach.cells.base(mid, x, y)[2]
        if (x, y) in warps and kind in arrow:
            yield leave(*reach.arrival(*warps[x, y])), "W" + arrow[kind]
        if (x, y - 1) in warps and reach.cells.base(mid, x, y - 1)[2] == ground["MB_ANIMATED_DOOR"]:
            yield leave(*reach.arrival(*warps[x, y - 1])), "WU"

    warp = data[ident[START]]["warp_events"][0]
    here = reach.arrival(START, warp["x"], warp["y"] + 1)
    here = here[:3] + (3, FOOT) if here[3] == 0 else here
    first, tour, left = here, [], set(ident) - {START}

    @functools.cache
    def reached(begin):
        """Los mapas que se andan desde ahí."""
        seen, queue = {begin}, collections.deque([begin])
        while queue:
            for nxt, _ in steps(queue.popleft()):
                if nxt not in seen and nxt[4] == FOOT:
                    seen.add(nxt)
                    queue.append(nxt)
        return frozenset(s[0] for s in seen)

    def jump():
        """El salto que más mapas nuevos abre: (casilla, cuántos)."""
        best, covered = (None, 0), set()
        for mid in sorted(left):
            if mid in covered or not data[ident[mid]]["warp_events"]:
                continue
            begin = max((leave(*reach.arrival(mid, w["x"], w["y"])) for w in data[ident[mid]]["warp_events"]),
                        key=lambda s: len(list(steps(s))))
            new = reached(begin) & left
            covered |= new
            if len(new) > best[1]:
                best = (begin, len(new))
        return best

    jumps, homes = [], [first]
    while left:
        parent, cost, goal = {here: None}, {here: 0}, None
        queue, order = [(0, 0, here)], 0
        while queue:
            so_far, _, state = heapq.heappop(queue)
            if so_far > cost[state]:
                continue
            if state[0] in left:
                goal = state
                break
            for nxt, key in steps(state):
                price = so_far + (DETOUR if nxt[:3] in patrol else 1)
                if nxt[4] != FOOT or price >= cost.get(nxt, price + 1):
                    continue
                parent[nxt], cost[nxt] = (state, key), price
                order += 1
                heapq.heappush(queue, (price, order, nxt))
        if goal is None:
            # Aquí se acaba lo que se anda: hace falta Surf, la bici, un barco o una escena.
            here, count = jump()
            if here is None:
                break
            tour.append(("J", here[:3]))
            homes.append(here)
            jumps.append(f"SALTO a {ident[here[0]]} {here[1]},{here[2]}: {count} mapas")
            left.discard(here[0])
            continue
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
              "  gone = { " + ", ".join(str(FLAG_BASE + flags[f]) for f in (*GONE.values(), *OPEN)) + " }, -- " + ", ".join((*GONE.values(), *OPEN)),
              "  -- J es un salto. Tecla (W es una puerta, y detrás hacia dónde se empuja, si hay que empujar) y dónde hay que estar después: mapa, x, y", "  steps = {"]
    lines += [f'    {{ "{key}", {index[p[0]]}, {p[1]}, {p[2]} }},' for key, p in tour]
    lines += ["  },", "}", ""]
    OUT.write_text("\n".join(lines), encoding="utf-8")
    print(f"{len(maps) - len(left)} de {len(maps)} mapas andados, {len(tour)} pasos, {len(jumps)} saltos")
    print("\n".join(jumps))
    for mid in sorted(left):
        print(f"SIN CAMINO {ident[mid]}")

    # Sitios a los que se llega y de los que ya no se puede volver al principio.
    back, queue = {h: [] for h in homes}, list(homes)
    while queue:
        state = queue.pop()
        for nxt, _ in steps(state):
            if nxt[4] == FOOT:
                if nxt not in back:
                    back[nxt] = []
                    queue.append(nxt)
                back[nxt].append(state)
    home, queue = set(homes), list(homes)
    while queue:
        for state in back[queue.pop()]:
            if state not in home:
                home.add(state)
                queue.append(state)
    traps = collections.defaultdict(set)
    for state in back.keys() - home:
        traps[state[0]].add(state[1:3])
    for mid, places in sorted(traps.items()):
        print(f"SIN SALIDA {ident[mid]}: {len(places)} casillas, {sorted(places)[:6]}")


def two(reach, mid, x, y, d):
    """La casilla de detrás de un bordillo."""
    one = reach.neighbour(mid, x, y, d)
    return reach.neighbour(*one, d) if one else None


if __name__ == "__main__":
    main()
