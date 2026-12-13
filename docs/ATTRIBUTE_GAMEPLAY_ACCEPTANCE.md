# Generalized attribute gameplay acceptance

Run these tests on Wayfarer Development with the `gear-sage-dialogue`
profile. This profile also enables the attribute prototypes, expanded small
armor and experimental shields, with Native XP and native prices. Use
dedicated local characters rather than altering an existing leveling
character. Initial human-client acceptance for the Gear Sage is complete.
Every gameplay test below is pending until the tester records observations.

## Setup and authoritative reference

- Sign in as the local administrator on a dedicated test character.
  Select yourself, or select the online dedicated test character receiving the item.
  Use `.character level <test-character> 80` and
  `.wayfarer attribute-grant <entry>`. The pinned level command resets the
  target's current XP and initializes talents. Never use it on an existing
  progression character. Grant one copy per item and leave other gear fixed.
- For plate tests, use a Warrior or Paladin with plate proficiency. Train
  it through the normal trainer at level 40 or later. Use a leather-proficient
  Druid for Feral and a Mage for both cloth cases. Set talents before taking
  baselines. Four dedicated characters suffice if the Mage runs both cloth tests.
- Run `.wayfarer attributes <entry> <level>` and
  `.wayfarer inspect <entry> <level>` as administrator. The first lists
  stat channels including zeros. The second omits zero stat rows.
  The [nine-anchor reference](ATTRIBUTE_SCALING.md#expected-item-contributions)
  lists all 45 raw results. Required level is 1 on the templates, with
  ordinary armor proficiency still required. The plate rows below level 40
  are calculation previews for naturally progressing Warriors and Paladins.
  No prototype grants item XP. The native template has 1 armor and no custom
  stat rows, so the tooltip can differ from server contributions.
- Keep the same spec, stance or form, buffs, gear, gems and enchants in
  each before/after pair. Use out-of-form Druid values first. Leave the
  shield slot unchanged throughout a Warrior test. Record raw ratings
  where the client shows them and record derived percentages separately.

## Essential acceptance

For each GA-01 through GA-05, grant the listed prototype with
`.wayfarer attribute-grant <entry>` and run the two diagnostic commands
at level 80. Record the empty-slot baseline, equip, compare the observable
change with the raw values, remove, and confirm the baseline returns.
Repeat once. Use `.additem <native entry> 1` on the dedicated test
character and swap native → prototype → native. Capture both native
readings. Both runs of the same item must agree. The table lists an
optional same-slot Wayfarer comparison as well.

| ID | Test character | Prototype | Expected raw values at 80 | Native rare / Wayfarer control | What to observe |
|---|---|---:|---|---|---|
| GA-01 | Protection Warrior or Paladin | 910830 | 733 armor, +35 Stamina, +18 Defense rating, +12 Dodge rating, +6 Block rating | 37040 / 910821 | Defense skill and dodge/block chances are derived. Block rating affects chance, not block value. |
| GA-02 | Feral Druid | 910831 | 290 armor, +50 Stamina, +27 Agility, +15 Dodge rating | 36951 / 910801 | Compare out of form first. Stamina, Agility and armor in Bear Form depend on form and talents. Dodge includes Agility and diminishing returns. |
| GA-03 | Holy Paladin | 910832 | 974 armor, +28 Intellect, +38 Spell power, +10 MP5 | 37152 / 910826 | Compare mana and spell/healing power in the same combat and casting state. Intellect may contribute additional spell power through talents. |
| GA-04 | Mage offensive caster | 910833 | 154 armor, +27 Spell hit rating, +41 Spell power, +15 Intellect | 41985 / 910806 | Spell hit changes. Melee and ranged Hit rating should stay at baseline. School talents and rating conversion affect the displayed percentages. |
| GA-05 | Mage or Warlock in a local PvP test setup | 910834 | 130 armor, +32 Resilience, +41 Stamina, +24 Spell power | 41986 / 910805 | Record Resilience separately from stamina-derived health. A duel outcome alone cannot establish a numerical modifier. |

For rating conversions use the pinned
[client data notes](SMALL_ARMOR_ITEMIZATION.md). For example, 27 raw spell
hit at level 80 gives about 1.03 percentage points when the class scalar
is 1, before other modifiers. Where the client exposes only a derived
value, document the conversion and rounding. Mark a raw value unobservable
if the available evidence cannot isolate it.

| ID | Preparation and exact commands | Expected and pass criteria |
|---|---|---|
| GA-06 Level changes | On the Mage grant 910833 once. Use `.character level <test-character> 20`, equip, then `.character level <test-character> 40` while equipped. Repeat 20 → 40 with the item unequipped, then equip afresh. | Level 20 gives 23 armor, 3 Spell hit, 4 Spell power, 1 Intellect. Level 40 gives 35 armor, 7 Spell hit, 10 Spell power, 4 Intellect. At each level compare against that level's own empty-slot baseline. Both routes must give the same level-40 contribution, and removal must restore the level-40 baseline. |
| GA-07 Persistence | Keep 910831 equipped on the level-80 Druid, record stats, log out and reconnect, then run `tools/playtest/realm restart` and reconnect. | Compare each state with GA-02. The same item remains equipped and the contribution is applied once. Removing it restores the baseline. |
| GA-08 Sage cross-check | Use the level-80 Mage with public 910806. Run `.wayfarer inspect 910806 80`, then open **Inspect my equipped equipment** in Sage gossip. Open the available armor-by-slot list and preview the same public item at level 40. For comparison, equip another public feet item and select a Sage feet recommendation, then compare both entries with `.wayfarer compare <current> <suggested> 80`. | Same raw contributions and signed deltas. Use another available same-slot match if a feet recommendation is absent. Prototypes are intentionally filtered out of Sage gossip, even for GMs. Cross-check prototype values through the two admin commands instead. |

## Extended lifecycle and balance

| ID | Preparation | Pass criteria |
|---|---|---|
| GA-09 Repeated cycles | With the GA-01 Warrior at 80, use 910830 and repeat five equip/remove cycles, then toggle a compatible unrelated item while the prototype remains equipped. | Equipped and empty-slot readings match their respective baselines each time. The unrelated modifier never duplicates or disappears. |
| GA-10 Death and talent recalculation | Use GA-03 at 80 with 910832. Die and resurrect normally or use `.revive <test-character>` as GM. Confirm durability before measuring. Change a relevant talent using the normal UI, then take fresh before/after readings. | Contribution agrees with a fresh equip in the same alive, intact and talent state. A changed derived value is expected where talents affect the conversion. |
| GA-11 Feral forms | Use GA-02 at 80 with 910831. Record both equipped and empty-slot Bear Form values, then revert and repeat out of form. | Native Bear Form modifies derived values. Each form agrees with its own fresh equip and the empty slot has no residual item contribution. |
| GA-12 Proficiency | Use a dedicated untrained Warrior with 910830. Set level 39 using `.character level <test-character> 39`. Verify native refusal. Set 40, verify the training requirement, train plate normally and retry. | Inspection is possible before proficiency. Equipping at 40 after training applies 185 armor, 9 Stamina, 4 Defense, 3 Dodge and 1 Block rating before derived conversions. |
| GA-13 Comparative balance | Use the native rare and Wayfarer controls from GA-01 through GA-05. Compare at 80, then compare relative progression for the prototype at anchors 1, 10 and 40. Use live combat only with matched conditions. | Record the benefit and the lost stat or throughput for each swap. Escalate unexplained spikes or missing tradeoffs separately from modifier defects. The level-1 zero rolls are expected. |

## Multiplayer and Playerbots

- **GA-14 · Visibility and dialogue isolation.** Use two separate local
  accounts at different levels. Interleave Sage pages, preview levels,
  comparisons and close/reopen cycles, then reconnect and repeat. Ordinary
  `.wayfarer inspect 910830 80` and the prototype grant command must not
  reveal or grant the item. The active reply must always match each
  player's own item, level and page. Restart with one client still running
  to check for stale text. The administrator can still inspect prototypes
  through commands.
- **GA-15 · Playerbot modifier lifecycle, deferred.** On a dedicated online
  level-80 Feral bot, select it as GM, grant 910831, and confirm the item in
  the bot inventory. Use `.playerbots exec <bot> equip <item-link>` and
  `.playerbots exec <bot> unequip <item-link>` with the actual linked item.
  Compare empty, equipped, removed, exchanged and relogged states with
  GA-02 while controlling form and gear. Record unsupported bot operations
  separately. Await additional testers.

## Evidence and Phase 7B.2B gate

Record one line per case or attach sanitized screenshots. Use the template
below. Keep character and account names private.

```text
Test ID / build / profile:
Class / spec / level / form / fixed buffs:
Item / comparator:
Expected raw | baseline | equipped | removed | repeated or persisted:
Derived calculation or unobservable field:
Pass / fail / blocked:
Evidence or follow-up:
```

Before Phase 7B.2B, the project owner must review passing GA-01–GA-08
and GA-11 evidence, review the GA-13 balance observations, and resolve
material modifier drift, visibility or progression defects. Record remaining
extended cases and any separate release gates explicitly. Multiplayer and
Playerbot coverage remain open until performed.
