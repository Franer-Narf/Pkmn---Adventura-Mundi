#!/usr/bin/env python3
"""Verify the integrated Phase 7 save pair and prepare an older-generation Continue fixture."""

import argparse
from pathlib import Path
from struct import unpack_from

from SavePatch import ID_SB2, SECTOR_SIZE, SUPPORTED_VERSIONS, Save, V, require_intact_slot


def section(block, offset, size):
    return bytes(block[offset:offset + size])


def slices(save):
    base = V["SB1.secretBases"]
    room = V["SB1.playerRoomDecorations"]
    route5 = V["SB3.region"] + V["RS.route5DayCareMon"]
    travel = V["SB3.region"] + V["RS.regionalTravel"]
    return {
        "base": section(save.sb1, base, 160) + section(save.sb1, room, 176),
        "crops": section(save.sb1, 0x1E84, 24) + section(save.sb1, V["SB1.privateGardenTrees"], 204),
        "nurseries": section(save.sb1, V["SB1.daycare"], 288) + section(save.sb3, route5, 140),
        "party": section(save.sb1, V["SB1.playerParty"], 600),
        "boxes": bytes(save.pk),
        "travel": section(save.sb3, travel, 168),
    }


def fingerprint(data):
    value = 0x811C9DC5
    for byte in data:
        value = (value ^ byte) * 0x01000193 & 0xFFFFFFFF
    return f"{value:08x}"


def account(save):
    return save.u32(save.sb2, V["SB2.bankAccount"])


def paid_day(save):
    return unpack_from("<Q", save.sb2, V["SB2.bankInterestDay"])[0]


def verify_slot(save):
    require_intact_slot(save)
    generation = save.slots[save.active]["counter"]
    assert save.slots[save.active]["flags"].bit_count() == 14
    assert save.sb2[V["SB2.saveVersion"]] in SUPPORTED_VERSIONS
    assert section(save.sb2, V["SB2.adventuraMagic"], 4) == b"AMND"
    assert save.u16(save.sb2, V["SB2.regionChecksum"]) == save.region_checksum()
    assert save.warp("location")[:2] == (101, 1)
    assert (save.s16(save.sb1, 0), save.s16(save.sb1, 2)) == (2, 8)
    assert save.flag(0xDD8) and save.flag(0xDD9) and save.party()[0] == 6
    print(f"PASS: slot {save.active}, generation {generation}, 14/14 sectors, AMND, "
          f"regional checksum, both deeds, wallet={save.money()}, "
          f"bank={account(save) & 0x3FFFFFFF}, last-day record={paid_day(save)}, "
          f"savings={'off' if account(save) & 0x40000000 else 'on'}.")
    return generation


def verify_changes(prior, latest, before, after):
    old_account, new_account = account(prior), account(latest)
    assert old_account >> 30 == 2 and new_account >> 30 == 3
    assert paid_day(latest) == paid_day(prior) + 1
    assert new_account == (old_account | 0x40000000) + (old_account & 0x3FFFFFFF) // 50 - 1
    assert latest.money() == prior.money() + 1
    for key in ("base", "crops", "travel"):
        assert before[key] == after[key], key
    assert before["base"][0] == 1 and before["base"][18] == 1
    assert before["crops"][-4:] == b"GRD4"
    assert all(record[0] and record[1] & 0x7F == 5
               for record in (before["crops"][i:i + 8] for i in range(0, 224, 8)))
    old_nursery, new_nursery = before["nurseries"], after["nurseries"]
    for start in (0, 140, 288):
        assert old_nursery[start + 19] & 2
        assert old_nursery[start:start + 136] == new_nursery[start:start + 136]
    pending = old_nursery[280:284]
    assert pending != bytes(4) and new_nursery[280:284] == bytes(4)
    assert prior.flag(0x86) and not latest.flag(0x86)
    assert before["party"][:500] == after["party"][:500]
    assert before["party"][519] & 4 == 0 and after["party"][519] & 4
    assert after["party"][500:504] == pending
    original = before["party"][500:508]
    assert original != after["party"][500:508]
    old_boxes, new_boxes = before["boxes"], after["boxes"]
    changed = [i for i in range(4, 4 + 420 * 80, 80)
               if old_boxes[i:i + 80] != new_boxes[i:i + 80]]
    assert len(changed) == 1
    added = changed[0]
    assert not old_boxes[added + 19] & 2 and new_boxes[added + 19] & 2
    assert new_boxes[added:added + 8] == original
    assert all(old_boxes[i:i + 8] != original for i in range(4, 4 + 420 * 80, 80))
    assert old_boxes[:added] == new_boxes[:added] and old_boxes[added + 80:] == new_boxes[added + 80:]
    print("PASS: credit, preference, withdrawal, PC deposit and egg delivery each change once; "
          "28 ripe plots, decorated base, travel and all three day care deposits remain coherent.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    parser.add_argument("oracle", type=Path)
    args = parser.parse_args()
    if len({path.resolve() for path in (args.saved, args.damaged_copy, args.oracle)}) != 3:
        parser.error("keep the source, damaged copy and oracle in distinct files")

    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)
    prior_gen = verify_slot(prior)
    assert verify_slot(latest) == prior_gen + 1
    before, after = slices(prior), slices(latest)
    verify_changes(prior, latest, before, after)
    offset = latest.holder[ID_SB2] * SECTOR_SIZE + V["SB2.bankAccount"]
    latest.flash[offset] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    restored = Save(args.damaged_copy)
    assert restored.save_counter == prior_gen
    assert (restored.sb1, restored.sb2, restored.sb3, restored.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: the invalid newest sector rolls back all four blocks to exactly the older generation.")

    values = [str(prior_gen), str(prior.money()), str(account(prior)), str(paid_day(prior))]
    values.extend(fingerprint(data) for data in before.values())
    args.oracle.write_text(" ".join(values) + "\n")


if __name__ == "__main__":
    main()
