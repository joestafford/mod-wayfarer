# Economy and vendor gold quotes

## Defaults and capabilities

Legacy is the default compatibility profile. Economy is disabled and the native paths use the current database terms. This includes any prior Restwow changes to shared templates. `Preserve` abstains from quoting. `Native` explicitly selects the same live database terms and native transaction behavior. Neither mode guesses an upstream price.

Standard builds have no gold quote hook. Enhanced detects vendor authorization and gold quoting independently. A core with only the authorization patch retains native prices. Setting a custom rule with economy enabled requires the gold quote API and `Wayfarer.Economy.Experimental = 1`, or explicit `Wayfarer.Economy.DiagnosticOnly = 1`. A rejected economy snapshot leaves native prices in force and reports the error. Availability remains a separate policy. Prices are restart-only. Keep experimental pricing in disposable staging until the [live transaction matrix](ACCEPTANCE_TESTS.md#economy-gameplay-matrix) passes.

## Pricing configuration

All keys below begin with `Wayfarer.Economy.`. `Enable`, `Experimental` and `DiagnosticOnly` default to 0. A rule is a complete group of fields at one scope. The first matching scope in this order wins:

| Scope | Example prefix after `Wayfarer.Economy.` |
|---|---|
| Exact vendor offer | `Offer.900001.910750.0` |
| Item | `Item.910750` |
| Merchant and category | `Category.Legacies.Offhands` |
| Merchant | `Merchant.Legacies` |
| Global default | `Default` |

Set `.Mode` to `Preserve`, `Native`, `Free`, `Fixed`, or `Multiplier`. Use `.Copper` for a positive Fixed price before discount, or as an optional Multiplier base. Without an explicit Multiplier base, the rule uses the live gold requirement for that offer. `.Multiplier` accepts 0.001 through 100.000 with up to three decimal places. Free requires `.ExtendedCost = Preserve` on the same rule. All other modes preserve native currency automatically. Removal and replacement are rejected.

The master module and merchant gates and offer authorization take precedence. An unavailable offer never reaches the priced purchase path. Availability diagnostic mode keeps actual vendor behavior native, including price. Price diagnostics preview the selected rule even when a gate or lack of capability prevents it from taking effect.

The [optional profile examples](../conf/examples) contain design choices. Legacy preserves existing terms. Casual previews free heirlooms and discounted consumables. Balanced previews fixed category prices. Classic explicitly selects Native. Hardcore previews higher costs. They contain no acquisition changes. A previewed rule can still be denied by resale or other safeguards.

## Native lifecycle and shared quote

| Step | Native behavior at the pinned revision |
|---|---|
| List | Resolve the physical vendor and native slot, then apply eligibility, stock, conditions and authorization. Serialize discounted gold per bundle, BuyCount and native ExtendedCost. |
| Purchase | Both client buy opcodes and playerbot BuyAction use `Player::BuyItemFromVendorSlot`. The core resolves the current inventory and ensures the item matches the selected slot. It checks authorization, stock, reputation requirements, arena rating, honor, arena points and required items before delivering a purchase. |
| Gold | The native listing floors template gold multiplied by the buyer discount. The native buy path floors after multiplying by order quantity. Preserve and Native retain this order. |
| Transfer | Destination validation precedes gold and native currency deduction. Delivery uses BuyCount times bundles. Stock is consumed after item creation. |
| Refund and buyback | Native refunds use stored paid money and the original ExtendedCost where the core marks a purchase refundable. Buyback is a separate path for sold items, using the stored sale price. It does not consult the vendor listing quote. |
| Resale | Native sale uses the shared template's SellPrice times unit count. Playerbots can also add and remove purchasing money through their own bot settings. |

The [generic gold quote patch](patches/vendor-gold-quote.patch) applies after the authorization patch. It receives const buyer, vendor, native offer and template, resolved list identity, and the core's buyer discount. It returns Native, Deny, or a final copper amount per native purchase bundle. The listing and purchase path call the same function. Purchase calculates a fresh authoritative quote server-side and owns the quantity. It multiplies the quoted per-bundle amount by the normalized bundle count with 64-bit arithmetic, checks the money cap and affordability, then passes the total to native delivery. The client never supplies a price. The quote cannot override validation or mutate native terms. If two extensions claim an override or any denies it, the core denies the offer. An override that omits its amount also fails the money-cap check.

Custom calculations use integer copper. Multiplier rounds base times fixed-point multiplier to nearest copper with ties up. Fixed skips this step. Apply the buyer discount once, flooring the per-bundle amount. A custom total must remain within 2,147,483,646 copper and the order count within the native uint8 range. Bundle size must be positive. A positive configured price that floors to zero is denied. Free is the explicit zero-gold policy. Experimental refundable offers are denied, leaving Preserve or Native available for those offers.

ExtendedCost is a client DBC identifier carried in the vendor packet. Eligibility, deduction, stored refund metadata and refund execution all use the native offer ID. Removal or replacement would need the same effective ID across every path and validation against server and client DBC. This patch deliberately changes neither the identifier nor its behavior.

Stale windows are still subject to native slot and item matching, then availability and the fresh buyer quote. Restart closes existing sessions. A change in reputation or another discount provider can change the server-side quote after a window opens. The core does not receive a client quote to compare or trust. In-game tests must verify packet behavior under these conditions before extending production support.

## Resale safeguards and diagnostics

Experimental quotes deny a bundle when its native sale proceeds exceed the quoted gold, even with a preserved extended cost. This conservative check counts no currency value and changes no template fields. Native and Preserve intentionally retain existing behavior. The guard covers direct vendor resale, including bundle sizes and reputation discount, and does not estimate auction, crafting, cross-currency or other indirect values.

Administrator commands `.wayfarer economy`, `.wayfarer price 900001 910750` and `.wayfarer economy-audit` are read-only. They show capability, policy origin, template copper, BuyCount, cost ID, availability, and resale risk. The displayed configuration quote assumes discount 1.0. Actual transactions use buyer-specific reputation and other native discount hooks.
