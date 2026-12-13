"""Write a startup overlay for the isolated Wayfarer realm."""

import argparse
from pathlib import Path
import tempfile

PREFIX = "Wayfarer."
AVAILABILITY = {"Inventory.Item.910750.Enable": "0"}
PRICING = {
    "Economy.Enable": "1",
    "Economy.Experimental": "1",
    "Economy.Offer.900001.910751.0.Mode": "Fixed",
    "Economy.Offer.900001.910751.0.Copper": "5000",
}
SHIELDS = {"Scaling.Enable": "1", "Scaling.Experimental": "1"}
XP_PREVIEW = {
    "Heirlooms.XP.Mode": "Configured",
    "Heirlooms.XP.DiagnosticOnly": "1",
    "Heirlooms.XP.Slot.Head": "10",
    "Heirlooms.XP.Slot.Finger": "5",
    "Heirlooms.XP.MaximumBonusPercent": "15",
}

ECONOMY = {"Economy.Enable": "1", "Economy.Experimental": "1"}
FIXED = {
    "Economy.Item.118.Mode": "Fixed",
    "Economy.Item.118.Copper": "300",
    "Economy.Offer.900002.118.0.Mode": "Fixed",
    "Economy.Offer.900002.118.0.Copper": "201",
    "Economy.Offer.900004.11023.0.Mode": "Fixed",
    "Economy.Offer.900004.11023.0.Copper": "15000",
}
MULTIPLIER = {
    "Economy.Offer.900003.3371.0.Mode": "Multiplier",
    "Economy.Offer.900003.3371.0.Copper": "201",
    "Economy.Offer.900003.3371.0.Multiplier": "1.500",
    "Economy.Offer.900005.159.0.Mode": "Multiplier",
    "Economy.Offer.900005.159.0.Multiplier": "2.000",
}
FREE = {
    "Economy.Offer.900003.2678.0.Mode": "Free",
    "Economy.Offer.900003.2678.0.ExtendedCost": "Preserve",
    "Economy.Offer.900002.118.0.Mode": "Free",
    "Economy.Offer.900002.118.0.ExtendedCost": "Preserve",
    "Economy.Offer.900004.11023.0.Mode": "Free",
    "Economy.Offer.900004.11023.0.ExtendedCost": "Preserve",
    "Economy.Offer.900005.159.0.Mode": "Free",
    "Economy.Offer.900005.159.0.ExtendedCost": "Preserve",
}

EXPANDED_ARMOR = {**SHIELDS, "SmallArmor.Experimental": "1", "SmallArmor.VendorOffers": "1"}

PROFILES = {
    "economy-native": SHIELDS,
    "economy-merchant": {**SHIELDS, "Merchants.Stablekeeper.Enable": "0"},
    "economy-category": {**SHIELDS, "Merchants.Quartermaster.Category.Potions.Enable": "0"},
    "economy-item": {**SHIELDS, **AVAILABILITY},
    "economy-fixed": {**SHIELDS, **PRICING, **FIXED},
    "economy-multiplier": {**SHIELDS, **ECONOMY, **MULTIPLIER},
    "economy-free": {**SHIELDS, **ECONOMY, **FREE},
    "economy-extended": {**SHIELDS, "Economy.Enable": "1", "Economy.Default.Mode": "Preserve"},

    "baseline": {},
    "availability": AVAILABILITY,
    "pricing": PRICING,
    "shields": SHIELDS,
    "small-armor": {**SHIELDS, "SmallArmor.Experimental": "1"},
    "small-armor-expanded": EXPANDED_ARMOR,
    "attribute-prototypes": {**EXPANDED_ARMOR, "Attributes.Experimental": "1"},
    "gear-sage-dialogue": {**EXPANDED_ARMOR, "Attributes.Experimental": "1", "GearSage.Enable": "1", "GearSage.Dialogue.Experimental": "1"},
    "gear-sage": {**EXPANDED_ARMOR, "Attributes.Experimental": "1", "GearSage.Enable": "1"},
    "native-xp": SHIELDS,
    "xp-native": SHIELDS,
    "xp-disabled": {**SHIELDS, "Heirlooms.XP.Mode": "Disabled"},
    "xp-configured": {**SHIELDS, "Heirlooms.XP.Mode": "Configured"},
    "xp-capped": {**SHIELDS, "Heirlooms.XP.Mode": "Configured", "Heirlooms.XP.MaximumBonusPercent": "15"},
    "xp-preview": {**SHIELDS, **XP_PREVIEW},
    "combined": {**AVAILABILITY, **PRICING, **SHIELDS, **XP_PREVIEW},
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("profile", choices=PROFILES)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    base = (root / "conf/mod_wayfarer.conf.dist").read_text()
    overrides = {PREFIX + key: val for key, val in PROFILES[args.profile].items()}
    lines = [f"# Local gameplay profile {args.profile}"]
    for line in base.splitlines():
        key = line.partition("=")[0].strip()
        if key in overrides:
            line = f"{key} = {overrides.pop(key)}"
        lines.append(line)
    lines.extend(f"{key} = {value}" for key, value in overrides.items())
    with tempfile.NamedTemporaryFile(mode="w", dir=args.destination.parent, delete=False) as output:
        output.write("\n".join(lines) + "\n")
    Path(output.name).replace(args.destination)
    print(f"Selected {args.profile}. Restart worldserver to load it.")


if __name__ == "__main__":
    main()
