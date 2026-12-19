#!/usr/bin/env python3
"""Verify the console generations and prepare a copy for Continue recovery."""
import argparse
from pathlib import Path

from SavePatch import SECTOR_DATA_SIZE, SECTOR_SIZE, Save, V
from VerifyPhase6Save import verify_slot


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("edited", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    args = parser.parse_args()
    if args.edited.resolve() == args.damaged_copy.resolve():
        parser.error("the recovery copy must be distinct from the original save")

    latest = Save(args.edited)
    older = Save(args.edited, 1 - latest.active)
    count, team = older.party()
    bank = older.u32(older.sb2, V["SB2.bankAccount"]) & V["BANK_BALANCE_MASK"]
    for save, counter in ((older, latest.save_counter - 1), (latest, latest.save_counter)):
        verify_slot(save, counter, (101, 2, 10, 5), older.money(), bank, True, count)

    # The first edit changed the box data of two team slots. The remaining mon records
    # and the persistent garden must be identical across the two save generations.
    party = V["SB1.playerParty"]
    before, after = older.sb1, latest.sb1
    assert all(before[party + i * 100:party + i * 100 + 80]
               != after[party + i * 100:party + i * 100 + 80] for i in range(2))
    assert before[party + 200:party + 600] == after[party + 200:party + 600]
    assert team[0]["hp"] == 7 and latest.party()[1][0]["hp"] == latest.party()[1][0]["maxhp"]
    assert team[1]["hp"] == latest.party()[1][1]["hp"] == 0
    assert older.pk == latest.pk
    for start, size in ((0x1E84, 24), (V["SB1.privateGardenTrees"], 200),
                        (V["SB1.privateGardenMarker"], 4)):
        assert before[start:start + size] == after[start:start + size]

    # Damage a byte in the selected mon's secure record of the recent slot.
    edited_offset = party + 32
    logical_sector = 1 + edited_offset // SECTOR_DATA_SIZE
    offset = latest.holder[logical_sector] * SECTOR_SIZE + edited_offset % SECTOR_DATA_SIZE
    latest.flash[offset] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    recovered = Save(args.damaged_copy)
    assert recovered.active == older.active
    assert (recovered.sb1, recovered.sb2, recovered.sb3, recovered.pk) == (older.sb1, older.sb2, older.sb3, older.pk)
    print("PASS: the older slot restores the party, both properties, bank, crops and boxes together")


if __name__ == "__main__":
    main()
