#!/usr/bin/env python3
"""Verify the complete teams referenced by the versioned regional and world catalogs."""

import argparse
from itertools import product
from pathlib import Path
from struct import unpack_from
import subprocess

from AuditPokedex import NAT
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
    def trainer_name(trainer_id, *, sinnoh=False):
        assert 0 < trainer_id < table_size // TRAINER_SIZE, trainer_id
        entry = table + TRAINER_SIZE * trainer_id
        size = (rom[entry + 30] >> 3) & 7
        team = unpack_from("<I", rom, entry + 8)[0] - ROM_BASE
        assert 1 <= size <= 6 and 0 <= team <= len(rom) - size * MON_SIZE, trainer_id
        assert (rom[entry + 29] >> 6) == 0 and rom[entry + 43] == 0, trainer_id
        assert unpack_from("<H", rom, entry + 48)[0] == 0, trainer_id
        name = rom[entry + 32:entry + 43].split(b"\xFF")[0]
        assert name, trainer_id
        for slot in range(size):
            mon = team + MON_SIZE * slot
            species = unpack_from("<H", rom, mon + 20)[0]
            level = rom[mon + 26]
            assert 0 < species < species_size // SPECIES_SIZE and 1 <= level <= 100, (trainer_id, slot)
            info = species_table + species * SPECIES_SIZE
            if sinnoh:
                number = unpack_from("<H", rom, info + NAT)[0]
                assert 1 <= number <= 493 and number not in (480, 481, 482, 483, 484, 487, 493), (trainer_id, species)
            assert rom[info] and not unpack_from("<I", rom, info + 140)[0] & BANNED, (trainer_id, species)
        return name

    def read_ids(symbol):
        address, size = symbols[symbol]
        assert size % 2 == 0, symbol
        return unpack_from(f"<{size // 2}H", rom, address)

    regions = []
    for i, region in enumerate(("Hoenn", "Johto", "Kanto")):
        symbol = f"s{region}Trainers"
        ids = read_ids(symbol)
        pointer, version, count = unpack_from("<IHH", rom, catalogs + 12 * i)
        assert pointer == symbols[symbol][0] + ROM_BASE and count == len(ids)
        assert version == 0x101 + i and count >= 7
        assert len(set(ids)) == count and len(set(map(trainer_name, ids))) == count, region
        regions.append(ids)
        print(f"{region}: {count}/{count} eligible complete teams, catalog 0x{version:03X}")

    # World retains slot 3. Sinnoh is a separate regional draw in slot 4.
    sinnoh = read_ids("sSinnohTrainers")
    pointer, version, count = unpack_from("<IHH", rom, catalogs + 12 * 4)
    assert pointer == symbols["sSinnohTrainers"][0] + ROM_BASE and version == 0x105
    assert len(sinnoh) == len(set(sinnoh)) == count == 13
    assert len({trainer_name(t, sinnoh=True) for t in sinnoh}) == count
    print(f"Sinnoh: {count}/{count} eligible complete teams, catalog 0x{version:03X}")

    hoenn, johto, kanto = regions
    regional_ids = set(hoenn + johto + kanto)
    assert len(regional_ids) == 38
    aliases = read_ids("sWorldAliases")
    johto_aliases, kanto_aliases = aliases[::2], aliases[1::2]
    assert len(aliases) == 6 and set(johto_aliases) <= set(johto) and set(kanto_aliases) <= set(kanto)
    assert all(trainer_name(a) == trainer_name(b) for a, b in zip(johto_aliases, kanto_aliases))
    guests = read_ids("sWorldSpecialTrainers")
    assert len(guests) == 2 and not regional_ids.intersection(guests)
    pointer, version, count = unpack_from("<IHH", rom, catalogs + 36)
    assert pointer == 0 and version == 0x104 and count == 37
    seen = set()
    for variants in product((0, 1), repeat=len(johto_aliases)):
        replacements = dict(zip(johto_aliases, (aliases[2*i + bit] for i, bit in enumerate(variants))))
        world = (hoenn + tuple(replacements.get(t, t) for t in johto)
                 + tuple(t for t in kanto if t not in kanto_aliases) + guests)
        assert len(world) == len(set(world)) == len(set(map(trainer_name, world))) == count
        seen.update(world)
    assert seen == regional_ids.union(guests) and seen.isdisjoint(sinnoh)
    print(f"World: {count} identities per edition, {len(seen)} eligible teams across 8 seed variants, catalog 0x{version:03X}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=Path("adventuramundi.gba"))
    parser.add_argument("--elf", type=Path, default=Path("adventuramundi.elf"))
    args = parser.parse_args()
    verify(args.rom, args.elf)
