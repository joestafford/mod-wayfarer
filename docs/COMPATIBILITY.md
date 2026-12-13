# Target discovery and compatibility

| Check | Baseline result |
|---|---|
| Local playerbots-compatible core | Sibling `azerothcore-wotlk` checkout at `45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8` |
| Local mod-playerbots | `63a27bf038a2215dc96d82b6a4b5027d4e8e9273` |
| Compiler | Core CMake specifies C++20. Local Apple Clang 21.0.0, arm64. Reference compiler and build settings pending. |
| Module discovery | `modules/CMakeLists.txt` generates `Addmod_wayfarerScripts()` and discovers module configuration. `UpdateFetcher.cpp` discovers SQL under `data/sql/db-world`. Module registration verified in a local Docker startup smoke test. |
| World schema | Reference MySQL 8.4.13 and InnoDB. The core base dump uses `id1`/ `id2`/ `id3`. World update `2026_06_16_00.sql` converts these to `creature.id` and `creature_multispawn`, matching the spawn schema expected by the pinned runtime. |
| mod-individual-xp | No checkout found in the local core tree. Deployment revision and XP interoperability pending. |

Confirm that the local revisions match the deployed build. Run the migration against an updated staging world schema. The repository contains GPLv3 license text and the pinned core checkout contains GPLv2 license text. Review licensing for the exact published combination before release.

## Phase 2 validation

| Check | Result |
|---|---|
| Standalone C++20 | Configuration parsing, gate resolution, interpolation, clamping, multipliers, rounding and validation passed with Apple Clang 21. |
| Reference content | Canonical baseline unchanged. All 278 native dependency IDs occur in the pinned core's base item dump. |
| MySQL 8.4 | Passed locally in Docker on MySQL 8.4.13 with the pinned world schema and actual reference export. See [migration](MIGRATION.md) for the verified counts and cases. |
| Pinned worldserver build | Built and linked in Docker on Ubuntu 24.04 ARM64 with Wayfarer and the pinned playerbots module. Both registration symbols were present. The core used Release optimization and the module translation units used `-O0` for this local smoke build. |
| Runtime | Valid settings loaded and an invalid merchant switch rejected the startup snapshot in the linked build with playerbots enabled. Initialization reached the client map check. Reload, gameplay and companion module interoperability remain unverified without extracted client assets. |

The core loads module configuration in `worldserver/Main.cpp` before initializing scripts. `World::LoadConfigSettings` subsequently fires `OnAfterConfigLoad` with the reload flag. The startup configuration script subscribes to this hook. Phase 3 also registers administrator commands.

## Shield modifier lifecycle

Source inspection at the pinned revision found the following paths.

| Event | Call path and implications |
|---|---|
| Equip, unequip and swaps | `PlayerStorage.cpp` routes equipment through `EquipItem` or `RemoveItem` and invokes `_ApplyItemMods` with the corresponding apply/remove flag. `SwapItem` uses core inventory operations. `_ApplyItemMods` exits for invalid slots, absent items or templates, and broken items before reaching `_ApplyItemBonuses`. |
| Login and logout | Inventory loading invokes `_ApplyAllItemMods`, which calls `_ApplyItemBonuses` directly for eligible, unbroken gear. `WorldSession::LogoutPlayer` saves and removes the player object from the map. Its logout hook is an object lifecycle event and gives no matching per-item modifier removal contract. |
| Level changes | `GiveLevel` runs `_ApplyAllLevelScaleItemMods(false)` before the level change and `_ApplyAllLevelScaleItemMods(true)` afterward. Both passes currently call the full `_ApplyItemMods` for eligible unbroken items. |
| Full resets and recalculation | `_RemoveAllStatBonuses` and `_ApplyAllStatBonuses` batch item and aura modifiers with updates suspended, then call `UpdateAllStats`. Their item loops call `_ApplyItemBonuses` directly. A plain `UpdateAllStats` or `UpdateArmor` recomputes from existing modifiers without reapplying item bonuses. |
| Breakage and repair | `DurabilityPointsLoss` removes modifiers before transitioning an equipped item to zero durability and reapplies after a broken item becomes usable. `DurabilityRepair` reapplies after restoring durability. |
| Talent and aura changes | Talent reset removes talent spells and auras. Base-armor percentage auras update `BASE_PCT`, and `UpdateArmor` multiplies native shield `BASE_VALUE` by it. Block uses native flat block plus strength and its percentage modifier. Talent changes need no extra item delta. |
| Bot equipment | The inspected playerbots equip action uses `SwapItem`. Factory and AI eligibility also have their own filters, including the core equip eligibility hook. Validate template selection, off-hand swaps and bot relog in a running fork. |

```text
equip/remove, level change, break/repair -> _ApplyItemMods
login and full stat rebuild            -> _ApplyAllItemMods / _RemoveAllItemMods
                                            |
                                            v
                                      _ApplyItemBonuses
                                      |  scaling-value hook
                                      |  native armor and block
                                      v
                                      _ApplyWeaponDamage (off-hand is an attack slot)
                                      |  scaling-value hook again
                                      v
                                      native weapon damage

disarm and shapeshift aura paths ----> _ApplyWeaponDamage directly
```

In `_ApplyItemBonuses`, the first hook invocation is after the optional missing-distribution guard and before the optional missing-values guard. The current level-up caller uses full item modifiers. In `_ApplyWeaponDamage` the same hook is before the attack-usability early return. The two call sites pass the same argument types, with no phase discriminator. A direct side effect can double-apply during equip/remove or change shield defense during disarm. An explicit native scaling mask also takes precedence over the hook's mask result. The proposed mask does not select a native armor curve.

Other existing hooks do not provide a complete replacement boundary. `OnPlayerApplyItemModsBefore` is inside the unscaled item-stat loop. `OnPlayerCustomScalingStatValue` is inside the scaled fallback without a distribution. Neither exposes both the separately applied armor and block values. The armor-damage modifier hook only gates a separate bonus. Weapon damage, enchantments, equip and level notifications cover different subsets of the lifecycle. No safe deterministic module-only adjustment was identified for the proposed templates.

The [proposed core patch](patches/item-armor-and-block.patch) provides one generic value hook inside `_ApplyItemBonuses` after scaling guards and before the native armor and block writes. It keeps the native modifier categories and the same resolution path for apply and remove. The hook can return deterministic target values from the item and current level without a character cache. The patch passed `git apply --check` against the pinned checkout. It has not been applied, compiled or exercised in a worldserver. Before enabling shields, test disarm followed by swap, level and relog in addition to ordinary item operations. The hook inherits core item lifecycle guards, including any differences in attack-usability handling across full rebuild and ordinary equipment paths.

## Companion module source review

| Module | Observed integration and open runtime check |
|---|---|
| mod-playerbots `63a27bf0` | Equipment action follows core swaps, and bot AI and factory have their own eligibility checks. Random bot XP can be changed in `OnPlayerGiveXP`. Verify bot equipment selection and order of XP effects. |
| mod-multibot-bridge `9f0e8ba7` | Observes visible slots and item creation. Flushes equip events on update and clears pending state on logout. Verify equip notifications and special off-hand workflows if gameplay hooks are added. |
| mod-autobalance `1d707cb6` | Adjusts dungeon reward XP in `OnPlayerGiveXP` and listens for level changes. Measure stacking and rounding with native heirloom XP. |
| mod-transmog `c13689cb` | Handles equipment and visible slots and intercepts purchases scoped to its configured transmog vendor. Verify disjoint vendor IDs and correct item handling when Wayfarer purchase policy is added. |
| mod-individual-xp and mod-individual-progression | No checkouts found in the local module list. XP order, progression restrictions and acquisition interactions are unverified. |

The Phase 2 loader registers only a world configuration callback. These findings establish shared call sites and potential interactions for future work. They do not establish runtime compatibility.

## Vendor availability and pricing

The pinned server's `WorldSession::SendListInventory` resolves the physical NPC and either its own vendor list or an alternate list chosen through `OnPlayerSendListInventory`. The latter hook changes the list entry as a whole and has no per-offer authorization result. The list packet preserves the native index and adds one for the client.

Both native buy opcodes call `Player::BuyItemFromVendorSlot`. The playerbots `BuyAction` also calls this method directly. Core purchase code independently resolves the physical NPC, session list, native index and matching item, then checks stock, requirements, currency and price. The early purchase hook receives the item ID by reference before the final list and offer are validated. Setting it to zero takes the custom-vendor early return, with no matching per-offer list hook. The store/equip notification is too late for a shared authorization decision.

The runtime vendor list is shared. Add/remove APIs can skip persistence, but removal operates by item ID across costs, changes slot indexes, and can be undone by the native vendor cache reload and event paths. Native vendor conditions use creature entry and item ID, with no extended-cost identity. Redirecting to a synthetic list would also couple authorization to mutable session list state. None of these is a safe common boundary for every requested policy.

The [vendor offer authorization proposal](patches/vendor-offer-authorization.patch) adds one read-only predicate with the physical creature, resolved inventory entry and exact native offer. Listing calls it before writing an offer and retains native slot indexes. Buying calls it on the matched offer before stock checks, payment or grants. It covers the native buy handlers and the traced playerbot purchase path. Other modules that directly grant an item in their own custom buy hook are outside the native path and must use disjoint vendor IDs. The pinned core was left unchanged. Unpatched builds expose registry and policy diagnostics only. The proposal and guarded adapter require approval and packet-level staging validation before enforcement is enabled.

Pricing remains native. Listing floors the reputation-discounted template gold price per bundle. The buy path applies its discount after multiplying by the order count and validates item turn-ins, rating and native currencies through the extended cost. The existing hooks have no shared payable-price output, and the proposed availability predicate cannot modify price. A future economy API needs a common quote used by both listing and purchase, plus tests for client-visible rounding, discounts, affordability, resale and refunds. Preserve shared item templates.

## Shield decision for Phase 3

The duplicate and weapon-only invocation problem remains unresolved. Neither the armor/block patch proposal nor the shield templates are active. Before activation, review the single-point hook proposal and demonstrate symmetry for equip, disarm, level changes, repair, stat rebuild, swaps and relog with extracted data and a running staging world.


## Phase 3 validation

The pinned worldserver linked with Wayfarer and playerbots in local Ubuntu 24.04 ARM64 Docker. A startup smoke rejected an unregistered extended-cost override and reported diagnostic-only mode. With administrator-provided client extraction outputs mounted read-only from `env/dist/bin/`, the disposable world initialized successfully. The console exercised status, merchant, inventory and item commands. After disabling Expanded in the staging configuration, a core reload retained 71 policy-available Keeper offers. Restart resolved 38 available and 33 disabled, and reported item 910750 as disabled by the collection gate. Random bot autologin was disabled for this console test. The original vendor records stayed in the world database.

The proposed vendor authorization patch passed `git apply --check` on the pinned core. The patch remained unapplied. In-game vendor filtering, purchase rejection and playerbot acquisition under the proposed hook remain pending. The standalone stale-offer test exercised the policy, rather than the live packet path.


## Phase 3B vendor lifecycle and price interface

```text
list request -> validate player-to-NPC interaction and resolve physical NPC
             -> resolve session inventory -> scan native slots
             -> native template, faction, stock and condition checks
             -> shared offer veto -> native price and slot serialization

native buy opcode or playerbots BuyAction -> early custom-vendor hooks
             -> validate request, template, faction, NPC, conditions
             -> resolve session inventory and exact slot, match item ID
             -> shared offer veto
             -> stock, requirements, extended cost, gold and destination checks
             -> debit gold and extended-cost resources, deliver item, consume stock
```

The shared predicate takes read-only inputs. Its denial is final. A true return adds no permissions and cannot cancel downstream native checks. A stale client slot is still matched against the current core inventory and checked against the active service policy. The core's custom-vendor hook can handle a request before entering native validation, so overlapping custom vendor IDs require a separate integration review.

For Phase 4, keep authorization independent from quoting. A generic quote should accept the physical vendor, normalized inventory entry, exact offer, template baseline and buyer discount context. Return a reviewed per-purchase-bundle payable amount plus the native extended-cost identity. List serialization and purchase should consume the same quote. Decide the discount and rounding order explicitly. Per-bundle rounding followed by checked multiplication gives a consistent displayed and charged total, while the pinned native buy path floors after applying the discount to the order total. Preserve native behavior for unhandled offers. In Phase 4 tests, cover reputation, `BuyCount`, quantities, overflow, changing settings, native extended prices, zero gold, resale and refunds before enabling overrides. Shared item templates remain outside the pricing interface.

The independent armor/block proposal remains appropriate because the existing mask hook can run during a weapon-only change. A native-value hook in the armor/block adjustment path can keep apply and removal symmetric without a character cache. It still requires the full lifecycle tests described above. No shield templates or scaling hooks are enabled.

## Phase 3B verification

| Check | Result |
|---|---|
| Standard and Enhanced builds | Both linked locally with pinned playerbots on Ubuntu 24.04 ARM64. The Enhanced binary exported the new core hook. The core patch applied and passed reversal checks in isolated copies. |
| Fully initialized runtime | Both modes initialized using administrator-provided extracted data mounted read-only. Standard rejected a restrictive policy and accepted explicit diagnostic mode. Enhanced reported enforcement active, all 311 defaults available by policy, and the expected restrictions after restart. |
| Database preservation | The disposable world retained vendor counts of 71, 37, 31, 101 and 71 after restricted startup. The reference MySQL fixture verified exact content, ownership, progression, replay and ownership-only rollback. |
| Native ordering | The source check verified the paired veto after native list and offer resolution and before stock, extended-cost and payment checks on purchase. |
| Gameplay | No client or protocol harness was available. List packets, successful purchases, denied purchases and their balance and stock effects, and in-game heirloom usability remain pending. Follow the [gameplay matrix](ACCEPTANCE_TESTS.md#enhanced-gameplay-matrix). |
| Restwow restore | Scoped reference fixture only. No complete coordinated production backup was supplied. No production access occurred. |

## Phase 4 verification

Standard and Enhanced linked locally with pinned playerbots on Ubuntu 24.04 ARM64. Both initialized with the extracted client data mounted read-only. The Standard server rejected an unsupported custom economy rule and retained native prices. Enhanced preserved native terms by default and reported a 5,000-copper experimental configuration quote for the exact 910750 offer in a test profile. Full staging snapshots of vendor rows and item price fields were unchanged. Applicable patch checks, source ordering, the standalone C++ engine suite, Python tests and the MySQL 8.4.13 migration and adoption suite passed.

The custom quote runtime check used an administrator command. Packet-level price and purchase validation remains a release blocker. Native extended costs, refund and buyback rules retain core behavior. Shields stayed disabled. See the [economy report](ECONOMY.md) and [live test matrix](ACCEPTANCE_TESTS.md#economy-gameplay-matrix).

## Restwow snapshot rehearsal

MySQL 8.4.13 matched the backup engine. The combined and independent per-schema restores passed integrity and exact count/checksum comparison on 487 original tables across world, characters, auth and playerbots. Adoption dry-run checks found no drift in managed content or the reviewed November 30 native price terms. Apply and replay recorded ownership only. The exact ledger-entry rollback and original-row comparisons passed. Production service configuration was not part of the backup, so the dry run used the proposed Standard default.

The backup's recorded core revision predates the Wayfarer development pin. Nine recorded modules were available locally, including the exact pinned playerbots revision. Guildhouse, individual progression and individual XP were unavailable locally, so full module-stack parity remains open. The worldserver test uses an internal-only network, a loopback staging realm, test database credentials, and disabled schema updates and random-bot autologin. Extracted client assets are mounted read-only. No live game client or protocol harness was provided.

The recorded core built with Wayfarer and all nine locally available modules at their recorded revisions. After adoption, that Standard build initialized the restored world and returned the native authentication challenge to a loopback connection. No login was attempted. The internal-only test exposed no host ports, used a test database principal and retained native pricing with scaling off. The loopback startup check did not establish post-start console readiness, gameplay behavior or parity for the three missing modules.

## Phase 5 verification

| Check | Result |
|---|---|
| Builds | Standard and Enhanced linked locally with pinned playerbots on Ubuntu 24.04 ARM64. The independent armor/block patch applied and reversed in scratch checkouts. Its source check validated one call before native armor and block application. |
| Standard and Enhanced defaults | Standard rejected experimental scaling without the required hook. Standard and Enhanced default startup retained the baseline 71 Keeper offers. Both reached the staging console. |
| Enhanced opt-in | The isolated worldserver reported 75 Keeper offers after explicitly enabling the experimental profile and installing the four shield templates. The console preview for item 910700 at level 80 showed 8,643 armor and 194 block with a 1.250 item-specific armor multiplier. |
| Enhanced retirement | After retiring the shield offers and restarting, the Keeper returned to 71 offers. The configured shield profile remained available for existing equipment. MySQL retained 311 persistent offers and all four shield templates. |
| Regression tests | Standalone C++ tests and 15 Python tests passed. The MySQL 8.4.13 scoped fixture passed adoption, replay, ownership rollback and the shield migration dry run, collision, install, replay and retirement checks. |
| Remaining gameplay | Console results measure configuration and offer registration. In-game character stats, modifier symmetry across the full lifecycle, playerbot equipment changes, tooltip behavior and vendor transactions remain release blockers. Follow the [acceptance tests](ACCEPTANCE_TESTS.md#experimental-shield-gameplay-matrix). |

The [scaling audit](HEIRLOOM_SCALING.md) records the DBC findings and proposed shield balance. The [production parity report](PRODUCTION_PARITY.md) lists the three missing revisions and the sanitized configuration export procedure.

## Phase 6 verification

- The standalone C++ suite and all 16 Python tests passed. The registry test matched all 71 Keeper items against the DBC-derived audit and checked the experimental shield defaults. Policy tests cover precedence, repeated slots, caps, unsupported capability, zero handling, rounding and saturation.
- The MySQL 8.4.13 disposable fixture passed fresh install, adoption, replay, ownership rollback and shield dry run, collision, install and retirement. It confirmed 311 persistent offers, 71 Keeper offers and intact pre-existing character inventory and progression.
- Standard and Enhanced compiled the changed module objects and linked them against their saved pinned core and playerbots archives on Ubuntu ARM64. Both linked executables ran the version command and contained the XP policy and playerbots symbols. This was an incremental link using the staged archives.
- Both XP and progression modules were inspected at the exact revisions recorded by Restwow. Their sources establish callback ordering at the native XP boundary and show zero-preserving individual and bot multipliers. The effective production configuration and combined runtime exercise remain pending.
- Phase 6 did not run logged-in character awards. Native aura coexistence, ring stacking, rest consumption, progression suppression, and bot behavior remain gameplay gates. XP replacement is diagnostic only, and the prior vendor and shield gameplay gates still apply. Follow the [equipment XP gameplay matrix](ACCEPTANCE_TESTS.md#equipment-xp-gameplay-matrix).


## Phase 6B local playtest

The persistent Enhanced realm uses the verified Restwow snapshot on MySQL 8.4.13 and all twelve exact recorded modules. It uses the newer pinned development core, local-only accounts and staging configuration. Adoption dry run, ownership registration and replay passed. The runtime baseline has 311 persistent offers, 71 Keeper offers, 33 existing custom templates and zero experimental shields. See the [operator runbook](LOCAL_PLAYTEST.md) for startup evidence, retained-data checks and remaining client acceptance.

## Phase 6C shield playtest

The persistent local Phase 6 Enhanced binary uses pinned core
`45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8` and its existing companion module
stack. The original binary digest still matches. The local database and private
configuration checkpoints passed checksum verification. Installation,
retirement, and reactivation passed against the persistent local realm.
Keeper cache counts were 71 before installation, 75 after activation, 71
after retirement with the scaling policy still active, and 75 after reactivation.
The final counts are 311 persistent offers, 315 effective offers, and 37 custom
templates. The non-shield item template hash and original vendor, character,
item-instance and inventory table checksums matched across the migration
steps. No balance changes were made.

The realm is running `shields` with vendor authorization and armor/block
capabilities. `Wayfarer.Scaling.Enable = 1`,
`Wayfarer.Scaling.Experimental = 1`, and
`Wayfarer.Scaling.DiagnosticOnly = 0`. The profile uses the built-in multipliers
of 1.000 and levels 1–80. Economy is disabled in Preserve mode, and equipment
XP is Native. The retirement check verified acquisition and policy state at
startup. An equipped-character retirement check is still pending.

The standalone C++ suite and all 16 Python tests passed. Each existing custom
item's shared report levels matched the earlier DBC audit. The administrator's
level-9 tooltip retest on the unchanged Restwow SQL deployment was successful.
The local test confirmed service and console readiness. A saved-credential
probe was rejected before the test and the local credentials were preserved.
An administrator subsequently verified Weathered Observer's Shield (910702)
on a Blood Elf Paladin. Paired server-side measurements matched the profile at
level 9 (430 armor, 9 block) and level 80 (6,914 armor, 194 block). At level 9,
Stamina and Intellect each increased by 1 and Spell Power increased by 2.
The client tooltip continued to display static template armor and block.
Intermediate equipped totals are observational evidence only. At level 80
Hellscream's Shield Wall (910703) showed 7,098 equipped armor and 279 block.
The 6,914 armor contribution matched the curve. Strength's share of derived
block remains to be measured independently.

The administrator manually verified normal human equip, exchange, re-equip,
removal, relog and worldserver restart. Ten measured cycles, remaining
profile measurements, death, talents, playerbots, retirement of an equipped
item and balance remain separate gates.
[Shield acceptance matrix](ACCEPTANCE_TESTS.md#experimental-shield-gameplay-matrix)

## Phase 6D merchant economy playtest

The persistent Enhanced realm used `economy-fixed` with Native XP and
experimental shields active for the fixed-price round. The pre-economy database and configuration
checkpoints passed checksum verification. The running console resolved
Keeper 900001/910751 to 5,000c, Quartermaster 900002/118 to 201c, and
Stablekeeper 900004/11023 to 15,000c per bundle at buyer discount 1.0.
The Quartermaster's exact rule won over the 300c item rule. Its native
template BuyPrice remained 20c. All eight profile overlays passed standalone
policy checks with the Enhanced capability. The full native item-template,
persistent vendor, character inventory and item-instance checksums matched
before and after activation. Counts remain 311 persistent offers, 33 baseline
custom heirlooms, four active shield templates and 75 Keeper cache offers.

The standalone C++ suite, 16 Python tests, and disposable MySQL 8.4.13 migration,
adoption replay, ownership rollback and shield regression checks passed.
The administrator manually passed the three fixed-price cases, including
display, actual deductions and delivery, and confirmed multiple-quantity
purchases, insufficient-funds rejection, resale, and buyback. Minor Healing
Potion (118) displayed and charged 201c at Wayfarer's Quartermaster (900002)
and 20c at Nata Dawnstrider (3012), with correct delivery from both. This
verifies merchant-specific fixed pricing and native vendor isolation for
that item. Free-profile client transactions, refunds, native currency,
playerbots and transaction persistence still require gameplay.
All 311 managed baseline offers have zero ExtendedCost. Existing native
controls are available for currency and refunds. An experimental
gold quote combined with nonzero managed ExtendedCost and limited-stock
rejection need a separate approved test fixture.
[Merchant economy acceptance matrix](ACCEPTANCE_TESTS.md#phase-6d-merchant-economy-gameplay-matrix)

The realm ran `economy-free` for the Free acceptance round. Console diagnostics showed 0c per bundle
for Mild Spices (900003/2678) and rejected the Free quotes for Minor Healing
Potion (900002/118), Ancona Chicken (900004/11023), and Refreshing Spring
Water (900005/159) because their native resale exceeds the quote. Experimental
shields remain active with 75 Keeper offers and XP remains Native. Item
templates, vendor rows, characters, inventory and item instances matched
before and after the profile switch. The C++ suite and 16 Python tests passed.
[Free acquisition and resale tests](ACCEPTANCE_TESTS.md#free-acquisition-and-resale-protection)


## Phase 6D consolidation and Phase 6E runtime XP

All 12 administrator-reported Free acquisition tests passed, covering
acquisition, resale rejection, guarded offers, native vendor isolation,
buyback, relogging, restart persistence, and profile transitions. Together
with the fixed-price cases, this meets the current private casual-server
scope. Remaining economic governance stays open under the
[pre-public-release milestone](../ROADMAP.md#economic-governance-before-public-release).

The optional XP hook applied in the disposable Enhanced checkout at the
pinned core revision. The two core paths and module rebuilt against the
existing exact companion-module stack. The source ordering checker confirmed
that both integration points precede the existing reward callbacks. A
standalone check of the hook covered removal of a managed aura while
retaining another aura, zero propagation, rounding, saturation and single
provider enforcement. The C++ suite, 16 Python tests and isolated MySQL
8.4.13 migration and adoption regressions passed.

The local realm passed startup checks for Native, Disabled, Configured with
a 15% cap and Configured with a 55% cap. The final profile is
`xp-configured`. Console status confirmed runtime replacement, native prices
and active shields. Item-template, vendor, character, inventory and item
instance checksums matched across activation. There are 311 persistent
offers and four active shield entries, yielding 315 effective offers with
75 in the Keeper cache. The private pre-integration checkpoints passed
checksum verification.

This is startup and source-level compatibility evidence for the pinned
AzerothCore, Individual XP, Individual Progression and Playerbots stack.
The later administrator report passed the human kill, quest, group, rested, Individual XP and Individual Progression cases. Exact individual award measurements were not supplied. Bot award acceptance remains open.
Unusual native aura exclusivity and extreme downstream module rate values
remain separate risks. Follow the [live XP matrix](ACCEPTANCE_TESTS.md#phase-6e-live-equipment-xp).

## Phase 7B.1 small armor

The disposable Enhanced build used AzerothCore
`45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8` and Playerbots
`63a27bf038a2215dc96d82b6a4b5027d4e8e9273`. It reused the armor/block and
XP extensions and compiled against the existing module stack. No additional
core hook or client change was required. The original pinned checkout
remained clean.

The private pre-implementation DB and configuration checkpoints passed
checksum verification. The local dry run, install and replay passed.
Protected hashes matched for all pre-existing item templates, vendor rows,
character records, inventory slots and item instances across migration.
The realm now runs the `small-armor` profile with native pricing, Native XP,
four active shield offers, and four active GM-grant prototype templates.
Counts remain 311 persistent vendor rows, 315 effective offers and 75 Keeper
offers. The 33 baseline custom templates remain unchanged.

The C++ suite, including multiplier, clamp and simulated modifier symmetry
checks, and all 16 Python tests passed. MySQL 8.4.13 fixture tests passed
adoption replay, ownership rollback, shield retirement and the small-armor
dry run, collision refusal, replay and retirement with a fixture-owned
instance. The local console reported 80/290/600/1,200 expected level-80 armor.
Manual application, equip restrictions, title/tooltip rendering,
special lifecycle and bot behavior remain open. The [playtest procedure](LOCAL_PLAYTEST.md#phase-7b1-small-armor-tests)
and [raw expected stats](SMALL_ARMOR_ITEMIZATION.md#calculated-prototype-modifiers)
document the next checks.

## Phase 7B.2 small armor expansion

The pinned Enhanced build uses the existing armor/block, equipment XP and
vendor authorization interfaces. No new core hook is required. Standard
keeps native item attributes and static template armor, and cannot expose
these runtime offers. The default has experimental acquisition off.

Pre-expansion checkpoint checksum verification, dry run, apply and replay
passed. Protected pre-existing templates, vendor rows, character records,
inventories and item instances matched across migration and retirement.
The local Keeper runtime cache went from 103 to 75 to 103 through
activation, retirement and reactivation. The final profile is
`small-armor-expanded` with native prices, Native XP, four shields, and
28 small-armor offers, including four retained pilot entries. The persistent
database still has 311 vendor rows. The 343 effective offers include 103
Keeper offers. No new vendor tables or inventory rows are needed.

C++ and 16 Python tests passed. MySQL 8.4.13 checks covered dry run, collision
refusal, replay, ownership-safe retirement and the existing adoption and
shield cases. Console and unit checks establish registration and policy;
client purchases, numerical modifier behavior, tooltip presentation,
Playerbot and full-loadout balance remain separate gameplay checks.

## Phase 7B.2A local rehearsal

The Enhanced build compiled and linked the pinned Playerbot core with the
generic attribute provider in the disposable build container. C++ foundation
regressions and 16 Python integration tests passed. MySQL 8.4.13 passed the
baseline adoption, shield, armor and attribute migration regressions, including
prototype collision refusal, replay and ownership-safe retirement. The pinned
reference checkout remained unchanged.

On the persistent realm, the checkpoint checksum passed. Dry run, apply and
replay succeeded. Pre/post fingerprints matched for all pre-existing world
item templates, vendor rows, characters, inventories and item instances.
The catalog retained 311 persistent offers and 103 cached Keeper offers,
yielding 343 effective offers with Native XP and native prices. The five
new templates generated zero vendor records. All five read-only GM diagnostics
returned at level 80 and reported active grants. Auth reported healthy and
the local realm registered online. The stored credentials failed the
automated SRP proof, so this rehearsal has no authenticated client evidence.
Active character modifiers, native tooltip rendering, broader purchases,
balance and special lifecycle cases including Playerbots remain manual gates.

## Phase 7B.2A.1 Gear Inspector and Gear Sage

The project owner confirmed manual authenticated client access to Wayfarer
Development after the intentional local password change. That result
supersedes the earlier failed probe as evidence of client access. No
authentication investigation or account changes were performed. Generalized
attribute modifier gameplay remains open.

The Enhanced build compiles the new native preview helper alongside the
existing equipment, merchant, shield and XP integration. C++ foundation
and 16 Python tests passed. MySQL 8.4.13 verified dry run, collision refusal,
replay, spawn retirement, reactivation and vendor isolation for the Sage.
The [inspection guide](GEAR_INSPECTOR.md) documents the smaller Standard
preview capability. Client-side gossip navigation, actual character stat
changes and recommendation suitability remain manual gates.

The Standard capability branches compiled with optional hooks disabled in
the disposable build environment. The persistent local rehearsal passed
the checkpoint checksum, collision preflight, apply and replay. Existing
vendor, item template, character, character inventory and item instance
fingerprints matched. Auth and worldserver restarted with the existing
local configuration. The Sage is registered with gossip flag 1, display
17870 and zero vendor offers. The realm retained 311 persistent offers and
103 cached Keeper offers for 343 effective offers, with Native XP and native
prices. Console inspection matched all 45 documented prototype anchor
previews. A native scaled weapon preview, cross-slot comparison and
out-of-range level rejection also returned as expected.

## Phase 7B.2A.2 conversation and identity refinement

The owner confirmed the initial native gossip interaction. The refined
build shares equipment calculations and recommendation ranking with the
existing console and chat interfaces. It uses player-local native gossip
options and page-specific row IDs for dynamic results. It does not change
shared NPC text records. The C++ foundation and 16 Python tests passed.
The pinned Enhanced worldserver rebuilt successfully. MySQL 8.4.13
verified dry run, exact model-row upgrade, drift refusal, replay,
appearance rollback and spawn retirement. The local checkpoint checksum
passed, and pre/post fingerprints matched for the Sage spawn and template,
all other creature templates and models, shared display records, vendor
rows, item templates, characters, inventories and equipment item instances.

The Sage now uses Haramad display 21020 at local display scale 0.75.
Native asset references were verified in the extracted DBCs. New client
rendering and animations, simultaneous player interaction, and refined
menu navigation remain open. Successful initial gossip did not validate
actual attribute application, recommendations, expanded catalog balance,
equipment lifecycle behavior, or Playerbots.

## Phase 7B.2A.3 ordinary NPC dialogue

The owner approved the Haramad appearance (display 21020, scale 0.75)
and confirmed that the previous option-row results appeared in the gossip
window. The appearance and placement were carried forward.

The pinned Enhanced build passed and the Standard capability branches
compiled with the dialogue hook disabled. The C++ foundation and 16
Python tests passed. A focused harness for the patched menu methods, with
stubbed transport, checked loaded-ID collision skipping, page ID rotation,
stale IDs, wrong-speaker and cross-session lookup, and body length limits.
The disposable MySQL regression suite passed again. The local upgrade
required no migration. There were zero static text rows in the experimental
ID interval on the local realm.

The realm is running the experimental `gear-sage-dialogue` profile.
Console inspection, comparison and invalid preview rejection passed.
The catalog still has 311 persistent and 343 effective offers, including
103 Keeper offers. The Sage and five attribute prototypes have no vendor
rows. Native pricing and Native XP remain active. Stock-client response
rendering, cache refresh, layout and simultaneous interactions remain
[manual acceptance gates](ACCEPTANCE_TESTS.md#phase-7b2a3-native-dialogue).

## Phase 7B.2A.5 accepted presentation and attribute test readiness

The owner approved the initial human-client Gear Sage presentation,
including display 21020 at 0.75 scale, ordinary dialogue, formatting,
in-window inspection and separation of information from actions. Refined
dialogue and the Standard fallback are retained.

The checksum and gzip integrity checks passed for the local
`phase7b2a5-gear-sage-accepted` database checkpoint. Its private manifest
records the working tree based on module revision
`4f7278c85383045450184ad93f36ee0a9620ddb5`, the pinned core
`45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`, the Enhanced binary digest and
the Release/Ninja/static build configuration. The built module sources
matched the workspace. The Standard capability/fallback compile check,
C++ tests, 16 Python tests and disposable MySQL migration regressions passed.

The Sage preflight rejected the installer default coordinates against
the current local spawn. With the actual stored coordinates supplied,
preflight returned already in the requested state. No migration was
applied. The isolated realm restarted with `gear-sage-dialogue` and
verified 311 persistent offers, 343 effective offers, 103 Keeper offers,
five installed prototypes and zero Sage or prototype vendor rows.

The live administrator `attributes` and `inspect` commands matched the
documented armor and raw stat rows for all 45 prototype/level pairs.
Inspector reported zero equipment XP for each. These checks verify server
calculation and display paths. Equipped character modifiers, the public
Gear Sage cross-check, multiplayer isolation and exhaustive cache behavior
remain pending. Playerbot gameplay acceptance is deferred.
