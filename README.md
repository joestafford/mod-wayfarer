# Wayfarer's Consortium

Wayfarer's Consortium (`mod-wayfarer`) is an in-development AzerothCore module for the WotLK 3.3.5a client. It aims to preserve five existing merchants and their inventories while giving administrators control over acquisition, prices, heirloom XP and equipment scaling. The target includes the playerbots fork and compatibility with mod-individual-xp. The baseline uses native client assets and prefers existing AzerothCore hooks. Players can use the original 3.3.5a client or choose compatible optional enhancements.

The November 30, 2026 reference export verifies 311 vendor entries, including 33 deployed custom heirlooms. A staging migration tool supports fresh installation and adoption of that baseline. The C++ foundation includes startup configuration and standalone scaling. Phase 3 adds merchant classification, startup availability rules and administrator diagnostics. Standard uses native vendors. Enhanced enforces availability through the optional [core extension](docs/patches/README.md).

- [Guiding design principle](docs/REQUIREMENTS.md#guiding-design-principle), [technical requirements](docs/REQUIREMENTS.md#technical-requirements) and [architecture](ARCHITECTURE.md)
- [Merchant catalog](docs/MERCHANT_CATALOG.md) and [item catalog](docs/ITEM_CATALOG.md) and [inventory classification](docs/INVENTORY_CLASSIFICATION.md)
- [Installation status](docs/INSTALLATION.md), [migration and export procedure](docs/MIGRATION.md), [production adoption runbook](docs/PRODUCTION_ADOPTION.md) and [configuration](docs/CONFIGURATION.md)
- [Target discovery and compatibility](docs/COMPATIBILITY.md), [research questions](docs/RESEARCH.md) and [acceptance tests](docs/ACCEPTANCE_TESTS.md)
- [Economy design and configuration](docs/ECONOMY.md) and [native price audit](docs/NATIVE_PRICE_AUDIT.md)
- [Heirloom scaling and shield staging](docs/HEIRLOOM_SCALING.md) and [production parity inputs](docs/PRODUCTION_PARITY.md)
- [Roadmap](ROADMAP.md), [changelog](CHANGELOG.md) and [repository instructions](AGENTS.md)

Native equipment XP is the default. The optional core extension enables live equipment XP replacement. The [experience guide](docs/EXPERIENCE.md) documents the integration and test profiles.

The [local playtest runbook](docs/LOCAL_PLAYTEST.md) covers the persistent realm, operator commands and administrator acceptance profiles.

### Adopting existing merchants in two cities

Use `tools/deploy_locations.py` for the family world with five existing merchants
in each of Silvermoon and Ironforge. Use this path instead of the single-site
baseline and Sage installers. The historical baseline stays intact.
`data/locations/family.json` lists each city's map, merchant rows
(GUID, entry, X, Y, Z, facing) and Sage row (same fields except entry).
All sites share one catalog and Sage template 900006. Add sites only after
reviewing their existing merchant exports. Changing an owned site requires
a separate migration. Avoid single-site retirement scripts after adoption.

Generate the preview with `python3 -B tools/deploy_locations.py > check.sql`
and installation with `python3 -B tools/deploy_locations.py --apply > apply.sql`.
Run each using MySQL 8.4 batch input, e.g.
`sudo mysql --skip-force --skip-reconnect acore_world < check.sql`.
Stop on any error. After preview, stop the worldserver, take a verified backup,
run apply.sql and repeat check.sql. Ledger creation commits separately and
may leave empty tables on failure. The serializable transaction checks existing
rows and inserts only missing Sage records and ownership metadata. No gear
expansion is installed. Expect 10 merchants, 2 previously owned Sages on
postflight and 311 offers. Restart and check gossip, height and facing near
each Keeper in game. Ironforge coordinates are provisional until visually tested.

#### Ironforge relocation and first shield installation

For worlds already adopted with family-v1.json, generate a one-time preview
with `python3 -B tools/upgrade_ironforge.py > check.sql` and use the same
command with `--apply` before the redirection for apply.sql. Follow the
backup and shutdown procedure above. For postflight use the current
`deploy_locations.py` preview, since the upgrade intentionally rejects a
second installation. The six Ironforge GUIDs move together with the location
digest and four experimental shield templates and offers. MySQL DDL can
leave an empty shield ledger on failure. Inspect before retrying. Verify
`wayfarer scaling` after startup (75 Keeper cache entries with only shields
added, 71 persistent). Check spacing and floor height in game. No extra
armor is installed.
