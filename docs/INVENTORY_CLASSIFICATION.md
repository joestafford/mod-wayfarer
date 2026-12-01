# Reference inventory classification

The [row-level catalog](../src/merchants/BaselineOffers.inc) lists all 311 offers by merchant ID, item ID and extended cost, along with each primary category and the custom/native tag. The catalog is checked against the authoritative [migration baseline](../data/baseline/2026-11-30.json). It supplies policy annotations. Native AzerothCore vendor records remain authoritative for item definitions, slots, stock and cost.

| Merchant | Primary category and count |
|---|---|
| Keeper of Legacies | Head 8, Shoulders 13, Chest 6, Legs 8, Cloaks 4, Necklaces 7, Rings 5, Trinkets 4, Weapons 14, Offhands 2, Shields 0 |
| Quartermaster | AdventuringEquipment 8, Potions 16, TravelSupplies 4, UtilityItems 9 |
| Artisan | ProfessionTools 9, ProfessionSupplies 14, CraftingMaterials 8 |
| Stablekeeper | GroundMounts 36, SwiftGroundMounts 23, FlyingMounts 6, SwiftFlyingMounts 8, Companions 28 |
| Provisioner | Food 8, Water 8, Arrows 5, Bullets 5, Bandages 14, Poisons 29, UtilitySupplies 2 |

The Keeper categorizes weapons by item class and armor by inventory type, including robe as Chest and held-in-offhand as Offhands. Native and Expanded are independent collection tags. The 33 verified custom templates are Expanded. The native ring contributes to the five Rings offers. Shield inventory is empty.

The Quartermaster uses container and potion classes and explicit IDs for teleport, hearth and slow-fall supplies (6948, 17031, 17032, 17056). The Artisan uses weapon tool subclasses and the explicit profession tools 6217, 6218, 20815, 20824 and 39505. Parts, cloth and leather trade goods are crafting materials, with consumable reagents and containers tagged as profession supplies.

The Stablekeeper distinguishes companions by miscellaneous subclass. Ground, swift ground, flying and swift flying follow the exported mount templates’ riding skill ranks 75, 150, 225 and 300. The Provisioner uses ammo subclasses and consumable subclasses for arrows, bullets, bandages and poisons. The shared food/drink subclass separates into Water and Food by the exported first-spell category, 59 and 11 respectively.

Every row has one primary category. Only Keeper offers currently add a secondary collection classification that participates in availability. The baseline lists no extended costs beyond zero, but the registry key includes that field for future offers.
