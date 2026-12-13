# Administrator tools

Use [the migration guide](../docs/MIGRATION.md) for staging check, fresh install, adoption, replay and read-only reference exports.

Use `bash tools/test_foundation.sh` for dependency-free module math and fixture tests. Use `test_mysql_staging.py` with the pinned core checkout and local reference export to test against a disposable MySQL server.

## Update AzerothCore and installed modules

Run from the Wayfarer repository with Python 3.8+ and Git. The script is standalone and can
also be copied outside the checkouts. Substitute your core path as needed.

```sh
python3 tools/update_azerothcore.py ~/azerothcore-wotlk --offline
python3 tools/update_azerothcore.py ~/azerothcore-wotlk
python3 tools/update_azerothcore.py ~/azerothcore-wotlk --apply
```

Offline mode inspects local branches. Preview fetches each configured upstream and updates
Git metadata while leaving working files and local branches alone. Apply fetches again and
fast-forwards clean checkouts. It includes independent Git repositories directly under
`modules/`, even disabled modules. Symlinks, pinned Git submodules and plain directories
are skipped. Manage those separately.

Resolve any reported local changes, untracked files, missing upstreams, detached heads,
ahead or divergent branches, or fetch failures before retrying. Preflight errors block all
branch updates. Keep other Git operations paused during the run. If applying an update fails,
earlier updates remain in place. The script does not check API compatibility, build, install,
restart services or run migrations.

Run the isolated regression test with `python3 tests/test_update_azerothcore.py`.
