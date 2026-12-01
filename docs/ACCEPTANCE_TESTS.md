# Acceptance tests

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

Use a disposable Enhanced staging realm with the read-only client-data mount and a normal shield-proficient test character. Choose a shield without unrelated equipment buffs. Record the character sheet and server-side inspected armor/block before and after each operation. The listed curve is the expected contribution before talents, percentage modifiers, auras or strength-derived block.

1. Start with defaults and check Standard and Enhanced. The Keeper cache should contain 71 offers, and the adoption baseline should contain 311 persistent offers and zero shield templates. On a separate opt-in fixture, install the four shields and verify Standard remains at 71 offers. Start Enhanced with approved experimental settings and confirm 75 Keeper cache entries.
2. Acquire shield 910700 on a disposable character. Test all anchor levels 1, 10, 20, 30, 40, 50, 60, 70 and 80 and an intermediate level such as 55 (2,604 armor and 53 block before talents). Compare with `.wayfarer scaling-item 910700 <level>` and the actual equipped deltas.
3. At each level, equip and unequip ten times and swap to an ordinary shield. Each cycle should return the character to the same original stats. Repeat with a native heirloom, an existing custom off-hand, and a non-proficient class. Native equips must keep their original requirements and values.
4. With the shield equipped, use the normal online level change path, including `.character level <test-character> <level>` for both increases and decreases. Check removal at the old level before applying the new value. Relog, run a full stat rebuild, change talents, disarm the off-hand, repair after breakage where applicable, and repeat with a playerbot. Verify exact absence of cumulative drift and compare tooltip differences.
5. Retire the shield offers and restart. Confirm the Keeper returns to 71 cache entries. The prior owned item and its original inventory and equipment slot remain. With experimental scaling still enabled, the retired item's expected server-side armor/block profile remains available. Verify an attempt from a stale vendor window cannot acquire it.
6. Record the exact binary, config, character level, before/after server stats, visible tooltip, and any received list or buy packet. Compare representative native assets from the balance table before approving any release.

Automated tests verify arithmetic, scope precedence, simulated apply/remove symmetry, DBC catalog evidence and migration ownership. Neither successful startup nor the console preview establishes player modifier symmetry or purchase behavior.
