#!/usr/bin/env python3
"""Check complete Battle Net rosters and type/size coverage in the linked retail data."""

import argparse
from collections import Counter, defaultdict
from pathlib import Path
from struct import unpack_from
import subprocess

from NativeRunner import arm_tool

ROM_BASE = 0x08000000
SPECIES_SIZE, TRAINER_SIZE, MON_SIZE, BRAIN_MON_SIZE, TEMPLATE_SIZE = 264, 52, 36, 20, 12
BANNED = 0x200007  # isFrontierBanned plus restricted, sub-legendary and mythical
LEGENDARIES_AND_MYTHICALS = {144, 145, 146, 150, 151, 243, 244, 245, 249, 250, 251, *range(377, 387)}
TYPE_NAMES = "None Normal Fighting Flying Poison Ground Rock Bug Ghost Steel Mystery Fire Water Grass Electric Psychic Ice Dragon Dark Fairy".split()


def verify(rom_path, elf_path):
    rom = rom_path.read_bytes()
    symbols = {}
    for line in subprocess.check_output([arm_tool("nm"), "-S", str(elf_path)], text=True).splitlines():
        fields = line.split()
        if len(fields) == 4:
            addr, size, _, name = fields
            symbols[name] = (int(addr, 16) - ROM_BASE, int(size, 16))

    def records(name, stride):
        base, length = symbols[name]
        assert base >= 0 and length % stride == 0 and base + length <= len(rom), name
        return range(base, base + length, stride)

    def half(offset):
        return unpack_from("<H", rom, offset)[0]

    def word(offset):
        return unpack_from("<I", rom, offset)[0]

    def pointer(offset):
        value = word(offset)
        return value - ROM_BASE if ROM_BASE <= value < ROM_BASE + len(rom) else None

    def terminated_values(offset, stride):
        while offset is not None and (value := half(offset)) != 0xFFFF:
            yield value
            offset += stride

    species_data = records("gSpeciesInfo", SPECIES_SIZE)
    menu_types = {rom[offset] for offset in records("sBnetTypes", 1)}
    assert menu_types == set(range(1, 20)) - {10}
    types = {species: set(rom[entry + 6:entry + 8]) for species, entry in enumerate(species_data[:387])
             if species and rom[entry] and not word(entry + 140) & BANNED}
    assert not LEGENDARIES_AND_MYTHICALS & types.keys()

    previous = defaultdict(set)
    for species, entry in enumerate(species_data):
        if rom[entry]:
            for method_entry in records_for_evolutions(rom, pointer(entry + 160)):
                previous[half(method_entry + 4)].add(species)

    def learnable_moves(species):
        moves, seen = set(), set()
        pending = [species]
        while pending:
            current = pending.pop()
            if current in seen:
                continue
            seen.add(current)
            entry = species_data[current]
            for offset, stride in ((148, 4), (152, 2), (156, 2)):
                moves.update(terminated_values(pointer(entry + offset), stride))
            pending.extend(previous[current])
        return moves

    coverage = defaultdict(set)

    def include(roster):
        if len(set(roster)) != len(roster) or not all(species in types for species in roster):
            return False
        for mon_type in set.intersection(*(types[species] for species in roster)) & menu_types:
            coverage[mon_type, len(roster)].add(roster)
        return True

    trainers = records("gTrainers", TRAINER_SIZE)
    for entry in trainers:
        count = (rom[entry + 30] >> 3) & 7
        party = pointer(entry + 8)
        if count in (2, 3, 4) and party is not None and not (
            rom[entry + 29] >> 6 or rom[entry + 43] or half(entry + 48)
        ):
            include(tuple(half(party + slot * MON_SIZE + 20) for slot in range(count)))

    brain_parties = records("sFrontierBrainsMons", 3 * BRAIN_MON_SIZE)
    assert len(brain_parties) == 14
    filtered = 0
    for index, entry in enumerate(brain_parties):
        if index // 2 == 4:  # Factory samples a pool in its original format.
            continue
        roster = tuple(half(entry + slot * BRAIN_MON_SIZE) for slot in range(3))
        if not include(roster) and LEGENDARIES_AND_MYTHICALS.intersection(roster):
            filtered += 1
    assert filtered > 0, "exercise the rejection of complete legendary-containing rosters"

    partners = records("gBattlePartners", TRAINER_SIZE)
    steven = pointer(partners[4] + 8)  # Normal difficulty, Steven.
    assert include(tuple(half(steven + slot * MON_SIZE + 20) for slot in range(3)))

    sets = records("gBattleFrontierMons", MON_SIZE)
    templates = records("sBattleNetTemplates", TEMPLATE_SIZE)
    for number, entry in enumerate(templates, 1):
        trainer, count, *members = unpack_from("<HBx4H", rom, entry)
        assert trainer < len(trainers) and count in (2, 3, 4), number
        assert all(index < len(sets) for index in members[:count]), number
        roster = []
        items = []
        for index in members[:count]:
            member = sets[index]
            species, item = unpack_from("<2H", rom, member + 20)
            moves = set(unpack_from("<4H", rom, member + 12)) - {0}
            assert moves and moves <= learnable_moves(species), (number, index, "move legality")
            roster.append(species)
            if item:
                items.append(item)
        assert len(set(items)) == len(items), (number, "repeated held item")
        assert include(tuple(roster)), (number, "species legality")
        assert set.intersection(*(types[species] for species in roster)) & menu_types, number

    for mon_type in sorted(menu_types):
        counts = [len(coverage[mon_type, size]) for size in (2, 3, 4)]
        assert all(counts), (TYPE_NAMES[mon_type], counts)
        print(f"{TYPE_NAMES[mon_type]:>8}   {counts[0]:>2}  {counts[1]:>2}  {counts[2]:>2}")
    for mon_type in (8, 16, 17, 18):
        assert len(coverage[mon_type, 3]) >= 2
    assert all(len(coverage[17, count]) >= 2 for count in (2, 3, 4))
    print(f"PASS: {len(templates)} legal templates, 54/54 type/size pairs, "
          f"{filtered} complete Frontier parties rejected for legendary species.")


def records_for_evolutions(rom, offset):
    while offset is not None and unpack_from("<H", rom, offset)[0] != 0xFFFF:
        yield offset
        offset += 12


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=Path("adventuramundi.gba"))
    parser.add_argument("--elf", type=Path, default=Path("adventuramundi.elf"))
    args = parser.parse_args()
    verify(args.rom, args.elf)
