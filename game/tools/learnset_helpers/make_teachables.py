#!/usr/bin/env python3

"""
Usage: python3 make_teachable.py SOURCE_DIR

Build a C-header defining the set of teachable moves for each configured-on
species-family based on the learnable moves defined in SOURCE_DIR/all_learnables.json.

A move is "teachable" if it is:
    1. Can be taught by some Move Tutor in the overworld, which is identified by
       using the ChooseMonForMoveTutor special in a script and setting VAR_0x8005
       to the offered MOVE constant. (e.g., MOVE_SWAGGER)
    2. Assigned to some TM or HM in include/constants/tms_hms.h using the
       FOREACH_TM macro.
    3. A universal move, as defined by universalMoves in
       src/data/pokemon/special_movesets.json

For a given species, a move is considered teachable to that species if:
    1. The species can learn the move via *any* method within any Expansion-
       supported game.
    2. The species rule defined by their teachingType in the species_info folder

The move relearner's Tutor page offers more than the tutors in the overworld: every move of the
first four generations that no TM or HM teaches. Those moves follow the first MOVE_UNAVAILABLE of
each list, up to a second one, in the order in which sTutorMoveLevels unlocks them. Everything that
stops at the first MOVE_UNAVAILABLE, such as the trainers' movesets, never sees them.
"""

from itertools import chain
from textwrap import dedent

import json
import pathlib
import re
import sys
import typing

from make_learnables import from_single
from make_move_natural_levels import LEARNSETS as LEVEL_UP_LEARNSETS, natural_levels


CONFIG_ENABLED_PAT = re.compile(r"^#define P_LEARNSET_HELPER_TEACHABLE\s+(?P<cfg_val>[^ ]*)", flags=re.MULTILINE)
ALPHABETICAL_ORDER_ENABLED_PAT = re.compile(r"^#define HGSS_SORT_TMS_BY_NUM\s+(?P<cfg_val>[^ ]*)", flags=re.MULTILINE)
TM_LITERACY_PAT = re.compile(r"^#define P_TM_LITERACY\s+GEN_(?P<cfg_val>[^ ]*)", flags=re.MULTILINE)
TMHM_MACRO_PAT = re.compile(r"F\((\w+)\)")
SNAKIFY_PAT = re.compile(r"(?!^)([A-Z]+)")
MOVE_PAT = re.compile(r"^    (MOVE_\w+)(?: = (\w+))?,", flags=re.MULTILINE)

SPECIES_PAT = re.compile(r"^\s*\[SPECIES_(\w+)\]\s*=", flags=re.MULTILINE)
LEARNSET_PAT = re.compile(r"\.teachableLearnset\s*=\s*s(\w+)TeachableLearnset")
EVOLUTION_PAT = re.compile(r"\{\s*EVO_\w+,[^,{}]+,\s*SPECIES_(\w+)")

LEARNABLES_DIR = pathlib.Path("./tools/learnset_helpers/porymoves_files")

# Legends: Arceus and Legends: Z-A rework every learnset, and Z-A mixes regional forms with their base species.
REWORKED_LEARNSETS = ("la", "za")

# No species learns these by leveling up, so they unlock with their closest equivalent.
SAME_LEVEL_AS = {
    "MOVE_BLAST_BURN": "MOVE_HYPER_BEAM",
    "MOVE_DRACO_METEOR": "MOVE_LEAF_STORM",
    "MOVE_FRENZY_PLANT": "MOVE_HYPER_BEAM",
    "MOVE_HYDRO_CANNON": "MOVE_HYPER_BEAM",
    "MOVE_ROCK_CLIMB": "MOVE_DIZZY_PUNCH",
    "MOVE_SWITCHEROO": "MOVE_TRICK",
    "MOVE_VOLT_TACKLE": "MOVE_FLARE_BLITZ",
}

def enabled() -> bool:
    """
    Check if the user has explicitly enabled this opt-in helper.
    """
    with open("./include/config/pokemon.h", "r") as cfg_pokemon_fp:
        cfg_pokemon = cfg_pokemon_fp.read()
        cfg_defined = CONFIG_ENABLED_PAT.search(cfg_pokemon)
        return cfg_defined is not None and cfg_defined.group("cfg_val") in ("TRUE", "1")

def extract_repo_tms() -> typing.Generator[str, None, None]:
    """
    Yield MOVE constants assigned to a TM or HM in the user's repo.
    """
    with open("./include/constants/tms_hms.h", "r") as tmshms_fp:
        tmshms = tmshms_fp.read()
        match_it = TMHM_MACRO_PAT.finditer(tmshms)
        if not match_it:
            return

        for match in match_it:
            yield f"MOVE_{match.group(1)}"

def extract_tm_litteracy_config() -> bool:
    config = False
    with open("./include/config/pokemon.h", "r") as cfg_pokemon_fp:
        cfg_pokemon = cfg_pokemon_fp.read()
        cfg_defined = TM_LITERACY_PAT.search(cfg_pokemon)
        if cfg_defined:
            cfg_val = cfg_defined.group("cfg_val")
            if ((cfg_val == "LATEST") or (int(cfg_val) > 6)):
                config = True
    return config

def species_key(learnset: str) -> str:
    return SNAKIFY_PAT.sub(r"_\1", learnset).upper()

def extract_moves() -> tuple[dict[str, str], set[str]]:
    """
    Return the current name of every move, including the old ones, and the moves of the first four generations.
    """
    with open("./include/constants/moves.h", "r") as moves_fp:
        text = moves_fp.read()
    names = {}
    for match in MOVE_PAT.finditer(text):
        name, value = match.groups()
        # The first move of each generation is set to the previous count, not to another move.
        names[name] = value if value is not None and value.startswith("MOVE_") else name
    early_moves = {names[match.group(1)] for match in MOVE_PAT.finditer(text.split("MOVES_COUNT_GEN4,")[0])}
    return names, early_moves - {"MOVE_NONE", "MOVE_STRUGGLE"}

def extract_tutor_levels(names: dict[str, str], early_moves: set[str]) -> dict[str, int]:
    """
    Level at which the relearner's Tutor page unlocks each move: the average at which species learn it by
    leveling up. Moves that are only ever known at level 1 unlock there.
    """
    natural = {names[move]: level for move, level in natural_levels(LEVEL_UP_LEARNSETS.read_text()).items()}
    levels = {move: natural.get(move, 1) for move in early_moves}
    for move, equivalent in SAME_LEVEL_AS.items():
        assert move not in natural, f"{move} has a natural level now"
        levels[move] = natural[equivalent]
    return levels

def extract_pre_evolutions() -> dict[str, set[str]]:
    """
    Map the name of each learnset to those of the species that evolve into its own.
    """
    learnsets = {}
    evolutions = []
    for fname in sorted(pathlib.Path("./src/data/pokemon/species_info").glob("*_families.h")):
        blocks = SPECIES_PAT.split(fname.read_text())
        for species, info in zip(blocks[1::2], blocks[2::2]):
            learnset = LEARNSET_PAT.search(info)
            if learnset:
                learnsets[species] = learnset.group(1)
            evolutions.extend((species, target) for target in EVOLUTION_PAT.findall(info))
    pre_evolutions = {}
    for species, target in evolutions:
        if species in learnsets and target in learnsets and learnsets[species] != learnsets[target]:
            pre_evolutions.setdefault(learnsets[target], set()).add(learnsets[species])
    return pre_evolutions

def extract_tutor_learnables(names: dict[str, str]) -> typing.Callable[[str], set[str]]:
    """
    Return the function that gives, by the name of a species' learnset, the moves that it or the species that
    evolve into it learn in any game.
    """
    learnables = {}
    for fname in sorted(LEARNABLES_DIR.glob("*.json")):
        if fname.stem in REWORKED_LEARNSETS:
            continue
        for species, moves in from_single(fname).items():
            learnables.setdefault(species, set()).update(names.get(move, move) for move in moves)

    pre_evolutions = extract_pre_evolutions()

    def with_pre_evolutions(learnset: str) -> set[str]:
        moves = set(learnables.get(species_key(learnset), ()))
        for pre_evolution in pre_evolutions.get(learnset, ()):
            moves |= with_pre_evolutions(pre_evolution)
        return moves

    return with_pre_evolutions

def prepare_output(all_learnables: dict[str, set[str]], tms: list[str], tutors: list[str], special_movesets, repo_teaching_types, header: str) -> str:
    """
    Build the file content for teachable_learnsets.h.
    """

    tm_litteracy_config = extract_tm_litteracy_config()

    names, early_moves = extract_moves()
    tutor_levels = extract_tutor_levels(names, early_moves)
    tutor_learnables = extract_tutor_learnables(names)
    only_from_tutors = early_moves.difference(names[tm] for tm in tms)

    new = header + dedent("""
    static const u16 sNoneTeachableLearnset[] = {
        MOVE_UNAVAILABLE,
        MOVE_UNAVAILABLE,
    };
    """)

    joinpat = ",\n    "
    longest = 0
    for species_data in repo_teaching_types:
        if isinstance(species_data, str):
            new += (species_data)
            continue
        species = species_data["name"]
        teaching_type = species_data["teaching_type"]
        new += f"static const u16 s{species}TeachableLearnset[] = "
        new += "{\n"
        species_upper =  species_key(species)
        if teaching_type == "ALL_TEACHABLES":
            part1 = list(filter(lambda m: m not in special_movesets["signatureTeachables"], tms))
            part2 = list(filter(lambda m: m not in special_movesets["signatureTeachables"], tutors))
        else:
            if teaching_type == "TM_ILLITERATE":
                learnables = all_learnables[species_upper]
                if not tm_litteracy_config:
                    learnables = set(learnables).difference(special_movesets["universalMoves"])
            else:
                learnables = all_learnables[species_upper] + special_movesets["universalMoves"]
            part1 = list(filter(lambda m: m in learnables, tms))
            part2 = list(filter(lambda m: m in learnables, tutors))


        repo_species_teachables = part1 + part2
        if species_upper == "TERAPAGOS":
             repo_species_teachables = filter(lambda m: m != "MOVE_TERA_BLAST", repo_species_teachables)

        repo_species_teachables = list(dict.fromkeys(repo_species_teachables))
        relearner_tutors = {names[move] for move in part2} | (tutor_learnables(species) & only_from_tutors)
        relearner_tutors = sorted(relearner_tutors, key=lambda move: (tutor_levels[move], move))
        longest = max(longest, len(relearner_tutors))
        new += "\n".join([
            f"    {joinpat.join(chain(repo_species_teachables, ('MOVE_UNAVAILABLE',)))},",
            f"    {joinpat.join(chain(relearner_tutors, ('MOVE_UNAVAILABLE',)))},",
            "};\n",
        ])

    return new + f"\nSTATIC_ASSERT({longest} <= MAX_RELEARNER_MOVES, TutorPageFitsInTheMoveRelearner);\n"

def prepare_header(h_align: int, tmshms: list[str], tutors: list[str], universals: list[str]) -> str:
    universals_title = "Near-universal moves found in data/special_movesets.json:"
    tmhm_title = "TM/HM moves found in \"include/constants/tms_hms.h\":"
    tutor_title = "Tutor moves found from map scripts:"
    h_align = max(h_align, len(universals_title), len(tmhm_title), len(tutor_title))

    lines = [
         "//",
         "// DO NOT MODIFY THIS FILE! It is auto-generated by tools/learnset_helpers/make_teachables.py",
         "//",
         "",
        f"// {'*' * h_align} //",
        f"// {tmhm_title: >{h_align}} //",
    ]
    lines.extend([f"// - {move: <{h_align - 2}} //" for move in tmshms])
    lines.extend([
        f"// {'*' * h_align} //",
        f"// {tutor_title: <{h_align}} //",
    ])
    lines.extend([f"// - {move: <{h_align - 2}} //" for move in sorted(tutors)])
    lines.extend([
        f"// {'*' * h_align} //",
        f"// {universals_title: <{h_align}} //",
    ])
    lines.extend([f"// - {move: <{h_align - 2}} //" for move in universals])
    lines.extend([
        f"// {'*' * h_align} //",
         "",
    ])

    return "\n".join(lines)

def create_tutor_moves_array(tutors):
    """
    Generate gTutorMoves[] and the levels that unlock moves in the relearner's Tutor page.
    """
    header = dedent("""\
        // DO NOT MODIFY THIS FILE! It is auto-generated by tools/learnset_helpers/make_teachables.py
        // Needed by tutor moves relearner!

        const u16 gTutorMoves[] = {
    """)

    lines = [f"    {move}," for move in tutors]
    lines.append("    MOVE_UNAVAILABLE\n};\n")
    lines.append("// Average level at which species learn each move. It unlocks the move in the relearner's Tutor page.")
    lines.append("static const u8 sTutorMoveLevels[MOVES_COUNT_GEN4] =\n{")
    lines.extend(f"    [{move}] = {level}," for move, level in sorted(extract_tutor_levels(*extract_moves()).items()))
    lines.append("};\n")
    with open("./src/data/tutor_moves.h", "w") as f:
        f.write(header + "\n".join(lines))

def make_move_tutors(build_dir, special_movesets):
    SOURCE_TUTORS_JSON = build_dir / "all_tutors.json"

    assert SOURCE_TUTORS_JSON.exists(), f"{SOURCE_TUTORS_JSON=} does not exist"
    assert SOURCE_TUTORS_JSON.is_file(), f"{SOURCE_TUTORS_JSON=} is not a file"

    with open(SOURCE_TUTORS_JSON, "r") as fp:
        repo_tutors = json.load(fp)

    repo_tutors = sorted(list(set(repo_tutors + special_movesets["extraTutors"])))
    return repo_tutors

def main():
    if not enabled():
        quit()

    mode = None
    if len(sys.argv) < 2 or len(sys.argv) > 3:
        print("Invalid number of arguments", file=sys.stderr)
        print(__doc__, file=sys.stderr)
        quit(1)

    if len(sys.argv) == 3:
        mode = sys.argv[1]
        if mode not in ("--tutors", "--learnsets"):
            print("Unknown make_teachables mode", file=sys.stderr)
            quit(1)

    SOURCE_DIR = pathlib.Path(sys.argv[-1])

    with open("src/data/pokemon/special_movesets.json", "r") as file:
        special_movesets = json.load(file)

    repo_tutors = make_move_tutors(SOURCE_DIR, special_movesets)
    if mode != "--learnsets":
        create_tutor_moves_array(repo_tutors)
    if mode == "--tutors":
        return

    SOURCE_LEARNSETS_JSON = SOURCE_DIR / "all_learnables.json"
    SOURCE_TEACHING_TYPES_JSON = SOURCE_DIR / "all_teaching_types.json"

    assert SOURCE_LEARNSETS_JSON.exists(), f"{SOURCE_LEARNSETS_JSON=} does not exist"
    assert SOURCE_LEARNSETS_JSON.is_file(), f"{SOURCE_LEARNSETS_JSON=} is not a file"

    assert SOURCE_TEACHING_TYPES_JSON.exists(), f"{SOURCE_TEACHING_TYPES_JSON=} does not exist"
    assert SOURCE_TEACHING_TYPES_JSON.is_file(), f"{SOURCE_TEACHING_TYPES_JSON=} is not a file"

    repo_tms = list(extract_repo_tms())

    with open("./include/config/pokedex_plus_hgss.h", "r") as cfg_pokemon_fp:
        cfg_pokemon = cfg_pokemon_fp.read()
        cfg_defined = ALPHABETICAL_ORDER_ENABLED_PAT.search(cfg_pokemon)
        if cfg_defined is None or cfg_defined.group("cfg_val") in ("FALSE", "0"):
            repo_tms = sorted(repo_tms)

    h_align = max(map(lambda move: len(move), chain(special_movesets["universalMoves"], repo_tms, repo_tutors))) + 2
    header = prepare_header(h_align, repo_tms, repo_tutors, special_movesets["universalMoves"])

    with open(SOURCE_LEARNSETS_JSON, "r") as source_fp:
        all_learnables = json.load(source_fp)

    with open(SOURCE_TEACHING_TYPES_JSON, "r") as source_fp:
        repo_teaching_types = json.load(source_fp)

    content = prepare_output(all_learnables, repo_tms, repo_tutors, special_movesets, repo_teaching_types, header)
    with open("./src/data/pokemon/teachable_learnsets.h", "w") as teachables_fp:
        teachables_fp.write(content)

if __name__ == "__main__":
    main()
