#!/usr/bin/env python3
"""Census of the follower graphics in the linked ROM and ELF."""
import collections
import hashlib
import pathlib
import re
import subprocess
import tempfile


def layout():
    expressions = (
        "NUM_SPECIES",
        "sizeof(struct SpeciesInfo)",
        "offsetof(struct SpeciesInfo, overworldData)",
        "offsetof(struct SpeciesInfo, overworldDataFemale)",
        "offsetof(struct SpeciesInfo, overworldPalette)",
        "offsetof(struct SpeciesInfo, overworldShinyPalette)",
        "offsetof(struct SpeciesInfo, overworldPaletteFemale)",
        "offsetof(struct SpeciesInfo, overworldShinyPaletteFemale)",
        "offsetof(struct ObjectEventGraphicsInfo, oam)",
        "offsetof(struct ObjectEventGraphicsInfo, images)",
        "offsetof(struct ObjectEventGraphicsInfo, width)",
        "OBJ_EVENT_PAL_TAG_DYNAMIC",
    )
    source = (
        '#include "global.h"\n#include "pokemon.h"\n'
        '#include "constants/event_objects.h"\n'
        "const unsigned int followerGraphicsAbi[] = {\n"
        + ",\n".join(expressions)
        + "\n};\n"
    )
    with tempfile.TemporaryDirectory() as work:
        path = pathlib.Path(work) / "probe.c"
        path.write_text(source)
        asm = subprocess.check_output(
            ["arm-none-eabi-gcc", "-S", "-o", "-", str(path), "-iquote", "include",
             "-DMODERN=1", "-DTESTING=0", "-DEMERALD", "-DALL_REGIONS=1",
             "-std=gnu17", "-mthumb", "-mabi=apcs-gnu", "-march=armv4t"],
            text=True,
        )
    words = [int(value) for value in re.findall(r"^\s*\.word\s+(\d+)", asm, re.M)]
    if len(words) != len(expressions):
        raise SystemExit("Follower ABI probe did not produce the expected layout")
    return words


def main():
    (num_species, stride, ow, female_ow, normal_palette, shiny_palette,
     female_palette, female_shiny, oam, images, width, dynamic_tag) = layout()
    rom = pathlib.Path("adventuramundi.gba").read_bytes()
    lua = pathlib.Path("test/overworld/lua/symbols.lua").read_text()
    expected = re.search(r'romMD5\s*=\s*"([0-9a-fA-F]+)"', lua).group(1).lower()
    if hashlib.md5(rom).hexdigest() != expected:
        raise SystemExit("ROM/symbol mismatch")
    nm = subprocess.check_output(["arm-none-eabi-nm", "adventuramundi.elf"], text=True)
    table = int(re.search(r"^([0-9a-f]+) \w gSpeciesInfo$", nm, re.M).group(1), 16) - 0x08000000

    def read(offset, size):
        return int.from_bytes(rom[offset:offset + size], "little")

    pictures = collections.defaultdict(list)
    sizes = collections.Counter()
    absent = []
    female = []
    palette_problems = []
    enabled = 0
    substitute = read(table + ow + images, 4)
    for species in range(1, num_species):
        entry = table + species * stride
        if not rom[entry]:  # base HP is the first field; disabled species have no entry.
            continue
        enabled += 1
        graphics = entry + ow
        picture = read(graphics + images, 4)
        if picture in (0, substitute) or read(graphics + oam, 4) == 0:
            absent.append(species)
            continue
        pictures[picture].append(species)
        sizes[read(graphics + width, 2)] += 1
        if not read(entry + normal_palette, 4) or not read(entry + shiny_palette, 4):
            palette_problems.append(species)
        female_graphics = entry + female_ow
        if read(female_graphics + 2, 2) == dynamic_tag:
            female.append(species)
            if not read(female_graphics + images, 4) or not read(female_graphics + oam, 4):
                palette_problems.append(species)
            if bool(read(entry + female_palette, 4)) != bool(read(entry + female_shiny, 4)):
                palette_problems.append(species)

    shared = [species for species in pictures.values() if len(species) > 1]
    print(f"ROM SHA-256={hashlib.sha256(rom).hexdigest()}")
    print(f"Enabled entries: {enabled}; direct graphics: {enabled - len(absent)}; substitute: {len(absent)}")
    print(f"Direct graphics by width: {dict(sorted(sizes.items()))}; female graphics: {len(female)}")
    print(f"Distinct default image tables: {len(pictures)}; shared groups: {len(shared)}")
    print(f"Substitute species IDs: {absent}")
    print("Shared image tables (species IDs):", " ".join("/".join(map(str, group)) for group in shared))
    print(f"Missing or incomplete palettes or female image metadata: {palette_problems}")
    if not substitute or palette_problems:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
