"""Render raw item modifiers from the scoped export and pinned extracted DBCs."""
import argparse
from pathlib import Path
import re

from audit_heirlooms import exported_items, first_mask, read_dbc
from migrate_shields import definitions

ROOT = Path(__file__).resolve().parents[1]
LEVELS = (*range(1, 11), 20, 30, 40, 50, 60, 70, 80)
ATTRIBUTES = {3: "Agility", 4: "Strength", 5: "Intellect", 6: "Spirit", 7: "Stamina",
              31: "Hit rating", 32: "Crit rating", 35: "Resilience rating", 38: "Attack power",
              43: "Mana per 5 seconds", 45: "Spell power"}
BUDGET_MASKS = ((1, 2), (2, 3), (4, 4), (8, 17), (16, 5), (262144, 18))
ARMOR_MASKS = tuple(zip((32, 64, 128, 256, 524288, 1048576, 2097152, 4194304, 8388608),
                        (6, 7, 8, 9, 19, 20, 21, 22, 23)))


def shield_curve():
    policy = (ROOT / "src/heirlooms/ShieldPolicy.cpp").read_text()
    anchors = [tuple(map(int, entry)) for entry in re.findall(r"\{(\d+),\{(\d+),(\d+)\}\}", policy)]
    if [row[0] for row in anchors] != [1, *range(10, 81, 10)]:
        raise ValueError("Unexpected shield anchors in ShieldPolicy.cpp")
    curve = {}
    for (start, armor, block), (end, next_armor, next_block) in zip(anchors, anchors[1:]):
        span = end - start
        for level in range(start, end + 1):
            curve[level] = tuple((left * (end - level) + right * (level - start) + span // 2) // span
                                 for left, right in ((armor, next_armor), (block, next_block)))
    return curve


def table_row(*cells):
    print("| " + " | ".join(map(str, cells)) + " |")


def render_item(item_id, name, distribution_id, mask, static_armor, static_block, xp, distributions, values, curve=None):
    distribution = distributions[distribution_id]
    cap = distribution[21]
    weights = {ATTRIBUTES[stat]: weight for stat, weight in zip(distribution[1:11], distribution[11:21]) if stat >= 0}
    first = {}
    samples = {}
    for level in range(1, 81):
        dbc = values[min(level, cap)]
        budget = first_mask(mask, BUDGET_MASKS, dbc)
        stats = {stat: budget * weight // 10000 for stat, weight in weights.items()}
        if mask & 32768:
            stats["Spell power"] = stats.get("Spell power", 0) + dbc[16]
        for stat, value in stats.items():
            if value:
                first.setdefault(stat, level)
        armor, block = curve[level] if curve else (first_mask(mask, ARMOR_MASKS, dbc) or static_armor, static_block)
        samples[level] = (budget, armor, block, *stats.values())

    print(f"## {item_id} — {name}\n")
    print(f"Distribution {distribution_id}, cap {cap}, mask `0x{mask:X}` ({mask}). "
          f"Static armor / block {static_armor} / {static_block}. XP spell {xp or 'none'}.\n")
    print("Distribution weights and first nonzero levels. " +
          ", ".join(f"{stat} {weight}/10000 (level {first.get(stat, 'never')})" for stat, weight in weights.items()) + ".")
    if mask & 32768:
        print(f"Separate spell-power mask budget first combines to nonzero at level {first.get('Spell power', 'never')}.")
    print()
    header = ("Level", "Budget", "Armor", "Block", *stats)
    table_row(*header)
    table_row(*("---" for _ in header))
    for level in LEVELS:
        table_row(level, *samples[level])
    print()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("dbc", type=Path)
    args = parser.parse_args()
    distributions = {row[0]: row for row in read_dbc(args.dbc / "ScalingStatDistribution.dbc", 22)}
    values = {row[1]: row for row in read_dbc(args.dbc / "ScalingStatValues.dbc", 24)}
    items = sorted(exported_items(args.reference / "07_custom_item_template.sql"), key=lambda row: int(row["entry"]))
    if len(items) != 33:
        raise ValueError("Expected the 33 scoped custom heirlooms")
    curve = shield_curve()
    print("""# Expected custom heirloom modifiers

The tables give raw per-item modifiers at the AzerothCore development pin
`45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`. They use
`ScalingStatDistribution.dbc` and `ScalingStatValues.dbc` from the extracted client
data and the scoped item templates. Regenerate from the module root:

```bash
python3 tools/report_expected_heirloom_stats.py reference/wayfarer-export \\
  ../azerothcore-wotlk/env/dist/bin/dbc > docs/HEIRLOOM_EXPECTED_STATS.md
```

The core clamps the DBC row to the distribution cap, chooses the first supported
budget and armor bits in its native priority order, and divides each
`budget × weight` by 10,000 using integer truncation. Zero values contribute
nothing. The first-nonzero figures scan every level through 80. A separate
spell-power mask is added when present. Spell 57353 has nominal 10% kill/quest
XP and 71354 has nominal 5%. Their actual stacking is a gameplay test.

Shield armor and block are the Enhanced profile values with 1.000× multipliers
and a 1–80 clamp. Each is interpolated separately and rounded to nearest,
with ties upward. Native shield attributes use the 262144 DBC budget. Shields
have no XP spell. With scaling disabled, installed shields have 100 raw armor
and 2 raw block at every level.

These are predictions at the server modifier boundary. Armor and block on the
character sheet include base stats, strength, talents and auras. Tooltip
rendering can omit zero attributes or show static shield values. A Restwow
client retest at level 9 showed custom SQL heirloom attributes. Numerical
verification of equipped-character deltas remains required.
""")
    for row in items:
        if float(row["ArmorDamageModifier"]):
            raise ValueError("Unexpected additional armor damage modifier")
        xp = ", ".join(row[f"spellid_{slot}"] for slot in range(1, 6)
                       if row[f"spellid_{slot}"] in ("57353", "71354") and row[f"spelltrigger_{slot}"] == "1")
        render_item(int(row["entry"]), row["name"][1:-1].replace(r"\'", "'"),
                    int(row["ScalingStatDistribution"]), int(row["ScalingStatValue"]),
                    int(row["armor"]), int(row["block"]), xp, distributions, values)
    for item, _, _, distribution, name in definitions():
        render_item(item, name, distribution, 262144, 100, 2, "", distributions, values, curve)

    print("""## Manual checks

A Blood Elf Paladin measured 910702 at +430 armor and +9 block at level 9 and
+6,914 armor and +194 block at level 80, with level-9 attributes matching the
table. For 910703 at level 80, equipped armor and block were 7,098 and 279, and
the armor contribution matched 6,914. The 279 is a derived equipped total.
Independent Strength and block measurements are still needed.
[Acceptance evidence](ACCEPTANCE_TESTS.md#interim-manual-results)""")


if __name__ == "__main__":
    main()
