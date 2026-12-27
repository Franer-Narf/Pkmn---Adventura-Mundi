#!/usr/bin/env python3
"""Check both generations written by the Phase 6 itinerary and prepare a recovery copy."""

import argparse
from pathlib import Path

from SavePatch import ID_SB2, SECTOR_SIZE, SUPPORTED_VERSIONS, Save, V


def verify_slot(save, generation, location, money, balance, owned, team_size, auto_save=True):
    slot = save.slots[save.active]
    assert slot["status"] == "OK" and slot["counter"] == generation
    assert slot["flags"].bit_count() == 14
    assert save.sb2[V["SB2.saveVersion"]] in SUPPORTED_VERSIONS
    magic = V["SB2.adventuraMagic"]
    assert save.sb2[magic:magic + 4] == b"AMND"
    assert save.u16(save.sb2, V["SB2.regionChecksum"]) == save.region_checksum()
    assert save.warp("location")[:2] == location[:2]
    assert (save.s16(save.sb1, 0), save.s16(save.sb1, 2)) == location[2:]
    assert save.money() == money
    flags = V["BANK_ACCOUNT_OPEN_BIT"] | (0 if auto_save else V["BANK_AUTO_SAVE_DISABLED_BIT"])
    assert save.u32(save.sb2, V["SB2.bankAccount"]) == flags | balance
    assert save.flag(0xDD8) == save.flag(0xDD9) == owned
    assert not save.flag(0xDD6)
    assert save.party()[0] == team_size
    print(f"Slot {save.active}, generation {generation}: 14/14, AMND, location={location}, "
          f"wallet={money}, bank={balance}, owned={owned}, party={team_size}.")


def verify_state(prior, latest):
    base = V["SB1.secretBases"]
    room = V["SB1.playerRoomDecorations"]
    inventories_end = V["SB1.tvShows"]
    assert prior.sb1[base] == latest.sb1[base] == 1
    placed = base + V["SecretBase.decorations"]
    assert prior.sb1[placed:placed + 3] == b"\x01\x25\x4c"
    assert prior.sb1[base:base + V["SecretBase.size"]] == latest.sb1[base:base + V["SecretBase.size"]]
    assert prior.sb1[room] == 88 and prior.sb1[room:inventories_end] == latest.sb1[room:inventories_end]

    region = V["SB3.region"] + V["RS.regionalTravel"]
    assert prior.sb3[region:region + V["RegionalTravel.size"]] == latest.sb3[region:region + V["RegionalTravel.size"]]
    start = V["SB1.playerParty"]
    before = [prior.sb1[start + i * 100:start + i * 100 + 8] for i in range(6)]
    after = [latest.sb1[start + i * 100:start + i * 100 + 8] for i in range(5)]
    assert after == before[1:]
    # The 6.7 fixture already contains an instrumented copy in slot 29.
    # Only the empty first slot may change during the real deposit.
    assert not prior.pk[4 + 19] & 2 and latest.pk[4 + 19] & 2
    assert latest.pk[4:12] == before[0] and latest.u16(latest.pk, 4 + 30) & 0xFFF == 0
    assert prior.pk[:4] == latest.pk[:4] and prior.pk[84:] == latest.pk[84:]
    assert prior.party()[1][0]["hp"] == 1
    assert latest.party()[1][0]["hp"] > 1

    def played(save):
        hours = save.u16(save.sb2, V["SB2.playTimeHours"])
        minutes = save.sb2[V["SB2.playTimeMinutes"]]
        seconds = save.sb2[V["SB2.playTimeSeconds"]]
        return (hours * 60 + minutes) * 60 + seconds

    assert 0 < played(latest) - played(prior) < 180


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("saved", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    args = parser.parse_args()
    if args.saved.resolve() == args.damaged_copy.resolve():
        parser.error("the recovery copy must be distinct from the original save")
    latest = Save(args.saved)
    prior = Save(args.saved, 1 - latest.active)
    verify_slot(prior, 15, (13, 10, 8, 11), 5000, 899999999, False, 6)
    verify_slot(latest, 16, (101, 1, 2, 8), 5001, 799999998, True, 5)
    verify_state(prior, latest)

    offset = latest.holder[ID_SB2] * SECTOR_SIZE + V["SB2.bankAccount"]
    latest.flash[offset] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    restored = Save(args.damaged_copy)
    assert restored.save_counter == 15
    assert (restored.sb1, restored.sb2, restored.sb3, restored.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: corruption of the newest bank sector selects all four blocks of generation 15.")


if __name__ == "__main__":
    main()
