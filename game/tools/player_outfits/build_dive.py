#!/usr/bin/env python3
"""Build every protagonist's own Dive sheet and palette.

Emerald dives in one shared blue palette, drawn with Brendan's hair or May's bow, so any other
appearance lost its clothes underwater. Each sheet here is the appearance's own sitting frames
(surfing.png) on the dark shape Emerald dives on, in the appearance's own colours seen through
water: <look>/underwater.png and <look>/underwater.pal.

Run from game/ after changing a surfing sheet or an overworld palette:
    python3 tools/player_outfits/build_dive.py
"""
import os
import sys

import numpy as np
from PIL import Image

OUTFITS = "graphics/player_outfits"
PEOPLE = "graphics/object_events/pics/people"
PALETTES = "graphics/object_events/palettes"

# look -> (directory with surfing.png, overworld palette, output directory)
LOOKS = {
    "hoenn_brendan": (PEOPLE + "/brendan", PALETTES + "/brendan.pal", OUTFITS + "/hoenn/brendan"),
    "hoenn_may": (PEOPLE + "/may", PALETTES + "/may.pal", OUTFITS + "/hoenn/may"),
    "johto_brendan": (OUTFITS + "/johto/brendan", OUTFITS + "/johto/brendan/ow.pal", OUTFITS + "/johto/brendan"),
    "johto_may": (OUTFITS + "/johto/may", OUTFITS + "/johto/may/ow.pal", OUTFITS + "/johto/may"),
    "kanto_brendan": (OUTFITS + "/kanto/brendan", PALETTES + "/player_frlg.pal", OUTFITS + "/kanto/brendan"),
    "kanto_may": (OUTFITS + "/kanto/may", PALETTES + "/player_frlg.pal", OUTFITS + "/kanto/may"),
    "franer": (OUTFITS + "/franer", OUTFITS + "/franer/ow.pal", OUTFITS + "/franer"),
    "ari": (OUTFITS + "/ari", PALETTES + "/may.pal", OUTFITS + "/ari"),
    "ari_coat": (OUTFITS + "/ari_coat", OUTFITS + "/ari_coat/ow.pal", OUTFITS + "/ari_coat"),
}

RAISE = 8               # the rider sits this much higher than on a Surf mount
BLOB_FRONT_ROW = 19     # facing the camera or away, the shape hides the legs from here down
WATER = np.array([16, 48, 112])
WATER_AMOUNT = 0.14
LIGHT = np.array([0.56, 0.62, 0.70])
SHAPE_COLOUR = (24, 41, 82)     # Emerald's own two tones
OUTLINE_COLOUR = (0, 0, 0)


def read_palette(path):
    with open(path, encoding="ascii") as f:
        rows = f.read().split()[3:]
    return np.array(rows, int).reshape(-1, 3)[:16]


def write_palette(path, colours):
    with open(path, "w", encoding="ascii", newline="") as f:
        f.write("\r\n".join(["JASC-PAL", "0100", "16"] + ["%d %d %d" % tuple(c) for c in colours]) + "\r\n")


def frames(path):
    sheet = np.array(Image.open(path))
    if sheet.shape[0] > 32:
        return [sheet[y:y + 32] for y in range(0, sheet.shape[0], 32)]
    return [sheet[:, x:x + 32] for x in range(0, sheet.shape[1], 32)]


def diving_shape(frame, facing):
    """Emerald's dark shape without its rider: 0 nothing, 1 body, 2 outline."""
    solid = frame > 0
    shape = np.zeros((32, 32), np.uint8)
    first = 18 if facing == "west" else 17
    for y in range(first, 32):
        xs = np.where(solid[y])[0]
        if len(xs):
            shape[y, xs[0]:xs[-1] + 1] = 2
    # the lit top of the shape, as wide as Emerald draws it
    for y in range(first + 1, 24):
        xs = np.where(frame[y] == 8)[0]
        if len(xs):
            shape[y, xs[0]:xs[-1] + 1] = 1
    return shape


def build(look, base):
    source, palette_path, out = LOOKS[look]
    riders = [frames(os.path.join(source, "surfing.png"))[i] for i in (0, 2, 4)]
    palette = read_palette(palette_path)
    seen = np.clip(palette * LIGHT * (1 - WATER_AMOUNT) + WATER * WATER_AMOUNT, 0, 255).round().astype(int)
    seen[0] = palette[0]
    used = set(np.unique(np.concatenate(riders)))
    free = [i for i in range(1, 16) if i not in used]

    def slot(colour):
        if free:
            seen[free[-1]] = colour
            return free.pop()
        distance = ((seen - colour) ** 2).sum(axis=1)
        distance[0] = 1 << 30
        if any(colour):
            distance[seen[:, 2] <= seen[:, 0] + 10] += 1 << 20     # a blue one, if there is any
        return int(np.argmin(distance))

    black = 1 + int(np.argmin(palette[1:].sum(axis=1)))
    if palette[black].sum() > 60:
        black = slot(OUTLINE_COLOUR)
    seen[black] = OUTLINE_COLOUR
    body = slot(SHAPE_COLOUR)

    result = []
    for facing, rider, emerald in zip(("south", "north", "west"), riders, base):
        shape = diving_shape(emerald, facing)
        frame = np.choose(shape, [0, body, black]).astype(np.uint8)
        raised = np.zeros_like(rider)
        raised[:32 - RAISE] = rider[RAISE:]
        visible = raised > 0
        if facing != "west":
            visible[BLOB_FRONT_ROW:] = False
        frame[visible] = raised[visible]
        result.append(frame)
    result.append(result[2][:, ::-1])

    os.makedirs(out, exist_ok=True)
    image = Image.fromarray(np.concatenate(result, axis=1), "P")
    image.putpalette([int(v) for c in seen for v in c])
    image.save(os.path.join(out, "underwater.png"), bits=4)
    write_palette(os.path.join(out, "underwater.pal"), seen)
    print("%-14s body %d outline %d" % (look, body, black))


def main():
    if not os.path.isdir(OUTFITS):
        sys.exit("run this from game/")
    base = frames(PEOPLE + "/brendan/underwater.png")[:3]
    for look in LOOKS:
        build(look, base)


if __name__ == "__main__":
    main()
