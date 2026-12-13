import json
from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[2]


class ExperienceRegistryTests(unittest.TestCase):
    def test_registry_matches_all_keeper_items_and_shield_defaults(self):
        audit = json.loads((ROOT / "data/baseline/heirloom-scaling-audit.json").read_text())
        registry = (ROOT / "src/experience/HeirloomExperience.inc").read_text()
        slots = dict(zip((1, 2, 3, 5, 7, 11, 12, 13, 15, 16, 17, 20, 21, 23, 26),
                         ("Head", "Neck", "Shoulders", "Chest", "Legs", "Finger", "Trinket",
                          "Weapon", "Ranged", "Back", "MainHand", "Chest", "MainHand", "OffHand", "Ranged")))
        rows = [(int(item), category, slot, int(profile), int(spell)) for item, category, slot, profile, spell
                in re.findall(r'\{(\d+), "(\w+)", "(\w+)", (\d+), (\d+)\}', registry)]
        expected = [(item["id"], "Expanded" if item["id"] >= 910000 else "Native", slots[item["inventory_type"]],
                     item["distribution"], int(next(iter(item["experience_spells"]), 0))) for item in audit["items"]]
        self.assertEqual(len(expected), 71)
        self.assertCountEqual(rows, expected)
        self.assertIn('{id, "Shield", "OffHand", dist, 0}', registry)
        self.assertIn('#include "heirlooms/ShieldDefinitions.inc"', registry)
        for spell, base_points in (("57353", 9), ("71354", 4)):
            self.assertTrue(audit["xp_spells"][spell]["passive"])
            self.assertEqual(audit["xp_spells"][spell]["aura"], [200, 291, 0])
            self.assertEqual(audit["xp_spells"][spell]["base_points"], [base_points, base_points, 0])
        self.assertTrue(all(trigger == 1 for item in audit["items"] for trigger in item["experience_spells"].values()))
