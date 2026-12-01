"""Exercise migration decisions and rollback using isolated in-memory SQL fixtures.

This adapter does not reproduce MySQL column coercion, locking, or privilege rules.
"""
from collections import Counter
import json
import sqlite3
import unittest

from tools import migrate_baseline as migration


class WorldFixture:
    def __init__(self, baseline):
        self.db = sqlite3.connect(":memory:", isolation_level=None)
        for table, data in baseline.items():
            columns = ", ".join(map(migration.identifier, data["columns"]))
            keys = ", ".join(map(migration.identifier, migration.SCOPES[table][0]))
            self.db.execute(f"CREATE TABLE {table} ({columns}, PRIMARY KEY ({keys}))")
            self.db.execute(f"CREATE TABLE baseline_{table} ({columns}, PRIMARY KEY ({keys}))")
            params = ", ".join(["?"] * len(data["columns"]))
            self.db.executemany(f"INSERT INTO baseline_{table} VALUES ({params})", data["rows"])
        self.db.executescript("""
            CREATE TABLE creature_template_addon (entry);
            CREATE TABLE creature_addon (guid);
            CREATE TABLE creature_multispawn (spawnId, entry);
            CREATE TABLE creature_equip_template (CreatureID);
            CREATE TABLE creature_model_info (DisplayID PRIMARY KEY);
            CREATE TABLE wayfarer_baseline (id PRIMARY KEY, digest);
            INSERT INTO creature_model_info
                SELECT CreatureDisplayID FROM baseline_creature_template_model;
            INSERT INTO item_template (entry)
                SELECT DISTINCT v.item FROM baseline_npc_vendor v
                LEFT JOIN baseline_item_template i ON i.entry = v.item WHERE i.entry IS NULL;
        """)
        self.result = None
        self.fail_table = None

    def start_transaction(self, *, isolation_level):
        self.db.execute("BEGIN")

    @property
    def in_transaction(self):
        return self.db.in_transaction

    def commit(self):
        self.db.commit()

    def rollback(self):
        self.db.rollback()

    def execute(self, query, args=()):
        if "information_schema.TABLES" in query:
            self.result = [("InnoDB",)]
        elif "information_schema.TRIGGERS" in query:
            self.result = []
        else:
            if self.fail_table and query.startswith(f"INSERT INTO `{self.fail_table}`"):
                raise sqlite3.IntegrityError("simulated write failure")
            query = query.removesuffix(" FOR UPDATE").replace("%s", "?")
            self.result = self.db.execute(query, args).fetchall()

    def fetchall(self):
        return self.result


class BaselineMigrationTests(unittest.TestCase):
    def setUp(self):
        self.baseline = json.loads(migration.BASELINE.read_text())
        self.world = WorldFixture(self.baseline)
        self.addCleanup(self.world.db.close)

    def run_migration(self, mode, apply=True):
        return migration.migrate(self.world, self.world, self.baseline, "a" * 64, mode, apply)

    def count(self, table):
        return self.world.db.execute(f"SELECT COUNT(*) FROM {table}").fetchone()[0]

    def test_curated_offer_counts(self):
        vendors = self.baseline["npc_vendor"]["rows"]
        self.assertEqual(Counter(row[0] for row in vendors),
                         {900001: 71, 900002: 37, 900003: 31, 900004: 101, 900005: 71})
        self.assertEqual(self.count("item_template"), 278)
        self.assertEqual(self.count("baseline_item_template"), 33)

    def test_fresh_dry_run_install_and_replay(self):
        self.assertEqual(self.run_migration("fresh", False), "Fresh check passed")
        self.assertEqual(self.count("npc_vendor"), 0)
        self.assertEqual(self.run_migration("fresh"), "Fresh migration committed")
        self.assertEqual(self.count("npc_vendor"), 311)
        self.assertEqual(self.run_migration("fresh"), "Baseline already recorded and verified")
        self.assertEqual(self.count("item_template"), 311)

    def test_adopt_existing_exact_deployment(self):
        for table in migration.SCOPES:
            self.world.db.execute(f"INSERT INTO {table} SELECT * FROM baseline_{table}")
        with self.assertRaisesRegex(migration.MigrationError, "vacant scope"):
            self.run_migration("fresh")
        before = self.world.db.total_changes
        self.assertEqual(self.run_migration("adopt"), "Adopt migration committed")
        self.assertEqual(self.world.db.total_changes - before, 1)
        self.assertEqual(self.run_migration("adopt"), "Baseline already recorded and verified")

    def test_collision_and_changed_record_stop_migration(self):
        for statement in (
            "INSERT INTO item_template (entry) VALUES (910700)",
            "INSERT INTO creature (guid, id) VALUES (5300684, 1)",
            "INSERT INTO npc_vendor (entry, item, ExtendedCost) VALUES (900001, 1, 0)",
        ):
            with self.subTest(statement=statement):
                world = WorldFixture(self.baseline)
                self.addCleanup(world.db.close)
                world.db.execute(statement)
                with self.assertRaisesRegex(migration.MigrationError, "differs from the baseline"):
                    migration.migrate(world, world, self.baseline, "a" * 64, "fresh", True)
                self.assertEqual(world.db.execute("SELECT COUNT(*) FROM wayfarer_baseline").fetchone()[0], 0)
        self.run_migration("fresh")
        self.world.db.execute("UPDATE npc_vendor SET slot = 999 WHERE entry = 900001 AND item = 910750")
        with self.assertRaisesRegex(migration.MigrationError, "changed:"):
            self.run_migration("adopt")

    def test_missing_native_dependency_blocks_install(self):
        self.world.db.execute("DELETE FROM item_template WHERE entry = (SELECT MIN(entry) FROM item_template)")
        with self.assertRaisesRegex(migration.MigrationError, "Missing native vendor item"):
            self.run_migration("fresh")
        self.assertEqual(self.count("npc_vendor"), 0)

    def test_partial_failure_rolls_back_content_and_ledger(self):
        self.world.fail_table = "npc_vendor"
        with self.assertRaises(sqlite3.IntegrityError):
            self.run_migration("fresh")
        self.assertEqual(self.count("creature_template"), 0)
        self.assertEqual(self.count("item_template"), 278)
        self.assertEqual(self.count("wayfarer_baseline"), 0)


if __name__ == "__main__":
    unittest.main()
