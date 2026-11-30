# Wayfarer's Consortium — agent instructions

Target AzerothCore WotLK 3.3.5a, including the playerbots fork. No client modifications; prefer zero core modifications. This repository starts as a design handoff, not a working module.

## First tasks
1. Read README, architecture, requirements, migration, catalog and tests. Locate the actual AzerothCore checkout and record its commit, module loader conventions, compiler and database schemas. Do not assume access to production.
2. Obtain scoped world database exports from the administrator; preserve all five merchants and their exact inventories, spawn/model records and item definitions. Do not invent missing inventory entries.
3. Implement non-destructive fresh-install and adoption migrations with collision checks, transactions and repeatability tests.
4. Implement startup-only configuration, independent merchant/category availability, pricing and scaling. Prove vendor purchase validation and client-visible prices before enabling pricing modes.
5. Prototype shield scaling using the existing hook described in ARCHITECTURE.md; compile and test before publishing shields.
6. Audit retail and historical heirloom catalogs against reliable sources before claiming completeness.

## Rules
- Never delete player-owned items or mutate unrelated item templates, vendors or spawns.
- No production database writes, deployments or secret collection without explicit administrator authorization.
- Do not commit credentials, private hostnames, character/account data, full database dumps, binaries or client assets.
- Preserve stable custom IDs and existing server behavior during adoption. Fail on unexpected collisions; never use blanket REPLACE or DELETE.
- Availability controls acquisition, not ownership or equip rights. Disabling content must not erase items.
- Scaling and pricing settings are restart-only initially; ensure symmetric stat apply/remove and no drift.
- Use native assets, spells and currencies when possible. Do not promise arbitrary vendor-specific gold pricing or native stat multipliers until verified.
- Keep tests, documentation and configuration in sync. Clearly label proposed vs verified features. Verify upstream licensing before public release; do not assume a license.
- Work in small reviewable commits. Do not push or deploy without user direction.
