"""Keep the classified registry tied to the authoritative vendor baseline."""
from collections import Counter
import json
from pathlib import Path
import re
import unittest

from tools.migrate_baseline import BASELINE


class OfferRegistryTests(unittest.TestCase):
    def test_classification_covers_the_exact_vendor_and_custom_template_keys(self):
        baseline = json.loads(BASELINE.read_text())
        vendor = baseline["npc_vendor"]
        indices = [vendor["columns"].index(column) for column in ("entry", "item", "ExtendedCost")]
        expected = {tuple(row[i] for i in indices) for row in vendor["rows"]}
        custom_templates = baseline["item_template"]
        custom_ids = {row[custom_templates["columns"].index("entry")] for row in custom_templates["rows"]}

        registry = Path(__file__).resolve().parents[2] / "src/merchants/BaselineOffers.inc"
        actual = {}
        for line in registry.read_text().splitlines()[1:]:
            match = re.fullmatch(r'\s*\{\{(\d+), (\d+), (\d+)\}, "(\w+)", (true|false)\},', line)
            self.assertIsNotNone(match, line)
            merchant, item, cost, category, custom = match.groups()
            key = (int(merchant), int(item), int(cost))
            self.assertNotIn(key, actual)
            self.assertEqual(custom == "true", key[1] in custom_ids)
            actual[key] = category

        self.assertEqual(set(actual), expected)
        self.assertEqual(list(actual), sorted(actual))
        self.assertEqual(Counter(actual.values())["Offhands"], 2)
        self.assertNotIn("Shields", actual.values())
