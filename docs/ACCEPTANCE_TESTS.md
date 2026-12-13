# Acceptance tests

For the persistent loopback test realm, see the [local playtest runbook](LOCAL_PLAYTEST.md).

Use a disposable staging environment and capture target SHAs, schema version, config, starting state and observed results. The standalone scaling and configuration tests and six migration fixture tests pass. The [MySQL runner](MIGRATION.md#repeating-mysql-validation) passed locally on 8.4.13. The [pinned worldserver smoke test](INSTALLATION.md) verified valid settings and invalid-value rejection with Wayfarer and playerbots enabled. Reload semantics and gameplay validation require a fully initialized world.

| Area | Cases and pass criteria |
|---|---|
| Export | Run against a frozen fixture. Compare full filtered rows, including vendor stock and currency, spawn/model dependencies and custom items with quotes and NULL fields. A wrong schema or interrupted dump fails visibly. |
| Fresh install | All five merchants, exact vendor keys and attributes, intended models and spawn GUIDs match the reviewed baseline. Unrelated world rows are identical. |
| Adoption | Existing GUIDs, definitions and prices survive. The real MySQL fixture seeds a character with equipped and bagged custom heirlooms before adoption and checks exact character, item instance and inventory records after it. Staging login checks usability. |
| Replay and collisions | Repeat both migration paths and compare rows and ownership metadata. Collide template, item, vendor and spawn keys independently. Inject a mid-transaction error. Confirm failure with no partial content writes. |
| Availability | Toggle global, each merchant, collection and equipment/stock categories. Verify precedence and item overrides. Check unrelated vendors, old vendor windows and direct purchase requests. Existing gear still equips and scales. |
| Pricing | Compare client-visible and charged copper plus currencies for single units and bundles, reputation discounts, stock, insufficient funds and stale listings. Test resale, refunds and arbitrage, including with shared items sold elsewhere. |
| Scaling curve | Verify all anchors, below/above range clamps, configured subrange, rounding and midpoint cases. Level 5 expects armor 265 and block 6 under the proposed baseline. |
| Scaling lifecycle | Equip and unequip repeatedly. Level up equipped, log out/in, reset stats and test armor talents and signed negative deltas. Assert exact net removal and unchanged ordinary equipment. Compare client tooltip with server stats. |
| Playerbots | Repeat vendor and equipment cases using bots and players on the pinned fork, including relog and level changes. |
| XP | Test each native spell candidate, mixed pieces and eligible/ineligible XP sources with mod-individual-xp on and off. Compare ordering, stacking and rounding with the expected policy. |
| Startup | Reject invalid values and unresolved references before any partial activation. A reload leaves the startup snapshot active. Restart applies valid changes, and adoption defaults preserve reference acquisition and pricing. |

## Phase 3 vendor staging cases

- On the unpatched fork, verify administrator permissions, default counts (71, 37, 31, 101, 71), controlling rules in inventory/item output, and the diagnostic-only startup message. Confirm native vendor behavior for a restrictive policy.
- On an approved test build with the proposed hook, check default inventory visibility for both factions and note native eligibility, conditions and stock. Turn off each master switch independently and verify managed merchants remain visible with empty lists while unrelated vendors are unaffected.
- Restart with each merchant, category, collection, item and exact offer override in turn. Compare diagnostics with list contents and actual purchase outcomes, including both native buy destinations and playerbots. Test an alternate inventory and two offers of the same item with distinct extended costs on disposable content.
- Capture the original vendor slot and item while the offer is visible. Restart with the offer disabled. Replay that old request through the staging client or integration harness without accepting a new list. Require rejection with no gold or currency debit, no stock change and no item grant. A normal restart disconnects existing windows. The automated policy test simulates that stale request across startup snapshots; it does not drive packets.
- Equip or retain an already owned copy, disable acquisition and restart. Verify ownership, equip rights and stats, then confirm the shared native item template and unrelated vendors match the starting snapshot.
- Change configuration and issue a core configuration reload. The Wayfarer policy must remain unchanged until restart. Restart with an invalid rule and verify complete invalid-policy diagnostics and managed-only denial in an enforced build.

## Enhanced gameplay matrix

Use an isolated patched world with the client-data mount, a disposable normal account and the matching WotLK client. Prepare a Keeper test character eligible for the two caster off-hands and a second character or linked bot for interaction checks. Use a GM only to inspect offers masked by native class or faction rules. Record the starting character inventory, gold, currency, vendor stock and the five vendors' SQL rows. Compare against the same character and native eligibility in every run.

1. With default settings, visit all five merchants. Compare the eligible offers with the registry and buy an eligible off-hand and an ordinary paid item. Verify delivery and the expected native debit.
2. Set `Wayfarer.Inventory.Offer.900001.910750.0.Enable = 0` and restart. Verify item 910750 is absent while 910751 remains. Repeat with an item override, a category override and both collection gates. Verify an exact enable overrides a disabled category and that it cannot override a closed merchant or collection gate.
3. Close the Artisan merchant gate. Visit its original NPC, confirm an empty list, and try the formerly valid purchase. Repeat with the merchant system gate. Visit a nearby unrelated vendor and verify normal transactions.
4. With an integration harness on the isolated server, submit the original vendor GUID, slot, item and quantity for a denied offer. Test the two native buy packet paths, a direct playerbot buy, out-of-range slots, a different item for a valid slot and a mismatched alternate list. Require rejection without any gold, item, currency or stock change. A normal restart discards open windows. To test an already-open window within the same session, pair a disposable test script whose veto can be toggled after listing with the same native hook. Keep test-only toggles out of the shipped module.
5. The reference offers use extended cost zero and unlimited stock. For debit and stock denial, use an isolated test vendor already selling a limited-stock, nonzero extended-cost offer and a test-only veto on that exact record. Verify gold, honor or arena points, turn-in items, stock and character delivery before and after denial. Confirm a permitted control purchase exercises the same counters.
6. Log in with the restored character that already owns equipped and bagged custom heirlooms. Disable acquisition and restart. Verify the same items, locations and usability. Compare the world, item template and character snapshots after the checks. The module does not edit them.

The policy tests and native source placement checker complement these tests. They cannot verify packets or provide before/after gameplay debit evidence.

## Economy gameplay matrix

Use a disposable Enhanced world and a matching client or protocol harness. Record the list packet gold, BuyCount, extended-cost ID and slot, then compare authoritative transaction results against money, currency, item instance and stock snapshots.

1. Start with Legacy defaults. Compare prices and currency with Standard across eligible offers and unrelated vendors. Buy an ordinary native item in both variants.
2. Enable experimental pricing for one exact offer. Exercise Fixed, Free and Multiplier, including a discounted 201-copper bundle and multiple purchase bundles. Verify the charged amount equals the displayed per-bundle gold times order quantity and the received item count follows BuyCount.
3. Use a test-only eligible offer with a nonzero native extended cost, positive stock and no refund flag. Confirm unchanged cost ID, normal turn-ins and stock decrement after a permitted purchase. Verify unsupported removal/replacement fails startup validation. Verify refundable experimental quotes are denied.
4. Try insufficient gold, missing required currency, excessive order quantity, disabled availability, and an old vendor slot. Verify rejection leaves item counts, gold, native currency and stock unchanged. Change reputation after opening a window and compare the repriced server charge with a freshly listed quote.
5. Attempt direct resale of an underpriced experimental bundle. Require denial of profitable configured quotes before purchase. Test existing player-owned items, unrelated vendors, native buyback, native refunds and the playerbot native purchase path separately.

Startup and console output do not establish packet or transaction correctness. Keep custom pricing experimental until this matrix passes.

## Experimental shield gameplay matrix

The persistent realm is prepared using the `shields` profile. Follow the
[local setup and diagnostics](LOCAL_PLAYTEST.md#phase-6c-shield-tests) and compare
the [raw reference](HEIRLOOM_EXPECTED_STATS.md). Record each case separately
with character level and class, exact shield, derived armor/block before and
after, and raw expected values.

### Interim manual results

A Blood Elf Paladin equipped Weathered Observer's Shield (910702). Paired
measurements confirmed the expected raw armor and block contributions at
levels 9 and 80.

| Level | Armor unequipped → equipped | Armor delta (expected) | Block unequipped → equipped | Block delta (expected) |
|---:|---:|---:|---:|---:|
| 9 | 52 → 482 | 430 (430) | 3 → 12 | 9 (9) |
| 80 | 184 → 7,098 | 6,914 (6,914) | 64 → 258 | 194 (194) |

At level 9 the shield also contributed +1 Stamina, +1 Intellect and +2 Spell
Power. The client tooltip continued to show the static template armor and
block values.

| Level | Equipped armor | Equipped block |
|---:|---:|---:|
| 10 | 525 | 14 |
| 20 | 679 | 21 |
| 30 | 1,111 | 35 |
| 40 | 1,786 | 52 |
| 50 | 2,087 | 67 |
| 60 | 3,369 | 111 |
| 70 | 5,284 | 185 |

The intermediate totals are consistent with the curve given inferred base
attributes. Independent raw contribution checks at those levels still require
paired unequipped measurements.

The tester also equipped Hellscream's Shield Wall (910703) at level 80 and
observed 7,098 armor and 279 block. Its armor contribution matched 6,914.
The higher derived block is consistent with the shield's native Strength.
An independent Strength and block decomposition remains open.

The tester manually verified human equip, exchange, re-equip, removal, logout
and login, and worldserver restart while equipped. These checks preserved the
correct calculated values and removed contributions on unequip.

### Remaining acceptance

Keep each of the following as a separate release gate. The reported lifecycle
checks cover ordinary human-player behavior. Ten consecutive measured cycles,
all profile/level controls, death, talent rebuilds, playerbots, retirement with
an owned equipped item and comparative balance still require their own runs.

| Case | Manual procedure and expected result |
|---|---|
| Purchase all four | Visit Keeper 900001 as the ordinary account. Buy 910700 through 910703 without GM item grants. Confirm four exact deliveries, baseline native price terms and expected inventory gain. |
| Apply/remove and ten cycles | With minimal equipment and no temporary auras, record baseline then equip each shield. At 10 expect 471 raw armor and 10 raw block on each. Compare the shield's specific native attributes from the reference. Repeat ten full cycles. The unequipped baseline must return exactly after each cycle. |
| Custom/native swap | Swap 910700 to the equipped native comparator 2362 and back. Verify the native shield returns to its measured native control and no custom bonus remains on it. Swap 910701 to 910702 to verify armor/block raw values match while the stat distributions change. |
| Online level change | Carry a shield equipped from 9 to 10 and back. Raw armor/block should move from 430/9 to 471/10 and back; compare against a fresh equip at each level after recording each level's naked control. Repeat at 55 and 80 for 2,604/53 and 6,914/194. |
| Relog and restart | Passed for the tested human Paladin. Repeat on other profiles and on a dedicated playerbot. |
| Death and resurrection | Record equipped stats before death and after resurrection. If gear breaks, repair and compare again. Compare fully repaired states and check the bonus does not accumulate. |
| Talents and full rebuild | Use a disposable copy or test character only. Compare no-talent and selected armor/block talent sets against their own unequipped controls. Run `.reset stats <test-character>` and recheck after the rebuild and again after relog. |
| Class restrictions | Warrior, Paladin and Shaman should equip shields subject to native requirements. A Mage should receive the native equip rejection. Compare with the native shield control and check bags and previous equipment. |
| Playerbot | Use a dedicated compatible local bot. Place each shield in its bags and test bot equip, replacement and unequip. Inspect the bot as a GM before/after, then change its level while equipped and test again after the bot's maintenance actions settle. |
| XP | Compare the same eligible kill and equivalent quest reward with and without a shield at the same level, with no rest or other gear XP aura. No shield applies an XP aura or increases the native reward. |
| Retirement with owned item | Keep a purchased shield equipped, retire acquisition and restart without switching profiles. Verify removal from the merchant list and unchanged owned item, slot and equipped profile. Switch to baseline and restart to check the owned shield falls back to 100 armor and 2 raw block with native attributes. |


Use a disposable Enhanced staging realm with the read-only client-data mount and a normal shield-proficient test character. Choose a shield without unrelated equipment buffs. Record the character sheet and server-side inspected armor/block before and after each operation. The listed curve is the expected contribution before talents, percentage modifiers, auras or strength-derived block.

1. Start with defaults and check Standard and Enhanced. The Keeper cache should contain 71 offers, and the adoption baseline should contain 311 persistent offers and zero shield templates. On a separate opt-in fixture, install the four shields and verify Standard remains at 71 offers. Start Enhanced with approved experimental settings and confirm 75 Keeper cache entries.
2. Acquire shield 910700 on a disposable character. Test all anchor levels 1, 10, 20, 30, 40, 50, 60, 70 and 80 and an intermediate level such as 55 (2,604 armor and 53 block before talents). Compare with `.wayfarer scaling-item 910700 <level>` and the actual equipped deltas.
3. At each level, equip and unequip ten times and swap to an ordinary shield. Each cycle should return the character to the same original stats. Repeat with a native heirloom, an existing custom off-hand, and a non-proficient class. Native equips must keep their original requirements and values.
4. With the shield equipped, use the normal online level change path, including `.character level <test-character> <level>` for both increases and decreases. Check removal at the old level before applying the new value. Relog, run a full stat rebuild, change talents, disarm the off-hand, repair after breakage where applicable, and repeat with a playerbot. Verify exact absence of cumulative drift and compare tooltip differences.
5. Retire the shield offers and restart. Confirm the Keeper returns to 71 cache entries. The prior owned item and its original inventory and equipment slot remain. With experimental scaling still enabled, the retired item's expected server-side armor/block profile remains available. Verify an attempt from a stale vendor window cannot acquire it.
6. Record the exact binary, config, character level, before/after server stats, visible tooltip, and any received list or buy packet. Compare representative native assets from the balance table before approving any release.

Automated tests verify arithmetic, scope precedence, simulated apply/remove symmetry, DBC catalog evidence and migration ownership. Neither successful startup nor the console preview establishes player modifier symmetry or purchase behavior.

### Remaining shield release gates

- **Playerbots** — Give a dedicated compatible test bot the native control
  (2362) and two experimental shields. Record the off-hand and server stats.
  Use `.playerbots exec <bot> equip <item-link>` and `unequip <item-link>` to
  cycle both custom and native items. Level the bot while equipped, allow its
  maintenance to settle, then unload and reload the bot and repeat after a
  world restart. Require the same results as fresh equip at each level and
  exact return to the unequipped control.
- **Death and talents** — Compare fully repaired gear before death and after
  resurrection. Repeat with no talents and a defined armor or block talent,
  using a separate unequipped control for each. Run `.reset stats <test-character>`
  and compare the fresh equip result. Require no drift.
- **Retirement** — Record one equipped and one stored instance, retire
  acquisition using the [local procedure](LOCAL_PLAYTEST.md#retirement-and-recovery),
  and restart with the shield profile still active. Require 71 Keeper offers,
  preserved instances and slots, and the same equipped contribution. Switch
  to baseline and verify that the same item retains its native attributes
  and uses 100 raw armor and 2 raw block.
- **Independent stats and balance** — At representative low, mid and cap
  levels, measure paired equipped/unequipped stats for 910700, 910701 and
  910703. Confirm 910703's Strength separately before decomposing block.
  Compare native shields 12997, 12602, 18485 and 18826 at their required levels
  using identical character states. Record the deltas and survival effects
  before any balance decision.

## Phase 6D merchant economy gameplay matrix

Use the ordinary local account. Use a GM solely to set up gold, item currency,
honor or reputation on disposable characters. Log before/after coin, relevant
currencies, bag counts, bundle size, selected vendor/NPC, price shown, and stock
where applicable. Gold amounts below are copper at a buyer discount of 1.0
unless specified. Use the [profile setup](LOCAL_PLAYTEST.md#phase-6d-economy-profiles)
and verify the console before each client test.

### Fixed-price results

All three fixed-price purchases passed manually. The displayed copper,
deduction, and delivery matched for Keeper 900001/910751 (5,000c),
Quartermaster 900002/118 (201c), and Stablekeeper 900004/11023 (15,000c).
Multiple-quantity purchasing, insufficient-funds rejection, resale, and
buyback also passed. The separate multiplier-specific bundle tests remain
open.

Shared native item isolation passed for Minor Healing Potion (118).
Wayfarer's Quartermaster displayed and charged 201c, while Nata Dawnstrider
(3012) displayed and charged 20c. Both delivered the expected item.

### Free-profile acceptance

The administrator reported all 12 manual Free acquisition tests passed,
covering acquisition, resale rejection, guarded offers, native vendor
isolation, buyback, relogging, restart persistence and pricing profile
transitions. With the fixed-price results, this is sufficient for private
casual-server use. Remaining economic governance cases are deferred to the
[pre-public-release milestone](../ROADMAP.md#economic-governance-before-public-release).
The deferred cases retain their original pass criteria and remain open.

### Cases and remaining tests

| Test and profile | Exact offer or control | Pass criteria |
|---|---|---|
| Native control, `economy-native` | Keeper 900001/910751, Quartermaster 900002/118, Artisan 900003/3371, Stablekeeper 900004/11023, Provisioner 900005/159 | One bundle each costs 0/20/20/10,000/25c and delivers 1/1/5/1/5 units respectively. Currency and unrelated inventory unchanged. |
| Merchant, `economy-merchant` | Stablekeeper 900004/11023; Keeper 900001/910751 control | Stablekeeper has no purchasable offers, and Keeper remains native. A denied request changes no gold, currency, inventory or stock. |
| Category, `economy-category` | Quartermaster 900002/118 (Potions) and 900002/21177 (other category) | Potion hidden and not delivered. Symbol of Kings remains at 3,000c for 20. No changes from denied attempts. |
| Item, `economy-item` | Keeper 900001/910750 and 900001/910751 | 910750 unavailable. 910751 remains 0c. Existing owned 910750 remains usable. Test stale or direct purchase only with an authorized local harness; login from a normal client verifies visibility only. |
| Fixed quote and sufficient funds, `economy-fixed` | 900002/118, 900001/910751, 900004/11023 | Client shows 201c, 5,000c and 15,000c per unit, and buys debit exactly those amounts. The 201c exact rule wins over the 300c item rule. |
| Insufficient funds, `economy-fixed` | Quartermaster 900002/118 with 200c balance | A one-unit request fails. Gold remains 200c, all currencies and inventory unchanged. Repeat with exactly 201c and expect one item and zero balance. |
| Multiple bundles, `economy-multiplier` | Artisan 900003/3371 and Provisioner 900005/159 | 201c × 1.500 rounds to 302c per 5 vials; 25c × 2.000 yields 50c per 5 waters. Two bundles cost 604c and 100c respectively and deliver 10 units each. Confirm native vendor 66 still prices 3371 at its native terms. |
| Free and resale guard, `economy-free` | 900003/2678 plus 900002/118, 900004/11023 and 900005/159 | Spices deliver five for 0c. The three positive-resale bundles must be denied before delivery. Follow the dedicated Free matrix below. |
| Native item cost and refund, `economy-extended` | Dalaran native vendor 31580 (Alliance) or 31582 (Horde), item 40701, ExtendedCost 2531 | With sufficient level and faction access, 34 Emblems of Heroism (40752) cannot buy it. At 35, a purchase spends exactly 35 emblems and 0c, delivering one shield. If the item is refundable, immediately return it unused to recover 35 emblems and 0c and remove the item. Record refund eligibility separately if the client does not expose it. |
| Native honor cost, `economy-extended` | Alliance native vendor 12781, item 18839, ExtendedCost 460 | With native eligibility, seek a listed cost of 1 honor and 0c. At 0 honor reject with no changes. At 1 honor deliver one potion and debit 1 honor. |
| Reputation and shared template control, `economy-multiplier` | Alliance native vendor 66/3371 with Stormwind faction 72; Artisan 900003/3371 | Compare vendor 66 at Neutral and Exalted. Expect 20c then 16c for five vials. Artisan remains 302c at discount 1.0. Managed vendors use faction template 35. A nontrivial experimental discount still needs a separate approved faction fixture or harness. |
| Resale and buyback, `economy-fixed` | Quartermaster 900002/118 | Buy at 201c, sell unused for native proceeds of 5c, then use the native buyback slot to debit 5c and recover it. The purchase/sale cycle loses 196c. Do not treat buyback as a refund. |
| Playerbot, `economy-fixed` then `economy-category` | 900002/118 | Isolate a compatible bot beside the Quartermaster and run `.playerbots exec <bot> buy <item-link>`. Require delivery under the fixed quote and denial after the category switch. Record any bot budget injection or restoration separately from the core debit. |
| Persistence, `economy-fixed` | 900002/118 | Buy one at 201c, record inventory and balance, relog, then restart without switching profiles. Require the same inventory/balance and a fresh 201c quote. |

All managed baseline offers have ExtendedCost zero and unlimited stock.
Native controls exercise currency and refund behavior without altering that
baseline. A nonzero ExtendedCost combined with an experimental quote on the
same managed offer and limited-stock denial remain separate fixture tests.

### Free acquisition and resale protection

All four rules request a 0c purchase quote and preserve ExtendedCost (zero
on these offers). Three offers must be hidden or denied by the live resale
guard. They have no freely acquired instance, sale, or buyback entry.
For resale controls, use intact copies purchased at native prices. Keep the
companion unlearned and sell the specified quantity.

| Merchant and entry | Item and entry | Expected purchase | Native SellPrice | Expected resale and ordinary-vendor control |
|---|---|---|---|---|
| Wayfarer's Artisan (900003) | Mild Spices (2678) | 0c for five | 0c each | Same result at Artisan and an ordinary native vendor. Native sale is rejected, no copper is paid, the spices stay in the bag, and there is no buyback entry. |
| Wayfarer's Quartermaster (900002) | Minor Healing Potion (118) | Denied. Native control costs 20c for one at 1.0 discount. | 5c each | No sale or buyback from a denied acquisition. For a native copy, Nata Dawnstrider (3012) pays 5c and immediate buyback costs 5c. |
| Wayfarer's Stablekeeper (900004) | Ancona Chicken (11023) | Denied. Native control costs 10,000c for one at 1.0 discount. | 2,500c each | For a native copy, an ordinary vendor pays 2,500c and immediate buyback costs 2,500c. The active Free rule does not change sell or buyback. |
| Expedition Provisioner (900005) | Refreshing Spring Water (159) | Denied. Native control costs 25c for five at 1.0 discount. | 1c each | For five native units, an ordinary vendor pays 5c and immediate buyback costs 5c. Sell exactly five to isolate the bundle. |

The guard runs when quoting an exact managed offer for listing or purchase.
It compares the bundle's native resale value with the quoted copper.
It stores no Free marker on the item instance. The native sell and buyback
paths use the item template and the recorded sale price respectively,
independent of acquisition merchant and profile.

1. On `economy-free`, capture copper and bags, buy one Mild Spices bundle,
   and require five extra units for zero copper. Attempt to sell that bundle
   to the Artisan and to Nata Dawnstrider or another eligible native vendor.
   Verify possession, unchanged money and no new buyback entry.
2. Visit the Quartermaster, Stablekeeper and Provisioner and confirm the
   three guarded offers are absent. If one is visible, attempt the purchase
   through the local client and record the result. Any delivery at 0c is a
   failure. Confirm unchanged balances, currencies and inventory.
3. Keep the free spices. Relog and repeat the sale check. Have the operator
   restart worldserver under the same profile. Log in again and verify that
   the existing spices remain unsellable, and the same offers are guarded.
4. Switch to `economy-native` and restart. Verify that the existing free
   spices remain in bags and unsellable. A new spice bundle should cost 10c
   at 1.0 discount. Purchase native copies of the guarded items and execute
   the native-vendor sale and immediate buyback controls above. Return to
   `economy-free`, keep the native copies and repeat their sale and buyback
   controls. They must retain their normal value. Measure immediate buyback
   in the same session.

## Equipment XP gameplay matrix

Use an isolated realm with fixed world rates and test-only accounts. Disable rested and recruit bonuses for the initial pass. Use the same-level, same-template eligible kill and a resettable quest on equivalent fresh characters. Capture build and module revisions, XP policy, equipment IDs and slots, active aura IDs and cast-item sources, level, starting/ending XP, rest pool, awarded base and bonus from the XP log, and progression stage. Use anonymous character labels in reports. Keep each event below a level-up except for explicit level-transition cases.

| Case | Measure and expected outcome |
|---|---|
| Native baseline | Record naked kill/quest rewards. Repeat with a 57353 shoulder, shoulder plus chest, then a 57353 piece plus 71354 cloak. Confirm which auras survive and compare to the native factors in the [XP audit](EXPERIENCE.md). Check exploration and battleground objective XP against the naked baseline. |
| Rings and full set | Try 50255 with an expanded ring, two different expanded rings and two copies of the same ring. Record equip rejections and actual aura provenance. Repeat with a full allowed set. |
| Equipment lifecycle | Kill and turn in a quest after equip, unequip, swap, relog and a level-up with identical gear. Repeat across merchant or category disablement. Verify that no equipment was lost and isolate each item's awarded contribution. |
| Progression and individual rates | Compare an eligible character at 1x and 2x, then a locked character at levels 60 and 70. Verify zero player XP with gear and rates enabled at each lock and separately record pet XP. Repeat with callbacks registered in each order where the stack permits. |
| Rested, groups and bots | Capture base, bonus and rest-pool delta for rested solo/group kills and quest turn-ins. Repeat on a headless random bot solo, in an all-bot group and with a human group member. Include dungeon kills and dungeon finder quest rewards. |
| Diagnostic build | Request Configured or Disabled without DiagnosticOnly and verify startup rejection with Native runtime. Then select each preview and verify actual awards still match Native. |
| Capable Enhanced build | Run the live replacement matrix below. |

## Phase 6E live equipment XP

Set up a dedicated level-9 Horde character, for example a Blood Elf Paladin.
Use `.wayfarer self-level 9` on the ordinary test account. Keep enough XP
distance from the next level for each sample. With that character selected,
use GM `.additem <entry> 1` for 910000 (head), 42985 (shoulders), 48691
(chest), 910100 (legs), 910200 (back), and two distinct rings 910400 and 910401.
Use no other XP gear. Confirm the selected gear via
`.wayfarer xp-equipment`. Use `.xp set 1` when Individual XP is enabled.
Avoid rested XP and Recruit-a-Friend until their separate tests.

Record level, equipment IDs, actual before/after XP (`.debug getvalue 634 1`
on the selected online character), XP gain notification, aura sources,
rest status, progression state, and selected profile. For kills, choose
same-level instances of Durotar Tiger (3121) below the character XP ceiling
and no helper. For quests use equivalent copies of a repeatable staged
turn-in that actually pays XP, or fresh equivalent characters before the
same one-time quest. A duplicate turn-in suppressed by the core is not a
positive XP control. Restart between profile switches and use a fresh
equivalent control in each profile.

Let `B` be the measured no-managed-gear reward after other aura factors
and before individual rate, quest progression adjustments, and rest.
When testing the formula, choose an eligible source without those adjustments.
The reference 100 XP examples are arithmetic examples, not guarantees for
the specific Durotar kill or quest.

| Case | Evidence and expected behavior |
|---|---|
| Native naked vs one piece | On `xp-native`, record naked B for each source, then equip head 910000. A surviving 57353 applies its native 10% to kill/quest. Confirm the native character XP and source amount, including truncation. |
| Disabled and unrelated aura | On `xp-disabled`, compare managed gear equipped vs removed. Managed gear should add zero. Use an unrelated non-item XP aura on a separate run and confirm it is retained. For example apply 57353 directly with GM `.aura 57353` to an otherwise naked test character and confirm its native effect. If both kinds coexist, record cast-item provenance. |
| Configured, stacking and cap | On `xp-configured`, test head alone (10%), both rings alone (10%), head plus both rings (20%), and the complete matching set (55%). Each expected award is `floor(B × (100 + percent) / 100)`. On `xp-capped`, the head/rings and full-set cases are capped at 15%. Two copies of the same unique-equipped ring must still obey native restrictions. |
| Equip, relog and restart | Test the same source after unequipping all managed gear. Repeat after relog and restart while equipped, then after removing gear again. Confirm no double contribution or persisting bonus after removal. |
| Item override | In local Configured mode set `Wayfarer.Heirlooms.XP.Item.910000 = 8` and restart. The head-only contribution should be 8%. Restore the profile afterward. |
| Rates and progression | On `xp-configured` compare `.xp set 1` and `.xp set 2`. For B=100 and a 55% set, expect 155 and 310 before other adjustments. On separate local characters locked at 60 or 70 by Individual Progression, require zero player XP for eligible kill and quest events regardless of gear and configured individual rate. Record pet awards separately. |
| Group and rested XP | Use two equivalent same-level group members and record the naked post-sharing control for each. Equip one and repeat against the same mob level. Separately set up rested kill XP and compare the awarded rested portion and pool consumption to the native rule using the larger adjusted kill reward. Quest XP must not consume ordinary rested XP. |
| Playerbot | Use a dedicated compatible headless random bot with a measured naked award and managed gear. Repeat the same kill and quest at bot rate 1×, then configured 2×. Verify the module's native human-group-member exception and progression lock independently. Record native maintenance changes so bot gear and level are controlled across attempts. |

### Phase 6E result

The administrator reported that all human-player cases passed. This covers
Native, Disabled and Configured XP, equipment stacking and removal, the
aggregate cap, kill and quest XP, rested and group XP, Individual XP and
Individual Progression, plus logout and restart persistence. No individual
award measurements were supplied. Phase 6E is accepted for private
casual-server use. Native remains the shipped default. Playerbot XP
acceptance is deferred until additional testers are available and remains
open.

## Phase 7A catalog review gates

Research and provisional entries are tracked in the
[coverage audit](HEIRLOOM_COVERAGE.md) and
[expanded catalog](EXPANDED_HEIRLOOM_CATALOG.md). No proposed item has a
gameplay pass yet.

| Gate | Required evidence before an implementation batch advances |
|---|---|
| Coverage | Confirm the role gap for each entry in a complete leveling loadout and verify role swaps remain viable at the relevant level bands. Compare alternatives in the intended playstyles and check that each has a meaningful tradeoff. Include mechanically viable hybrid and unconventional builds where relevant. |
| Appearance and equipability | Verify template/Item.dbc/ItemDisplayInfo.dbc linkage and unmodified-client display. Test required skills, Hero class start, training, armor transitions, both hands, forms, and class relic restrictions. |
| Numeric small slots | Compare quest/dungeon controls within each armor family and band. Capture raw attribute and armor deltas at 1, 10, 39, 40, 60, 70 and 80 as applicable. Include low-level zeros, full-loadout totals, equip/remove and default XP parity. |
| Weapon and class behavior | Record speed and damage, proc cadence, dual-wield penalties, ranged weapon behavior and Feral form contributions. Verify each relic can only affect its intended class and spell or stat path. |
| Coexistence and ownership | Replay adoption and expansion in staging, validate reserved IDs and merchant counts, and verify existing character-owned items and shield deltas. Repeat gear swaps, relogging and restart. |

## Phase 7B.1 prototype gameplay gates

Use a dedicated local test character and the [GM setup](LOCAL_PLAYTEST.md#phase-7b1-small-armor-tests).
Record level, item entry, slot, exact modifiers, native control item, and
before/after derived fields. [Expected modifier tables](SMALL_ARMOR_ITEMIZATION.md#calculated-prototype-modifiers).

| Case | Pass condition |
|---|---|
| Equip, swap and remove | At each documented eligible level, compare an empty slot, the prototype and a comparable native item. Require raw expected attributes and armor, native values for the control, and the original empty-slot values after ten cycles. |
| Level and restriction | Level up while equipped and compare a fresh equip at the same level. Check 39/40 proficiency transitions and a disallowed class without GM-forcing the equipment. |
| Login/restart and special lifecycle | Compare before/after relog/restart, death and resurrection, damaged/broken gear and repair, talents, form changes, full rebuild, and return to an empty slot. Hold other modifiers constant. |
| XP, shields and local policy | Use Native XP first. Compare with and without prototypes, then enable Configured XP on a copy of the small-armor overlay and compare with an existing managed loadout. Require zero additional bonus and the 55% cap. Repeat native item and experimental shield controls. Confirm acquisition remains GM-only. |
| Retirement and bots | Record equipped and stored items and retire grants. Confirm items and active-profile contributions survive. Repeat equip, swap and level tests with a compatible controlled bot. |
| Balance and choice | Compare similarly leveled drops for at least two playstyles per intended family. Look for playable alternatives and useful upgrading rather than uniform best-in-slot behavior. |

Automated curve, migration and startup checks prepare this matrix. Logged-in
measurements, client rendering, and Playerbot cases still require testers.

### Phase 7B.1 provisional result

The administrator reported the initial human-player prototype tests passed.
No numerical measurements or individual lifecycle cases were supplied.
Phase 7B.1 is provisionally accepted for private casual development. Broader
player balance, tooltip, lifecycle and bot acceptance remains open.

## Phase 7B.2 expanded armor acceptance

- Verify the Keeper lists 28 eligible small armor offers when the experimental
  profile is active. Purchase a new item and a promoted pilot. Check exact entry,
  no charge or currency deduction, and a single delivery. Compare merchant,
  collection, category, item and offer gates before and after restart.
- Repeat the Phase 7B.1 numerical and lifecycle checks with at least one
  piece per slot/material and multiple same-curve families. Use native and
  shield controls. Check complete loadout totals, character attributes,
  derived stats, XP parity and meaningful alternatives.
- Retire acquisition while retaining a purchased prototype and a new item
  in the bag or equipped. Confirm 75 Keeper cache offers with shields active
  and preserved items and modifiers. Reactivate and verify 103.
- Use the [short leveling report](LOCAL_PLAYTEST.md#report-a-leveling-session)
  for broader gameplay. Manual acceptance remains open.

## Phase 7B.2A attribute prototypes

The preceding Phase 7B.2 migration and effective catalog counts are covered
by automated verification. Expanded catalog client purchases, broader
player acceptance, tooltip display, full-loadout balance, special lifecycle
cases and Playerbots are open. Phase 7B.2A C++ tests verify budgets, rounding,
bounds and modeled modifier symmetry. Isolated MySQL covers dry run, collision,
replay and retirement with an owned fixture. All gameplay rows below are pending.

| Prototype | Test character and controlled observations |
|---|---|
| 910830 | Plate-trained Protection Warrior or Paladin with the same shield equipped throughout. Record raw Defense, Dodge and Block rating, then derived dodge and block percentages. |
| 910831 | Feral Druid. Record armor, Agility, Stamina and Dodge rating out of form, then repeat in Bear Form at the same level. |
| 910832 | Plate-trained Holy Paladin. Record Intellect and spell/healing power, then compare mana regen in the same combat and casting state. |
| 910833 | Mage or Warlock. Record spell hit and spell power with empty feet slot and repeat equipped. Check melee Hit rating stays at its previous value. |
| 910834 | Cloth caster. Record Resilience rating, Stamina and spell power. For balance compare controlled PvP damage with the same opponent and ability, repeating enough times to account for combat variation. |

1. Select the `attribute-prototypes` profile. On a dedicated test character
   run `.wayfarer attribute-grant <entry>` as local administrator.
   Remove buffs and leave the other slots fixed, including any native control
   heirloom. Record level, spec, form, raw ratings and derived values.
2. Set the character to each eligible level in the
   [expected tables](ATTRIBUTE_SCALING.md#expected-item-contributions)
   using `.character level <test-character> <level>`. Run
   `.wayfarer attributes <entry> <level>`. Compare empty-slot and equipped
   measurements. Check that raw deltas match the table where the client exposes
   them. For derived numbers compare the native conversion with an equivalent
   raw-rating control. Record tooltip values separately.
3. Equip and remove three times, then swap to a native same-slot item and
   back. The same raw modifiers must reappear each time and return to the
   empty-slot baseline on removal. Keep a second unmanaged item equipped
   to detect unrelated changes.
4. Keep the item equipped through a level increase and decrease. Compare with
   a fresh equip at the new level and remove it to check for residual values.
   Repeat with logout/login and `tools/playtest/realm restart`.
5. Repeat after talent changes, full stat recalculation, death/resurrection
   and form changes. Test broken equipment and repair where durability applies.
   Confirm every state matches a fresh equip in that state.
6. Explicitly equip, replace and remove a prototype on a test Playerbot.
   Repeat level changes and persistence checks. Record bot auto-selection
   separately from modifier correctness.
7. Replay retirement with an owned prototype, keep the profile enabled, and
   restart. Check that new grants are blocked and that the existing item and
   scaled contributions remain. Compare native-gear and prototype loadouts
   within each role before proposing catalog or balance changes.

## Phase 7B.2A.1 Gear Inspector and Gear Sage

The owner manually authenticated and entered the local realm after Phase
7B.2A. The earlier automated proof failure likely reflected the intentional
password change. This is authentication evidence only. Attribute modifier
gameplay remains pending.

1. On the ordinary local account use `.wayfarer inspect 910000 10`,
   `.wayfarer compare 910000 910001 80` and `.wayfarer equipped`.
   Confirm entries, native and custom labels, and no level or equipment
   change. Try an unknown entry, level 0, level 81 and prototype 910830.
   The prototype must remain inaccessible. Repeat as GM for 910830–910834
   and verify all [nine anchors](ATTRIBUTE_SCALING.md#expected-item-contributions).
2. Visit the Sage next to the Keeper. Try every opening choice, including
   Back, Change priorities, Choose another slot and Farewell. Inspect a
   result, then check the Keeper still opens the native vendor window.
3. Try the goals below at matching gear levels. Repeat the same request to
   confirm stable ordering. Compare against the equipped slot and verify
   alternate goals can yield different suggestions or an honest coverage gap.
   Check current eligibility, test a lower-level character for future results,
   and test an untrained armor type. Disable a Keeper offer through its
   existing policy in a dedicated test profile, restart, and confirm it
   disappears from discovery and recommendations. An owned disabled item
   should remain inspectable. Restore the playtest profile afterward.
4. Follow [attribute prototype acceptance](#phase-7b2a-attribute-prototypes)
   for actual application, removal, swaps, level changes, relog, restart,
   Feral form and rating conversions. Record client tooltip, Inspector
   result and measured character difference separately.

| Class | Suggested priority check |
|---|---|
| Warrior | `threat` versus `mitigation` |
| Paladin | `hybrid` versus `sustain` |
| Hunter | `ranged` versus `survival` |
| Rogue | `threat` for physical stats versus `pvp` |
| Priest | `sustain` versus spell power in `casting` |
| Death Knight | `threat` versus `mitigation` |
| Shaman | `casting` versus `hybrid` |
| Mage | `survival` versus `casting` |
| Warlock | `survival` versus `casting` |
| Druid | `feral` versus `sustain` |

Client-side permission, NPC navigation, appearance and recommendation quality
checks remain pending.

## Phase 7B.2A.2 Sage conversation and appearance

The project owner successfully opened the initial Sage conversation in the
native client. They reported that the original Sage and Keeper looked alike
and that response text in chat interrupted the conversation. The refined
appearance and navigation checks below remain pending in the client.

1. With the `gear-sage` profile active, visit the Sage beside Keeper 900001.
   Confirm the Sage is visibly distinct, with Haramad's regal Ethereal
   appearance, while the Keeper retains its previous display and vendor
   window. Check the Sage's idle and interaction animations, reasonable
   height and approach clearance. Check its original name and subtitle.
2. As an ordinary player, choose **Help me find equipment for my playstyle**,
   then **Solo or exploration survivability**. Choose a suggestion and
   inspect its reason, eligibility and source. Check that the results and
   page navigation stay in gossip without printing to chat. Try another
   goal using **Change playstyle preferences**. A gap should lead back to
   other choices. Compare the same goal in `.wayfarer recommend survival`.
3. Equip an existing Wayfarer item on a local test character. Choose
   **Inspect my equipped equipment** and its slot. Preview level 10 and
   level 80, return to the original list, then repeat with another item.
   At the actual level compare the raw output with `.wayfarer inspect`.
   Where possible, choose a same-slot recommendation and check the named
   items, armor and XP differences, and signed attribute gains and losses.
   Select **Send a detailed report to chat** once and verify it is opt-in.
4. Browse an armor slot with more than six active offers, use **Next page**
   and **Previous page**, inspect one item, and return to its list page.
   Try an offer denied by a temporary test profile and verify it is absent.
   Check that prototypes 910830–910834 remain absent from gossip and ordinary
   commands. As GM, confirm independent commands can still inspect them.
5. Open the same Sage with two separate local accounts at different levels.
   Choose different goals and pages, then interleave interactions. Confirm
   the selected preferences and results never cross sessions. Close and
   reopen one conversation, repeat after logout and after worldserver
   restart, and confirm each starts from the main conversation. Change or
   remove an equipped item while viewing its options and confirm stale
   inspection returns to the list. Move out of interaction range to check
   that an old selection fails safely.
6. Confirm the Sage did not grant or change equipment, currencies or
   progression. Generalized attribute application and removal, broader
   catalog balance, special lifecycle behavior and Playerbots remain
   separate acceptance gates.

## Phase 7B.2A.3 native dialogue

The owner confirmed display 21020 and the Sage's 75% scale, and confirmed
that initial results appeared inside gossip as option rows. That feedback
does not cover ordinary body text, multiplayer, equipment lifecycle,
recommendation quality or generalized attributes.

1. On the unmodified client, open the Sage next to the Keeper with the
   `gear-sage-dialogue` profile active. Confirm that the introductory
   sentence is ordinary text and only actions have option affordances.
2. Choose **Inspect my equipped equipment** and select an equipped heirloom.
   Confirm the name, raw attributes and XP appear as ordinary body text.
   Return to the list, choose a different item and check its name and stats.
3. On one item choose **Preview another level**, then test levels 10, 40
   and 80. Cross-check with `.wayfarer inspect <entry> <level>`. Use
   **Next page** and **Previous page** on longer results, then switch levels
   back and forth. Confirm each body refreshes without a client restart,
   cache clear or reconnect.
4. Choose **Help me find equipment for my playstyle**, pick survivability,
   select an offered replacement for an occupied slot and choose
   **Compare with my equipped item**. Confirm the signed changes appear
   in body text. Try another goal and verify its explanation or coverage
   gap refreshes. The options and reasons should match the chat commands.
5. Close and reopen the window. Request **Send a detailed report to chat**
   explicitly and confirm other navigation does not print a report.
   Check long item names, line breaks, wrapping, scrolling and whether
   navigation remains accessible.
6. Repeat using two local accounts at different levels, selecting different
   items, goals and pages in the same Sage. Interleave navigation, then log
   out and reconnect one account. Restart worldserver while leaving the
   clients running and retest. Check for stale or crossed bodies. Walk out
   of range and ensure an old option cannot open another inspection.
7. Verify that owned items, progression and currencies are unchanged.
   Repeat a short inspection with `gear-sage` to confirm the selectable
   fallback rows work. Record the exact action and page if an ordinary body
   is blank, stale, truncated or unreadable.

These are manual client checks. Compilation, unit tests and worldserver
startup do not establish client rendering or cache behavior.

## Phase 7B.2A.4 dialogue formatting

The owner confirmed the approved appearance and native ordinary dialogue
in the initial human-client test. The refined layout still needs a client
readability check.

1. On `gear-sage-dialogue`, inspect an equipped item. Check the item name,
   section heading, blank line, actual level, and preview level. Page through
   its attributes, XP where applicable, and availability. Try an item with
   a long name and confirm all actions remain reachable.
2. Preview levels 10, 40 and 80. Compare the displayed values with the
   corresponding `.wayfarer inspect` output. Check the scaling cap and
   eligibility at the character's actual level.
3. Compare a recommended replacement against the equipped item. Check that
   increases and decreases are grouped and signed, that armor and XP are
   readable, and that all information remains ordinary text.
4. Switch among recommendation goals. Check that the goal, reasons,
   acquisition and future-level labels are clear. Try a coverage gap,
   navigate back and request a detailed chat report.
5. Verify line breaks, blank-line spacing, wrapping, scrolling, and that
   no informational paragraphs have selection affordances. Repeat a page
   with the `gear-sage` fallback profile. Keep the outstanding multiplayer,
   cache, scaling and equipment lifecycle checks open.

## Phase 7B.2A.5 foundation closure

The project owner passed initial Phase 7B.2A.4 presentation acceptance
on the human client. Accepted items include Haramad display 21020 at 75%
scale, in-window inspection, ordinary descriptive text, separation from
interactive options, and the refined dialogue readability and experience.

Use the [generalized attribute gameplay guide](ATTRIBUTE_GAMEPLAY_ACCEPTANCE.md)
for essential, extended, multiplayer and deferred Playerbot cases. Record
calculation and observation evidence separately. No prototype equipment
lifecycle or simultaneous-client case is marked passed by this milestone.
