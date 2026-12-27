#!/usr/bin/env python3
"""Verify a save written during the 9.5 appearance matrix.

Both slots must hold 14 valid sectors, save version 16, the AMND magic and a matching regional
checksum. The newest generation must carry the expected gender and VAR_PLAYER_PALETTE value,
which 9.4 stores in place (no new save fields). Optionally write a copy whose newest sector is
damaged and confirm the previous generation is what a load would restore.
"""
import argparse
from pathlib import Path

from SavePatch import ID_SB1_START, SECTOR_DATA_SIZE, SECTOR_SIZE, SUPPORTED_VERSIONS, Save, V

VAR_PLAYER_PALETTE = 0x40FC
LOOK_OFFSET = V["SB1.vars"] + (VAR_PLAYER_PALETTE - 0x4000) * 2
FLASH_SIZE = 131072


def check_slot(save, label):
    slot = save.slots[save.active]
    assert slot["status"] == "OK" and len(save.holder) == 14, f"{label}: {slot}"
    assert save.sb2[V["SB2.saveVersion"]] in SUPPORTED_VERSIONS, f"{label}: version"
    magic = V["SB2.adventuraMagic"]
    assert save.sb2[magic:magic + 4] == b"AMND", f"{label}: magic"
    assert save.u16(save.sb2, V["SB2.regionChecksum"]) == save.region_checksum(), f"{label}: region checksum"
    return slot["counter"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("--gender", type=int, required=True)
    parser.add_argument("--look", type=int, required=True, help="stored VAR_PLAYER_PALETTE value")
    parser.add_argument("--damaged-copy", type=Path)
    args = parser.parse_args()

    size = args.saved.stat().st_size
    assert size >= FLASH_SIZE, f"flash is {size} B"
    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)
    newest = check_slot(latest, "newest")
    older = check_slot(prior, "previous")
    gender = latest.sb2[V["SB2.playerGender"]]
    look = latest.u16(latest.sb1, LOOK_OFFSET)
    assert gender == args.gender and look == args.look, f"gender={gender} look={look}"
    print(f"Generations {older} and {newest}: 14/14 sectors each, v16, AMND, regional checksum;"
          f" newest gender={gender} appearance={look}")

    if args.damaged_copy:
        if args.damaged_copy.resolve() == args.saved.resolve():
            parser.error("provide a distinct output path")
        sector, offset = divmod(LOOK_OFFSET, SECTOR_DATA_SIZE)
        latest.flash[latest.holder[ID_SB1_START + sector] * SECTOR_SIZE + offset] ^= 1
        args.damaged_copy.write_bytes(latest.flash)
        restored = Save(args.damaged_copy)
        assert restored.slots[restored.active]["counter"] == older
        assert (restored.sb1, restored.sb2, restored.sb3, restored.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
        print(f"PASS: damaging the newest appearance sector restores generation {older} intact")
    else:
        print("PASS")


if __name__ == "__main__":
    main()
