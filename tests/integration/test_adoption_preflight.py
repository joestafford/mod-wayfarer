import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools import migrate_baseline as migration


class AdoptionPreflightTests(unittest.TestCase):
    def test_config_drift_compares_keys_without_printing_values(self):
        with TemporaryDirectory() as tmp:
            effective = Path(tmp) / "effective.conf"
            effective.write_text("[worldserver]\nWayfarer.Heirlooms.Expanded.Enable = 0\n")
            with self.assertRaisesRegex(migration.MigrationError, "Wayfarer.Heirlooms.Expanded.Enable"):
                migration.check_adoption_config(effective, migration.DEFAULT_CONFIG)
            migration.check_adoption_config(effective, effective)

    def test_reviewed_native_terms_cover_exact_baseline_dependencies(self):
        baseline = json.loads(migration.BASELINE.read_text())
        custom = baseline["item_template"]
        custom_ids = {row[custom["columns"].index("entry")] for row in custom["rows"]}
        vendor = baseline["npc_vendor"]
        native_ids = {row[vendor["columns"].index("item")] for row in vendor["rows"]} - custom_ids
        terms = json.loads(migration.NATIVE_TERMS.read_text())
        self.assertEqual(len(terms), 278)
        self.assertEqual({row[0] for row in terms}, native_ids)
        self.assertTrue(all(len(row) == 5 and all(isinstance(value, int) for value in row) for row in terms))

    def test_approved_native_terms_cannot_drop_dependencies(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "approved.json"
            terms = migration.read_reviewed_terms(migration.NATIVE_TERMS)
            terms[0][2] += 1
            path.write_text(json.dumps(terms))
            self.assertEqual(migration.read_reviewed_terms(path), terms)
            path.write_text(json.dumps(terms[:-1]))
            with self.assertRaisesRegex(migration.MigrationError, "cover all 278"):
                migration.read_reviewed_terms(path)
