# Configuration

Use `conf/mod_wayfarer.conf.dist` and set overrides in the installed module configuration. Supported keys take `0` or `1`. Individual entries default to enabled. The loader rejects the entire policy and logs each invalid key, value or unregistered identifier. Restart to apply edits. Core configuration reload leaves the startup policy in place.

| Setting | Default | Effect |
|---|---:|---|
| `Wayfarer.Enable` | 1 | Master acquisition gate |
| `Wayfarer.Merchants.Enable` | 1 | Merchant system gate |
| `Wayfarer.Merchants.<name>.Enable` | 1 | Individual merchant gate |
| `Wayfarer.Heirlooms.Enable` | 1 | Keeper of Legacies acquisition gate |
| `Wayfarer.Heirlooms.Native.Enable` | 1 | Native Keeper collection gate |
| `Wayfarer.Heirlooms.Expanded.Enable` | 1 | Expanded Keeper collection gate |
| `Wayfarer.Heirlooms.Category.<category>.Enable` | 1 | Keeper equipment category override |
| `Wayfarer.Merchants.<name>.Category.<category>.Enable` | 1 | Category override for the other four merchants |
| `Wayfarer.Inventory.Item.<item>.Enable` | 1 | Item override across registered offers |
| `Wayfarer.Inventory.Offer.<merchantID>.<itemID>.<extendedCost>.Enable` | 1 | Exact offer override |
| `Wayfarer.Scaling.Enable` | 0 | Enable the optional experimental shield scaling policy. |
| `Wayfarer.Availability.DiagnosticOnly` | 0 | Explicitly simulate policy while keeping native vendor behavior. |
| `Wayfarer.Debug.Enable` | 0 | Log a startup policy summary |

Merchant names in configuration are `Legacies`, `Quartermaster`, `Artisan`, `Stablekeeper` and `Provisioner`. Names and categories are case-sensitive. See the [classification reference](INVENTORY_CLASSIFICATION.md) for exact category names.

Master, merchant-system, individual merchant and applicable heirloom collection gates are authoritative. Disabling Native or Expanded suppresses that collection across all equipment categories, even when a category, item or offer is explicitly enabled. Below those gates, resolve exact offer override, item override, category override, merchant enabled state, and the baseline default, in that order. An item override can re-enable an offer in a disabled category if the gates permit it. XP settings remain planned. See [economy configuration](ECONOMY.md#pricing-configuration) for experimental gold quotes.

```ini
Wayfarer.Heirlooms.Category.Offhands.Enable = 0
Wayfarer.Inventory.Offer.900001.910750.0.Enable = 1
```

This policy allows the registered Musty Tome of the Lost offer while the other caster off-hand remains disabled, provided the Expanded collection, Keeper and master gates are open.

### Capability modes

**Standard** runs on the unmodified pinned core and preserves native vendors. Migration and adoption, native heirlooms, classifications and administrator diagnostics are available. A restriction is rejected at startup unless `Wayfarer.Availability.DiagnosticOnly = 1` explicitly opts in to simulation. Rejection keeps the native server running and reports why the policy was rejected. Neither rejected nor diagnostic policy represents native availability.

**Enhanced** detects core vendor authorization version 1 at build time. It enforces both listing and purchase unless diagnostic mode is selected. Disabled merchants remain visible and interactable with an empty list. Invalid configuration denies all managed offers in this mode. Other vendors remain native. Shield scaling is independently gated by its own core hook and explicit experimental settings. See [scaling configuration](HEIRLOOM_SCALING.md#scaling-policy).

The vendor or template records and existing player equipment are outside the policy. See [extension setup](patches/README.md).

## Administration

Administrator-only commands are available in chat or console. `.wayfarer status` shows the global policy state, detected capability, and whether enforcement is active. `.wayfarer merchants` shows per-merchant registered, available and disabled counts. `.wayfarer inventory 900001` shows all policy decisions for that merchant. `.wayfarer item 910750` shows the matching offers, categories, native/custom tags and controlling rules. Counts are baseline policy counts. Native player-specific stock and eligibility checks still apply.

## Equipment experience

`Wayfarer.Heirlooms.XP.Enable = 1` and `Mode = Native` are the compatibility defaults. `Enable = 0` selects native behavior. `Mode = Disabled` and `Mode = Configured` require the optional core XP hook for runtime use. Set `DiagnosticOnly = 1` to preview on either build. An unsupported or invalid XP policy logs a startup error and leaves native XP active. These keys are startup-only and independent of merchant, price and shield settings.

`DefaultBonusPercent`, `Category.<Native|Expanded|Shield>`, `Slot.<name>`, `Profile.<distribution ID>`, and `Item.<item ID>` set an integer percentage from 0 to 100. The last matching scope in that order wins. An omitted value uses the built-in slot default when no explicit scope matches. Head, Shoulders, Chest and Legs default to 10, Back and Finger to 5, and remaining slots to zero. Slots are Head, Neck, Shoulders, Chest, Legs, Back, Finger, Trinket, Weapon, MainHand, OffHand and Ranged. A one-handed Weapon uses an explicit actual-hand rule when present, otherwise Weapon. Each equipped item is evaluated independently, including both rings and both trinkets. `MaximumBonusPercent` defaults to 55 and caps only the configured total. Set it to 100 to use the policy's full supported range.

Choose an [example XP overlay](../conf/examples/experience/) explicitly. Legacy keeps native behavior. Classic previews the native WotLK items' nominal values with expanded contributions set to zero and a proposed 25% cap. Casual and Accelerated preview proposed expanded equipment budgets. Hardcore previews suppression of managed bonuses. The four preview overlays make no runtime changes. Apply the overlay keys in the existing module configuration rather than appending duplicates.

`.wayfarer xp` shows capability, mode, cap and spell evidence. `.wayfarer xp-item <item ID>` shows the baseline and policy origin. In game, select an online character and run `.wayfarer xp-equipment` to preview their eligible equipment and configured total without printing a character name or account data. Preview percentages are independent of observed XP awards.
