#!/usr/bin/env python3
"""Build black_bike.png for every player look from its acro_bike.png.

The rider's pixels and the 4bpp palette do not change: only the pixels of the bike move to dark
indices of the same palette, so no look needs another palette. The bike has no colours of its own
in those sheets (Emerald draws it with the red, skin and brown of the rider), so the script finds
it by its place in the frame: the bottom rows, and the wheel that a trick lifts off the ground.

Run from game/: python3 tools/player_outfits/build_black_bike.py
"""
import numpy as np
from PIL import Image

W = 32
PEOPLE = "graphics/object_events/pics/people"
OUTFITS = "graphics/player_outfits"
# Frames seen from the side; the rest are front and back views.
SIDE_FRAMES = {2, 7, 8, *range(17, 21), 25, 26}
FRONT_WHEEL_UP = {18, 25, 26}
BACK_WHEEL_UP = {19, 20}

# Palette index -> dark index: "frame" is the painted metal, "wheel" the rims and hubs that
# borrow skin and brown. Skin is only touched where the rider's skin never reaches.
EMERALD_M = ({12: 7, 13: 8}, {1: 9, 2: 9, 3: 5, 4: 6})
EMERALD_F = ({12: 5, 13: 6}, {1: 9, 2: 9, 3: 5, 4: 6})
COAT = ({12: 10, 13: 11}, {1: 9, 2: 9, 3: 5, 4: 11})
JOHTO_M = ({11: 5, 12: 6}, {4: 6})
JOHTO_F = ({11: 7, 12: 7}, {4: 7})
KANTO = ({11: 6, 12: 15}, {4: 6})

LOOKS = (
    # source sheet, output sheet, colours
    (f"{PEOPLE}/brendan/acro_bike.png", f"{OUTFITS}/hoenn/brendan/black_bike.png", EMERALD_M),
    (f"{PEOPLE}/may/acro_bike.png", f"{OUTFITS}/hoenn/may/black_bike.png", EMERALD_F),
    (f"{OUTFITS}/johto/brendan/acro_bike.png", f"{OUTFITS}/johto/brendan/black_bike.png", JOHTO_M),
    (f"{OUTFITS}/johto/may/acro_bike.png", f"{OUTFITS}/johto/may/black_bike.png", JOHTO_F),
    (f"{OUTFITS}/kanto/brendan/acro_bike.png", f"{OUTFITS}/kanto/brendan/black_bike.png", KANTO),
    (f"{OUTFITS}/kanto/may/acro_bike.png", f"{OUTFITS}/kanto/may/black_bike.png", KANTO),
    (f"{OUTFITS}/franer/acro_bike.png", f"{OUTFITS}/franer/black_bike.png", JOHTO_M),
    (f"{OUTFITS}/ari/acro_bike.png", f"{OUTFITS}/ari/black_bike.png", EMERALD_F),
    (f"{OUTFITS}/ari_coat/acro_bike.png", f"{OUTFITS}/ari_coat/black_bike.png", COAT),
)


def bike_masks(frame, number):
    """Where the painted frame and the wheels of the bike can be."""
    ys = np.where(frame.any(axis=1))[0]
    y, x = np.indices(frame.shape)
    up = ys[-1] - y  # rows above the lowest pixel
    if number not in SIDE_FRAMES:
        return (up <= 7) & (x >= 13) & (x <= 18), np.zeros_like(frame, bool)
    front = (x <= 12) & (up <= 9)
    back = (x >= 19) & (up <= (9 if number in BACK_WHEEL_UP else 6))
    return (up <= (7 if number in FRONT_WHEEL_UP else 5)) | front | back, (up <= 4) | front | back


def recolor(frame, number, colours):
    out = frame.copy()
    for mask, table in zip(bike_masks(frame, number), colours):
        for old, new in table.items():
            out[mask & (frame == old)] = new
    return out


def main():
    for source, target, colours in LOOKS:
        im = Image.open(source)
        assert im.mode == "P" and im.size == (27 * W, W), source
        a = np.array(im)
        frames = [recolor(a[:, i * W:(i + 1) * W], i, colours) for i in range(27)]
        out = Image.fromarray(np.concatenate(frames, axis=1), "P")
        out.putpalette(im.getpalette()[:48])
        out.save(target, bits=4)
        print(target)


if __name__ == "__main__":
    main()
