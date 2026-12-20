#!/usr/bin/env python3
"""Verify the complete teams referenced by the three versioned regional catalogs."""

import argparse
from pathlib import Path
from struct import unpack_from
import subprocess

from NativeRunner import arm_tool
from VerifyBattleNetTemplates import BANNED, MON_SIZE, ROM_BASE, SPECIES_SIZE, TRAINER_SIZE


def verify(rom_path, elf_path):
    rom = rom_path.read_bytes()
    symbols = {}
    for line in subprocess.check_output([arm_tool("nm"), "-S", str(elf_path)], text=True).splitlines():
        fields = line.split()
        if len(fields) == 4:
            addr, size, _, name = fields
            symbols[name] = (int(addr, 16) - ROM_BASE, int(size, 16))

    table, table_size = symbols["gTrainers"]
    species_table, species_size = symbols["gSpeciesInfo"]
    catalogs, _ = symbols["sCatalogs"]
    seen = set()
    for i, region in enumerate(("Hoenn", "Johto", "Kanto")):
        base, length = symbols[f"s{region}Trainers"]
        count = length // 2
        pointer, version, catalog_count = unpack_from("<IHH", rom, catalogs + 12 * i)
        assert pointer == base + ROM_BASE and catalog_count == count
        assert version == 0x101 + i and count >= 7 and length % 2 == 0
        ids = unpack_from(f"<{count}H", rom, base)
        assert len(set(ids)) == count, region
        names = set()
        for trainer_id in ids:
            assert 0 < trainer_id < table_size // TRAINER_SIZE, (region, trainer_id)
            entry = table + TRAINER_SIZE * trainer_id
            size = (rom[entry + 30] >> 3) & 7
            team = unpack_from("<I", rom, entry + 8)[0] - ROM_BASE
            assert 1 <= size <= 6 and 0 <= team <= len(rom) - size * MON_SIZE, trainer_id
            assert (rom[entry + 29] >> 6) == 0 and rom[entry + 43] == 0, trainer_id
            assert unpack_from("<H", rom, entry + 48)[0] == 0, trainer_id
            name = rom[entry + 34:entry + 43].split(b"\xFF")[0]
            assert name and name not in names, trainer_id
            names.add(name)
            for slot in range(size):
                mon = team + MON_SIZE * slot
                species = unpack_from("<H", rom, mon + 20)[0]
                level = rom[mon + 26]
                assert 0 < species < species_size // SPECIES_SIZE and 1 <= level <= 100, (trainer_id, slot)
                info = species_table + species * SPECIES_SIZE
                assert rom[info] and not unpack_from("<I", rom, info + 140)[0] & BANNED, (trainer_id, species)
            seen.add(trainer_id)
        print(f"{region}: {count}/{count} eligible complete teams, catalog 0x{version:03X}")
    assert len(seen) == 38


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=Path("pokemonworld.gba"))
    parser.add_argument("--elf", type=Path, default=Path("pokemonworld.elf"))
    args = parser.parse_args()
    verify(args.rom, args.elf)
