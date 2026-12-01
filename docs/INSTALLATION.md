# Build and staging installation

The pinned core is branch `Playerbot` at `45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`. The companion playerbots commit is `63a27bf038a2215dc96d82b6a4b5027d4e8e9273`. Use a disposable core checkout with the Wayfarer directory named `modules/mod-wayfarer`. The [GitHub Actions workflow](../.github/workflows/foundation.yml) shows the exact checkout, Linux build dependencies and commands. It builds `worldserver` with the two modules linked into the core build.

```bash
cmake -S core -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMODULES=static
cmake --build build --target worldserver --parallel 2
```

On a staging worldserver with the matching WotLK data and updated databases, copy the distributed defaults to the local module configuration. Enable `Wayfarer.Debug.Enable` and start the server. Check the startup summary, then set one feature key to `2` and restart to check for a diagnostic naming that key and rejection of all settings. Correct the value, reload configuration in the running server and verify the startup snapshot does not change until restart. Verify the five native inventories remain available with the master switch disabled.

Use the [baseline migration guide](MIGRATION.md) for world content and the isolated MySQL test. The startup loader performs no database migration. The Wayfarer and playerbots build and startup config validation passed locally in Docker. The first smoke test stopped at the missing client maps. Phase 3 mounted the extracted data below and verified full world initialization, console commands and restart-only policy. Use the [Enhanced build instructions](patches/README.md) to enable the vendor authorization hooks on a disposable staging core.

## Administrator-provided client data

Use an administrator-owned WotLK 3.3.5a client installation (build 12340). Build the extractors from the pinned core with `-DTOOLS_BUILD=all`. Run `map_extractor` from the client working directory for `dbc/`, `maps/` and `Cameras/` when produced. Run `vmap4_extractor`, then `vmap4_assembler Buildings vmaps`. With those outputs available, run `mmaps_generator` for pathfinding. The pinned core's `apps/extractor/extractor.sh` shows the sequence. Use a dedicated extraction working copy because that script can clear previous outputs.

For this workspace, the administrator-provided data is already available at `../azerothcore-wotlk/env/dist/bin/` relative to the Wayfarer repository. Set `CLIENT_DATA` to its absolute path. Mount just the extracted data directory for other staging installations.

```text
client-data/
├── dbc/
├── maps/
├── vmaps/
├── mmaps/
└── Cameras/  (when produced)
```

Start staging with dedicated auth, character, world and playerbots schemas. Run the appropriate baseline migration first and confirm no database endpoint points at production. Mount the extracted data read-only when launching the worldserver container:

```bash
# Add this argument to the staging docker run or Compose mount.
--mount "type=bind,source=$CLIENT_DATA,target=/client-data,readonly"
```

Set `DataDir = "/client-data"` in the staging `worldserver.conf`. For a native process, set `DataDir` to the extracted data's absolute host path. Keep server logs, config, database volumes and build output outside that data mount. Confirm startup passes the map and DBC checks, then log in with a disposable test account and run the [vendor acceptance cases](ACCEPTANCE_TESTS.md#phase-3-vendor-staging-cases). Supply client files privately and locally. The repository has no client assets.
