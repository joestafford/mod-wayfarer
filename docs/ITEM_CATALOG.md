# Reference item catalog

| Stable IDs | Category | Count | Reference status |
|---|---|---:|---|
| 910000–910007 | Helmets | 8 | Deployed and tested |
| 910100–910107 | Leggings | 8 | Deployed and tested |
| 910200–910203 | Cloaks | 4 | Deployed and tested |
| 910300–910306 | Necklaces | 7 | Deployed and tested |
| 910400–910403 | Rings | 4 | Deployed and tested |
| 910700–910703 | Shields | 4 | Proposed |
| 910750–910751 | Caster off-hands | 2 | Deployed |

The reserved range is 910000–910999. The original heirloom assortment had 38 rows. The 33 deployed additions bring it to 71. The reference configuration offered free heirlooms. Typical custom templates were reported with quality 7, flags 134221824 (rings 134742016), buy count 1, buy and sell prices 0, bonding 1, item and required levels 1, max durability 0 and verified build 0. Use exported definitions as the source of truth for each item.

## Deployed caster off-hands

| ID | Name | InventoryType | ScalingStatDistribution | ScalingStatValue | Merchant | Slot |
|---:|---|---:|---:|---:|---:|---:|
| 910750 | Musty Tome of the Lost | 23 | 334 | 262144 | 900001 | 69 |
| 910751 | Hellscream's Tome of Destruction | 23 | 336 | 262144 | 900001 | 70 |

The export confirms zero buy/sell prices for all 33 custom templates. Their first spell slot contains spell 57353 on 16 templates, 71354 on eight, and no spell on nine. This is template evidence. XP behavior still requires runtime verification.

## Proposed shields

If all four shields are deployed with one offer each, the collection would reach 37 custom heirlooms, 75 total heirloom offers and 315 offers across all merchants.

Proposed shields use scaling mask 262144, static armor 100 and static block 2.

| Custom ID | Asset item ID | Proposed name | Scaling distribution |
|---:|---:|---|---:|
| 910700 | 12997 | Battered Deflector | 7 |
| 910701 | 12602 | Flamescarred Draconian Deflector | 300 |
| 910702 | 18485 | Weathered Observer's Shield | 332 |
| 910703 | 18826 | Hellscream's Shield Wall | 333 |

The collection audit is pending. For each native, retail-inspired, historical or Wayfarer-exclusive item, record source and date or game era, canonical name and ID where available, WotLK asset and mechanics, adaptation differences, and deployment status. Record the evidence for classifying an item as discontinued.

See the [scaling audit and opt-in shield instructions](HEIRLOOM_SCALING.md). The deployed reference catalog above remains unchanged.
