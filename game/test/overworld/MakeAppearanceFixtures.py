#!/usr/bin/env python3
"""Subtask 9.4 fixtures: own v16/AMND saves carrying 9.2 appearance values.

From an own v16 save (default: the phase 1.1 story fixture) this writes, into OUT:

  legacy-<value>.sav   the active slot with VAR_PLAYER_PALETTE = value, re-checksummed.
  female-<value>.sav   the same with playerGender = FEMALE, for the animation suites.
  slot-fallback.sav    slot 1 (newest) holds the Johto value 12 and one corrupted byte with
                       its old checksum; slot 0 is an intact older copy holding Kanto (6).
                       The game must load slot 0 and show Kanto.

Nothing else in the save changes. Usage:
  python3 test/overworld/MakeAppearanceFixtures.py OUT [SOURCE]
"""
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import SavePatch as P  # noqa: E402

VAR_PLAYER_PALETTE = 0x40FC
SB1_VARS = 6042
VAR_OFFSET = SB1_VARS + (VAR_PLAYER_PALETTE - 0x4000) * 2
LEGACY = [0, 3, 6, 9, 12, 17, 18, 23, 24, 30, 36, 0xFFFF]
DEFAULT_SOURCE = HERE.parents[2] / "docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav"


def with_var(save, value):
    struct.pack_into("<H", save.sb1, VAR_OFFSET, value)
    save.writeback()


def write(save, path):
    Path(path).write_bytes(bytes(save.flash) + save.trailer)


def copy_slot(flash, src, dst, counter):
    """Copy every sector of slot src into slot dst with a new save counter."""
    for i in range(P.SECTORS_PER_SLOT):
        a = (src * P.SECTORS_PER_SLOT + i) * P.SECTOR_SIZE
        b = (dst * P.SECTORS_PER_SLOT + i) * P.SECTOR_SIZE
        flash[b:b + P.SECTOR_SIZE] = flash[a:a + P.SECTOR_SIZE]
        footer = b + P.SECTOR_DATA_SIZE + P.SB3_CHUNK
        struct.pack_into("<I", flash, footer + 8, counter)


def main():
    out = Path(sys.argv[1])
    source = Path(sys.argv[2]) if len(sys.argv) > 2 else DEFAULT_SOURCE
    out.mkdir(parents=True, exist_ok=True)
    base = P.Save(str(source))
    if base.status != "OK":
        raise SystemExit(f"{source}: save status {base.status}")
    print(f"source {source} active slot {base.active} var {base.u16(base.sb1, VAR_OFFSET)}")
    for value in LEGACY:
        save = P.Save(str(source))
        with_var(save, value)
        check = P.Save(str(source))
        check.flash, check.trailer = save.flash, save.trailer
        check._scan()
        assert check.status == "OK" and check.u16(check.sb1, VAR_OFFSET) == value
        write(save, out / f"legacy-{value}.sav")
        print(f"legacy-{value}.sav")

    for value in (6, 12, 18):
        save = P.Save(str(source))
        save.sb2[8] = 1
        with_var(save, value)
        write(save, out / f"female-{value}.sav")
        print(f"female-{value}.sav")

    # Slot fallback: older slot 0 = Kanto, newest slot 1 = Johto with a corrupted sector.
    save = P.Save(str(source))
    active = save.active
    newest_counter = save.slots[active]["counter"] + 2
    older = 1 - active
    with_var(save, 6)
    copy_slot(save.flash, active, older, newest_counter - 1)
    save._scan()
    assert save.active == older, (save.active, older)
    with_var(save, 6)
    copy_slot(save.flash, older, active, newest_counter)
    save._scan()
    assert save.active == active
    with_var(save, 12)
    save._scan()
    assert save.status == "OK" and save.u16(save.sb1, VAR_OFFSET) == 12
    sector = next(s for s in save.slots[active]["sectors"] if s.id == P.ID_SB1_START)
    save.flash[sector.phys * P.SECTOR_SIZE + VAR_OFFSET % P.SECTOR_DATA_SIZE + 64] ^= 0xFF
    save._scan()
    assert save.slots[active]["status"] == "ERROR" and save.slots[older]["status"] == "OK"
    assert save.active == older and save.u16(save.sb1, VAR_OFFSET) == 6
    write(save, out / "slot-fallback.sav")
    print("slot-fallback.sav: newest slot corrupted, older slot holds Kanto")


if __name__ == "__main__":
    main()
