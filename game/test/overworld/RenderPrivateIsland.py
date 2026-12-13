#!/usr/bin/env python3
"""Render the 6.3 terrain from its real blockdata, without field sprites or weather."""
import argparse
from functools import cache
import json
from pathlib import Path
import struct

from PIL import Image


ROOT = Path(__file__).resolve().parents[2]
GENERAL = ROOT / "data/tilesets/primary/general"
RUSTBORO = ROOT / "data/tilesets/secondary/rustboro"


def tiles(sheet):
    with Image.open(sheet) as image:
        assert image.mode == "P"
        for y in range(0, image.height, 8):
            for x in range(0, image.width, 8):
                yield image.crop((x, y, x + 8, y + 8))


def render(output):
    layouts = json.loads((ROOT / "data/layouts/layouts.json").read_text())["layouts"]
    layout = next(row for row in layouts if row and row["id"] == "LAYOUT_PRIVATE_ISLAND_EXTERIOR")
    assert layout["primary_tileset"] == "gTileset_GeneralNight"
    assert layout["secondary_tileset"] == "gTileset_Rustboro"
    blocks = (ROOT / layout["blockdata_filepath"]).read_bytes()
    definitions = [(GENERAL / "night_metatiles.bin").read_bytes(), (RUSTBORO / "metatiles.bin").read_bytes()]
    graphics = list(tiles(GENERAL / "tiles.png")) + list(tiles(RUSTBORO / "tiles.png"))
    # Tile destinations from src/tileset_anims.c. Show the surf at the shoreline.
    for offset, name, frame in ((432, "water", 0), (464, "sand_water_edge", 3),
                                (480, "land_water_edge", 3), (496, "waterfall", 0), (508, "flower", 0)):
        for i, tile in enumerate(tiles(GENERAL / "anim" / name / f"{frame}.png")):
            graphics[offset + i] = tile
    palettes = []
    for i in range(13):
        path = (GENERAL if i < 6 else RUSTBORO) / "palettes" / f"{i:02}.pal"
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
    image = Image.new("RGB", (16 * width, 16 * height))
    for i, (block,) in enumerate(struct.iter_unpack("<H", blocks)):
        image.paste(metatile(block & 0x3FF), (16 * (i % width), 16 * (i // width)))
    image.save(output, "PNG")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    render(parser.parse_args().output)
