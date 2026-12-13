# Equipment experience

Native remains the default in Standard and Enhanced. The optional Phase 6E
equipment XP hook enables live Disabled or Configured policies. Both modes
can still be previewed with DiagnosticOnly on either build. No SQL, item,
spell or client changes are required.

## Native award paths

| Source | Pinned AzerothCore order | Heirloom effects |
|---|---|---|
| Creature kill | `KillRewarder` gets `Acore::XP::Gain` with the kill rate or the map-specific battleground kill rate. It resolves eligibility, distance and kill credit, dungeon/raid group adjustments, level share and gray penalties. The early `OnPlayerRewardKillRewarder` receives the share rate. `_RewardXP` applies aura 200, truncates to integer, calls `OnPlayerGiveXP(KILL)`, then calls `GiveXP`. Eligible pets can receive XP based on the same pre-rested integer. | Aura 200 |
| Quest | `CalculateQuestRewardXP` uses the effective level and `GetQuestRate` with the world quest rate and quest-rate hook, then aura 291. `RewardQuest` suppresses repeats where applicable, calls `OnPlayerQuestComputeXP`, checks conversion to money, calls `OnPlayerGiveXP(QUEST)`, then `GiveXP`. Quest packets can call the shared calculation before actual reward callbacks. | Aura 291 |
| Dungeon finder | Dungeon creature kills take the kill path. Dungeon finder completion uses the quest calculation with the DF rate and the `QUEST_DF` source, then `GiveXP` with the LFG flag. | Aura 200 for kills, 291 for completion |
| Exploration | `Player` computes area/level XP with `Rate.XP.Explore`, calls `OnPlayerGiveXP(EXPLORE)`, then `GiveXP`. | Neither |
| Battleground objectives | The honor reward path computes bonus XP using honor, level and the battleground bonus rate, then calls `OnPlayerGiveXP(BATTLEGROUND)` and `GiveXP`. Any XP-eligible kill follows its kill path. | Neither for objective XP |
| Other awards | Direct `GiveXP` callers receive the amount supplied by the caller. Pet XP uses a separate pet lifecycle. | No implicit aura application inside `GiveXP` |

`GiveXP` rejects zero, applicable deaths, XP-off and no-play-time flags and creature kills without loot recipients. It uses the effective level hook, favored-zone adjustment, world and trial caps and partial play-time reduction. It then applies Recruit-a-Friend or consumes up to the post-modifier kill amount from the rest pool. It adds base and bonus XP, processes level-ups and updates character XP. The rested pool and recruit bonus remain native. Gear can change the input to the native rested calculation without changing its rules.

## Native item eligibility

The extracted Spell.dbc rows for 57353 and 71354 are passive and contain two Apply Aura effects. Aura 200 affects kill XP and aura 291 affects quest XP. The stored base points are 9 and 4 respectively, giving 10% and 5%. Every eligible item in the scoped export uses the On Equip trigger. The [machine-readable audit](../data/baseline/heirloom-scaling-audit.json) records every item name, ID, profile and spell trigger.

| Collection and slot | Exact IDs | Equipped spell |
|---|---|---|
| Native shoulders | 42949–42952, 42984–42985, 44099–44103, 44105, 44107 | 57353 |
| Native chest and robes | 48677, 48683, 48685, 48687, 48689, 48691 | 57353 |
| Native ring | 50255 | 71354 |
| Native weapons | 42943–42948, 44091–44096, 48716, 48718 | None |
| Native trinkets | 42991–42992, 44097–44098 | None |
| Expanded head | 910000–910007 | 57353 |
| Expanded legs | 910100–910107 | 57353 |
| Expanded back | 910200–910203 | 71354 |
| Expanded neck | 910300–910306 | None |
| Expanded rings | 910400–910403 | 71354 |
| Expanded caster off-hands | 910750–910751 | None |
| Experimental shields | 910700–910703 | None. Default configured contribution zero unless a rule explicitly reaches them. |

The core passes the cast item GUID into the equip spell and removes by spell and cast item on unequip. Passive instances from distinct cast items can coexist on the inspected aura path. `Unit::GetTotalAuraMultiplier` multiplies independent applied effects and uses only the strongest effect per applicable same-effect spell group. Thus two surviving 10% instances predict a 1.21 factor, and a surviving 10% and 5% pair predicts 1.155. Two surviving 5% instances would predict 1.1025. The five audited rings are unique-equipped per item entry and have no shared item-limit category. The template and core equip check therefore predict rejection of two identical rings and allow two different eligible rings, subject to other restrictions. These are source-derived predictions. Live aura coexistence, ring eligibility, relog, level changes and exact multiplication/rounding remain unverified. Neither spell row defines an XP-specific level cutoff. Native award caps still apply. The item scaling distribution cap is separate from XP eligibility.

## Exact module revisions

- Individual XP at `1e7640aac09a62a5ca521456aff71e45fa915155` multiplies and rounds the integer received by `OnPlayerGiveXP` when enabled and character rate data exists. Kill and quest XP therefore include their earlier equipment aura factors.
- Individual Progression at `e1795553d381e561ab5f37585566c22e23cdff73` can multiply the post-aura quest amount by the vanilla-to-original XP ratio in `OnPlayerQuestComputeXP`. Its `OnPlayerGiveXP` writes zero at locked level 60/70 thresholds or at the configured bot-account cap. It skips excluded accounts and can award eligible pets before setting player XP to zero.
- Playerbots at `63a27bf038a2215dc96d82b6a4b5027d4e8e9273` multiplies and rounds in `OnPlayerGiveXP` for eligible headless random bots. A human group member disables that multiplier. The active reward uses the player lifecycle. The old packet action no longer awards a second XP amount.

The hook dispatcher iterates registered scripts. The two rate callbacks preserve zero under normal finite rate settings, so neither revives progression-suppressed awards. Their order relative to one another can affect rounding, and the order relative to progression can affect its explicit pet award. No semantic priority is defined for unrelated scripts that might write a positive constant after suppression. Effective production settings and live integration with the exact stack remain open. See [production parity](PRODUCTION_PARITY.md).

## Policy and replacement boundary

Configured sums one percentage per usable equipped managed item. Default
percentages are Head, Shoulders, Chest and Legs 10 each, Back and each
eligible Finger 5 each, all other slots zero. The default total cap is 55%.
Starting at the built-in slot default, matching explicit rules resolve in
this order, with the last match winning:

1. `DefaultBonusPercent`.
2. `Category.<Native|Expanded|Shield>`.
3. `Slot.<slot>`.
4. `Profile.<distribution ID>`.
5. `Item.<item ID>`.

Zero is a valid explicit override. Two eligible rings contribute 10
percentage points before the cap. Capped is Configured with a lower
`MaximumBonusPercent`. Disabled replaces managed contributions with zero.
Equipment availability and shield acquisition are separate from XP policy.

The [optional core patch](patches/equipment-experience.patch) detects capability
version 1 independently of the other Enhanced patches. It exposes one
startup provider for kill, quest and dungeon-quest XP. The adapter scans
equipped items per calculation. It filters a managed native effect only
when the aura has the same player caster, exact cast-item GUID and matching
on-equip XP spell. Unmanaged item and non-item effects that are active
continue through native aura stacking. The native aura application itself
is unchanged, so unusual interactions where native spell-group rules prevented
an unmanaged aura from becoming active still require gameplay review.
A second provider cannot replace an existing registration.

With no active replacement plan, the native XP calculation remains in use.
With a plan, the core first applies and truncates the remaining native aura
multiplier, then computes `floor(afterAuras × (100 + cappedPercent) / 100)`
using a widened intermediate and a bounded result. A zero remains zero.
This protects the new calculation. Existing downstream core and companion
rate calculations retain their original integer and floating-point behavior.

The hook sits after native group sharing for kills and after quest rate
selection for quests, before the quest adjustments and `OnPlayerGiveXP`
callbacks. A 100 XP eligible reward with 55% gear and no unrelated modifier
becomes 155 before Individual XP. A downstream 2× rate yields 310 before
progression, rested or other core effects. The pinned Individual XP and
random-bot callbacks multiply the incoming amount and preserve zero under
their supported rates. Individual Progression may still zero the award.
Wayfarer does not reapply a modifier afterward. Rested XP consumes its pool
using the native post-modifier kill reward. Group and pet behavior follows
the existing kill path. Exploration, battleground objective XP and direct
awards remain outside this equipment boundary.

Auras remain visible to the client. The client tooltip can show nominal
native XP even when the runtime replaces that contribution. Quest reward
previews can omit downstream adjustments. Compare actual awarded XP using
the [manual acceptance matrix](ACCEPTANCE_TESTS.md#phase-6e-live-equipment-xp).
