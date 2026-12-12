"""Audit the authored message pools and compute the exact initial emotion draw."""
from collections import Counter
from pathlib import Path
import re

game = Path(__file__).resolve().parents[2]
movement = (game / "src/event_object_movement.c").read_text()
helper = (game / "src/follower_helper.c").read_text()
messages = (game / "src/data/text/follower_messages.h").read_text()
constants = (game / "include/constants/followers.h").read_text()
header = (game / "include/follower_helper.h").read_text()

reactions = movement.split("static void ChooseFollowerAction(", 1)[1]
weights_pattern = r"\[FOLLOWER_EMOTION_(\w+)\]\s*=\s*(\d+)"
weight_table = re.search(r"u8 emotion_weight\[.*?\]\s*=\s*\{(.*?)\};", reactions, re.S)[1]
weights = {key: int(value) for key, value in re.findall(weights_pattern, weight_table)}
# The enum gives the order of the cumulative boundaries in RandomWeightedIndex.
ordered = re.findall(r"^\s*FOLLOWER_EMOTION_(?!LENGTH)(\w+)\b", header, re.M)
assert len(weights) == len(ordered) == 11

def overrides(bound):
    body = re.search(rf"if \(friendship > {bound}\)\s*\{{(.*?)\}}", reactions, re.S)[1]
    return {key: int(value) for key, value in re.findall(r"emotion_weight\[FOLLOWER_EMOTION_(\w+)\] = (\d+)", body)}

def probabilities(selected):
    whole, remainder = divmod(65536, sum(selected.values()))
    start = 0
    result = {}
    for emotion in ordered:
        width = selected[emotion]
        hits = whole * width + max(0, min(remainder - start, width))
        result[emotion] = 100 * hits / 65536
        start += width
    return result

print("Friendship | Base sum | Happy + love (healthy) | Happy + love (sad weight 30)")
for friendship in (0, 80, 81, 170, 171, 191, 255):
    selected = weights.copy()
    for bound in (80, 170):
        if friendship > bound:
            selected.update(overrides(bound))
    total = sum(selected.values())
    healthy = probabilities(selected)
    selected["SAD"] = 30
    sad = probabilities(selected)
    print(f"{friendship:3} | {total:3} | {healthy['HAPPY'] + healthy['LOVE']:.4f}% | "
          f"{sad['HAPPY'] + sad['LOVE']:.4f}%")
    if friendship in (0, 81, 171):
        print("  All initial emotions:", ", ".join(f"{key}={value:.4f}%" for key, value in healthy.items()))

lookup = {}
for emotion in ordered:
    name = re.search(rf"\[FOLLOWER_EMOTION_{emotion}\]\s*=\s*\{{(\w+),", helper)[1]
    visible = int(re.search(rf"FOLLOWER_{emotion}_MESSAGE_COUNT\s+(\d+)", constants)[1])
    pool = re.search(rf"\b{name}\[\]\s*=\s*\{{(.*?)\n\}};", messages, re.S)[1]
    entries = re.findall(r"\{\s*(s\w+)(?:\s*,\s*EventScript_\w+)?\s*\}", pool)
    assert len(entries) == pool.count("{") and visible <= len(entries) and visible > 0
    assert all(re.search(rf"\b{entry}\[\]\s*=\s*_", messages) for entry in entries)
    lookup[emotion] = len(entries)
    print(f"{emotion:9} {visible}/{len(entries)} entries available at base")

special = re.findall(r"\.emotion = FOLLOWER_EMOTION_(\w+), \.index = (\d+)", reactions)
assert len(special) == 6 and all(0 <= int(index) < lookup[emotion] for emotion, index in special)
conditional = re.findall(r"\[COND_MSG_(?!COUNT\])\w+\]\s*=\s*\{(.*?)(?=\n    \},)", helper, re.S)
names = re.findall(r"^\s*COND_MSG_(?!NONE|COUNT)(\w+),", header.split("enum ConditionalMessage", 1)[1], re.M)
assert len(conditional) == len(names)
spreads = Counter()
for block in conditional:
    assert ".emotion =" in block and ".conditions =" in block
    assert len(re.findall(r"\bMATCH_\w+\(", block)) in range(1, 6)
    if ".textSpread = 1" in block:
        name = re.search(r"\.text = \(u8\*\)(\w+),", block)[1]
        entries = re.search(rf"\b{name}\[\]\s*=\s*\{{([^}}]+)}};", helper)[1].split(",")
        entries = [item.strip() for item in entries]
        assert entries[-1] == "NULL" and 1 <= len(entries) - 1 <= 4
        spreads[len(entries) - 1] += 1
    else:
        assert re.search(r"\.text = sCondMsg\d+,", block)
print(f"PASS: {len(ordered)} pools, {len(special)} indexed specials, "
      f"{len(conditional)} scripted conditions, {dict(sorted(spreads.items()))} alternate text lists")
