#!/usr/bin/env python3
"""Verify the two generations before and after the daycare egg collection."""
import argparse
from pathlib import Path

from SavePatch import ID_SB1_START, SECTOR_DATA_SIZE, SECTOR_SIZE, Save, V
from VerifyPhase6Save import verify_slot


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("collected", type=Path)
    parser.add_argument("damaged_copy", type=Path)
    args = parser.parse_args()
    if args.collected.resolve() == args.damaged_copy.resolve():
        parser.error("provide a separate path for the damaged copy")

    latest = Save(args.collected)
    prior = Save(args.collected, 1 - latest.active)
    for saved, cash, bank in ((prior, 5002, 1041), (latest, 5003, 1040)):
        verify_slot(saved, saved.slots[saved.active]["counter"], (101, 1, 2, 8),
                    cash, bank, True, 6, auto_save=False)
    assert latest.save_counter == prior.slots[prior.active]["counter"] + 1

    shared = V["SB1.daycare"]
    route5 = V["SB3.region"] + V["RS.route5DayCareMon"]
    mon_size = V["DaycareMon.size"]
    steps = V["DaycareMon.steps"]
    deposits = []
    for which, start in (("sb1", shared), ("sb1", shared + mon_size), ("sb3", route5)):
        before, after = getattr(prior, which), getattr(latest, which)
        pid = prior.u32(before, start)
        assert pid and before[start:start + steps] == after[start:start + steps]
        assert latest.u32(after, start + steps) >= prior.u32(before, start + steps)
        deposits.append(pid)
    assert len(set(deposits)) == 3

    offspring = shared + V["DayCare.offspring"]
    egg = prior.u32(prior.sb1, offspring)
    flag = V["FLAG_PENDING_DAYCARE_EGG"]
    assert egg and prior.flag(flag) and not latest.flag(flag)
    assert latest.u32(latest.sb1, offspring) == 0
    party = V["SB1.playerParty"]
    last_member = party + 5 * 100
    assert prior.sb1[party:last_member] == latest.sb1[party:last_member]
    assert not prior.sb1[last_member + 19] & 4
    assert latest.sb1[last_member + 19] & 4 and latest.u32(latest.sb1, last_member) == egg
    assert prior.pk == latest.pk

    logical, in_sector = divmod(offspring, SECTOR_DATA_SIZE)
    physical = latest.holder[ID_SB1_START + logical]
    latest.flash[physical * SECTOR_SIZE + in_sector] ^= 1
    args.damaged_copy.write_bytes(latest.flash)
    recovered = Save(args.damaged_copy)
    assert recovered.active == prior.active
    assert recovered.save_counter == prior.slots[prior.active]["counter"]
    assert (recovered.sb1, recovered.sb2, recovered.sb3, recovered.pk) == (prior.sb1, prior.sb2, prior.sb3, prior.pk)
    print("PASS: rollback restores both daycare banks, the pending egg, party, cash, bank and regional records")
    counters = (prior.u32(prior.sb1, shared + steps), prior.u32(prior.sb1, shared + mon_size + steps),
                prior.u32(prior.sb3, route5 + steps), prior.u32(prior.sb1, shared + V["DayCare.stepCounter"]))
    print("DAYCARE_RECOVERY", recovered.save_counter,
          *(f"{value:08X}" for value in (*deposits, egg, prior.u32(prior.sb1, last_member), *counters)))


if __name__ == "__main__":
    main()
