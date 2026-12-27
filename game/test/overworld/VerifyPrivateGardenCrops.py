"""Check 7.4 BG reservations and inspect or prepare disposable two-slot crop saves."""
import argparse
import json
from pathlib import Path
import struct

from SavePatch import SECTOR_DATA_SIZE, SECTOR_SIZE, SUPPORTED_VERSIONS, Save, V

ROOT = Path(__file__).resolve().parents[2]
TREES = 0x1A9C
MARKER = 0x34445247
EXTRA = V["SB1.privateGardenTrees"]
INIT = V["SB1.privateGardenMarker"]
RESERVE = V["SB1.reservedAfterPrivateGarden"]
TAIL = TREES + 125 * 8
BERRIES = 0xB6C - 46 * 4
CHERI = 514


def words(path):
    return [word for word, in struct.iter_unpack("<H", path.read_bytes())]


def audit_background():
    layouts = json.loads((ROOT / "data/layouts/layouts.json").read_text())["layouts"]
    garden = next(layout for layout in layouts if layout["id"] == "LAYOUT_PRIVATE_ISLAND_GARDEN")
    tile_defs = words(ROOT / "data/tilesets/primary/general/night_metatiles.bin")
    tile_defs += words(ROOT / "data/tilesets/secondary/rustboro/metatiles.bin")
    assert len(tile_defs) == (512 + 500) * 8
    metatiles = {cell & 1023 for path in ("blockdata_filepath", "border_filepath")
                 for cell in words(ROOT / garden[path])}
    references = {tile for i in metatiles for tile in tile_defs[i * 8:(i + 1) * 8]}
    assert 12 not in {tile >> 12 for tile in references}
    used = {tile & 1023 for tile in references}
    animations = set(range(640, 672)) | set(range(960, 964)) | set(range(1016, 1024))
    assert set(range(836, 876)).isdisjoint(used | animations)
    blocks = words(ROOT / garden["blockdata_filepath"])
    for x, y, width in [(3, 5, 3), (14, 5, 3), (2, 9, 4), (14, 9, 4)]:
        for dy in range(2):
            for dx in range(width):
                entry = blocks[(y + dy) * 20 + x + dx]
                assert entry & 0xC00 and entry >> 12 == 3
                tile = entry & 1023
                assert tile_defs[tile * 8 + 4:tile * 8 + 8] == [0] * 4
    print("PASS: 40 BG tiles and palette 12 unused by garden graphics, border and animation windows")
    print("PASS: all 28 solid soil metatiles have a transparent top layer for crop graphics")


def inject_legacy(path, output):
    save = Save(path)
    assert save.slots[save.active]["status"] == "OK"
    assert save.sb2[145] in SUPPORTED_VERSIONS and save.sb2[3884:3888] == b"AMND"
    save.sb1[EXTRA:RESERVE] = bytes([0xCC]) * (RESERVE - EXTRA)
    save.sb1[TAIL:TAIL + 24] = bytes([0xEE]) * 24
    save.sb1[RESERVE:RESERVE + 8] = b"n" * 8
    for i in (0, 57, 101, 104, 122):
        save.sb1[TREES + i * 8:TREES + i * 8 + 8] = bytes([0, 0, 0, 0, 0, 0, 0, i])
    save.writeback()
    output.write_bytes(save.flash)
    modified = Save(output)
    assert modified.slots[modified.active]["status"] == "OK"
    print("PASS: legacy residual fixture prepared with valid checksums, 131072 bytes and no RTC trailer")


def decoded(path, slot):
    save = Save(path, slot=slot)
    record = save.slots[slot]
    assert record["status"] == "OK" and record["flags"].bit_count() == 14
    assert save.sb2[145] in SUPPORTED_VERSIONS and save.sb2[3884:3888] == b"AMND"
    assert struct.unpack_from("<I", save.sb1, INIT)[0] == MARKER
    key = struct.unpack_from("<H", save.sb2, V["SB2.encryptionKey"])[0]
    qty = sum(q ^ key for berry, q in struct.iter_unpack("<HH", save.sb1[BERRIES:BERRIES + 46 * 4]) if berry == CHERI)
    stages = tuple(save.sb1[offset + 1] & 7 for offset in (TAIL, EXTRA + 24 * 8))
    yield_ = sum(save.sb1[offset + 4] & 31 for offset in (TAIL, EXTRA + 24 * 8))
    print(f"Slot {slot}, generation {record['counter']}: 14/14, stages={stages}, total yield={yield_}, Cheri={qty}")
    return save, stages, yield_, qty


def verify_recovery(path, damaged, phase):
    active = Save(path).active
    prior, old_stage, old_yield, old_bag = decoded(path, 1 - active)
    recent, new_stage, _, new_bag = decoded(path, active)
    assert recent.slots[active]["counter"] == prior.slots[1 - active]["counter"] + 1
    if phase == "plant":
        assert (old_stage, new_stage, old_bag, new_bag) == ((0, 0), (1, 1), 6, 4)
    else:
        assert old_stage == (5, 5) and new_stage == (0, 0) and old_yield > 0 and new_bag == old_bag + old_yield
    # Exercise both sector positions, one per save transition.
    crop_offset = TAIL if phase == "plant" else EXTRA
    logical_sector = 1 + crop_offset // SECTOR_DATA_SIZE
    offset = recent.holder[logical_sector] * SECTOR_SIZE + crop_offset % SECTOR_DATA_SIZE
    recent.flash[offset] ^= 1
    damaged.write_bytes(recent.flash)
    recovered = Save(damaged)
    assert recovered.active == 1 - active
    assert (recovered.sb1, recovered.sb2, recovered.sb3, recovered.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: damage recovers the complete preceding generation")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=["bg", "legacy", "plant", "harvest"])
    parser.add_argument("source", type=Path, nargs="?")
    parser.add_argument("output", type=Path, nargs="?")
    args = parser.parse_args()
    if args.mode == "bg":
        audit_background()
    elif not args.source or not args.output or args.source.resolve() == args.output.resolve():
        parser.error("provide separate source and output fixtures")
    elif args.mode == "legacy":
        inject_legacy(args.source, args.output)
    else:
        verify_recovery(args.source, args.output, args.mode)


if __name__ == "__main__":
    main()
