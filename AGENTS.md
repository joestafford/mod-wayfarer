# Wayfarer's Consortium — agent instructions

Target AzerothCore WotLK 3.3.5a, including the playerbots fork. Preserve the unmodified client as the foundational operating mode. Prefer zero core modifications. This repository starts as a design handoff, not a working module.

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

## Heirloom design and validation

- Review playstyle alternatives by mechanical purpose across classes and
  specializations. The 30-specialization matrix is the minimum coverage audit.
- Keep appearance, equipability, attribute distribution, numerical budgets,
  acquisition and XP independent when proposing new equipment.
- Label experimental gear separately. Use evidence-based budgets, isolated
  dry-run migrations, and gameplay checks against comparable native gear.
  Document tooltip differences and keep retirement ownership-safe.

- Preserve adopted prototype IDs and player possessions when expanding the
  catalog. Keep persistent counts and experimental cache counts separate.
  Review and approve a new runtime attribute extension before implementing it.

## Equipment transparency

Players should be able to understand the equipment they acquire, the benefits it provides, how it evolves, and the alternatives available to them. Custom equipment mechanics must remain transparent, accessible, and consistent with server-authoritative behavior.

Equipment recommendations should expand player agency. Support mechanically viable alternatives beyond conventional endgame specialization builds, and explain why each recommendation fits and what it trades away.

## Progressive client enhancement

Support the unmodified World of Warcraft 3.3.5a client for foundational gameplay, equipment progression, merchant access, and existing character progression. Optional Lua addons and supplemental client data archives may extend presentation, accessibility, immersion, and functionality.

Explicitly identify features that require enhanced client capabilities. Give each an independent administrator control and isolate it from baseline gameplay. The server remains authoritative for mechanics, equipment calculations, acquisition, eligibility, and character state.

Version and document each enhancement, including supported combinations and removal instructions. Preserve player progress on removal and design for coexistence with compatible modifications wherever practical. Players choose the original or enhanced experience.

Every path deserves a legacy.

## Immersive in-world interaction

Wherever practical, Wayfarer's Consortium should present its capabilities through natural, immersive in-world interactions. Keep administrative and diagnostic mechanisms available without interrupting ordinary play. Prioritize readable, accessible, contextual information and coherent navigation. The Gear Sage should feel like a knowledgeable inhabitant of Azeroth.
