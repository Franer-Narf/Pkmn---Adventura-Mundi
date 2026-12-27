#!/usr/bin/env python3
"""Verify the Jirachi retry and catch generations and prepare a corrupt copy."""
import argparse
from pathlib import Path

from SavePatch import ID_SB1_START, SECTOR_DATA_SIZE, SECTOR_SIZE, SUPPORTED_VERSIONS, Save, V

ATTEMPT_OFFSET = V["SB1.vars"] + (0x40DB - 0x4000) * 2
JIRACHI_DEX_BIT = 384


def verify(save, stamp, caught):
    slot = save.slots[save.active]
    assert slot["status"] == "OK" and len(save.holder) == 14
    assert save.sb2[V["SB2.saveVersion"]] in SUPPORTED_VERSIONS
    magic = V["SB2.adventuraMagic"]
    assert save.sb2[magic:magic + 4] == b"AMND"
    assert save.u16(save.sb2, V["SB2.regionChecksum"]) == save.region_checksum()
    assert save.u32(save.sb1, ATTEMPT_OFFSET) == stamp
    assert save.flag(0xDD8) and save.flag(0xDD9) and save.flag(0xDE0) == caught
    assert save.sb1[V["SB1.dexSeen"] + JIRACHI_DEX_BIT // 8] & 1
    assert bool(save.sb1[V["SB1.dexCaught"] + JIRACHI_DEX_BIT // 8] & 1) == caught
    assert save.party()[0] == 1 + caught
    print(f"Generation {slot['counter']}: 14/14 sectors, AMND, day stamp {stamp}, caught={caught}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    args = parser.parse_args()
    if args.saved.resolve() == args.damaged_copy.resolve():
        parser.error("provide a distinct output path")

    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)
    verify(latest, 3, True)
    verify(prior, 2, False)
    prior_counter = prior.slots[prior.active]["counter"]
    assert latest.slots[latest.active]["counter"] == prior_counter + 1
    assert latest.money() == prior.money()
    assert latest.u32(latest.sb2, V["SB2.bankAccount"]) == prior.u32(prior.sb2, V["SB2.bankAccount"])
    assert latest.pk == prior.pk

    sector, offset = divmod(ATTEMPT_OFFSET, SECTOR_DATA_SIZE)
    latest.flash[latest.holder[ID_SB1_START + sector] * SECTOR_SIZE + offset] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    restored = Save(args.damaged_copy)
    assert restored.slots[restored.active]["counter"] == prior_counter
    assert (restored.sb1, restored.sb2, restored.sb3, restored.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: the failed-night generation is recovered with all four save blocks.")


if __name__ == "__main__":
    main()
