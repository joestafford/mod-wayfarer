# Experimental attribute scaling

Phase 7B.2A adds five GM-only armor prototypes to the Enhanced development build.
Their attribute rows replace the template and DBC attribute rows for these IDs.
The native equipment switch applies or removes the resolved values using the
ordinary item modifier lifecycle. The same replacement suppresses the separate
DBC spell-power contribution for these items. Unmanaged items and native
modifiers from other equipment, enchants, gems, auras and talents retain their
normal paths. Armor is calculated separately using the existing same-slot and
same-material curves. The new templates have zero XP and require no client changes.

The native switch supports Strength, Agility, Stamina, Intellect, Spirit, attack
power, spell power, Defense, dodge, parry, block rating, flat block value, hit,
spell hit, crit, haste, expertise, armor penetration, resilience and mana regen.
Native hit affects the usual melee, ranged and spell channels. The caster profile
uses spell-specific hit. Block rating affects block chance, flat block value
affects damage absorbed, and the existing shield block channel remains separate.
Spell power and MP5 use the dedicated native modifier handlers. Class and form
conversions, caps, diminishing returns and derived character-sheet values are
calculated by the core. Weapon damage, feral attack power, armor, shield base
block, procs, spells and XP have their own mechanics.

## Budgets and relative costs

For levels 1/10/20/30/40/50/60/70/80, budgets are 1/4/7/11/16/21/29/42/62
for wrists, 1/5/9/14/20/27/37/54/78 for hands and feet, and
1/5/10/15/22/29/40/57/82 for waist. The core reports each item's current
character level. The profile interpolates and clamps to levels 1–80.
A per-item coefficient defaults to 1000 thousandths. Each entry floors
its share independently. Given the scaled integer budget B, weight w in basis
points, and cost c in thousandths, raw points equal floor(B × w / (10 × c)).
Shares must total 10,000. Zero rolls are valid at low levels.

| Entry and name | Native source / display | Allocation by budget share |
|---|---|---|
| 910830 Wayfarer's Bulwark Bracers, plate wrists | 16735 / 29961 | 40% Stamina, 30% Defense, 20% Dodge, 10% Block rating |
| 910831 Wayfarer's Feral Guard Gloves, leather hands | 16712 / 28166 | 45% Stamina, 35% Agility, 20% Dodge |
| 910832 Wayfarer's Lightforge Healer Belt, plate waist | 16723 / 29966 | 35% Intellect, 40% Spell power, 25% MP5 |
| 910833 Wayfarer's Spellstrike Sandals, cloth feet | 16704 / 29799 | 35% Spell hit, 45% Spell power, 20% Intellect |
| 910834 Wayfarer's Resolute Sash, cloth waist | 16702 / 29793 | 40% Resilience, 35% Stamina, 25% Spell power |

Current costs per raw point are 0.70 Stamina, 0.85 Spell power, 2.00 MP5
and 1.00 for other channels used above. These are provisional tuning inputs.
The [itemization evidence](SMALL_ARMOR_ITEMIZATION.md) describes the sample and
its limits. The five profiles isolate different tradeoffs for playtesting.

## Readouts and client behavior

`.wayfarer attributes 910830 80` reports server-calculated item-level
contributions. The worldserver console accepts the same command without the
leading dot. The native item-query template carries 1 armor and zero custom
attribute rows. Character-sheet deltas include class and form conversions,
buffs, talents and rating curves. The unmodified client's tooltip display
remains a gameplay test. A future optional addon could display server-provided
inspection values while leaving gameplay and acquisition independent of the addon.

## Expected item contributions

These values come from the implemented C++ curves with default coefficients.
They are raw item amounts, before class and form multipliers. Observe the
native armor proficiency requirement at low levels.

### 910830

| Level | Armor | Stamina | Defense rating | Dodge rating | Block rating |
|---:|---:|---:|---:|---:|---:|
| 1 | 4 | 0 | 0 | 0 | 0 |
| 10 | 46 | 2 | 1 | 0 | 0 |
| 20 | 92 | 4 | 2 | 1 | 0 |
| 30 | 139 | 6 | 3 | 2 | 1 |
| 40 | 185 | 9 | 4 | 3 | 1 |
| 50 | 209 | 12 | 6 | 4 | 2 |
| 60 | 230 | 16 | 8 | 5 | 2 |
| 70 | 398 | 24 | 12 | 8 | 4 |
| 80 | 733 | 35 | 18 | 12 | 6 |

### 910831

| Level | Armor | Stamina | Agility | Dodge rating |
|---:|---:|---:|---:|---:|
| 1 | 3 | 0 | 0 | 0 |
| 10 | 28 | 3 | 1 | 1 |
| 20 | 58 | 5 | 3 | 1 |
| 30 | 69 | 9 | 4 | 2 |
| 40 | 79 | 12 | 7 | 4 |
| 50 | 103 | 17 | 9 | 5 |
| 60 | 141 | 23 | 12 | 7 |
| 70 | 164 | 34 | 18 | 10 |
| 80 | 290 | 50 | 27 | 15 |

### 910832

| Level | Armor | Intellect | Spell power | MP5 |
|---:|---:|---:|---:|---:|
| 1 | 4 | 0 | 0 | 0 |
| 10 | 47 | 1 | 2 | 0 |
| 20 | 94 | 3 | 4 | 1 |
| 30 | 142 | 5 | 7 | 1 |
| 40 | 189 | 7 | 10 | 2 |
| 50 | 273 | 10 | 13 | 3 |
| 60 | 404 | 14 | 18 | 5 |
| 70 | 524 | 19 | 26 | 7 |
| 80 | 974 | 28 | 38 | 10 |

### 910833

| Level | Armor | Spell hit rating | Spell power | Intellect |
|---:|---:|---:|---:|---:|
| 1 | 1 | 0 | 0 | 0 |
| 10 | 11 | 1 | 2 | 1 |
| 20 | 23 | 3 | 4 | 1 |
| 30 | 30 | 4 | 7 | 2 |
| 40 | 35 | 7 | 10 | 4 |
| 50 | 45 | 9 | 14 | 5 |
| 60 | 70 | 12 | 19 | 7 |
| 70 | 82 | 18 | 28 | 10 |
| 80 | 154 | 27 | 41 | 15 |

### 910834

| Level | Armor | Resilience rating | Stamina | Spell power |
|---:|---:|---:|---:|---:|
| 1 | 1 | 0 | 0 | 0 |
| 10 | 9 | 2 | 2 | 1 |
| 20 | 18 | 4 | 5 | 2 |
| 30 | 24 | 6 | 7 | 4 |
| 40 | 29 | 8 | 11 | 6 |
| 50 | 34 | 11 | 14 | 8 |
| 60 | 56 | 16 | 20 | 11 |
| 70 | 67 | 22 | 28 | 16 |
| 80 | 130 | 32 | 41 | 24 |

The pinned level-change routine removes equipped item modifiers before
changing level and reapplies them afterward through the normal item path.
A future core revision that changes how the level-only path is called needs
a fresh lifecycle review.

Phase 7B.2A.1 verified that console `wayfarer inspect <entry> <level>`
reports the armor and attribute rows above at all 45 prototype/level pairs
on the Enhanced development worldserver. These are calculation results.
Client testing must still measure application and removal on an equipped
character.

Use the [generalized attribute gameplay guide](ATTRIBUTE_GAMEPLAY_ACCEPTANCE.md)
to measure equip/remove symmetry, level changes and derived values.
All five templates require level 1 and retain native material proficiency
requirements. Prototype armor and attributes use their independent curves.
A preview at an otherwise ineligible level is a calculation reference.
Prototypes grant zero equipment XP and are unavailable through Sage
gossip and merchant inventory.
