#!/usr/bin/env python3
"""Exercise both sides of the v16/v17 boundary with disposable flash images.

Run from game/, with MGBA_HEADLESS set. Pass the built v16 game directory
(including its matching NativeRunner and symbols generator) as --previous.
"""
import argparse
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

import SavePatch as sp
from SavePatch import V

HERE = Path(__file__).resolve().parent
GAME = HERE.parents[1]
FIXTURE = GAME.parent / "docs/personal-edition/phase1-1-fixtures/own-v16-items-mail-id.raw.sav"


def check(ok, label):
    if not ok:
        raise ValueError(label)


def load(path, version, slot=None):
    save = sp.self_test(path, slot)
    sp.require_intact_slot(save)
    info = save.slots[save.active]
    check(info["status"] == "OK", "sector checksum or generation mismatch")
    check(save.sb2[V["SB2.saveVersion"]] == version, f"expected v{version}")
    pos = V["SB2.adventuraMagic"]
    check(save.sb2[pos:pos + 4] == b"AMND", "wrong game")
    check(save.region_checksum() == save.u16(save.sb2, V["SB2.regionChecksum"]), "region checksum")
    return save


def prepare(path):
    # The owned fixture has six party members, 416 boxed Pokémon, badges in
    # three regions, items and mail, but no Dex entries or machines.
    save = load(FIXTURE, 16)
    save.sb1[V["SB1.dexSeen"]] = 7
    save.sb1[V["SB1.dexCaught"]] = 3
    tm = V["SB1.bag"] + V["Bag.firstTMsHMs"]
    check(save.u16(save.sb1, tm) == 0, "expected empty TM pocket")
    struct.pack_into("<HH", save.sb1, tm, V["ITEM_TM01"], 1 ^ save.u16(save.sb2, V["SB2.encryptionKey"]))
    save.writeback()
    path.write_bytes(save.flash)


def run(root, rom, suite, source, dest, *args):
    with tempfile.TemporaryDirectory() as out:
        subprocess.run([sys.executable, root / "test/overworld/NativeRunner.py", "run",
                        HERE / "lua" / (suite + ".lua"), rom, source,
                        "--out", out, "--timeout", "500", *args], cwd=root, check=True)
        flash, = Path(out).glob("*/emulator/Verify1.sav")
        # Exclude only the emulator's optional RTC trailer.
        data = flash.read_bytes()[:sp.FLASH_SIZE]
        check(len(data) == sp.FLASH_SIZE, "short flash")
        dest.write_bytes(data)


def items(save, offset, count):
    key = save.u16(save.sb2, V["SB2.encryptionKey"])
    return [(i, n ^ key if i else 0) for i, n in
            struct.iter_unpack("<HH", save.sb1[offset:offset + 4 * count])]


def snapshot(save):
    start = V["SB1.playerPartyCount"]
    end = V["SB1.playerParty"] + V["PARTY_SIZE"] * 100
    badge_keys = ("FLAG_BADGE01_GET", "FLAG_JOHTO_BADGE_1", "FLAG_KANTO_BADGE_1")
    return {
        "party": save.sb1[start:end],
        "boxes": save.pk[:V["PK.sinnohBerries"]],
        "bag": items(save, V["SB1.bag"], V["Bag.size"] // 4),
        "money": save.money(),
        "badges": [save.flag(V[key] + n) for key in badge_keys for n in range(8)],
        "dex": [save.sb1[V[key]:V[key] + V["NUM_DEX_FLAG_BYTES"]] for key in ("SB1.dexSeen", "SB1.dexCaught")],
    }


def verify(before, after):
    reference = snapshot(before)
    actual = snapshot(after)
    for name in reference:
        check(actual[name] == reference[name], f"slot {after.active}: changed {name}")
    start = V["SB1.sinnoh"]
    bank = after.sb1[start:start + V["Sinnoh.size"]]
    check(not any(bank[4:V["Sinnoh.TMsHMs"]]), "unexpected Sinnoh progress")
    check(sum(n for n, in struct.iter_unpack("<I", bank)) % (1 << 32) == 0, "v16 sector compatibility")
    old = items(before, V["SB1.bag"] + V["Bag.firstTMsHMs"], V["BAG_TMHM_COUNT_V16"])
    new = items(after, start + V["Sinnoh.TMsHMs"], (len(bank) - V["Sinnoh.TMsHMs"]) // 4)
    check(old[0] == (V["ITEM_TM01"], 1) and new[:len(old)] == old and not any(i for i, _ in new[len(old):]),
          "TM pocket migration")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--previous", required=True, type=Path)
    parser.add_argument("--rom", type=Path, default=GAME / "adventuramundi.gba")
    args = parser.parse_args()
    previous = args.previous.resolve()
    legacy = previous / "adventuramundi.gba"
    sp.require_pins()
    with tempfile.TemporaryDirectory() as work:
        source, baseline, migrated, refused = [Path(work) / (s + ".sav") for s in ("input", "v16", "v17", "refused")]
        prepare(source)
        # Let v16 perform its own earlier friendship migration first.
        run(previous, legacy, "SinnohMigration", source, baseline)
        before = load(baseline, 16)
        check(before.dex_counts() == (2, 3) and before.party()[0] == 6, "v16 control")
        run(GAME, args.rom.resolve(), "SinnohMigration", baseline, migrated)
        for slot in (0, 1):
            after = load(migrated, 17, slot)
            check(after.slots[slot]["counter"] in (before.save_counter + 1, before.save_counter + 2), "stale slot")
            verify(before, after)
        run(previous, legacy, "RefuseAdventuraSave", migrated, refused, "--env", "PW_EXPECT_REASON=2")
        check(refused.read_bytes() == migrated.read_bytes(), "v16 changed the v17 flash")
        print("PASS: v16 -> both v17 slots, party, boxes, bag, TMs, money, badges, Dex and refusal without writing")


if __name__ == "__main__":
    main()
