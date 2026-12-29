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

from pasos import make_steps

sys.path.insert(0, str(GAME / "test/overworld"))
from ValidateReachability import FOOT, Reach  # noqa: E402

OUT = GAME / "test/overworld/lua/sinnoh_recorrido.lua"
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

    steps, leave = make_steps(reach, ident)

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


if __name__ == "__main__":
    main()
