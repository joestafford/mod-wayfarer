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
