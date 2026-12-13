# Roadmap

| Milestone | Priority and exit condition |
|---|---|
| v0.1.0 Foundations of Legacy | The pinned worldserver build, startup configuration, standalone scaling and MySQL 8.4.13 tests pass locally. A fully initialized staging world confirmed restart-only policy. Rehearse the production adoption runbook on a restored backup before release. |
| v0.2.0 Availability | Registry, policy and diagnostics implemented. Validate opt-in Enhanced enforcement through client or harness purchase tests before release. |
| v0.3.0 Economy | Standalone pricing and opt-in gold quote adapter implemented. Verify exact client/server totals in live gameplay before enabling any deployed custom price. Test resale, refunds and unrelated vendors. |
| v0.4.0 Heirlooms | Classify the deployed collection and add independent collection, equipment and item acquisition settings. |
| v0.5.0 Scaling | Standalone curves, optional native-value hook and shield staging migration implemented. Verify equipped-character symmetry and tooltip behavior before release. |
| v0.6.0 XP | Equipment XP replacement and human gameplay accepted for private use. Native remains the default. Track Playerbot acceptance separately. |
| v0.7.0 Catalog expansion | Audit leveling loadout coverage by class, specialization, role, slot and level range. Prioritize gaps, document historical adaptations and validate additions in play. Follow the [guiding design principle](docs/REQUIREMENTS.md#guiding-design-principle). |
| v0.8.0 Administration | Provide scoped inspection and diagnostics for resolved policy and content. |
| v0.9.0 Validation | Run compatibility, regression and balancing suites on pinned staging builds. |
| v1.0.0 Public release | Resolve licensing and publish verified installation, upgrade and configuration documentation. |


## Economic governance before public release

Phase 6D validates the fixed and free profiles for private casual-server use.
Retain the existing protections and move expanded governance to a
pre-public-release milestone. Its scope is comprehensive resale-profit
prevention across pricing modes, configurable Deny and Floor policies,
acquisition-aware resale tracking feasibility, discount and rounding
edge cases, extended-cost economic interactions, playerbot purchasing,
remaining multiplier and availability acceptance, and exploit/abuse testing.

## Phase 6E equipment XP

The optional runtime XP hook passed reported human-player acceptance for private
casual-server use. Native remains the shipped default.

## Phase 7A catalog research

Catalog research is authorized. The [coverage audit](docs/HEIRLOOM_COVERAGE.md)
reviews the 75 effective Keeper offers and all 30 specializations. The
[proposed catalog](docs/EXPANDED_HEIRLOOM_CATALOG.md) groups 32 candidates
for approval before implementation. Research leaves the live catalog and
realm intact.

## Independent release milestones

- Playerbot gameplay acceptance for XP, equipment behavior and purchasing.
- Shield edge cases, including repeated measurements, retirement with owned
  equipment, special lifecycle cases and balance comparisons.
- [Advanced economic governance](#economic-governance-before-public-release).
- Public-release hardening, including licensing, pinned compatibility and
  clean install, adoption, upgrade and rollback verification.

These milestones remain tracked independently of catalog research and
expansion.

## Phase 7B staged equipment scaling

Phase 7B.1 passed initial reported human tests and is provisionally accepted
for private development. Broader player, balance, tooltip, lifecycle and
Playerbot checks remain open. Phase 7B.2 expands small armor using the
existing hooks and native DBC profiles. Dedicated custom attribute weights
require separate approval.

Phase 7B.3 requires approval. First validate tank one-hand, Strength
dual-wield, caster wand and Hunter weapon gaps. Prototype each approved
weapon against native speed, damage, proficiency, procs and form behavior.
Verify off-hand symmetry and current heirloom regressions before local
acquisition. Keep class relic design on its own validation path.

## Wayfarer's Companion Collection

Future independent research covers WotLK native collection capacity,
pagination and display limits, the complete summon-spell catalog, acquisition
items and creature entries, missing Stablekeeper companions, promotional
and seasonal sources, and original variants using native assets. Evaluate
optional account-wide collection and simultaneous cosmetic companions
separately. Combat pets and Hunter stable expansion are outside this scope.

### Phase 7B.2A review gates

Review the GM-only generalized attribute prototypes after the human and
Playerbot lifecycle and balance matrix. Phase 7B.3 remains gated. For future
adoption on existing heirlooms, begin with opt-in, per-item profiles and
compare native and replacement contributions before enabling a reviewed
batch. Keep IDs, acquisition and rollback independent of stat profiles.
Weapons need separate validation of DPS, delay, damage ranges, feral and
ranged behavior. Relics need class eligibility and native spell-effect
validation with their own test fixtures. Keep companion collection work
and public-release governance on their existing milestones.

### Gear Inspector and Gear Sage follow-up

Validate the first native gossip and command experience on the local realm.
Keep generalized attribute gameplay acceptance and Phase 7B.2B/7B.3 review
gated. Follow-up work includes coherent multi-slot loadouts, nested activity
and role preferences, collection pagination and broader meaningfully distinct
alternatives. An optional WotLK addon is a separate milestone gated on a
versioned, bounded, server-authoritative communication protocol. Native
commands and gossip remain supported without an addon.

Supplemental client data archives may be evaluated as separate optional
enhancements. Each enhancement needs a declared client dependency, an
independent administrator control, version and removal documentation, and
acceptance checks with the unmodified client. The Gear Inspector addon must
consume server-authoritative results and preserve the native commands and
gossip experience.

The Sage's native gossip now presents paginated results in the conversation.
Validate readability, animation and navigation using the original client.
A future optional interface can add richer item tooltips, side-by-side
visual comparisons, sorting and a level slider while sharing the same
server-authoritative calculations and availability checks. Phase 7B.2B
and 7B.3 remain gated by gameplay acceptance.

Phase 7B.2A.3 adds a local, opt-in ordinary dialogue prototype. Client
acceptance must verify refresh and cache behavior through repeated page
changes and reconnects before considering broader use. Phase 7B.2B and
7B.3 remain gated.

### Phase 7B.2A.5 acceptance gate

Gear Sage initial development is functionally complete. Preserve it as the
playtest baseline. Before 7B.2B, the owner reviews the
[essential gameplay evidence](docs/ATTRIBUTE_GAMEPLAY_ACCEPTANCE.md#evidence-and-phase-7b2b-gate),
Feral form and balance checks, and any modifier, visibility or progression
defects. Simultaneous-player dialogue, exhaustive caching, additional
lifecycle coverage and Playerbots remain open.
