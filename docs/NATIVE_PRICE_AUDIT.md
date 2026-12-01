# Scoped native price audit

Compared the 278 scoped native dependency records from the November 30 Restwow export with a clean, fully updated local MySQL 8.4.13 world. The reference is the pinned Playerbot fork at `45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`, with its pinned playerbots module loaded by the updater. All 278 item IDs were found. These values describe that updated fork, and say nothing about Blizzard's original prices. [Restwow terms](../data/baseline/native-price-terms-2026-11-30.json) · [Pinned terms and vendor references](../data/baseline/native-price-pinned-upstream.json)

| Comparison | Item count |
|---|---:|
| Any difference | 109 |
| Different BuyPrice | 109 |
| Different SellPrice | 102 |
| Different BuyCount or FlagsExtra | 0 |
| Revised items with another direct vendor entry or event spawn reference | 101 |
| Missing authoritative row at the pinned revision | 0 |

Rows are item ID, BuyCount, BuyPrice, SellPrice and FlagsExtra. The second artifact also records ordinary vendor entry IDs and event vendor spawn GUIDs from the pinned world. They identify direct potential impact. Before reconciliation, account for alternate lists, event state and other locally customized vendor references on the actual target. The scoped Restwow export cannot establish the complete Restwow vendor graph.

No exported native offer shows direct gold profit using its Restwow face price or a 20% reputation discount. Restoring upstream SellPrice while retaining the Restwow purchase quote would introduce the following risks. The sell proceeds are calculated for one native bundle.

| Item | Restwow buy | At 20% discount | Pinned resale |
|---|---:|---:|---:|
| 4497 Heavy Brown Bag | 5,000 | 4,000 | 5,000 |
| 4499 Huge Brown Sack | 7,500 | 6,000 | 25,000 |
| 22829 Super Healing Potion | 5,000 | 4,000 | 5,000 |
| 22832 Super Mana Potion | 5,000 | 4,000 | 5,000 |

Huge Brown Sack is profitable even without a discount in that counterfactual. These are reasons to block reconciliation rather than change SellPrice or raise a Wayfarer price silently.

## Separate reversible migration design

The offline planner defaults to a dry run and produces exact expected and proposed fields. It requires explicit IDs and a current snapshot in the same five-field array format as the Restwow evidence. It refuses missing terms, changed bundle/flag terms, live drift, invalid prices and a resale gain under its 20% discount screen. The inverse plan checks the post-reconciliation values before proposing rollback. It opens no database connection.

```bash
python3 -m tools.plan_native_price_reconciliation current-native-terms.json --item 1251
python3 -m tools.plan_native_price_reconciliation post-change-terms.json --item 1251 --rollback
```

Treat the output as review input, not an approved migration. The 20% screen cannot model custom discounts or every acquisition path. Before any writer is developed or used, verify the phase's client and transaction matrix and rehearse the following separately from installation or adoption:

1. Back up the exact shared item rows and identify other affected vendors. Preserve Restwow effective Wayfarer terms through independently approved, offer-scoped quotes. Verify single and multiple bundle totals with the same reputation and currency requirements. Native order-level rounding and experimental bundle-level rounding can differ. Require equivalence on the intended transaction set before proceeding.
2. In a separate maintenance transaction, lock only the reviewed item IDs. Recheck all five expected fields and schema, then update only the approved BuyPrice and SellPrice columns and require exactly the planned row count. Abort on any divergence. Record the exact before/after values and corresponding Wayfarer config revision.
3. Roll back both the shared rows and the coordinating Wayfarer quote configuration together. Lock the same IDs and require the exact reviewed post-change row state before restoring the saved values. Preserve any unrelated administrator changes through review instead of overwriting drift.

There is no writer in this phase. Neither installation nor adoption runs this planner or alters shared native prices.
