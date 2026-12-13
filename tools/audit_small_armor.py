"""Summarize rare small-slot armor from the pinned AzerothCore SQL dump."""
import argparse
from collections import defaultdict
import csv
from pathlib import Path
import re
from statistics import median

MATERIALS = {1: "Cloth", 2: "Leather", 3: "Mail", 4: "Plate"}
SLOTS = {9: "Wrists", 10: "Hands", 6: "Waist", 8: "Feet"}
LEVELS = (1, 10, 20, 30, 40, 50, 60, 70, 80)
RATING_GROUPS = ((3, 4, 5, 6, 7), (31, 32, 36, 37, 44), (12, 13, 14, 15, 48), (45,), (38,), (43,))


def observations(path):
    columns = []
    for line in path.open():
        if line.startswith("  `"):
            columns.append(line.split("`")[1])
        if not re.match(r"^\(\d+,4,[1-4],", line):
            continue
        fields = next(csv.reader([line[1:].rsplit(")", 1)[0]], quotechar="'", escapechar="\\"))
        if len(fields) != len(columns):
            raise ValueError("Unexpected SQL field count")
        row = dict(zip(columns, fields))

        def number(key):
            return int(row[key])

        slot, level, item_level = (number(key) for key in ("InventoryType", "RequiredLevel", "ItemLevel"))
        if slot not in SLOTS or number("Quality") != 3 or not 1 <= level <= 80:
            continue
        restrictions = ("itemset", "RequiredSkill", "requiredhonorrank", "RequiredReputationFaction")
        if any(number(key) for key in restrictions) or any(number(f"spellid_{i}") for i in range(1, 6)):
            continue
        stats = {number(f"stat_type{i}"): number(f"stat_value{i}") for i in range(1, 11)
                 if number(f"stat_value{i}") > 0}
        if stats.keys() & {22, 23, 24, 25, 26, 27, 35}:
            continue
        bracket = min(LEVELS, key=lambda center: (abs(center - level), center))
        if (bracket == 80 and item_level > 200) or (bracket == 70 and level >= 68 and item_level > 120):
            continue
        peaks = [max(stats.get(stat, 0) for stat in group) for group in RATING_GROUPS]
        yield (number("subclass"), slot, bracket), (number("armor"), *peaks)


def summary(values):
    ordered = sorted(values)
    lower = ordered[len(ordered) // 4]
    upper = ordered[(3 * len(ordered) - 1) // 4]
    return f"{median(ordered):g} [{lower}–{max(lower, upper)}]"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("item_template", type=Path)
    args = parser.parse_args()
    groups = defaultdict(list)
    for key, row in observations(args.item_template):
        groups[key].append(row)
    print("| Material | Slot | Required-level bracket | N | Armor | Peak primary | Combat rating | Defense | SP | AP | MP5 |")
    print("|---|---|---:|---:|---|---|---|---|---|---|---|")
    for material, name in MATERIALS.items():
        for slot, label in SLOTS.items():
            for level in LEVELS:
                rows = groups[material, slot, level]
                results = [summary(values) for values in zip(*rows)] if rows else ["—"] * 7
                print("| " + " | ".join(map(str, (name, label, level, len(rows), *results))) + " |")


if __name__ == "__main__":
    main()
