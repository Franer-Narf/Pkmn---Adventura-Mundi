#!/usr/bin/env python3
"""Verify the marked egg in the old PC slot and its hatched identity in the new slot."""
import argparse
from pathlib import Path

from SavePatch import ID_SB2, SECTOR_SIZE, SUPPORTED_VERSIONS, Save, V, require_intact_slot


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    args = parser.parse_args()
    if args.saved.resolve() == args.damaged_copy.resolve():
        parser.error("provide a separate path for the damaged copy")

    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)
    flags = V["SB2.currentRegion"] + 2
    for saved in (prior, latest):
        require_intact_slot(saved)
        assert saved.sb2[V["SB2.saveVersion"]] in SUPPORTED_VERSIONS
        magic = V["SB2.adventuraMagic"]
        assert saved.sb2[magic:magic + 4] == b"AMND" and saved.sb2[flags] & 8
        assert saved.u16(saved.sb2, V["SB2.regionChecksum"]) == saved.region_checksum()
        print(f"Slot {saved.active}, generation {saved.slots[saved.active]['counter']}: 14/14, AMND, initialized.")

    assert latest.save_counter == prior.slots[prior.active]["counter"] + 1
    assert prior.party()[0] == 1 and latest.party()[0] == 2
    box = 4 + prior.pk[0] * 30 * V["BoxPokemon.size"]
    hatched = V["SB1.playerParty"] + 100
    assert prior.pk[box + 19] & 12 == 12 and latest.pk[box + 19] & 2 == 0
    assert latest.sb1[hatched + 19] & 12 == 0
    assert prior.pk[box:box + 8] == latest.sb1[hatched:hatched + 8]

    physical = latest.holder[ID_SB2]
    latest.flash[physical * SECTOR_SIZE + flags] ^= 8
    args.damaged_copy.write_bytes(latest.flash)
    recovered = Save(args.damaged_copy)
    assert recovered.active == prior.active
    assert (recovered.sb1, recovered.sb2, recovered.sb3, recovered.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: rollback selects the complete generation with the marked boxed egg.")


if __name__ == "__main__":
    main()
