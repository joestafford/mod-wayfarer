# Module architecture

Load and validate one immutable startup policy snapshot. Resolve merchant and vendor row acquisition, price policies and scaling profiles before their first use. Acquisition filtering must cover the listing and the server purchase check, including direct purchase requests. Equipment bonuses remain independent of vendor availability. The economy layer must produce the same payable terms for display and validation. Preserve native paths until a candidate pricing mechanism passes the [acceptance tests](docs/ACCEPTANCE_TESTS.md).

Native world tables hold content. Proposed module tables include `wayfarer_merchant` and `wayfarer_inventory` for managed entries and vendor row keys, `wayfarer_item` and `wayfarer_heirloom` for ownership metadata and classification, `wayfarer_price` for scoped policy, and `wayfarer_scaling_profile`, `wayfarer_scaling_curve` and `wayfarer_scaling_item` for reusable curves and assignments. Finalize keys and relationships after inspecting the target schema. The reference `npc_vendor` primary key was reported as `(entry, item, ExtendedCost)` with slot, maxcount, incrtime and VerifiedBuild also present.

## Module layout

The pinned fork generates `Addmod_wayfarerScripts()` for `modules/mod-wayfarer`. Its database updater discovers module SQL under `data/sql/db-world`. Baseline migration is an explicit administrator action outside the automatic updater. The loader, startup configuration and standalone scaling engine are implemented. Phase 3 adds the merchant registry, acquisition policy and read-only commands. Standard uses native vendors. Enhanced uses the versioned vendor authorization API. [AzerothCore module guide](https://www.azerothcore.org/wiki/create-a-module)

## Runtime boundaries

The loader registers a startup-only world script and administrator commands. It validates the full availability policy before publishing it and ignores configuration reloads. The curated offer classifications index the verified migration baseline by merchant, item and extended cost. They carry policy categories and native/custom tags. The world database still owns vendor selection, stock, price, item definition and spawn records.

A single policy resolver evaluates both the physical NPC and the effective inventory source. The guarded adapter sends both listing and purchase through this resolver when the proposed core hook exists. No vendor cache or templates are modified. Merchant and collection gates are authoritative. Offer, item and category overrides select the first applicable rule beneath those gates. Diagnostics share the same policy and label the enforcement backend.

The economy engine resolves startup rules against the same merchant and offer keys. Enhanced can provide experimental gold quotes through an independent core hook after availability, while native extended costs stay in the core. The standalone scaling engine and native XP paths do not consult acquisition policy. The [vendor compatibility analysis](docs/COMPATIBILITY.md#vendor-availability-and-pricing) documents the hook and boundaries.

## Shield scaling

The standalone engine evaluates armor and block curves using exact integer arithmetic. It clamps to configured bounds covered by the anchors, applies independent fixed-point multipliers to the interpolated result, and rounds once to nearest with ties upward. The experimental reference curve remains a test profile.

Native shield armor uses `BASE_VALUE`, and the experimental mask 262144 does not select native armor scaling. The original stat-value hook cannot reliably distinguish the item bonus path from the weapon damage path. Standard keeps native scaling. Enhanced can register the independent experimental armor/block hook. The [lifecycle analysis](docs/COMPATIBILITY.md#shield-modifier-lifecycle) documents the proposed single-point core API and runtime cases needed to prove symmetry. Client tooltips may continue displaying static template armor and block.

The [heirloom and scaling design](docs/HEIRLOOM_SCALING.md) includes the shield migration, read-only diagnostics and Phase 6 XP research.

## Equipment experience

The XP policy reads an immutable equipment registry and resolves startup rules independently of vendor availability. An optional single-provider core hook replaces managed equipment contributions at native kill and quest aura aggregation, before the existing reward callbacks. The [experience audit](docs/EXPERIENCE.md) describes the contract.

## Phase 7B.1 equipment scaling architecture

Keep equipment identity and display separate from native classification
(class, subclass, slot, proficiency) and from intent (mechanical purposes
and supported playstyles). A distribution describes the types and relative
attribute weights. A budget supplies the level-dependent magnitudes.
Acquisition, XP and modifier application remain separate. The same curve
may serve several identities, and one identity can be relevant to several
playstyles without adding class restrictions.

The pilot implements a typed prototype registry and a reusable armor
curve keyed by native slot and material. The item lookup resolves that
curve and confirms the loaded template matches its expected classification,
display, distribution and mask. A startup coefficient configures armor
in thousandths. `StatCurve` validates bounds and anchor order, clamps
levels, and rounds once using integer arithmetic. Native item templates
own the attribute distribution and mask. This uses the existing native
attribute lifecycle rather than injecting a second modifier. The existing
generic armor/block hook replaces the armor input once. Shield behavior
and equipment XP are independent.

Template ownership and GM acquisition use a separate experimental ledger.
Neither the verified baseline ledger nor the persistent vendor data needs a
schema redesign. Retirement stops grants and preserves equipped scaling
under the active profile. For general deployment, profile ID,
slot/material curve, channel, role distribution, and override can be
validated independently at startup. Future coefficients and per-item
overrides should resolve to a frozen profile at startup. Weapon and relic
consumers may reuse scalar curves and eligibility boundaries once their
native effects are measured. Per-item attribute overrides and external
profile tables remain design work. See [itemization evidence](docs/SMALL_ARMOR_ITEMIZATION.md).

## Phase 7B.2 catalog lifecycle

The expansion verifies all 28 registered templates and the expected Keeper
cache before adding runtime-only offers. Keeper slot categories are part
of the existing availability registry and use the same category, item and
exact-offer precedence. The expansion ledger is separate from the original
pilot grant ledger. Retiring offers leaves both template ownership and
the equipped scaling path intact. The shipped default omits the activation
switch. Standard can retain installed items and native DBC stats but cannot
apply custom armor or expose the experimental runtime offers.

## Generalized item attributes

The Enhanced build adds a generic optional stat-row provider at
`Player::_ApplyItemBonuses`. The armor and block hooks expose different
channels. Existing per-row native hooks depend on the source template or DBC
layout and cannot represent an independent sparse profile. The provider
supplies up to ten stat rows to the existing signed apply/remove switch and
bypasses the DBC spell-power supplement for replaced items. Returning no rows
via the optional preserves the existing native path. An explicitly empty
replacement suppresses the managed template and DBC rows.

Wayfarer installs the provider at startup for matching prototype templates.
An invalid config or unavailable hook disables the feature. The pinned core's
level transition removes equipment mods before changing the level and reapplies
them afterward through the normal equipment path. A core upgrade must preserve
that sequence and re-validate lifecycle call sites. See the profile math and
supported fields in [Attribute scaling](docs/ATTRIBUTE_SCALING.md).

## Equipment transparency and discovery

Players should be able to understand the equipment they acquire, the benefits
it provides, how it evolves, and the alternatives available to them. Custom
equipment mechanics must remain transparent, accessible, and consistent with
server-authoritative behavior. Recommendations support varied playstyles and
explain the tradeoffs without prescribing an endgame build.

The [Gear Inspector](docs/GEAR_INSPECTOR.md) shares read-only native preview
helpers and the same module calculations used for applying custom armor,
shield block, stat rows and XP policy. The [Gear Sage](docs/GEAR_SAGE.md)
adapts that information to native gossip. It uses a separate NPC entry,
script and migration. Both access paths are read-only and share visibility
and availability checks. Client navigation and performance acceptance are
tracked separately from calculation tests.

## Progressive client enhancement

The unmodified WotLK 3.3.5a client is the foundational operating mode.
Optional Lua addons and supplemental client data archives may improve
presentation, accessibility, immersion, and functionality. Features that
require enhanced clients must declare their client dependencies, have
independent administrator controls, and remain isolated from foundational
gameplay, equipment progression, merchants, and existing character state.

The server owns gameplay decisions, equipment calculations, acquisition
policies, eligibility, and character state in both modes. Version each
enhancement and document installation, compatibility, coexistence with
other modifications, and removal. Removing an enhancement must preserve
access to baseline gameplay and character progression.

## Conversation-first presentation

The Gear Sage presents equipment and recommendation results in native
gossip. It shares the equipment calculations, candidate ranking and detail
formatters with chat. Separate presentation paths preserve chat commands
and provide a basis for a future optional client interface.

Gossip results use bounded lists in the caller's native PlayerMenu. Context
and action data are attached to server-generated options rather than stored
in a parallel session map. A new page replaces the previous options and uses
a different row ID range. The core verifies the sender and selected row,
and the Sage rechecks interaction range, configuration, visibility, live
offers and current equipment before displaying details. No player-specific
results enter shared NPC text records or the database.

### Experimental ordinary NPC dialogue

The [dynamic dialogue extension](docs/DYNAMIC_NPC_DIALOGUE.md) separates
informational bodies from action rows. Enhanced builds can serve a bounded,
private body through the native NPC text request in the active PlayerMenu.
The module keeps navigation in its existing server-owned option context and
renders the same results through fallback gossip or explicit chat reports.

The Gear Sage foundation closed after initial human-client acceptance of
the native dialogue and formatting. Generalized attribute acceptance uses
administrator diagnostics for prototypes and the approved Sage interface
for public-gear consistency tests. The rendering and acquisition
boundaries are independent.
