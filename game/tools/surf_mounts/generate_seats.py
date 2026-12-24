#!/usr/bin/env python3
"""Writes src/data/object_events/surf_mount_seats.h: where the player sits on each Surf mount.

The mount is the Pokémon's own follower sprite, so every species has its back at a different
height and column. This script reads each overworld sheet and measures, per facing, how far the
mount's centre has to be from the player's centre for the player to rest on its back:

  west   the saddle: a level stretch of the back, behind the head (east is its mirror image)
  south  the head comes first, so the player looks over it
  north  the player is nearer than the mount, a little lower than in profile

Run it from game/ after changing an overworld sprite:  python3 tools/surf_mounts/generate_seats.py
"""

import glob
import os
import re
import sys

import numpy as np
from PIL import Image

OUT = "src/data/object_events/surf_mount_seats.h"

# Rows and columns inside the player's 32x32 sitting frames.
RIDER_CENTRE = 16
RIDER_SEAT_ROW = 27     # what touches the back in profile
RIDER_SEAT_COLUMN = 17
RIDER_CHIN_ROW = 25     # what the mount's head may reach when facing south
RIDER_LAST_ROW = 29

SOUTH_MAX_DROP = 10     # how much lower than in profile the mount may be, facing south
NORTH_DROP = 2

# The part of the rider that has to touch the mount: columns and rows of the frame, and pixels.
TOUCH_COLUMNS = slice(10, 22)
TOUCH_ROWS = slice(25, 30)
TOUCH_MAX_LIFT = 6
SIDE_TOUCH = 24
SOUTH_TOUCH = 20

# Raised wings hide the back in profile: how many rows below the wing tip it is.
BACK_BELOW_WINGS = {
    "graphics/pokemon/lugia/overworld.png": 16,
    "graphics/pokemon/swanna/overworld.png": 7,
}


def follower_sheets():
    """species constant -> overworld.png, for every species that names its own sheet"""
    pics = {}
    for path in glob.glob("src/data/graphics/*.h") + glob.glob("src/data/object_events/*.h"):
        with open(path, encoding="utf-8") as f:
            for m in re.finditer(r'gObjectEventPic_(\w+)\[\] = INC\w+\("(graphics/pokemon/[^"]*/overworld)\.', f.read()):
                pics[m.group(1)] = m.group(2) + ".png"
    sheets = {}
    for path in sorted(glob.glob("src/data/pokemon/species_info/gen_*_families.h")):
        with open(path, encoding="utf-8") as f:
            parts = re.split(r"\n    \[(SPECIES_\w+)\]\s*=", f.read())
        for species, body in zip(parts[1::2], parts[2::2]):
            m = re.search(r"OVERWORLD\(\s*sPicTable_(\w+)", body)
            if m and m.group(1) in pics and os.path.exists(pics[m.group(1)]):
                sheets[species] = pics[m.group(1)]
    return sheets


def solid_top(opaque, column, reach=5, enough=6):
    """First row with body around a column: crests and antennae are too narrow to count."""
    band = opaque[:, max(0, column - reach):column + reach + 1].sum(axis=1)
    return int(np.argmax(band >= max(1, min(enough, band.max() // 2))))


def find_saddle(opaque):
    top = np.where(opaque.any(axis=0), opaque.argmax(axis=0), 999)
    columns = np.where(top < 999)[0]
    first, last = int(columns[0]), int(columns[-1])
    width = last - first + 1
    rows = np.where(opaque.any(axis=1))[0]
    head, height = int(rows[0]), int(rows[-1] - rows[0] + 1)
    reach = max(2, min(4, width // 6))
    best = None
    for x in range(first + reach, last - reach + 1):
        stretch = np.sort(top[x - reach:x + reach + 1])
        row = float(stretch[len(stretch) // 2])
        thickness = opaque[:, x].sum() / height
        cost = (abs(x - (first + width * 0.60)) / width * 22      # just behind the middle
                + np.abs(stretch - row).mean() * 0.8              # level
                + abs((row - head) / height - 0.33) * 14          # below the head, above the tail
                + max(0, 0.4 - thickness) * 25)                   # body, not fins
        if best is None or cost < best[0]:
            best = (cost, x, int(round(row)))
    return best[1], max(best[2], solid_top(opaque, best[1]))


def settle(opaque, x, y, enough):
    """Lifts the mount until the rider does not float over a thin crest or a hollow back.

    x, y: column and row of the rider's frame where the sheet starts."""
    canvas = np.zeros((224, 224), bool)
    for lift in range(TOUCH_MAX_LIFT + 1):
        canvas[:] = False
        canvas[96 + y - lift:96 + y - lift + opaque.shape[0], 96 + x:96 + x + opaque.shape[1]] = opaque
        if canvas[96:, 96:][TOUCH_ROWS, TOUCH_COLUMNS].sum() >= enough:
            return y - lift
    return y - TOUCH_MAX_LIFT


def seat(path):
    sheet = np.array(Image.open(path))
    size = sheet.shape[0]
    south, north, west = (sheet[:, i * size:(i + 1) * size] > 0 for i in (0, 2, 4))
    centre = size // 2
    column, row = find_saddle(west)
    row += BACK_BELOW_WINGS.get(path, 0)
    side = RIDER_SEAT_ROW - row
    front = max(side, min(side + SOUTH_MAX_DROP, RIDER_CHIN_ROW - solid_top(south, centre, enough=4)))
    back = min(side + NORTH_DROP, RIDER_LAST_ROW - 3 - solid_top(north, centre))
    side = settle(west, RIDER_SEAT_COLUMN - column, side, SIDE_TOUCH)
    front = settle(south, RIDER_CENTRE - centre, front, SOUTH_TOUCH)
    to_centre = centre - RIDER_CENTRE
    return (RIDER_SEAT_COLUMN - column + to_centre, side + to_centre, front + to_centre, back + to_centre)


def main():
    if not os.path.isdir("graphics/pokemon"):
        sys.exit("run this from game/")
    seats = {}
    lines = ["// Generated by tools/surf_mounts/generate_seats.py from the follower sprites. Do not edit.",
             "// Mount centre minus player centre, in pixels: {west x, west y, south y, north y}.",
             "static const struct SurfMountSeat sSurfMountSeats[NUM_SPECIES] =", "{"]
    for species, path in follower_sheets().items():
        if path not in seats:
            seats[path] = seat(path)
        lines.append("    [%s] = {%d, %d, %d, %d}," % ((species,) + seats[path]))
    lines.append("};")
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    print("%d species, %d sheets -> %s" % (len(lines) - 5, len(seats), OUT))


if __name__ == "__main__":
    main()
