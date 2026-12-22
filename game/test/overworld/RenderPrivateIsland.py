#!/usr/bin/env python3
"""Render the exterior from its real blockdata, without field sprites or weather."""
import argparse
from functools import cache
import json
from pathlib import Path
import struct

from PIL import Image


ROOT = Path(__file__).resolve().parents[2]
GENERAL = ROOT / "data/tilesets/primary/general"
RUSTBORO = ROOT / "data/tilesets/secondary/rustboro"
GARDEN = ROOT / "data/tilesets/secondary/private_garden"


def tiles(sheet):
    with Image.open(sheet) as image:
        assert image.mode == "P"
        for y in range(0, image.height, 8):
            for x in range(0, image.width, 8):
                yield image.crop((x, y, x + 8, y + 8))


def chalet_overlay(blocks, width):
    """Apply the same ROM footprint as the island's load script."""
    header = (ROOT / "include/constants/private_island.h").read_text()
    dimensions = dict(line.split()[1:] for line in header.splitlines()
                      if line.startswith("#define PRIVATE_ISLAND_CHALET_"))
    x, y, w, h = (int(dimensions[f"PRIVATE_ISLAND_CHALET_{key}"]) for key in ("X", "Y", "WIDTH", "HEIGHT"))
    footprint = (ROOT / "data/maps/PrivateIsland_Exterior/chalet.bin").read_bytes()
    tiles = struct.unpack(f"<{w*h}H", footprint)
    result = list(blocks)
    for i, tile in enumerate(tiles):
        if tile:
            cell = (y + i // w)*width + x + i % w
            collision = 0 if i == (h-1)*w + w//2 else 0xC00
            result[cell] = (result[cell] & 0xF000) | collision | tile
    return result


def garden_roof_overlay(blocks, width, border):
    header = (ROOT / "include/constants/private_island.h").read_text()
    constants = dict(line.split()[1:] for line in header.splitlines()
                     if line.startswith(("#define PRIVATE_ISLAND_CHALET_WIDTH",
                                         "#define PRIVATE_ISLAND_GARDEN_ROOF_")))
    x = int(constants["PRIVATE_ISLAND_GARDEN_ROOF_X"])
    rows = int(constants["PRIVATE_ISLAND_GARDEN_ROOF_ROWS"])
    roof_width = int(constants["PRIVATE_ISLAND_CHALET_WIDTH"])
    data = ROOT / "data/layouts/PrivateIsland_Garden/roof.bin"
    roof = struct.unpack(f"<{rows * roof_width}H", data.read_bytes())
    north = [border[(row % 2) * 2 + col % 2] for row in range(rows) for col in range(width)]
    for row in range(rows):
        offset = row * width + x
        north[offset:offset + roof_width] = roof[row * roof_width:(row + 1) * roof_width]
    return [*north, *blocks]


def render(output, built=False, floor=None, garden=False):
    layouts = json.loads((ROOT / "data/layouts/layouts.json").read_text())["layouts"]
    if floor is None:
        layout_id = "LAYOUT_PRIVATE_ISLAND_GARDEN" if garden else "LAYOUT_PRIVATE_ISLAND_EXTERIOR"
        primary, secondary = GENERAL, GARDEN if garden else RUSTBORO
        primary_metatiles = "night_metatiles.bin"
    else:
        layout_id = f"LAYOUT_PRIVATE_ISLAND_CHALET{floor}F"
        primary = ROOT / "data/tilesets/primary/building"
        secondary = ROOT / "data/tilesets/secondary/private_chalet"
        primary_metatiles = "metatiles.bin"
    layout = next(row for row in layouts if row and row["id"] == layout_id)
    blocks = (ROOT / layout["blockdata_filepath"]).read_bytes()
    definitions = [(primary / primary_metatiles).read_bytes(), (secondary / "metatiles.bin").read_bytes()]
    graphics = list(tiles(primary / "tiles.png"))
    graphics.extend([Image.new("P", (8, 8))] * (512 - len(graphics)))
    graphics.extend(tiles(secondary / "tiles.png"))
    if floor is None:
        # Tile destinations from src/tileset_anims.c. Show the surf at the shoreline.
        for offset, name, frame in ((432, "water", 0), (464, "sand_water_edge", 3),
                                    (480, "land_water_edge", 3), (496, "waterfall", 0), (508, "flower", 0)):
            for i, tile in enumerate(tiles(GENERAL / "anim" / name / f"{frame}.png")):
                graphics[offset + i] = tile
    palettes = []  # The garden uses the palettes of Rustboro.
    for i in range(13):
        path = (primary if i < 6 else RUSTBORO if garden else secondary) / "palettes" / f"{i:02}.pal"
        palettes.append([tuple(map(int, row.split())) for row in path.read_text().splitlines()[3:]])

    @cache
    def metatile(index):
        result = Image.new("RGB", (16, 16))
        bank, number = divmod(index, 512)
        for i, ref in enumerate(struct.unpack_from("<8H", definitions[bank], number * 16)):
            source = graphics[ref & 0x3FF]
            palette = palettes[ref >> 12]
            for y in range(8):
                for x in range(8):
                    color = source.getpixel((7-x if ref & 0x400 else x, 7-y if ref & 0x800 else y))
                    if color or i < 4:
                        result.putpixel((8 * (i % 2) + x, 8 * (i % 4 // 2) + y), palette[color])
        return result

    width, height = layout["width"], layout["height"]
    assert len(blocks) == 2 * width * height
    blocks = struct.unpack(f"<{width*height}H", blocks)
    if built:
        blocks = chalet_overlay(blocks, width)
    if garden:
        border = struct.unpack("<4H", (ROOT / layout["border_filepath"]).read_bytes())
        blocks = garden_roof_overlay(blocks, width, border)
        height = len(blocks) // width
    image = Image.new("RGB", (16 * width, 16 * height))
    for i, block in enumerate(blocks):
        image.paste(metatile(block & 0x3FF), (16 * (i % width), 16 * (i // width)))
    image.save(output, "PNG")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--chalet", action="store_true", help="show the constructed facade")
    modes.add_argument("--floor", type=int, choices=(1, 2), help="render the selected chalet floor")
    modes.add_argument("--garden", action="store_true", help="render the rear garden")
    args = parser.parse_args()
    render(args.output, args.chalet, args.floor, args.garden)
