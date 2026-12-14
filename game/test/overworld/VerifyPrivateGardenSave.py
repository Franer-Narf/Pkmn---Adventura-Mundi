#!/usr/bin/env python3
"""Check both garden test generations and invalidate only the newest bank sector."""
import argparse
from pathlib import Path

from SavePatch import ID_SB2, SECTOR_SIZE, Save, V
from VerifyPhase6Save import verify_slot


def played(save):
    return (save.u16(save.sb2, V["SB2.playTimeHours"]) * 60
            + save.sb2[V["SB2.playTimeMinutes"]]) * 60 + save.sb2[V["SB2.playTimeSeconds"]]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    args = parser.parse_args()
    if args.saved.resolve() == args.damaged_copy.resolve():
        parser.error("the recovery copy must be distinct from the original save")
    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)
    verify_slot(prior, 17, (101, 1, 6, 2), 5001, 799999998, True, 5)
    verify_slot(latest, 18, (101, 3, 10, 8), 5002, 799999997, True, 5)

    for name, length in (("SB1.secretBases", V["SecretBase.size"]), ("SB1.lastHealLocation", 8),
                         ("SB1.playerRoomDecorations", V["SB1.tvShows"] - V["SB1.playerRoomDecorations"])):
        offset = V[name]
        assert prior.sb1[offset:offset + length] == latest.sb1[offset:offset + length], name
    start = V["SB1.secretBases"]
    assert latest.sb1[start] == 1 and latest.sb1[start + V["SecretBase.decorations"]] == 1
    region_start = V["SB3.region"] + V["RS.regionalTravel"]
    region_end = region_start + V["RegionalTravel.size"]
    assert prior.sb3[region_start:region_end] == latest.sb3[region_start:region_end]
    assert prior.pk == latest.pk and prior.party() == latest.party()
    for i in range(5):
        start = V["SB1.playerParty"] + i * 100
        assert prior.sb1[start:start + 28] == latest.sb1[start:start + 28]
    assert 600 <= played(prior) < 1200 <= played(latest) < 1800

    bank_offset = latest.holder[ID_SB2] * SECTOR_SIZE + V["SB2.bankAccount"]
    latest.flash[bank_offset] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    restored = Save(args.damaged_copy)
    assert restored.save_counter == 17
    assert (restored.sb1, restored.sb2, restored.sb3, restored.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: verified the two generations and recovered all four underlying records of generation 17.")


if __name__ == "__main__":
    main()
