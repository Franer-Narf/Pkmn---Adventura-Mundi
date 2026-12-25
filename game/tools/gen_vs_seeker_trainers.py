#!/usr/bin/env python3
"""Extract battle identities and rematch dialogue for the VS Seeker.

Run from game/ and redirect stdout to data/scripts/vs_seeker_trainers.inc.
Direct trainerbattle scripts are decoded from their first command by the engine, which
also reads their speech there. Only those with their own rematch lines need a row.
"""
from pathlib import Path
import json
import re


# Leaders and rivals whose scripts only speak of a first meeting, a badge or a League title.
INTROS = {
    "VioletCity_Gym_EventScript_Falkner": "VSSeeker_Text_FalknerIntro",
    "AzaleaTown_Gym_EventScript_Bugsy": "VSSeeker_Text_BugsyIntro",
    "GoldenrodCity_Gym_EventScript_Whitney": "VSSeeker_Text_WhitneyIntro",
    "EcruteakCity_Gym_EventScript_Morty": "VSSeeker_Text_MortyIntro",
    "CianwoodGym_EventScript_Chuck": "VSSeeker_Text_ChuckIntro",
    "OlivineCity_Gym_EventScript_Jasmine": "VSSeeker_Text_JasmineIntro",
    "MahoganyTown_Gym_EventScript_Pryce": "VSSeeker_Text_PryceIntro",
    "BlackthornGym_EventScript_Clair": "VSSeeker_Text_ClairIntro",
    "PewterCity_Gym_EventScript_Brock": "VSSeeker_Text_BrockIntro",
    "CeruleanCity_Gym_EventScript_Misty": "VSSeeker_Text_MistyIntro",
    "VermilionCity_Gym_EventScript_LtSurge": "VSSeeker_Text_LtSurgeIntro",
    "CeladonCity_Gym_EventScript_Erika": "VSSeeker_Text_ErikaIntro",
    "FuchsiaCity_Gym_EventScript_Koga": "VSSeeker_Text_KogaIntro",
    "SaffronCity_Gym_EventScript_Sabrina": "SaffronCity_Gym_Text_RematchAsk",
    "CinnabarIsland_Gym_EventScript_Blaine": "VSSeeker_Text_BlaineIntro",
    "ViridianCity_Gym_EventScript_Giovanni": "VSSeeker_Text_GiovanniIntro",
    "FortreeCity_Gym_EventScript_Winona": "VSSeeker_Text_WinonaIntro",
    "FourIsland_LoreleisHouse_EventScript_Lorelei": "VSSeeker_Text_LoreleiIntro",
}
RIVAL_SCRIPTS = ("Route103_EventScript_Rival", "Route104_EventScript_Rival", "RustboroCity_EventScript_Rival")


def load_labels():
    main = Path("data/event_scripts.s")
    includes = re.findall(r'^\s*\.include "([^"]+\.inc)"', main.read_text(), re.M)
    labels = {}
    for path in [main, *(Path(name) for name in includes)]:
        if path.name == "vs_seeker_trainers.inc" or not path.is_file():
            continue
        label = None
        for line in path.read_text().splitlines():
            line = line.split("@", 1)[0].strip()
            match = re.fullmatch(r"(\w+)::?", line)
            if match:
                label = match[1]
                labels[label] = []
            elif label and line:
                if line.startswith((".string", ".macro", ".align", ".set")):
                    label = None
                else:
                    parts = line.split(maxsplit=1)
                    args = re.split(r"\s*,\s*|\s+", parts[1].strip()) if len(parts) == 2 else []
                    labels[label].append((parts[0], args))
    return labels


def battle(opcode, args):
    """(trainer A, trainer B, doubles, intro, defeat A, defeat B, is rematch) of a trainerbattle command."""
    if opcode == "trainerbattle" and len(args) >= 16:
        return args[2], args[7], args[13], args[3], args[4], args[9], args[15]
    if not opcode.startswith("trainerbattle_") or not args:
        return None
    if opcode == "trainerbattle_two_trainers":
        return args[0], args[2], "TRUE", "NULL", args[1], args[3], "FALSE"
    double = "TRUE" if opcode in ("trainerbattle_double", "trainerbattle_rematch_double") else "FALSE"
    rematch = "TRUE" if opcode.startswith("trainerbattle_rematch") else "FALSE"
    if opcode.startswith("trainerbattle_no_intro"):
        intro, defeat = "NULL", args[1]
    elif opcode == "trainerbattle_earlyrival":
        intro, defeat = "NULL", args[2]
    else:
        intro, defeat = args[1], args[2]
    return args[0], "TRAINER_NONE", double, intro, defeat, "NULL", rematch


def walk(labels, label, visited, spoken="NULL"):
    """Battles reachable from a script. One without an intro takes the message shown before it."""
    if label in visited:
        return
    visited.add(label)
    for opcode, args in labels.get(label, []):
        if opcode in ("msgbox", "message"):
            spoken = args[0]
        match = battle(opcode, args)
        if match is not None:
            yield match if match[3] != "NULL" else (*match[:3], spoken, *match[4:])
        if args and (opcode in ("goto", "call", "goto_if", "call_if", "case", "case_default")
                     or opcode.startswith(("goto_if_", "call_if_"))):
            yield from walk(labels, args[-1], visited, spoken)
        if opcode in ("return", "end", "goto"):
            break


def speech(script, first, battles):
    """Prefer the lines written for a rematch over those of the first battle."""
    own = [b for b in battles if b[0] == first]
    chosen = next((b for b in own if b[6] == "TRUE"), own[0] if own else battles[0])
    intro, defeat, defeat_b = chosen[3:6]
    if chosen[6] != "TRUE":
        # Leaders with several teams share the defeat line of the rematch that follows the League.
        defeat = next((b[4] for b in battles if "Rematch" in b[4]), defeat)
    if script in INTROS:
        intro = INTROS[script]
    elif script in RIVAL_SCRIPTS:
        intro = "VSSeeker_Text_MayIntro" if "_MAY_" in first else "VSSeeker_Text_BrendanIntro"
    if "NULL" in (intro, defeat):
        raise SystemExit(f"{script}: {first} has no rematch dialogue")
    return intro, defeat, defeat_b


def main():
    labels = load_labels()
    objects, direct = set(), set()
    for path in sorted(Path("data/maps").glob("*/map.json")):
        map_name = path.parent.name
        if map_name.startswith(("JohtoPokemonLeague_", "PokemonLeague_")) or (
            map_name.startswith("EverGrandeCity_") and ("Room" in map_name or "Hall" in map_name)
        ):
            continue  # The League circuit has its own battle and story sequence.
        for obj in json.loads(path.read_text()).get("object_events") or []:
            script = obj.get("script")
            if script in labels and labels[script]:
                (direct if battle(*labels[script][0]) else objects).add(script)

    # The original object uses dialogue here. Link it to the original battle
    # without running its storyline or changing when the object appears.
    aliases = {
        "FourIsland_LoreleisHouse_EventScript_Lorelei":
            ("TRAINER_ELITE_FOUR_LORELEI", "VSSeeker_Text_LoreleiIntro", "VSSeeker_Text_LoreleiDefeat"),
        "VictoryRoad_1F_EventScript_EntranceWally":
            ("TRAINER_WALLY_VR_1", "VictoryRoad_1F_Text_WallyIntro", "VictoryRoad_1F_Text_WallyDefeat"),
    }
    objects.update(aliases)
    # Stern starts a scene, but the two Aqua objects are the actual combatants.
    objects.discard("SlateportCity_OceanicMuseum_2F_EventScript_CaptStern")
    # Companions battle under their own rules.
    objects.discard("Companion_EventScript_Talk")

    print("@ Generated by tools/gen_vs_seeker_trainers.py")
    print("\t.align 2")
    print("gVsSeekerScriptedRematches::")
    for script in sorted(objects):
        options, battles = {}, []
        for match in walk(labels, script, set()):
            first, second, doubles = match[:3]
            if first.startswith("TRAINER_") and first not in ("TRAINER_NONE", "TRAINER_SECRET_BASE"):
                options.setdefault((first, second), doubles)
                battles.append(match)
        if script in aliases:
            trainer, intro, defeat = aliases[script]
            options = {(trainer, "TRAINER_NONE"): "FALSE"}
            battles = [(trainer, "TRAINER_NONE", "FALSE", intro, defeat, "NULL", "TRUE")]
        if script == "Route111_EventScript_Victor":
            options = {pair: mode for pair, mode in options.items() if pair[0] == "TRAINER_VICTOR"}

        for (first, second), doubles in options.items():
            print(f"\t.4byte {script}")
            print(f"\t.2byte {first}, {second} | ({doubles} << 15)")
            print(f"\t.4byte {', '.join(speech(script, first, battles))}")
    print("\t.4byte 0, 0, 0, 0, 0")

    print("\ngVsSeekerRematchSpeeches::")
    for script in sorted(direct):
        battles = list(walk(labels, script, set()))
        first = battles[0]
        if any(match[6] == "TRUE" and match[0] == first[0] for match in battles):
            print(f"\t.4byte {script}, {', '.join(speech(script, first[0], battles)[:2])}")
        elif "NULL" in first[3:5]:
            raise SystemExit(f"{script}: {first[0]} has no dialogue")
    print("\t.4byte 0, 0, 0")


if __name__ == "__main__":
    main()
