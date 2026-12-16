import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
import deploy_locations as locations


class LocationTests(unittest.TestCase):
    def setUp(self):
        self.sites = json.loads(locations.PROFILE.read_text())

    def test_preview(self):
        sql = locations.generate(self.sites)
        self.assertIn('ROLLBACK;', sql)
        self.assertNotRegex(sql, r'CREATE TABLE|INSERT INTO (wayfarer_|creature)|COMMIT;')

    def test_additive(self):
        sql = locations.generate(self.sites, True)
        self.assertIn('5300691,5300698', sql)
        self.assertIn('COMMIT;', sql)
        self.assertNotRegex(sql, r'(?im)^(UPDATE|DELETE|REPLACE|INSERT INTO (npc_vendor|item_template))')

    def test_collision(self):
        self.sites[1]['sage'][0] = self.sites[0]['merchants'][0][0]
        self.assertRaises(ValueError, locations.generate, self.sites)

    def test_drift(self):
        self.sites[0]['merchants'][0][2] += 1
        self.assertRaises(ValueError, locations.generate, self.sites)

    def test_missing_merchant(self):
        self.sites[1]['merchants'].pop()
        self.assertRaises(ValueError, locations.generate, self.sites)

    def test_ironforge_upgrade(self):
        from upgrade_ironforge import upgrade
        old = json.loads(locations.PROFILE.with_name('family-v1.json').read_text())
        self.assertEqual(old[0], self.sites[0])
        preview = locations.generate(old, False, upgrade)
        self.assertNotRegex(preview, r'(?m)^(UPDATE |INSERT INTO item_template|COMMIT;)')
        sql = locations.generate(old, True, upgrade)
        self.assertEqual(sql.count('INSERT INTO wf_shields '), 4)
        self.assertIn('UPDATE creature c JOIN wf_move m USING(guid,id,map)', sql)
        self.assertNotIn('INSERT INTO npc_vendor', sql)
        self.assertEqual(sql.count('COMMIT;'), 1)
