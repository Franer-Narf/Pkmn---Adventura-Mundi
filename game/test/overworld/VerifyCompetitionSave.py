#!/usr/bin/env python3
"""Check two real tournament save generations; damage only the newer bracket."""
import argparse
from pathlib import Path
import struct

from SavePatch import ID_SB2, SECTOR_SIZE, SUPPORTED_VERSIONS, Save, V


def competition(save):
    return struct.unpack_from("<Q I HH 8B", save.sb2, V["SB2.competition"])


def verify_generation(save, counter):
    slot = save.slots[save.active]
    assert slot["status"] == "OK" and slot["counter"] == counter
    assert len(save.holder) == 14
    assert save.sb2[V["SB2.saveVersion"]] in SUPPORTED_VERSIONS
    magic = V["SB2.adventuraMagic"]
    assert save.sb2[magic:magic + 4] == b"AMND"
    assert save.u16(save.sb2, V["SB2.regionChecksum"]) == save.region_checksum()
    assert save.money() == 5061
    print(f"Slot {save.active}, generation {counter}: 14/14, AMND, regional checksum valid")


def verify_world(prior, latest):
    a, b = competition(prior), competition(latest)
    assert a[:5] == b[:5] and a[2:4] == (0x104, 37)
    assert a[5:9] == (8, 3, 5, 3) and b[5:9] == (0, 3, 5, 3)
    assert prior.u32(prior.sb2, V["SB2.bankAccount"]) == 0
    assert latest.u32(latest.sb2, V["SB2.bankAccount"]) == (0x80000000 | 999999999)
    caps = V["SB1.vars"] + (0x40E5 - 0x4000) * 2
    assert prior.u16(prior.sb1, caps) == 3 and latest.u16(latest.sb1, caps) == 0
    print("World: pending rights and settled prizes belong to separate generations.")


def verify_phase8(prior, latest):
    a, b = competition(prior), competition(latest)
    assert a[:5] == b[:5] and a[2:5] == (0x104, 37, 15)
    assert a[5:9] == (15, 3, 5, 3) and b[5:9] == (0, 3, 5, 3)
    account = V["SB2.bankAccount"]
    interest = V["SB2.bankInterestDay"]
    assert prior.u32(prior.sb2, account) == 0
    assert latest.u32(latest.sb2, account) == (0x80000000 | 61200000)
    assert struct.unpack_from("<Q", prior.sb2, interest)[0] == a[0] + 1
    assert struct.unpack_from("<Q", latest.sb2, interest)[0] == a[0] + 2
    print("Phase 8: pending rights, attempts, bank, savings and interest match both generations.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--world", action="store_true", help="Check the world pending/settled fixture")
    mode.add_argument("--phase8", action="store_true", help="Check the integrated Phase 8 fixture")
    args = parser.parse_args()
    if args.saved.resolve() == args.damaged_copy.resolve():
        parser.error("provide a distinct output path")

    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)
    counter = latest.save_counter if args.world else 26
    verify_generation(prior, counter - 1)
    verify_generation(latest, counter)
    if args.phase8:
        verify_phase8(prior, latest)
    elif args.world:
        verify_world(prior, latest)
    else:
        assert competition(prior) == (128, 0x89011234, 301, 136, 9, 1, 3, 2, 1, 0, 0, 0)
        assert competition(latest) == (129, 5, 204, 7, 2, 0, 1, 0, 2, 1, 0, 0)
        assert prior.u32(prior.sb2, V["SB2.bankAccount"]) == 0
        assert latest.u32(latest.sb2, V["SB2.bankAccount"]) == (0x80000000 | 40000000)
    assert latest.pk == prior.pk
    start = V["SB1.playerParty"]
    assert latest.sb1[start:start + 600] == prior.sb1[start:start + 600]

    # Modify a competition byte, not the bank or its checksum. The engine
    # must recover all four blocks of the previous generation together.
    address = latest.holder[ID_SB2] * SECTOR_SIZE + V["SB2.competition"] + 19
    latest.flash[address] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    restored = Save(args.damaged_copy)
    assert restored.save_counter == counter - 1
    assert (restored.sb1, restored.sb2, restored.sb3, restored.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: corruption of the newest bracket recovers its predecessor and both balances together.")


if __name__ == "__main__":
    main()
