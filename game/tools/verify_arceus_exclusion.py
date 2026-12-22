#!/usr/bin/env python3
"""Directed read-only check of the shipping Arceus exclusion (subtask 3.2).

Checks the English ROM; with --es, the Spanish one (10.6).
"""
from __future__ import annotations

import hashlib
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
cfg = (ROOT / "include/config/species_enabled.h").read_text()
assert re.search(r"#define\s+P_FAMILY_ARCEUS\s+FALSE\b", cfg)
makefile = (ROOT / "Makefile").read_text()
assert re.search(r"^TEST\s*\?=\s*0\s*$", makefile, re.M)

spanish = "--es" in sys.argv[1:]
symbols = (ROOT / ("build/es" if spanish else ".") / "test/overworld/lua/symbols.lua").read_text()
rom = (ROOT / ("adventuramundi-es.gba" if spanish else "adventuramundi.gba")).read_bytes()
expected_md5 = re.search(r'romMD5\s*=\s*"([0-9a-fA-F]+)"', symbols).group(1)
assert hashlib.md5(rom).hexdigest().lower() == expected_md5.lower(), "ROM/symbol mismatch"
species_address = int(re.search(r"gSpeciesInfo\s*=\s*0x([0-9a-fA-F]+)", symbols).group(1), 16)
stride = int(re.search(r"SpeciesInfo\s*=\s*\{\s*stride\s*=\s*(\d+)", symbols).group(1))
assert stride == 264
offset = species_address - 0x08000000

def info(species: int) -> tuple[int, int]:
    at = offset + species * stride
    return rom[at], int.from_bytes(rom[at + 60:at + 62], "little")

assert info(1)[0] > 0 and info(381)[0] > 0, "positive controls failed"
arceus_ids = [493, *range(1073, 1090)]
assert all(info(species) == (0, 0) for species in arceus_ids), "Arceus enabled in ROM"

paths = (
    "data",
    "src/data/battle_frontier",
    "src/data/trainers.party",
    "src/data/trainers_frlg.party",
    "src/data/wild_encounters.json",
)
scan = subprocess.run(
    ["git", "grep", "-n", "-i", "arceus", "--", *paths],
    cwd=ROOT, text=True, capture_output=True, check=False,
)
assert scan.returncode == 1 and not scan.stdout, scan.stdout or scan.stderr

# In-game text: A-Z start at 0xBB and a-z at 0xD5 in charmap.txt.
def encode(text: str) -> bytes:
    return bytes(ord(c) - ord("A") + 0xBB if c.isupper() else ord(c) - ord("a") + 0xD5 for c in text)

assert encode("Pikachu") in rom, "text encoding control failed"
assert not any(encode(word) in rom for word in ("Arceus", "ARCEUS")), "Arceus text in ROM"

print("PASS: P_FAMILY_ARCEUS=FALSE; TEST defaults to 0")
print(f"PASS: ROM/symbol MD5 match; ROM SHA-256={hashlib.sha256(rom).hexdigest()}")
print("PASS: compiled Arceus base and 17 forms have baseHP=0 and natDexNum=0 (18/18)")
print("PASS: enabled control species remain present")
print("PASS: no Arceus reference in tracked game data, trainer, frontier or encounter files")
print("PASS: the ROM holds no text naming Arceus")
