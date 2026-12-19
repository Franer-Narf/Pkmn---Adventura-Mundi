#!/usr/bin/env python3
"""Verify the saving preference and balances in successive save generations."""
import argparse
from pathlib import Path
import struct

from SavePatch import ID_SB2, SECTOR_SIZE, Save, V
from VerifyPhase6Save import verify_slot


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    args = parser.parse_args()
    if args.saved.resolve() == args.damaged_copy.resolve():
        parser.error("provide a separate path for the damaged copy")
    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)

    for save, cash, bank, day, enabled in ((prior, 5001, 1022, 8074, True),
                                          (latest, 5002, 1041, 8075, False)):
        counter = 25 if enabled else 26
        verify_slot(save, counter, (101, 1, 2, 8), cash, bank, True, 5, auto_save=enabled)
        encoded, = struct.unpack_from("<Q", save.sb2, V["SB2.bankInterestDay"])
        assert encoded == day + 1
        print(f"Recorded paid day: {day}. Auto-save: {'on' if enabled else 'off'}.")

    start = V["SB1.playerParty"]
    assert latest.sb1[start:start + 600] == prior.sb1[start:start + 600]
    assert latest.pk == prior.pk
    for start, size in ((0x1E84, 24), (V["SB1.privateGardenTrees"], 200),
                        (V["SB1.privateGardenMarker"], 4)):
        assert latest.sb1[start:start + size] == prior.sb1[start:start + size]

    # Damage just the preference bit in the recent account. The same checksum
    # protects the flag and balance, so the complete prior generation must win.
    offset = latest.holder[ID_SB2] * SECTOR_SIZE + V["SB2.bankAccount"] + 3
    latest.flash[offset] ^= 0x40
    args.damaged_copy.write_bytes(latest.flash)
    recovered = Save(args.damaged_copy)
    assert recovered.active == prior.active and recovered.save_counter == 25
    assert (recovered.sb1, recovered.sb2, recovered.sb3, recovered.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: the wallet, bank, preference, paid day, crops and party recover together")


if __name__ == "__main__":
    main()
