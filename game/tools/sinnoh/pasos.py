"""Los pasos que puede dar el jugador, con las reglas del juego (test/overworld/ValidateReachability.py).

Lo usan recorrido.py, que prepara el paseo por todos los mapas, y camino.py, que busca por dónde ir mientras
se juega la partida de prueba.
"""
import sys

from base import GAME

sys.path.insert(0, str(GAME / "test/overworld"))
from ValidateBorderTerrain import behaviour_values  # noqa: E402
from ValidateReachability import DIRS, elevation_after  # noqa: E402

KEY = {"N": "U", "S": "D", "W": "L", "E": "R"}


def make_steps(reach, maps):
    """Devuelve steps(estado), que da cada estado siguiente con su tecla, y leave(...), dónde se queda quien
    llega por una puerta. Un estado es (mapa, x, y, altura, modo). maps son los mapas por los que se anda."""
    ground = behaviour_values(str(GAME))
    reach.bike = False  # si va en bici y puede pasar por los puentes estrechos
    # Las cuestas de barro son para la bici.
    for mid in maps:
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

    spin = {ground["MB_SPIN_" + n]: d for n, d in (("UP", "N"), ("DOWN", "S"), ("LEFT", "W"), ("RIGHT", "E"))}

    def slide(state, d):
        """En el hielo se sigue hasta que algo para o hasta pisar suelo firme. Las flechas del suelo llevan a
        quien las pisa hasta un panel de parada, otra flecha o algo que lo pare."""
        spinning = False
        for _ in range(200):
            floor = reach.cells.base(*state[:3])[2]
            if floor in spin:
                d, spinning = spin[floor], True
            elif floor == ground["MB_STOP_SPINNING"] or floor != ground["MB_ICE"] and not spinning:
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
            if cell[2] in rails and not reach.bike and not (cell[1] == 15 and elev <= 3):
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
    return steps, leave


def two(reach, mid, x, y, d):
    """La casilla de detrás de un bordillo."""
    one = reach.neighbour(mid, x, y, d)
    return reach.neighbour(*one, d) if one else None
