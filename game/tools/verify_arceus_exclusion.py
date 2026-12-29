#!/usr/bin/env python3
"""Read-only S-02 checks for the English or Spanish (--es) shipping ROM."""
from __future__ import annotations

import argparse
import hashlib
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
# Number of distinct records including the base form. Numeric aliases in
# species.h share a record and must not hide a missing form.
FAMILIES = {"Arceus": 18, "Dialga": 2, "Palkia": 2, "Giratina": 2,
            "Azelf": 1, "Uxie": 1, "Mesprit": 1}
PATHS = ("data", "src/data/battle_frontier", "src/data/trainers.party",
         "src/data/trainers_frlg.party", "src/data/sinnoh_rematches.party", "src/data/wild_encounters.json")


def check_config(cfg: str) -> None:
    for name in FAMILIES:
        macro = "P_FAMILY_" + name.upper()
        values = re.findall(rf"^[ \t]*#\s*define\s+{macro}\b([^\n]*)", cfg, re.M)
        if len(values) != 1 or values[0].split("//")[0].strip() != "FALSE":
            raise ValueError(f"{macro} must be FALSE")


def check_records(rom: bytes, offset: int, stride: int) -> None:
    def info(species: int) -> tuple[int, int]:
        at = offset + species * stride
        return rom[at], int.from_bytes(rom[at + 60:at + 62], "little")

    if offset < 0 or stride != 264 or not (info(1)[0] and info(381)[0]):
        raise ValueError("unexpected SpeciesInfo layout or missing controls")
    header = (ROOT / "include/constants/species.h").read_text()
    for name, count in FAMILIES.items():
        pattern = rf"\bSPECIES_{name.upper()}(?:_\w+)?\s*=\s*(\d+)\s*,"
        ids = {int(n) for n in re.findall(pattern, header)}
        if len(ids) != count:
            raise ValueError(f"review {name} forms in species.h: {sorted(ids)}")
        for species in ids:
            if info(species) != (0, 0):
                raise ValueError(f"{name} enabled in ROM (species {species})")


def check_data() -> None:
    # '_' delimits species constants. A substring search for Mesprit would
    # also match gLavaPlumeSpriteTemplate and other unrelated symbols.
    pattern = "(^|[^a-z])(" + "|".join(FAMILIES) + ")([^a-z]|$)"
    scan = subprocess.run(["git", "grep", "-inE", pattern, "--", *PATHS],
                          cwd=ROOT, text=True, capture_output=True)
    if scan.returncode != 1:
        raise ValueError(scan.stdout or scan.stderr or "git grep failed")


def check_text(rom: bytes) -> None:
    # In charmap.txt the two alphabets start at 0xBB and 0xD5.
    folded = rom.translate(bytes.maketrans(bytes(range(0xBB, 0xD5)), bytes(range(0xD5, 0xEF))))

    def encode(name: str) -> bytes:
        return bytes(ord(c) - ord("a") + 0xD5 for c in name.lower())

    if encode("Pikachu") not in folded:
        raise ValueError("text encoding control failed")
    for name in FAMILIES:
        if encode(name) in folded:
            raise ValueError(f"{name} text in ROM")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--es", action="store_true")
    spanish = parser.parse_args().es
    check_config((ROOT / "include/config/species_enabled.h").read_text())
    if not re.search(r"^TEST\s*\?=\s*0\s*$", (ROOT / "Makefile").read_text(), re.M):
        raise ValueError("TEST must default to 0")
    symbols = (ROOT / ("build/es" if spanish else ".") / "test/overworld/lua/symbols.lua").read_text()
    rom_name = re.search(r'romName\s*=\s*"([^"]+)"', symbols).group(1)
    allowed = ("adventuramundi-es.gba", "adventuramundi-es-play.gba") if spanish else ("adventuramundi.gba",)
    if rom_name not in allowed:
        raise ValueError(f"unexpected ROM: {rom_name}")
    rom = (ROOT / rom_name).read_bytes()
    expected = re.search(r'romMD5\s*=\s*"([0-9a-fA-F]+)"', symbols).group(1)
    if hashlib.md5(rom).hexdigest() != expected.lower():
        raise ValueError("ROM/symbol mismatch")
    address = int(re.search(r"gSpeciesInfo\s*=\s*0x([0-9a-fA-F]+)", symbols).group(1), 16)
    stride = int(re.search(r"SpeciesInfo\s*=\s*\{\s*stride\s*=\s*(\d+)", symbols).group(1))
    check_records(rom, address - 0x08000000, stride)
    check_data()
    check_text(rom)
    print(f"PASS: {len(FAMILIES)} families disabled, {sum(FAMILIES.values())} empty records,"
          " no references in checked data or ROM text, controls OK")
    print(f"PASS: ROM/symbol MD5 match, ROM SHA-256={hashlib.sha256(rom).hexdigest()}")


if __name__ == "__main__":
    main()
