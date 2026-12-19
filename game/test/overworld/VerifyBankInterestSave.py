#!/usr/bin/env python3
"""Check both interest test generations and damage the newer interest day in a copy."""
import argparse
from pathlib import Path
import struct

from SavePatch import ID_SB2, SECTOR_SIZE, Save, V
from VerifyPhase6Save import verify_slot


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    parser.add_argument("initial_day", type=int)
    args = parser.parse_args()
    if args.saved.resolve() == args.damaged_copy.resolve():
        parser.error("provide a separate path for the damaged copy")
    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)

    for save, balance, day in ((prior, 1001, args.initial_day), (latest, 1021, args.initial_day + 1)):
        counter = latest.save_counter - (save is prior)
        verify_slot(save, counter, (101, 1, 2, 8), 5002, balance, True, 5)
        encoded, = struct.unpack_from("<Q", save.sb2, V["SB2.bankInterestDay"])
        assert encoded == day + 1
        print(f"Recorded paid day: {day}.")

    start = V["SB1.playerParty"]
    assert latest.sb1[start:start + 600] == prior.sb1[start:start + 600]
    assert latest.pk == prior.pk
    for start, size in ((0x1E84, 24), (V["SB1.privateGardenTrees"], 200),
                        (V["SB1.privateGardenMarker"], 4)):
        assert latest.sb1[start:start + size] == prior.sb1[start:start + size]

    # Damage a byte of the new day itself, leaving the bank balance bytes
    # untouched. The checksum must reject the entire newer generation.
    offset = latest.holder[ID_SB2] * SECTOR_SIZE + V["SB2.bankInterestDay"]
    latest.flash[offset] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    recovered = Save(args.damaged_copy)
    assert recovered.active == prior.active and recovered.save_counter == prior.slots[prior.active]["counter"]
    assert (recovered.sb1, recovered.sb2, recovered.sb3, recovered.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: the older balance, day, party, PC storage and crops recover together")


if __name__ == "__main__":
    main()
