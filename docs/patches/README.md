# Optional AzerothCore extensions

The supported repository is `mod-playerbots/azerothcore-wotlk`, branch `Playerbot`, revision `45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`. Build with playerbots at `63a27bf038a2215dc96d82b6a4b5027d4e8e9273`. Use a disposable clone or staging worktree and matching core and module objects. A full rebuild is required when changing the virtual hook interface.

The [vendor authorization patch](vendor-offer-authorization.patch) has no prerequisite patch or SQL migration. It exposes capability version `ACORE_HAS_VENDOR_OFFER_HOOK=1` through the core's PlayerScript header. Wayfarer detects that exact version when built. Without it the module builds in Standard mode. The server reports detected capability and whether actual enforcement is active.

```bash
git -C "$STAGING_CORE" apply --check "$WAYFARER/docs/patches/vendor-offer-authorization.patch"
git -C "$STAGING_CORE" apply "$WAYFARER/docs/patches/vendor-offer-authorization.patch"
python3 "$WAYFARER/tools/check_vendor_hook.py" "$STAGING_CORE"
cmake -S "$STAGING_CORE" -B "$STAGING_BUILD" -G Ninja -DMODULES=static -DCMAKE_BUILD_TYPE=Release
cmake --build "$STAGING_BUILD" --target worldserver --parallel 2
```

Place Wayfarer in `modules/mod-wayfarer` before configuration. To reverse the extension in the staging clone, check and apply the reverse patch with `git apply -R --check` and `git apply -R`, then rebuild core and every module together. Remove restrictive settings or opt into diagnostics before starting Standard. The vendor patch makes no persistent data changes.

## Hook contract

`OnPlayerCanAccessVendorOffer` is a veto. It receives a const player, a const physical vendor, the resolved inventory entry and the exact read-only native offer, which includes item ID and extended cost. It must be deterministic for the same policy and offer, and free of side effects. A negative result from any participating script denies the offer. A positive result leaves core checks in force. A common predicate gives listing and purchase identical policy semantics while retaining native validation and native slot numbering. The playerbots native buy path goes through the same check.

Native custom-vendor scripts can short-circuit before the core buy path by handling an order themselves. Keep their vendor IDs disjoint unless their custom path implements equivalent checks. Gold quoting and any later scaling hooks are separate capabilities. The [armor/block proposal](item-armor-and-block.patch) is independent and remains unapplied.


## Gold quote extension

Apply the [gold quote patch](vendor-gold-quote.patch) after the vendor authorization patch, using the same applicability check and isolated checkout. Run `python3 "$WAYFARER/tools/check_vendor_quote.py" "$STAGING_CORE"` and rebuild. Version `ACORE_HAS_VENDOR_GOLD_QUOTE=1` is separate from vendor authorization. Reverse the gold quote patch before reversing authorization. Neither patch installs content. See [economy](../ECONOMY.md) for the hook contract and activation gates.


## Experimental item armor and block extension

The [scaling patch](item-armor-and-block.patch) applies independently on the pinned revision, and also after both vendor patches. It exposes `ACORE_HAS_ITEM_ARMOR_BLOCK_HOOK=1`. Use `git apply --check` and a full rebuild. In combined builds reverse the scaling patch first. It adjusts native armor/block values at a single calculation boundary and installs neither templates nor offers.
