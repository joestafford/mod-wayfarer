"""Derive heirloom scaling evidence from a scoped SQL export and local WotLK DBCs."""
import argparse
import csv
import json
from pathlib import Path
import re
import struct


def read_dbc(path, width):
    raw = path.read_bytes()
    signature, count, fields, size, strings = struct.unpack_from("<4s4I", raw)
    if signature != b"WDBC" or fields != width or size != width * 4 or len(raw) != 20 + count * size + strings:
        raise ValueError(f"Unexpected layout for {path.name}")
    return list(struct.iter_unpack("<" + "i" * fields, raw[20:20 + count * size]))


def exported_items(path):
    for line in path.read_text().splitlines():
        if not line.startswith("INSERT INTO `item_template`"):
            continue
        fields, raw = line.split(" VALUES ", 1)
        cols = re.findall(r"`(\w+)`", fields)[1:]
        values = re.findall(r"'(?:\\.|[^'\\])*'|NULL|[-\d.]+", raw)
        if len(cols) != len(values):
            raise ValueError("Unsupported item template export syntax")
        yield dict(zip(cols, values))


def first_mask(mask, choices, values):
    return next((values[col] for bit, col in choices if mask & bit), 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("dbc", type=Path)
    args = parser.parse_args()

    distribution = {row[0]: row for row in read_dbc(args.dbc / "ScalingStatDistribution.dbc", 22)}
    # AzerothCore indexes this storage by the 'n' in the second format column.
    table = {row[1]: row for row in read_dbc(args.dbc / "ScalingStatValues.dbc", 24)}
    spells = {row[0]: row for row in read_dbc(args.dbc / "Spell.dbc", 234) if row[0] in (57353, 71354)}
    assets = {row[0]: row for row in read_dbc(args.dbc / "Item.dbc", 8)}
    displays = {row[0] for row in read_dbc(args.dbc / "ItemDisplayInfo.dbc", 25)}
    items = {int(row["entry"]): row for file in ("07_custom_item_template.sql", "08_existing_vendor_items.sql")
             for row in exported_items(args.reference / file)}
    with (args.reference / "10_inventory_manifest.tsv").open() as manifest:
        offers = [row for row in csv.DictReader(manifest, delimiter="\t") if row["MerchantID"] == "900001"]

    result = []
    for offer in offers:
        entry = int(offer["ItemID"])
        item = items[entry]
        cap_row = distribution.get(int(item["ScalingStatDistribution"]))
        max_level = cap_row[21] if cap_row else None
        weights = [[stat, weight] for stat, weight in zip(cap_row[1:11], cap_row[11:21]) if stat >= 0] if cap_row else []
        mask = int(item["ScalingStatValue"])
        all_samples = []
        for level in range(1, 81):
            values = table[min(level, max_level or 80)]
            budget = first_mask(mask, ((1, 2), (2, 3), (4, 4), (8, 17), (16, 5), (262144, 18)), values)
            scaled_armor = first_mask(mask, zip((32, 64, 128, 256, 524288, 1048576, 2097152, 4194304, 8388608),
                                             (6, 7, 8, 9, 19, 20, 21, 22, 23)), values)
            scaled_dps = first_mask(mask, zip((512, 1024, 2048, 4096, 8192, 16384), range(10, 16)), values)
            stats = ([[stat, (budget * weight) // 10000] for stat, weight in weights] if mask and cap_row
                     else [[int(item[f"stat_type{i}"]), int(item[f"stat_value{i}"])]
                           for i in range(1, 11) if int(item[f"stat_value{i}"] or 0)])
            damage = [float(item["dmg_min1"]), float(item["dmg_max1"])]
            if scaled_dps and int(item["class"]) == 2:
                average = scaled_dps * int(item["delay"]) / 1000
                spread = 0.2 if mask & (1024 | 4096) else 0.3
                damage = [round(average * (1 - spread), 2), round(average * (1 + spread), 2)]
            bonus = values[16] if mask & 32768 else 0
            all_samples.append({
                "level": level,
                "armor": scaled_armor or int(item["armor"]),
                "block": int(item["block"]),
                "stats": stats,
                "dps": scaled_dps,
                "first_weapon_damage": damage,
                "spell_power_mask": bonus,
                "spell_power_total": bonus + sum(value for stat, value in stats if stat == 45),
            })
        stats = {stat for stat, _ in weights}
        role = ("non-stat / proc" if not stats else "caster / support" if stats & {43, 45} or mask & 32768
                else "defensive or PvP" if stats & {12, 15, 35, 48} else "physical with resource stat"
                if stats & {3, 4, 38} and stats & {5, 6} else "physical" if stats & {3, 4, 38}
                else "caster / support" if stats & {5, 6} else "mixed / general")
        result.append({
            "id": entry, "name": offer["ItemName"],
            "collection": "legacy custom; provenance unresolved" if 910000 <= entry <= 910999 else "native WotLK",
            "inventory_type": int(item["InventoryType"]), "class": int(item["class"]), "subclass": int(item["subclass"]),
            "display": int(item["displayid"]), "display_present": int(item["displayid"]) in displays,
            "native_asset_row": entry in assets, "role_hint": role,
            "distribution": int(item["ScalingStatDistribution"]), "mask": mask, "weights": weights, "cap": max_level,
            "eligibility": {key: int(item[key]) for key in ("AllowableClass", "AllowableRace", "RequiredLevel",
                                                           "RequiredSkill", "RequiredSkillRank")},
            "experience_spells": {item[f"spellid_{n}"]: int(item[f"spelltrigger_{n}"]) for n in range(1, 6)
                                  if int(item[f"spellid_{n}"]) in spells},
            "weapon_template": {key: float(item[key]) for key in ("delay", "dmg_min1", "dmg_max1")},
            "levels": [all_samples[i - 1] for i in (1, 10, 20, 30, 40, 50, 60, 70, 80)],
        })

    assert len(result) == 71 and sum(row["id"] >= 910000 for row in result) == 33
    xp = {key: {"effect": row[71:74], "base_points": row[80:83],
                "aura": row[95:98], "stack_amount": row[49], "passive": bool(row[4] & 0x40)} for key, row in spells.items()}
    print('{"items": [')
    print(",\n".join("  " + json.dumps(item) for item in result))
    print('], "xp_spells": ' + json.dumps(xp) + '}')


if __name__ == "__main__":
    main()
