#!/usr/bin/env python3
"""Check on the linked ROM and its sources that the game stops at generation 4.

No enabled species, form, type, move or item newer than generation 4 may reach
the player, except the items listed in KEPT_ITEMS. Run from game/.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import re

from AuditPokedex import (Cartridge, FLAGS, LEVEL_UP_LEARNSET, MEGA, NAT, REGIONAL,
                          SPECIES_SIZE, explicit_numbers)

TYPES, ITEMS = 6, 14
TEACHABLE_LEARNSET, EGG_LEARNSET = 152, 156
TYPE_FAIRY = 19
LAST_GEN4_SPECIES, LAST_GEN4_MOVE = 493, 467
# Needed to finish the Pokédex without trading, or rewards made for this edition.
KEPT_ITEMS = {"LINKING_CORD", "PRISM_SCALE", "ICE_STONE",
              "CATCHING_CHARM", "EXP_CHARM", "OVAL_CHARM", "SHINY_CHARM"}
LATE_ITEMS = set("""
ABILITY_CAPSULE ABILITY_PATCH ABILITY_SHIELD ABSORB_BULB ADRENALINE_ORB AIR_BALLOON ASSAULT_VEST
AUSPICIOUS_ARMOR BALM_MUSHROOM BIG_NUGGET BINDING_BAND BLACK_AUGURITE BLUNDER_POLICY BOOSTER_ENERGY
BOTTLE_CAP CASTELIACONE CATCHING_CHARM CELL_BATTERY CLEAR_AMULET COMET_SHARD COVERT_CLOAK DREAM_BALL
EJECT_BUTTON EJECT_PACK ELECTRIC_SEED EVIOLITE EXP_CHARM FAIRY_FEATHER FLOAT_STONE GALARICA_CUFF
GALARICA_WREATH GOLD_BOTTLE_CAP GRASSY_SEED HEAVY_DUTY_BOOTS ICE_STONE KEE_BERRY LINKING_CORD
LOADED_DICE LUMINOUS_MOSS LUMIOSE_GALETTE MALICIOUS_ARMOR MARANGA_BERRY MEGA_RING METAL_ALLOY
MIRROR_HERB MISTY_SEED OVAL_CHARM PEAT_BLOCK PEARL_STRING PIXIE_PLATE PRISM_SCALE PROTECTIVE_PADS
PSYCHIC_SEED PUNCHING_GLOVE RED_CARD RELIC_COPPER RELIC_CROWN RELIC_GOLD RELIC_SILVER RELIC_STATUE
RELIC_VASE RING_TARGET ROCKY_HELMET ROOM_SERVICE ROSELI_BERRY SACHET SAFETY_GOGGLES SHALOUR_SABLE
SHINY_CHARM SNOWBALL SWEET_APPLE SWEET_HEART TART_APPLE TERRAIN_EXTENDER THROAT_SPRAY
UTILITY_UMBRELLA WEAKNESS_POLICY WHIPPED_DREAM CRACKED_POT CHIPPED_POT
""".split())
LATE_ITEM_PATTERN = re.compile(r"(?:\w+_MINT|\w+_FEATHER|EXP_CANDY_\w+|DYNAMAX_\w+|\w+_TERA_SHARD|"
                               r"\w+_NECTAR|\w+_MEMORY|\w+_SWEET|\w+_GEM|\w+IUM_Z|\w+NITE(?:_[XYZ])?|\w+ITE_[XYZ])")
KEPT_PATTERN_EXCEPTIONS = {"METEORITE"}
# Every place where a script or data file can hand an item to the player or a trainer.
ITEM_SOURCES = ("data/maps", "data/scripts", "data/event_scripts.s", "src/data/trainers.party",
                "src/data/trainers_frlg.party", "src/data/sinnoh_rematches.party", "src/battle_net.c", "src/competition.c",
                "src/private_garden_crops.c", "src/battle_script_commands.c", "src/data/battle_frontier", "src/data/trade.h")


def item_name(text):
    return re.sub(r"\W+", "_", text.strip().removeprefix("ITEM_").replace("'", "").upper())


def is_late_item(name, stones):
    if name in KEPT_ITEMS or name in KEPT_PATTERN_EXCEPTIONS:
        return False
    return name in LATE_ITEMS or name in stones or bool(LATE_ITEM_PATTERN.fullmatch(name))


def source_files():
    for source in map(Path, ITEM_SOURCES):
        yield from ([source] if source.is_file() else
                    (path for path in source.rglob("*") if path.suffix in {".inc", ".json", ".h"}))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=Path("adventuramundi.gba"))
    parser.add_argument("--elf", type=Path, default=Path("adventuramundi.elf"))
    args = parser.parse_args()
    cart = Cartridge(args.rom, args.elf)
    species = explicit_numbers("include/constants/species.h", "SPECIES_")
    moves = {number: name for name, number in explicit_numbers("include/constants/moves.h", "MOVE_").items()}
    # The first move of each generation takes its number from the previous count.
    header = Path("include/constants/moves.h").read_text()
    for first, count in re.findall(r"(MOVE_\w+) = (MOVES_COUNT_GEN\d),", header):
        last = re.search(rf"MOVE_\w+ = (\d+),\s*{count},", header)
        moves[int(last[1]) + 1] = first
    items = explicit_numbers("include/constants/items.h", "ITEM_")
    names = {}
    for name, number in species.items():
        names.setdefault(number, name)
    problems = defaultdict(list)

    offsets = dict(enumerate(cart.records("gSpeciesInfo", SPECIES_SIZE)))
    bulbasaur, pikachu = offsets[species["SPECIES_BULBASAUR"]], offsets[species["SPECIES_PIKACHU"]]
    # Deliberately fail if a new build shifts the layout.
    assert list(cart.rom[bulbasaur + TYPES:bulbasaur + TYPES + 2]) == [13, 4]
    assert cart.half(pikachu + ITEMS + 2) == items["ITEM_LIGHT_BALL"]
    stones = {name.removeprefix("ITEM_") for name in re.findall(
        r"FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM,\s*\w+,\s*(ITEM_\w+)",
        Path("src/data/pokemon/form_change_tables.h").read_text())}
    late_ids = {number for name, number in items.items() if is_late_item(name.removeprefix("ITEM_"), stones)}

    enabled = [sp for sp, at in offsets.items() if sp and cart.half(at + NAT) and cart.rom[at]]
    for sp in enabled:
        at, name = offsets[sp], names.get(sp, str(sp))
        if cart.half(at + NAT) > LAST_GEN4_SPECIES:
            problems["especies"].append(name)
        if cart.word(at + FLAGS) & (MEGA | REGIONAL):
            problems["formas"].append(name)
        if TYPE_FAIRY in cart.rom[at + TYPES:at + TYPES + 2]:
            problems["tipo Hada"].append(name)
        for slot in range(2):
            if cart.half(at + ITEMS + 2 * slot) in late_ids:
                problems["objetos salvajes"].append(name)
        for field, stride in ((LEVEL_UP_LEARNSET, 4), (TEACHABLE_LEARNSET, 2), (EGG_LEARNSET, 2)):
            for entry in cart.sequence(cart.pointer(at + field), stride):
                move = cart.half(entry)
                if move > LAST_GEN4_MOVE and moves.get(move) != "MOVE_UNAVAILABLE":
                    problems["movimientos"].append(f"{name}: {moves.get(move, move)}")

    late_moves = {re.sub(r"\W|_", "", name.removeprefix("MOVE_")): name
                  for number, name in moves.items() if number > LAST_GEN4_MOVE}
    for party in ("src/data/trainers.party", "src/data/trainers_frlg.party", "src/data/sinnoh_rematches.party"):
        for line in Path(party).read_text().splitlines():
            if line.startswith("- ") and re.sub(r"\W|_", "", line[2:].removeprefix("MOVE_")).upper() in late_moves:
                problems["ataques de rivales"].append(f"{party}: {line}")
            if " @ " in line and is_late_item(item_name(line.split(" @ ")[1]), stones):
                problems["objetos de rivales"].append(f"{party}: {line}")
    for path in source_files():
        for name in re.findall(r"\bITEM_(\w+)\b", path.read_text(errors="replace")):
            if is_late_item(name, stones):
                problems["objetos entregados"].append(f"{path}: {name}")

    print(f"{len(enabled)} IDs, {len({cart.half(offsets[sp] + NAT) for sp in enabled})} entradas nacionales, "
          f"{len(late_ids)} objetos vigilados")
    for kind, found in problems.items():
        print(f"{kind}: {len(found)}: {', '.join(sorted(set(found))[:12])}")
    if problems:
        raise SystemExit("FAIL")
    print("PASS")


if __name__ == "__main__":
    main()
