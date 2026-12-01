import unittest

from tools.migrate_baseline import MigrationError
from tools.plan_native_price_reconciliation import index_terms, price_transition


class NativePriceReconciliationTests(unittest.TestCase):
    def test_dry_run_and_inverse_keep_live_terms_unmodified(self):
        before = index_terms([[17, 2, 100, 10, 0]])
        upstream = index_terms([[17, 2, 150, 15, 0]])
        current = before.copy()
        plan = price_transition(17, current, before, upstream)
        self.assertEqual(plan["expected"]["BuyPrice"], 100)
        self.assertEqual(plan["proposed"], {"BuyPrice": 150, "SellPrice": 15})
        self.assertEqual(plan["wayfarer_base_copper_to_preserve"], 100)
        self.assertEqual(current, before)
        inverse = price_transition(17, upstream, before, upstream, rollback=True)
        self.assertEqual(inverse["expected"]["BuyPrice"], 150)
        self.assertEqual(inverse["proposed"], {"BuyPrice": 100, "SellPrice": 10})

    def test_drift_and_rollback_drift(self):
        before = index_terms([[17, 2, 100, 10, 0]])
        upstream = index_terms([[17, 2, 150, 15, 0]])
        current = index_terms([[17, 2, 125, 15, 0]])
        for rollback in (False, True):
            with self.assertRaisesRegex(MigrationError, "live price terms differ"):
                price_transition(17, current, before, upstream, rollback)

    def test_ambiguous_fields_missing_evidence_and_resale(self):
        before = index_terms([[17, 2, 100, 10, 0]])
        for actual, message in [
            ([], "missing authoritative price evidence"),
            ([[17, 3, 150, 15, 0]], "ambiguous"),
            ([[17, 2, 150, 41, 0]], "resale gain"),
        ]:
            with self.subTest(actual=actual), self.assertRaisesRegex(MigrationError, message):
                price_transition(17, before, before, index_terms(actual))
