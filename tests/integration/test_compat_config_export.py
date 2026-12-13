from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.export_compat_config import export


class CompatibilityConfigExportTests(unittest.TestCase):
    def test_allowlist_environment_and_secret_filter(self):
        with TemporaryDirectory() as tmp:
            base = Path(tmp) / "worldserver.conf.dist"
            extra = Path(tmp) / "worldserver.conf"
            base.write_text('Rate.XP.Kill = 1\nMaxPlayerLevel = 80\nWorldDatabaseInfo = "secret"\n')
            extra.write_text('Rate.XP.Kill=2\nWayfarer.Economy.ApiKey=123456\n'
                             'Wayfarer.Economy.Default.Mode=Native\nIndividualXP.XPRate="https://private"\n'
                             'IndividualXp.MaxXPRate=10\nIndividualProgression.BotAccountsMaxLevel=80\n'
                             'Wayfarer.Heirlooms.XP.Mode=Configured\nIndividualProgression.BotAccountList=123456\n')
            self.assertEqual(export([base, extra], {"AC_RATE_XP_KILL": "3"}), {
                "Rate.XP.Kill": "3", "MaxPlayerLevel": "80", "Wayfarer.Economy.Default.Mode": "Native",
                "IndividualXp.MaxXPRate": "10", "IndividualProgression.BotAccountsMaxLevel": "80",
                "Wayfarer.Heirlooms.XP.Mode": "Configured",
            })
