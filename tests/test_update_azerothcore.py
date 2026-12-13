"""Exercise the updater using only temporary local repositories."""

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[1] / "tools/update_azerothcore.py"


def git(path, *args):
    return subprocess.check_output(
        ["git", "-C", str(path), "-c", "user.name=Test", "-c", "user.email=test@example.invalid",
         "-c", "commit.gpgsign=false", *args], text=True
    ).strip()


class UpdateTest(unittest.TestCase):
    def test_group_preflight_and_repeat(self):
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp)
            git(source, "init", "-q", "-b", "Playerbot")
            (source / "modules").mkdir()
            (source / "modules/CMakeLists.txt").touch()
            (source / ".gitignore").write_text("/modules/mod-*/\n")
            git(source, "add", ".")
            git(source, "commit", "-qm", "base")
            base = git(source, "rev-parse", "HEAD")
            core = source / "core"
            module = core / "modules/mod-test"
            git(source, "clone", "-q", ".", str(core))
            git(source, "clone", "-q", ".", str(module))
            git(source, "commit", "--allow-empty", "-qm", "update")
            target = git(source, "rev-parse", "HEAD")

            def update(*args, code=0):
                result = subprocess.run([sys.executable, str(SCRIPT), str(core), *args],
                                        capture_output=True, text=True)
                self.assertEqual(result.returncode, code, result.stderr)
                return [git(repo, "rev-parse", "HEAD") for repo in (core, module)]

            self.assertEqual(update(), [base, base])
            local = module / "local"
            local.touch()
            self.assertEqual(update("--apply", code=1), [base, base])
            local.unlink()
            self.assertEqual(update("--apply"), [target, target])
            self.assertEqual(update("--apply"), [target, target])


if __name__ == "__main__":
    unittest.main()
