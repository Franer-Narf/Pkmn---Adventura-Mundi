"""Quien pasea de un lado a otro solo da la vuelta al llegar a su límite. En la base algunos lo tienen
detrás de una pared: chocan con ella y se quedan ahí para siempre, a veces en el único paso. Aquí el
límite pasa a ser la última casilla libre.
"""
import json
import re
import sys

from base import GAME

sys.path.insert(0, str(GAME / "test/overworld"))
from ValidateReachability import Reach  # noqa: E402

STEP = {"UP": (0, -1, "y"), "DOWN": (0, 1, "y"), "LEFT": (-1, 0, "x"), "RIGHT": (1, 0, "x")}
WALK = re.compile(r'"MOVEMENT_TYPE_WALK_(UP|DOWN|LEFT|RIGHT)_AND_(UP|DOWN|LEFT|RIGHT)"')


def limit(maps):
    """Corrige los map.json de esos mapas y devuelve qué ha cambiado."""
    grids, changed = Reach(str(GAME)).cells.grids, []
    for name in maps:
        path = GAME / "data/maps" / name / "map.json"
        text = path.read_text(encoding="utf-8")
        data = json.loads(text)
        width, height, cells = grids[data["id"]]

        def room(event, side):
            dx, dy, _ = STEP[side]
            x, y, count = event["x"], event["y"], 0
            level = cells[y * width + x][1]
            while (0 <= x + dx < width and 0 <= y + dy < height and cells[(y + dy) * width + x + dx][0] == 0
                   and cells[(y + dy) * width + x + dx][1] in (0, 15, level)):
                x, y, count = x + dx, y + dy, count + 1
            return count

        for event in data["object_events"]:
            walk = WALK.fullmatch(f'"{event["movement_type"]}"')
            if not walk:
                continue
            first, second = walk.groups()
            axis = f"movement_range_{STEP[first][2]}"
            free = room(event, first)
            if 0 < event[axis] <= free:
                continue
            if free == 0:  # Empieza pegado a la pared: sale hacia el otro lado.
                first, second, free = second, first, room(event, second)
                event["movement_type"] = f"MOVEMENT_TYPE_WALK_{first}_AND_{second}" if free else f"MOVEMENT_TYPE_FACE_{first}"
            event[axis] = min(event[axis] or free, free)
            changed.append(f"{name} {event['x']},{event['y']}")
        if any(c.startswith(name + " ") for c in changed):
            path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    return changed
