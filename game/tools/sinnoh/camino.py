#!/usr/bin/env python3
"""Busca por dónde ir mientras se juega la partida de prueba (test/overworld/lua/SinnohCampaign.lua).

La prueba lo deja abierto y le manda una pregunta por línea en la entrada. La respuesta sale en el archivo que
diga la pregunta. Cuenta con lo que hay en la partida en ese momento: las marcas que esconden a la gente, el
suelo del mapa actual con los cambios de los guiones y las casillas que la prueba ha encontrado ocupadas.

Pregunta, en JSON:
    out     archivo de la respuesta
    at      [grupo, número, x, y, altura, modo]
    to      [mapa, x, y]
    near    si basta con llegar a una casilla de al lado
    marks   las marcas de Sinnoh, en hexadecimal
    grid    el suelo del mapa actual, en hexadecimal, o nada
    walls   [[mapa, x, y], ...]
    people  [[número, x, y], ...], dónde está la gente del mapa actual que se ve
    bike    si va en bici y puede pasar por los puentes estrechos
    free    si se da por hecho que se aparta quien tenga marca de escondido
O solo out y maps, para la lista de mapas: «nombre grupo número».
Respuesta: una línea «tecla grupo número x y» por paso, o «SIN CAMINO».
"""
import heapq
import json
import os
import sys

from base import GAME, HERE
from pasos import make_steps
from recorrido import PUSH_BACK

sys.path.insert(0, str(GAME / "test/overworld"))
from ValidateReachability import FOOT, SURF, Reach  # noqa: E402

# Lo que se quita con un movimiento, y su medalla de Sinnoh (src/field_move.c), contando desde 0
OBSTACLES = {"EventScript_CutTree": 1, "EventScript_RockSmash": 0}
SURF_BADGE, WATERFALL_BADGE = 4, 7
BADGES = 0x4F8  # FLAG_SINNOH_BADGE_1 - FLAG_SINNOH_BASE
# El control del carril bici solo para a quien entra: el del norte, hacia abajo, y el del sur, hacia arriba.
BIKE = {"Route206_North_EventScript_SNBikeOnly": "D", "Route206_South_EventScript_SNBikeOnly": "U"}
# El paseo empieza en el Frente de Batalla de Hoenn.
FRONTIER = "BattleFrontier_"
OBSTACLE_COST = 25  # Lo que cuesta, en pasos, quitar un árbol o una roca


def main():
    groups = json.loads((GAME / "data/maps/map_groups.json").read_text(encoding="utf-8"))
    number = {m: (g, i) for g, name in enumerate(groups["group_order"]) for i, m in enumerate(groups[name])}
    data = {m: json.loads((GAME / "data/maps" / m / "map.json").read_text(encoding="utf-8")) for m in number}
    data = {m: d for m, d in data.items() if d.get("region") == "REGION_SINNOH" or m.startswith(FRONTIER)}
    ident = {d["id"]: m for m, d in data.items()}
    by_number = {number[m]: d["id"] for m, d in data.items()}
    flags = {f["name"]: f["id"] for f in json.loads((HERE / "ids.json").read_text(encoding="utf-8"))["flags"].values()}

    reach = Reach(str(GAME))
    reach.locked = frozenset({"dive"})
    reach.maps_in = set(ident)
    # Al Lago Valor se entra por una salida que pone el guion de la orilla (setdynamicwarp).
    shore, lake = (data[m]["warp_events"] for m in ("ValorLakefront", "LakeValor"))
    for w in shore:
        if w["dest_map"] == "MAP_DYNAMIC":
            reach.warps.setdefault("MAP_VALOR_LAKEFRONT", {})[w["x"], w["y"]] = ("MAP_LAKE_VALOR", lake[0]["x"], lake[0]["y"])
    steps, _ = make_steps(reach, ident)
    always = reach.walls | {(d["id"], c["x"], c["y"]) for d in data.values() for c in d["coord_events"]
                            if c.get("script", "").endswith(PUSH_BACK) and c["script"] not in BIKE}
    gates = {(d["id"], c["x"], c["y"]): BIKE[c["script"]] for d in data.values() for c in d["coord_events"]
             if c.get("script") in BIKE}
    falls = reach.rules.waterfall

    def moves(state):
        yield from steps(state)
        mid, x, y, elev, mode = state
        up = reach.neighbour(mid, x, y, "N")
        if mode == SURF and "waterfall" not in reach.locked and up and reach.cells.base(*up)[2] == falls:
            while up and reach.cells.base(*up)[2] == falls:
                up = reach.neighbour(*up, "N")
            if up:
                yield up + (reach.cells.base(*up)[1], SURF), "U"

    def search(ask):
        marks = bytes.fromhex(ask["marks"])
        g, n, x, y, elev, mode = ask["at"]
        here = by_number[g, n]
        price, walls = {}, set(always)
        reach.bike = ask.get("bike", False)

        def badge(i):
            return marks[(BADGES + i) // 8] >> (BADGES + i) % 8 & 1

        moved = {i: (x, y) for i, x, y in ask.get("people", ())}
        for d in data.values():
            for i, o in enumerate(d["object_events"], 1):
                place = (d["id"], *(moved.get(i) if d["id"] == here and i in moved else (o["x"], o["y"])))
                flag = flags.get(o["flag"])
                if flag is not None and marks[flag // 8] >> flag % 8 & 1:
                    continue
                if o["script"] in OBSTACLES and badge(OBSTACLES[o["script"]]):
                    price[place] = OBSTACLE_COST
                elif not (ask.get("free") and o["flag"] != "0"):
                    walls.add(place)
        walls |= {(data[m]["id"], a, b) for m, a, b in ask["walls"]}
        modes = (FOOT, SURF) if badge(SURF_BADGE) or mode == SURF else (FOOT,)
        reach.locked = frozenset({"dive"} if badge(WATERFALL_BADGE) else {"dive", "waterfall"})
        goal = (data[ask["to"][0]]["id"], ask["to"][1], ask["to"][2])
        goals = {goal}
        if ask.get("near"):
            goals = {(goal[0], goal[1] + a, goal[2] + b) for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0))} - walls
        else:
            walls.discard(goal)
        reach.walls = walls
        saved = reach.cells.grids[here]
        if ask.get("grid"):
            layout = reach.world.layouts[reach.world.maps[here]["layout"]]
            raw = bytes.fromhex(ask["grid"])
            blocks = [raw[i] | raw[i + 1] << 8 for i in range(0, len(raw), 2)]
            assert len(blocks) == len(saved[2]), (here, len(blocks), len(saved[2]))
            reach.cells.grids[here] = (saved[0], saved[1], [reach.cells.decode(layout, b) for b in blocks])
        try:
            start = (here, x, y, elev, mode)
            parent, cost, queue, order = {start: None}, {start: 0}, [(0, 0, start)], 0
            while queue:
                so_far, _, state = heapq.heappop(queue)
                if so_far > cost[state]:
                    continue
                if state[:3] in goals:
                    path = []
                    while parent[state]:
                        before, key = parent[state]
                        path.append((key, *number[ident[state[0]]], state[1], state[2]))
                        state = before
                    return path[::-1]
                for nxt, key in moves(state):
                    total = so_far + price.get(nxt[:3], 1)
                    if gates.get(nxt[:3]) == key[-1]:
                        continue
                    if nxt[4] in modes and total < cost.get(nxt, total + 1):
                        parent[nxt], cost[nxt] = (state, key), total
                        order += 1
                        heapq.heappush(queue, (total, order, nxt))
            return None
        finally:
            reach.cells.grids[here] = saved

    for line in sys.stdin:
        ask = json.loads(line)
        try:
            if "maps" in ask:
                path = [(m, *number[m]) for m in data]
            else:
                path = search(ask)
            text = "SIN CAMINO\n" if path is None else "".join(" ".join(map(str, p)) + "\n" for p in path) + "FIN\n"
        except Exception as error:  # la prueba tiene que recibir respuesta
            text = f"ERROR {error!r}\n"
        with open(ask["out"] + ".tmp", "w", encoding="utf-8") as out:
            out.write(text)
        os.replace(ask["out"] + ".tmp", ask["out"])


if __name__ == "__main__":
    main()
