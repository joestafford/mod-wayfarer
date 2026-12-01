import json
from pathlib import Path
import unittest

from tools.migrate_baseline import BASELINE


class HeirloomAuditTests(unittest.TestCase):
    def test_audit_matches_exact_keeper_catalog_and_custom_templates(self):
        content = json.loads(BASELINE.read_text())
        evidence = json.loads(BASELINE.with_name("heirloom-scaling-audit.json").read_text())
        vendor = content["npc_vendor"]
        ids = {row[vendor["columns"].index("item")] for row in vendor["rows"] if row[0] == 900001}
        actual = evidence["items"]
        self.assertEqual(len(actual), 71)
        self.assertEqual({row["id"] for row in actual}, ids)
        rows = content["item_template"]
        by_id = {row[0]: dict(zip(rows["columns"], row)) for row in rows["rows"]}
        self.assertEqual(sum(row["id"] in by_id for row in actual), 33)
        for row in actual:
            self.assertEqual([level["level"] for level in row["levels"]], [1, 10, 20, 30, 40, 50, 60, 70, 80])
            if row["id"] in by_id:
                template = by_id[row["id"]]
                self.assertEqual(row["display"], template["displayid"])
                self.assertEqual(row["distribution"], template["ScalingStatDistribution"])
                self.assertEqual(row["mask"], template["ScalingStatValue"])
        self.assertEqual(evidence["xp_spells"]["57353"]["aura"][:2], [200, 291])
