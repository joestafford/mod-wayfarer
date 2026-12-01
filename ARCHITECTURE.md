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
