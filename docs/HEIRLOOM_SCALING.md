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

The administrator’s level-9 retest on the existing Restwow SQL deployment showed
custom heirloom attributes in the client descriptions. Native integer truncation
can produce zero values at the lowest levels. The retest establishes tooltip
visibility at level 9. Numerical before/after character modifiers still require
acceptance. The [expected-stat reference](HEIRLOOM_EXPECTED_STATS.md) covers all 33
legacy custom items and four experimental shields. The unchanged catalog remains
the basis for validation.

## Scaling policy

The standalone `StatCurve` evaluates one modifier channel. It can represent attributes, attack power, spell power or weapon damage independently of armor and block. Phase 5 exposes runtime overrides only for experimental shield armor and block. Native attributes, spell power and weapon damage remain untouched. Configuration for unsupported channels is rejected.

Use `Wayfarer.Scaling.Enable`, `Wayfarer.Scaling.Experimental` and `Wayfarer.Scaling.DiagnosticOnly`. All default to zero. Under `Wayfarer.Scaling.`, the fields are `ArmorMultiplier`, `BlockMultiplier`, `MinLevel` and `MaxLevel`. Use a global field or prefix it with `Category.Shields.`, `Profile.Shield.` or `Item.<id>.`. Per field, item overrides profile, then category, then global, then the built-in profile. Multiply exactly once by the selected factor. Integer thousandths express multipliers, so 1250 is 1.25×. Levels clamp to the selected 1–80 bounds. Interpolation and multiplication use checked integer arithmetic and round once to nearest, with ties upward. Zero factors are permitted for experimental comparisons.

The module validates the entire scaling policy and requires an explicit experiment switch and versioned armor/block capability to apply it. An unsupported active request is rejected. Explicit diagnostics can preview on Standard. Policies are fixed until restart. `.wayfarer heirlooms`, `.wayfarer scaling` and `.wayfarer scaling-item 910700 80` show the registry, capability, cache state, per-field policy origins or theoretical native inputs. Tooltips may show static template values or reflect native DBC behavior. Use the server's equipped character statistics for acceptance.

## Modifier lifecycle

The [armor and block patch](patches/item-armor-and-block.patch) adds one generic read-only-context calculation hook at the existing native modifier writes inside `_ApplyItemBonuses`. It runs after early exits and after native armor resolution. The value parameters are mutable but there are no additional apply/remove side effects. The player and template are read-only. The adapter returns the same values for the same template, level and immutable policy. It never installs the duplicate mask hook. The core retains its native signed apply/remove path and modifier categories.

There is one hook call site. Ordinary equip, unequip and swaps reach it via
`_ApplyItemMods`. Login inventory loading calls `_ApplyAllItemMods`. A full item
rebuild pairs `_RemoveAllItemMods` with `_ApplyAllItemMods`. Those paths all
converge on `_ApplyItemBonuses`. `GiveLevel` calls
`_ApplyAllLevelScaleItemMods(false)` before setting the new level and calls the
same helper with `true` afterward. The hook therefore resolves the old level
for removal and the new level for application. Logging out discards the
in-memory player modifiers. Login rebuilds from persistent equipment. Native
attribute weights and the XP spell lifecycle still use their native paths. Downlevel tests must use the actual level-changing path rather than assuming every GM command or module uses `GiveLevel`. Weapon-only recalculation and disarm do not trigger this hook. Talent changes can alter the multipliers over the native armor category. Repair, broken-item transitions, logout teardown, off-hand swaps, bot equipment and any competing hook still require real-client or equivalent instrumented tests. Two extensions must not independently override the same item without coordination.

## Shields and comparative balance

| Custom ID | Source display | Distribution | Native source at required level |
|---|---:|---:|---|
| 910700 Battered Deflector | 28811 | 7 | Redbeard Crest (12997), level 19, 547 armor and 11 block |
| 910701 Flamescarred Draconian Deflector | 23419 | 300 | Draconian Deflector (12602), level 58, 2,153 armor and 40 block |
| 910702 Weathered Observer's Shield | 20900 | 332 | Observer's Shield (18485), level 56, 2,089 armor and 38 block |
| 910703 Hellscream's Shield Wall | 31746 | 333 | High Warlord's Shield Wall (18826), level 60, 3,366 armor and 73 block |

The native sources are from pinned world templates and their client displays match Item.dbc. The experimental shared curve is 100/2, 471/10, 613/12, 1,031/19, 1,690/29, 1,973/36, 3,235/70, 5,126/134 and 6,914/194 at levels 1 through 80 using the documented anchors. For example the curve yields 599/12 at level 19, 2,983/63 at 58, 2,730/56 at 56, and 3,235/70 at 60. It is stronger than several native source items at their original level. This is a balance flag for staging review, not a correction to the native or deployed items. The mask 262144 supplies only the native attribute budget. Distribution 332 is a spell-power, stamina, intellect and MP5 profile. Distributions 7 and 333 use strength, stamina and crit, while 300 uses strength, stamina and resilience. These results provide a clearer role distinction than the names.

### Interim server-side measurements

A Blood Elf Paladin wearing Weathered Observer's Shield (910702) measured
430 armor and 9 block from the shield at level 9, and 6,914 armor and 194 block
at level 80. Each delta came from paired equipped and unequipped measurements
and matched the configured curve. The level-9 native attributes contributed
+1 Stamina, +1 Intellect and +2 Spell Power. The tooltip continued to show the
static template armor and block of 100 and 2. Intermediate equipped character
totals require paired controls before they can verify raw item contributions.
At level 80, Hellscream's Shield Wall (910703) produced 7,098 equipped armor
and 279 equipped block, with 6,914 armor attributable to the item. The higher
derived block is consistent with native Strength-derived block. Exact
attribute confirmation remains open. The Paladin also passed equip, exchange,
re-equip, removal, relog and restart checks. Repeated measured cycles,
playerbot behavior, edge cases and balance remain open.
[Detailed measurements](ACCEPTANCE_TESTS.md#interim-manual-results)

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

## Equipment XP

The [experience audit](EXPERIENCE.md) records the two native XP effects, all managed items, the exact companion-module source review, and requirements for runtime replacement.

## Phase 7A slot capability research

Pinned `ScalingStatValuesEntry` resolves the first matching attribute bit.
There is no dedicated native attribute channel for wrists, hands, waist or
feet. The existing armor selector exposes shoulder material columns, cloak,
and four other material curves. It has no small-slot armor column. These
are representative extracted values before applying distribution weights.

| Level | Shoulder / Trinket | One-hand | 0x8 | Ranged | 0x40000 | Cloak armor | Other cloth / leather / mail / plate armor |
|---:|---:|---:|---:|---:|---:|---:|---|
| 1 | 2 | 1 | 3 | 1 | 1 | 7 | 13 / 43 / 43 / 85 |
| 20 | 10 | 6 | 14 | 4 | 8 | 21 | 43 / 95 / 95 / 201 |
| 40 | 19 | 11 | 26 | 8 | 14 | 33 | 65 / 133 / 273 / 480 |
| 60 | 37 | 21 | 49 | 16 | 28 | 59 | 117 / 225 / 491 / 873 |
| 80 | 97 | 56 | 131 | 41 | 73 | 140 | 280 / 527 / 1,171 / 2,093 |

A wearer can receive a borrowed native attribute budget on a supported item
template. Small-piece balance still needs an independent review. Using
`0x8` unmodified would assign the same budget as the current head/leg
profile, 131 at 80. Reweighting a distribution or using 0x40000 as a pilot
can shorten the prototype, but 73 remains only a candidate scalar. Define
separate wrist, hand, waist and foot armor/stat anchors using representative
Wrath quest and dungeon gear near those levels, and natively attainable
analogues where possible. Record actual raw increments, first nonzero levels,
truncation, and total all-slot balance. An optional shared small-slot
calculation is preferable if borrowing a DBC channel cannot meet those goals.
Use the existing symmetric equipment modifier lifecycle, keep shield resolution
separate, and compare all existing equipment deltas before enabling it.

- **Tank.** Defense, dodge, parry, block rating, block value, armor and
  stamina are distinct. Parry and shield effects apply only to eligible
  builds. A bear and a Death Knight need separate defensive controls.
  Avoid equating resilience with PvE mitigation or avoidance.
- **Healer/caster.** Validate Intellect, Spirit, MP5 and spell power against
  actual spell use and mana regeneration. Hit is a damage consideration and
  should not consume healer budget by default. Keep distribution spell power
  and the separate 0x8000 bonus auditable to avoid double application.
- **Physical.** Measure Strength and Agility for the class and spec before
  assigning AP, Hit, Crit or Armor Penetration. Revisit hybrid profiles such
  as 331 for physical wearers.
- **Weapons.** Existing one-hand, two-hand, caster, ranged and wand DPS
  channels can be candidates where the inventory type, scaling distribution
  and skill are compatible. Delay is the template's fixed speed. Verify
  normalized damage, both hands, proc cadence, auto-shots, and Feral melee
  interactions. The pinned `getFeralBonus` returns zero; feral behavior must
  be measured through the actual WotLK weapon and form paths.
- **Relics.** Use the supported idol, libram, totem or sigil subclass and
  native class/subclass restrictions. A weapon DPS budget cannot establish
  relic behavior. First validate native slot occupancy and existing effect
  mechanics; then design a deliberately scoped supported proc or attribute
  profile. Keep native and bot restrictions intact.
- **Tooltips.** DBC-visible stats and server-authoritative modifier curves
  can differ, as with experimental shields. Verify same-level before/after
  server fields and compare the unmodified client. Do not use the tooltip
  alone as acceptance evidence.

## Phase 7B.1 small armor implementation

The four pilots use existing first-match DBC attribute budgets and
independent slot/material armor curves. The Enhanced adapter reuses the
generic armor/block hook and changes only the armor argument on matching
prototype templates. The core applies and removes that value through its
native signed modifier path. Equipped level changes remove the previous
level before applying the new level. Native attributes, shields, spells and
XP follow their existing paths. Small armor entries have no XP spell or
configured XP registry entry.

Login, restart, form, talent, broken-item, death/resurrection and bot
equipment changes follow the core application/removal paths. No new
item-specific modifier cache or event subscription is involved.
Arithmetic symmetry tests verify the curve. Actual lifecycle cases remain
required. See [empirical targets and expected values](SMALL_ARMOR_ITEMIZATION.md).

## Phase 7B.2 boundaries

The expansion covers 16 slot/material armor curves and seven families of
native DBC weights. It reuses the existing armor hook and native stat
application. Retained pilot templates and curves remain unchanged. The
native DBC set is adequate for broad physical, caster, and mana bridges.
It cannot express the needed mix for dedicated mitigation or avoidance,
spell-hit casters, healer-specific attributes and some PvP hybrids.
Approval is needed before a separate generic API exposes a calculated
typed attribute vector to the existing signed modifier path. It should
completely resolve managed stat inputs at one point, preserve native
equipment and XP, and validate removal symmetry. Weapon damage and class
relic spell effects remain independent future work.

## Generalized attributes

The Enhanced Phase 7B.2A build can replace native stat rows on five separate
GM-only test items. Supported native channels, coefficients, budget math and
expected item contributions are in [Attribute scaling](ATTRIBUTE_SCALING.md).
Existing DBC-scaled heirlooms retain their native distributions.

Phase 7B.2A.5 separates calculated item fields from observed character
modifiers. Use the [prototype anchor tables](ATTRIBUTE_SCALING.md#expected-item-contributions)
and [gameplay procedure](ATTRIBUTE_GAMEPLAY_ACCEPTANCE.md) as paired evidence.
Talents, proficiency, form and native rating conversion can change the
character-sheet reading while the raw item contribution stays the same.
