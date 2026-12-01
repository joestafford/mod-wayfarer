# Heirloom and equipment scaling

## Verified baseline and registry

The [heirloom evidence file](../data/baseline/heirloom-scaling-audit.json) covers all 71 Keeper offers, including all 33 deployed custom items. Each record contains the item name and ID, inventory and proficiency inputs, display ID, role hint, DBC scaling distribution, mask, stat weights, cap, spell triggers, and theoretical armor, block, spell power, DPS and first weapon damage at levels 1, 10, 20, 30, 40, 50, 60, 70 and 80. Every display ID exists in the locally extracted ItemDisplayInfo table. No client data files are included.

The existing registry distinguishes native WotLK from legacy custom content. The custom IDs establish ownership, but the current evidence does not reliably establish which names are historically accurate, retail-inspired, or Wayfarer-original. Historical provenance remains unresolved rather than inferred from names. The four proposed shields are explicitly Wayfarer adaptations using native WotLK display assets. None belongs to the baseline.

To reproduce the audit from the local scoped reference and extracted WotLK data:

```bash
python3 tools/audit_heirlooms.py reference/wayfarer-export "$CLIENT_DATA/dbc" \
  > /tmp/wayfarer-heirloom-scaling-audit.json
```

The core indexes ScalingStatValues by its level field, the second DBC column. It clamps the DBC lookup to the distribution cap, chooses the first matching attribute, armor and weapon masks independently and applies a separate spell-power mask. The audit reproduces those selections, static fallbacks and integer attribute rounding. It describes base item modifiers before talent, aura, class and equipment interaction. It is not an equipped-character stat measurement.

### Balance and provenance findings

- All 33 custom distributions cap at level 80. The paired helmets and leggings share both distribution and mask within each of eight pairs. The two caster off-hands also share their actual distribution weights and mask. They each contribute 44 spell power at level 80 before other effects. These are verified profile duplications and do not by themselves establish defects.
- The mail physical profile mixes attack power, agility, stamina and intellect. A purely caster label would be misleading. The Talisman of Evasion uses strength, stamina and resilience, so its name does not establish an avoidance budget.
- None of the audited 71 items simultaneously uses distribution stat 45 and the separate spell-power mask. This rules out that specific double contribution in the reviewed definitions. It does not measure external gear, buffs or module effects.
- Mail and plate use steep native DBC changes. The custom physical mail helm rises from 112 armor at 30 to 273 at 40, and the Valor helm rises from 235 to 480. These changes are present in native data. The core has an equip proficiency exception for some mail and plate heirlooms before the corresponding proficiency is learned. The client may display the alternate appearance or reject a right-click visually. Measure actual character stats at levels 39 and 40 before proposing changes.
- Legacy custom spells are 57353 on 16 items, 71354 on eight, and neither on nine. No rebalancing or provenance reclassification was applied to deployed templates.

## Scaling policy

The standalone `StatCurve` evaluates one modifier channel. It can represent attributes, attack power, spell power or weapon damage independently of armor and block. Phase 5 exposes runtime overrides only for experimental shield armor and block. Native attributes, spell power and weapon damage remain untouched. Configuration for unsupported channels is rejected.

Use `Wayfarer.Scaling.Enable`, `Wayfarer.Scaling.Experimental` and `Wayfarer.Scaling.DiagnosticOnly`. All default to zero. Under `Wayfarer.Scaling.`, the fields are `ArmorMultiplier`, `BlockMultiplier`, `MinLevel` and `MaxLevel`. Use a global field or prefix it with `Category.Shields.`, `Profile.Shield.` or `Item.<id>.`. Per field, item overrides profile, then category, then global, then the built-in profile. Multiply exactly once by the selected factor. Integer thousandths express multipliers, so 1250 is 1.25×. Levels clamp to the selected 1–80 bounds. Interpolation and multiplication use checked integer arithmetic and round once to nearest, with ties upward. Zero factors are permitted for experimental comparisons.

The module validates the entire scaling policy and requires an explicit experiment switch and versioned armor/block capability to apply it. An unsupported active request is rejected. Explicit diagnostics can preview on Standard. Policies are fixed until restart. `.wayfarer heirlooms`, `.wayfarer scaling` and `.wayfarer scaling-item 910700 80` show the registry, capability, cache state, per-field policy origins or theoretical native inputs. Tooltips may show static template values or reflect native DBC behavior. Use the server's equipped character statistics for acceptance.

## Modifier lifecycle

The [armor and block patch](patches/item-armor-and-block.patch) adds one generic read-only-context calculation hook at the existing native modifier writes inside `_ApplyItemBonuses`. It runs after early exits and after native armor resolution. The value parameters are mutable but there are no additional apply/remove side effects. The player and template are read-only. The adapter returns the same values for the same template, level and immutable policy. It never installs the duplicate mask hook. The core retains its native signed apply/remove path and modifier categories.

Ordinary equip, unequip, login inventory loading and full stat rebuild use the existing paths. `GiveLevel` removes old contributions before changing level and reapplies afterward. Downlevel tests must use the actual level-changing path rather than assuming every GM command or module uses `GiveLevel`. Weapon-only recalculation and disarm do not trigger this hook. Talent changes can alter the multipliers over the native armor category. Repair, broken-item transitions, logout teardown, off-hand swaps, bot equipment and any competing hook still require real-client or equivalent instrumented tests. Two extensions must not independently override the same item without coordination.

## Shields and comparative balance

| Custom ID | Source display | Distribution | Native source at required level |
|---|---:|---:|---|
| 910700 Battered Deflector | 28811 | 7 | Redbeard Crest (12997), level 19, 547 armor and 11 block |
| 910701 Flamescarred Draconian Deflector | 23419 | 300 | Draconian Deflector (12602), level 58, 2,153 armor and 40 block |
| 910702 Weathered Observer's Shield | 20900 | 332 | Observer's Shield (18485), level 56, 2,089 armor and 38 block |
| 910703 Hellscream's Shield Wall | 31746 | 333 | High Warlord's Shield Wall (18826), level 60, 3,366 armor and 73 block |

The native sources are from pinned world templates and their client displays match Item.dbc. The experimental shared curve is 100/2, 471/10, 613/12, 1,031/19, 1,690/29, 1,973/36, 3,235/70, 5,126/134 and 6,914/194 at levels 1 through 80 using the documented anchors. For example the curve yields 599/12 at level 19, 2,983/63 at 58, 2,730/56 at 56, and 3,235/70 at 60. It is stronger than several native source items at their original level. This is a balance flag for staging review, not a correction to the native or deployed items. The mask 262144 supplies only the native attribute budget. Distribution 332 is a spell-power, stamina, intellect and MP5 profile. Distributions 7 and 333 use strength, stamina and crit, while 300 uses strength, stamina and resilience. These results provide a clearer role distinction than the names.

### Install or retire only in staging

The migration is separate from adoption and never persists offers in `npc_vendor`. It validates assets, rejects collisions, adds the four item templates and records the intended slots in its own ledger. It creates no ownership of player items. To keep the four offers unavailable on Standard, Enhanced appends them to the vendor cache only after startup validation of both core hooks, the policy, all four active ledger rows and the exact baseline Keeper cache. Native vendor reload may clear them. Restart after changes.

```bash
python3 tools/migrate_shields.py "$WORLD_SCHEMA" --option-file "$STAGING_OPTIONS"
mysql --defaults-file="$STAGING_OPTIONS" "$WORLD_SCHEMA" < tools/create_shield_ledger.sql
python3 tools/migrate_shields.py "$WORLD_SCHEMA" --option-file "$STAGING_OPTIONS" --apply
python3 tools/migrate_shields.py "$WORLD_SCHEMA" --option-file "$STAGING_OPTIONS" --retire
python3 tools/migrate_shields.py "$WORLD_SCHEMA" --option-file "$STAGING_OPTIONS" --retire --apply
```

Apply creates four templates and an acquisition ledger. Once both hooks and experimental scaling are active, the effective cache is 75 Keeper offers and 315 combined offers. The database still holds 311 persistent offers. Retirement disables acquisition after restart and preserves existing templates, equipped items and inventory. Experimental scaling can remain configured for already-owned shields even after retirement. On Standard or with scaling disabled, owned items remain with their static armor/block and native attribute profile. Normal adoption still compares the unexpanded reference baseline, so explicitly installed shield rows are detectable expansion drift and require review. Do not write persistent shield NPC offers manually.

## Phase 6 XP research

Local Spell DBC confirms 57353 and 71354 each apply a general XP aura (200) and quest XP aura (291) for 10% and 5% respectively. The DBC stores base points 9 and 4 using the core's base-point convention. KillRewarder and PlayerQuest consume their respective aura multipliers before their corresponding XP callbacks in the inspected paths. Active aura stacking follows the core aura and same-effect spell-group rules. A DBC stack amount of one is insufficient to infer the behavior of two equipped instances from different items. The two production XP/progression modules remain unavailable locally, so actual interaction and duplicate application are unverified.

Phase 6 should trace one authoritative XP calculation per source, distinguish general and quest effects, and give explicit precedence to player-specific and progression controls. Keep native spells intact and avoid double-counting existing gear auras when supplying a server-side bonus. Test no heirloom, one item, duplicate spells, mixed spells, kill and quest XP against eligible and capped progression with both companion modules enabled.
