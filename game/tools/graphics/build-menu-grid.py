#!/usr/bin/env python3
"""Draw the fixed graph-paper background and the amber accents of the menus.

The background is a fine line every 8 pixels and a stronger one every 32, so it only takes four
tiles. It is written to graphics/interface/menu_grid (used by the main menu, options, story
progress, move relearner and PC boxes) and into the BG3 tiles that the bag, party and summary
tilesets already reserve. It also recolours the red panels of the party, summary and start menus
and outlines the white party slots of the bag, which are hard to see over a light background.
The Spanish tilesets under localization/es get the same changes.

Run from the game directory: python3 tools/graphics/build-menu-grid.py
"""
from pathlib import Path
import struct

from PIL import Image

G = Path('graphics')
ES = Path('localization/es/files/graphics')
BASE, FINE, STRONG = [(v, v, v) for v in (247, 239, 214)]
AMBER, AMBER_DARK = (214, 140, 8), (173, 107, 0)  # AMBER is WORLD_MENU_ACCENT in world_menu_theme.h
SLOT_EDGE = (189, 189, 189)
SCREEN = 32
SLOT_WHITE, SLOT_BORDER = 4, 9  # colours of the bag slots inside a palette bank


def tile(strong_x, strong_y, colours):
    """One 8x8 tile: its top row and left column are lines, strong or fine."""
    base, fine, strong = colours
    return [strong if (y == 0 and strong_y) or (x == 0 and strong_x) else fine if x == 0 or y == 0 else base
            for y in range(8) for x in range(8)]


def draw_tiles(image, first, colours):
    for i in range(4):
        put_tile(image, first + i, tile(i & 1, i & 2, colours))


def put_tile(image, number, pixels):
    columns = image.width // 8
    x, y = number % columns * 8, number // columns * 8
    for i, value in enumerate(pixels):
        image.putpixel((x + i % 8, y + i // 8), value)


def get_tile(image, number):
    columns = image.width // 8
    x, y = number % columns * 8, number // columns * 8
    return list(image.crop((x, y, x + 8, y + 8)).tobytes())


def write_map(path, first, bank=0):
    entries = [bank << 12 | first + (x % 4 == 0) + 2 * (y % 4 == 0)
               for y in range(SCREEN) for x in range(SCREEN)]
    path.write_bytes(struct.pack(f'<{len(entries)}H', *entries))


def recolour(image, colours):
    palette = image.getpalette()
    for index, colour in colours.items():
        palette[index * 3:index * 3 + 3] = colour
    image.putpalette(palette)


def tileset(name, first, count, grid, others):
    """Replace the `count` background tiles from `first` and set the grid and other colours."""
    for root in (G, ES):
        path = root / name
        if not path.exists():
            continue
        image = Image.open(path)
        for number in range(first, first + count):
            put_tile(image, number, [0] * 64)
        draw_tiles(image, first, grid)
        recolour(image, dict(zip(grid, (BASE, FINE, STRONG))) | others)
        if name.startswith('bag'):
            outline_slots(image)
        image.save(path)


def outline_slots(image):
    """Give the white party slots a thin edge where they touch the background (colour 0)."""
    slots = (G / 'bag/swsh/party_slots.bin').read_bytes()  # tile numbers, 6 columns by 18 rows
    width, height = 6, len(slots) // 6
    tiles = {n: get_tile(image, n) for n in set(slots)}

    def pixel(x, y):
        if not (0 <= x < width * 8 and 0 <= y < height * 8):
            return 0
        return tiles[slots[y // 8 * width + x // 8]][y % 8 * 8 + x % 8]

    edges = {}
    for y in range(height * 8):
        for x in range(width * 8):
            if pixel(x, y) not in (SLOT_WHITE, SLOT_BORDER):
                continue
            edge = any(pixel(x + dx, y + dy) == 0 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            key = slots[y // 8 * width + x // 8], y % 8 * 8 + x % 8
            assert edges.setdefault(key, edge) == edge, f'tile {key[0]} needs two different edges'
    for (number, i), edge in edges.items():
        tiles[number][i] = SLOT_BORDER if edge else SLOT_WHITE
    for number, pixels in tiles.items():
        put_tile(image, number, pixels)


def shared_grid():
    image = Image.new('P', (32, 8))
    image.putpalette([0, 0, 0, *BASE, *FINE, *STRONG] + [0] * 36)
    draw_tiles(image, 0, (1, 2, 3))
    image.save(G / 'interface/menu_grid.png', bits=4)
    write_map(G / 'interface/menu_grid.bin', 0, bank=3)  # world_menu_theme.c
    write_map(G / 'pokemon_storage/swsh/menu_grid.bin', 0, bank=2)  # PAL_STORAGE_WALLPAPER


def main():
    shared_grid()
    # Bank 0 holds the grid; the slot edge follows the slot colour in the selected and partner banks.
    tileset('bag/swsh/tiles.png', 118, 29, (15, 14, 8),
            {SLOT_BORDER: SLOT_EDGE, 16 + SLOT_BORDER: (99, 99, 99),
             48 + SLOT_BORDER: (163, 186, 204), 64 + SLOT_BORDER: (0, 11, 118)})
    write_map(G / 'bag/swsh/bg3.bin', 118)
    tileset('party_menu/swsh/tiles.png', 23, 37, (1, 6, 15), {4: AMBER, 5: AMBER_DARK})
    write_map(G / 'party_menu/swsh/bg_scroll.bin', 23)
    tileset('summary_screen/swsh/tiles.png', 242, 37, (8, 10, 11),
            {1: AMBER, 2: AMBER_DARK, 17: AMBER, 18: AMBER_DARK})
    write_map(G / 'summary_screen/swsh/scroll_bg.bin', 242)

    path = G / 'unbound_start_menu/bg/background_bank14.pal'
    lines = path.read_bytes().decode().splitlines(keepends=True)
    for index, colour in {12: AMBER_DARK, 13: AMBER}.items():
        line = lines[3 + index]  # three header lines
        lines[3 + index] = '%d %d %d' % colour + line[len(line.rstrip()):]
    path.write_bytes(''.join(lines).encode())


if __name__ == '__main__':
    main()
