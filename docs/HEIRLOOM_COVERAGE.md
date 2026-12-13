# Heirloom coverage at the WotLK pin

The audited Keeper inventory contains 38 native heirlooms, 33 baseline custom
heirlooms, and four experimental shields. The persistent baseline has 71 Keeper
offers. The Enhanced shield profile adds four offers to its runtime cache.
The source evidence is the scoped baseline, the pinned core
`45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`, and the extracted 3.3.5a DBCs.
Class and role coverage is a design assessment that still requires gameplay.

## Slot inventory

| Slot | Native | Custom | Shields | Coverage finding |
|---|---:|---:|---:|---|
| Head | 0 | 8 | 0 | Broad armor families. Dedicated tank avoidance remains thin. |
| Neck | 0 | 7 | 0 | Universal slots with caster and physical profiles. Strength/resilience reads as a PvP or stamina bridge. |
| Shoulders | 13 | 0 | 0 | Broad armor families and PvP choices. |
| Back | 0 | 4 | 0 | Shared physical and caster coverage. |
| Chest | 6 | 0 | 0 | Broad armor families. Use cloth as a healer bridge if a matching armor profile is absent. |
| Wrists | 0 | 0 | 0 | Full gap. |
| Hands | 0 | 0 | 0 | Full gap. |
| Waist | 0 | 0 | 0 | Full gap. |
| Legs | 0 | 8 | 0 | Same archetypes as head. |
| Feet | 0 | 0 | 0 | Full gap. |
| Rings | 1 | 4 | 0 | Shared physical/caster options. Track distinct entries and unique-equipped restrictions. |
| Trinkets | 4 | 0 | 0 | Physical and caster sustain, plus faction-specific PvP controls. Dedicated tank/healer tradeoffs are thin. |
| Main-hand only | 3 | 0 | 0 | Physical sword and healing/caster maces. |
| Flexible one-hand | 4 | 0 | 0 | Physical weapons can fill either hand when weapon skill and dual wield permit. No dedicated off-hand-only weapons. |
| Two-hand | 5 | 0 | 0 | Strength axes/swords, caster staves and feral mace. |
| Shields | 0 | 0 | 4 | Physical, defensive/PvP and caster choices, Enhanced experimental. |
| Caster off-hands | 0 | 2 | 0 | Same effective stat profile, different appearances. |
| Ranged | 2 | 0 | 0 | Physical bow and gun. Wand, thrown and crossbow gaps. |
| Class relics | 0 | 0 | 0 | No idol, libram, totem or sigil. |
| **Total** | **38** | **33** | **4** | **75 effective** |

Main-hand coverage includes eligible flexible weapons. A two-handed choice
competes with a one-hand/off-hand or shield pair. A ranged physical stat stick
provides limited value to a caster. Wrath cloth can be a useful temporary
bridge for higher-armor healers. Do not infer role fit from this eligibility.
Assess level bands 1–9, 10–39, 40–59, 60–69 and 70–80. Death Knight starts in
its hero-class bracket. Verify skill trainers, Titan's Grip, dual-wield unlocks,
and Hunter/Shaman leather-to-mail and Warrior/Paladin mail-to-plate transitions.
Druids use role-specific weapons or gear across forms. PvP resilience and
control removal supplement PvE paths and do not establish avoidance, defense,
healing, or threat coverage.

## Ten classes and 30 talent specializations

Each row evaluates the occupied slots above as a coherent loadout. **All rows
share the four small-armor gaps.** Item IDs identify representative workable
choices. The gap column captures specialization fit beyond basic equipability.
These are representative playtest loadouts. A specialization can have several useful builds. Compare mechanical tradeoffs across the intended playstyles using the [playstyle criteria](REQUIREMENTS.md#playstyle-inclusivity-and-player-agency).

| Class | Specialization | Role | Existing loadout and role-specific gap |
|---|---|---|---|
| Warrior | Arms | Melee/PvP | Valor plate + 42943; physical back/neck/rings, 42946 if trained. Compare 44092 for PvP; no small armor. |
| Warrior | Fury | Melee | Valor plate + 48716 and flexible weapons; later dual two-hand only under Titan's Grip. Strength one-hand and coherent early dual wield thin. |
| Warrior | Protection | Tank | Might plate 910007/910107, 910700/910703, 910303 bridge. Resilience is not avoidance; tank one-hand and dedicated defensive profile needed. |
| Paladin | Holy | Healer | Lightforge expansion + 42948/910702, 910306 and caster accessories. Cloth bridge where needed; no libram. |
| Paladin | Protection | Tank | Might/Valor + physical experimental shield. No dedicated defense/threat sword or libram. |
| Paladin | Retribution | Melee | Valor + 42943 or 44092 and strength accessories; no libram. |
| Hunter | Beast Mastery | Physical ranged | Berserker/Deathdealer mail + 42946/44093; 910202 and 910401. Pet leveling remains native; physical two-hand stat stick thin. |
| Hunter | Marksmanship | Physical ranged | Same ranged foundation, hit/AP accessory and physical mail. Compare aim/shot cadence and weapon delay. |
| Hunter | Survival | Physical ranged | Same weapons; 331 mixes Intellect with physical stats. Prefer Agility-focused small mail evaluation. |
| Rogue | Assassination | Melee | Shadowcraft + dual 42944/44091; hit and pace matter. Verify poison cadence and daggers in both hands. |
| Rogue | Combat | Melee | Shadowcraft + 42945 and a flexible off-hand; no dedicated fast complementary sword. |
| Rogue | Subtlety | Melee/PvP | Shadowcraft and daggers, resilience alternatives; bow/gun can occupy ranged. Check PvP tradeoffs. |
| Priest | Discipline | Healer | Dreadmist + 42948/910750, healer neck and caster trinket. No wand; throughput/absorb and mana tuning separate. |
| Priest | Holy | Healer | Dreadmist + 42948 or 42947 and caster accessories. Mana regen choices useful; no wand. |
| Priest | Shadow | Caster DPS | Dreadmist + 42947, SP/Hit options are uneven. No wand; do not assume a caster weapon solves spell hit. |
| Death Knight | Blood | Tank/melee | Valor/Might + 42943. No shield use, no sigil; defense and survivability distinct from physical damage. |
| Death Knight | Frost | Melee/tank | Same plate and two-hand bridge; 48716 is an Agility-biased dual-wield option. Strength one-hands and sigil absent. |
| Death Knight | Unholy | Melee/tank | Strength two-hand and physical accessories. No sigil; test pets and role swaps. |
| Shaman | Elemental | Caster DPS | Elements mail + 42948/910702 or 42947. Caster off-hand is an alternative to shield; no totem. |
| Shaman | Enhancement | Melee | Physical mail + 48716 dual wield when learned; speed matching and early two-hand progression. No totem. |
| Shaman | Restoration | Healer | Elements + 42948/910702 and MP5 accessories. Verify healing vs caster tradeoffs; no totem. |
| Mage | Arcane | Caster DPS | Dreadmist + 42947 or dagger and caster off-hand. A true one-hand caster weapon is thin; no wand. |
| Mage | Fire | Caster DPS | Dreadmist + 42947 and caster accessories. Crit is available in staff profile, no wand. |
| Mage | Frost | Caster DPS/PvP | Caster or resilience staff, caster off-hand alternatives. No wand; PvP tradeoffs need validation. |
| Warlock | Affliction | Caster DPS | Dreadmist + 42947, SP/SPirit accessories. Spell hit and wand slots thin. |
| Warlock | Demonology | Caster DPS | Dreadmist and caster staff; test pet scaling and acceptable spirit profile. No wand. |
| Warlock | Destruction | Caster DPS | Caster staff or trained dagger/off-hand. One-hand caster and wand options thin. |
| Druid | Balance | Caster DPS | Preened leather + 42947 or 42948/910750. No idol; examine hit and mana. |
| Druid | Feral | Melee/tank | Shadowcraft + 48718 and physical accessories. Cat and bear share a weapon bridge; bear mitigation and idol support thin. |
| Druid | Restoration | Healer | Preened leather + 42948/910750 or staff. No idol; distinguish Spirit and mana needs from damage profiles. |

## Item-level audit

Wr Warrior, Pa Paladin, Hu Hunter, Ro Rogue, Pr Priest, DK Death Knight,
Sh Shaman, Ma Mage, Wl Warlock, Dr Druid. Listed compatibility is the class
proficiency ceiling, subject to skill training, equip flags and native
requirements. Held caster off-hands marked All* require a free, usable off-hand.
An item listed as native is an authentic item entry in the pinned baseline.
IDs 910000–910751 are Wayfarer definitions. Four shield rows are experimental.
Shared native displays establish a locally available appearance, with historical
intent confirmed separately. Role labels infer actual modifiers.

B is the level-80 native attribute budget selected by the mask, capped at
the distribution limit. SP mask indicates a separate spell power term.
DPS is the native curve value at the listed fixed delay. Numeric XP entries
are native on-equip spell IDs. Native spells 57353 and 71354 nominally contribute
10% and 5% respectively to eligible kill/quest XP. Configured runtime XP
uses its separate slot/item policy. Full weights, spell-power totals and
level samples are in the [DBC audit](../data/baseline/heirloom-scaling-audit.json)
and [custom expected stats](HEIRLOOM_EXPECTED_STATS.md). Native trinket proc
and faction effects are outside the attribute budget. Shared profiles and
discontinuous armor curves require in-game review.

| Entry and name | Slot / type / eligible classes | Role inference | Profile and mask | Level-80 item modifiers | XP | Display / appearance source | Limits |
|---|---|---|---|---|---|---|---|
| 42943 Bloodied Arcanite Reaper | Two-hand / 2H axe / Wr Pa Hu DK Sh | physical | 1 / `0x408` / B131 | Strength 68, Stamina 103, Crit rating 68, 156 DPS / 3.80s | — | 23904 / 42943 (native) | weapon proficiency |
| 42944 Balanced Heartseeker | One-hand / Dagger / Wr Hu Ro Pr Sh Ma Wl Dr | physical | 2 / `0x204` / B56 | Attack power 81, Agility 22, Hit rating 17, 120 DPS / 1.70s | — | 23248 / 42944 (native) | weapon proficiency |
| 42945 Venerable Dal'Rend's Sacred Charge | Main-hand / 1H sword / Wr Pa Hu Ro DK Ma Wl | physical | 3 / `0x204` / B56 | Attack power 58, Stamina 44, Crit rating 29, 120 DPS / 2.80s | — | 25648 / 42945 (native) | weapon proficiency |
| 42946 Charmed Ancient Bone Bow | Ranged / Bow / Wr Hu Ro | physical | 4 / `0x2010` / B41 | Attack power 54, Crit rating 19, Hit rating 15, 108 DPS / 2.80s | — | 30926 / 42946 (native) | weapon proficiency |
| 42947 Dignified Headmaster's Charge | Two-hand / Staff / Wr Hu Pr Sh Ma Wl Dr | caster / support | 5 / `0x9008` / B131 | Stamina 93, Intellect 76, Crit rating 62, SP mask +343, 112 DPS / 2.90s | — | 45947 / 42947 (native) | weapon proficiency |
| 42948 Devout Aurastone Hammer | Main-hand / 1H mace / Wr Pa Ro Pr DK Sh Dr | caster / support | 6 / `0x8804` / B56 | Stamina 28, Intellect 42, Mana per 5 seconds 7, SP mask +343, 86 DPS / 2.70s | — | 34109 / 42948 (native) | weapon proficiency |
| 42949 Polished Spaulders of Valor | Shoulders / Plate / Wr Pa DK | physical | 7 / `0x101` / B97 | Strength 64, Stamina 64, Crit rating 43, armor 1570 | 57353 | 29964 / 42949 (native) | armor transition |
| 42950 Champion Herod's Shoulder | Shoulders / Mail / Wr Pa Hu DK Sh | physical with resource stat | 8 / `0x81` / B97 | Attack power 102, Agility 51, Stamina 54, Intellect 29, armor 878 | 57353 | 15809 / 42950 (native) | armor transition |
| 42951 Mystical Pauldrons of Elements | Shoulders / Mail / Wr Pa Hu DK Sh | caster / support | 9 / `0x81` / B97 | Spell power 50, Stamina 64, Intellect 43, Mana per 5 seconds 17, armor 878 | 57353 | 30925 / 42951 (native) | armor transition |
| 42952 Stained Shadowcraft Spaulders | Shoulders / Leather / Wr Pa Hu Ro DK Sh Dr | physical | 10 / `0x41` / B97 | Attack power 140, Hit rating 39, Stamina 46, armor 395 | 57353 | 28179 / 42952 (native) | role fit depends on loadout |
| 42984 Preened Ironfeather Shoulders | Shoulders / Leather / Wr Pa Hu Ro DK Sh Dr | caster / support | 11 / `0x41` / B97 | Spell power 59, Stamina 38, Intellect 38, Spirit 51, armor 395 | 57353 | 25700 / 42984 (native) | role fit depends on loadout |
| 42985 Tattered Dreadmist Mantle | Shoulders / Cloth / All | caster / support | 16 / `0x21` / B97 | Spell power 59, Stamina 38, Intellect 38, Spirit 51, armor 210 | 57353 | 29798 / 42985 (native) | role fit depends on loadout |
| 42991 Swift Hand of Justice | Trinket / Accessory / All | mixed / general | 251 / `0x2` / B97 | Haste 64 | — | 6337 / 42991 (native) | procs or use effects separate |
| 42992 Discerning Eye of the Beast | Trinket / Accessory / All | caster / support | 271 / `0x2` / B97 | Spell power 75 | — | 24784 / 42992 (native) | procs or use effects separate |
| 44091 Sharpened Scarlet Kris | One-hand / Dagger / Wr Hu Ro Pr Sh Ma Wl Dr | defensive or PvP | 292 / `0x204` / B56 | Attack power 58, Stamina 44, Resilience rating 29, 120 DPS / 1.50s | — | 3363 / 44091 (native) | weapon proficiency |
| 44092 Reforged Truesilver Champion | Two-hand / 2H sword / Wr Pa Hu DK | defensive or PvP | 293 / `0x408` / B131 | Strength 95, Stamina 62, Resilience rating 53, 156 DPS / 3.60s | — | 23264 / 44092 (native) | weapon proficiency |
| 44093 Upgraded Dwarven Hand Cannon | Ranged / Gun / Wr Hu Ro | defensive or PvP | 294 / `0x2010` / B41 | Attack power 33, Crit rating 29, Resilience rating 13, 108 DPS / 2.90s | — | 28636 / 44093 (native) | weapon proficiency |
| 44094 The Blessed Hammer of Grace | Main-hand / 1H mace / Wr Pa Ro Pr DK Sh Dr | caster / support | 295 / `0x8804` / B56 | Stamina 37, Resilience rating 37, Mana per 5 seconds 9, SP mask +343, 86 DPS / 2.70s | — | 21956 / 44094 (native) | weapon proficiency |
| 44095 Grand Staff of Jordan | Two-hand / Staff / Wr Hu Pr Sh Ma Wl Dr | caster / support | 296 / `0x9008` / B131 | Stamina 103, Hit rating 68, Resilience rating 68, SP mask +343, 112 DPS / 3.70s | — | 20298 / 44095 (native) | weapon proficiency |
| 44096 Battleworn Thrash Blade | One-hand / 1H sword / Wr Pa Hu Ro DK Ma Wl | defensive or PvP | 297 / `0x204` / B56 | Resilience rating 29, 120 DPS / 2.40s | — | 29769 / 44096 (native) | weapon proficiency |
| 44097 Inherited Insignia of the Horde | Trinket / Accessory / All | defensive or PvP | 298 / `0x2` / B97 | Resilience rating 64 | — | 37841 / 44097 (native) | procs or use effects separate |
| 44098 Inherited Insignia of the Alliance | Trinket / Accessory / All | defensive or PvP | 299 / `0x2` / B97 | Resilience rating 64 | — | 37840 / 44098 (native) | procs or use effects separate |
| 44099 Strengthened Stockade Pauldrons | Shoulders / Plate / Wr Pa DK | defensive or PvP | 300 / `0x101` / B97 | Strength 51, Stamina 76, Resilience rating 51, armor 1570 | 57353 | 28282 / 44099 (native) | armor transition |
| 44100 Pristine Lightforge Spaulders | Shoulders / Plate / Wr Pa DK | caster / support | 301 / `0x101` / B97 | Spell power 50, Stamina 64, Mana per 5 seconds 17, Resilience rating 43, armor 1570 | 57353 | 29971 / 44100 (native) | armor transition |
| 44101 Prized Beastmaster's Mantle | Shoulders / Mail / Wr Pa Hu DK Sh | defensive or PvP | 302 / `0x81` / B97 | Attack power 86, Agility 43, Stamina 64, Resilience rating 43, armor 878 | 57353 | 34651 / 44101 (native) | armor transition |
| 44102 Aged Pauldrons of The Five Thunders | Shoulders / Mail / Wr Pa Hu DK Sh | caster / support | 303 / `0x81` / B97 | Spell power 59, Stamina 51, Intellect 34, Resilience rating 51, armor 878 | 57353 | 34697 / 44102 (native) | armor transition |
| 44103 Exceptional Stormshroud Shoulders | Shoulders / Leather / Wr Pa Hu Ro DK Sh Dr | defensive or PvP | 304 / `0x41` / B97 | Attack power 86, Agility 37, Stamina 64, Resilience rating 46, armor 395 | 57353 | 25687 / 44103 (native) | role fit depends on loadout |
| 44105 Lasting Feralheart Spaulders | Shoulders / Leather / Wr Pa Hu Ro DK Sh Dr | caster / support | 305 / `0x41` / B97 | Spell power 59, Stamina 51, Spirit 34, Resilience rating 51, armor 395 | 57353 | 34643 / 44105 (native) | role fit depends on loadout |
| 44107 Exquisite Sunderseer Mantle | Shoulders / Cloth / All | caster / support | 306 / `0x21` / B97 | Spell power 59, Stamina 51, Crit rating 34, Resilience rating 51, armor 210 | 57353 | 23737 / 44107 (native) | role fit depends on loadout |
| 48677 Champion's Deathdealer Breastplate | Chest / Mail / Wr Pa Hu DK Sh | physical with resource stat | 331 / `0x400008` / B131 | Attack power 137, Agility 68, Stamina 68, Intellect 45, armor 1171 | 57353 | 28712 / 48677 (native) | armor transition |
| 48683 Mystical Vest of Elements | Chest / Mail / Wr Pa Hu DK Sh | caster / support | 332 / `0x400008` / B131 | Spell power 80, Stamina 52, Intellect 52, Mana per 5 seconds 34, armor 1171 | 57353 | 31416 / 48683 (native) | armor transition |
| 48685 Polished Breastplate of Valor | Chest / Plate / Wr Pa DK | physical | 333 / `0x800008` / B131 | Strength 78, Stamina 78, Crit rating 68, armor 2093 | 57353 | 29958 / 48685 (native) | armor transition |
| 48687 Preened Ironfeather Breastplate | Chest / Leather / Wr Pa Hu Ro DK Sh Dr | caster / support | 334 / `0x200008` / B131 | Spell power 80, Stamina 52, Intellect 52, Spirit 68, armor 527 | 57353 | 25699 / 48687 (native) | role fit depends on loadout |
| 48689 Stained Shadowcraft Tunic | Chest / Leather / Wr Pa Hu Ro DK Sh Dr | physical | 335 / `0x200008` / B131 | Attack power 137, Stamina 103, Hit rating 68, armor 527 | 57353 | 28160 / 48689 (native) | role fit depends on loadout |
| 48691 Tattered Dreadmist Robe | Chest / Cloth / All | caster / support | 336 / `0x100008` / B131 | Spell power 80, Stamina 52, Intellect 52, Spirit 68, armor 280 | 57353 | 29792 / 48691 (native) | role fit depends on loadout |
| 48716 Venerable Mass of McGowan | One-hand / 1H mace / Wr Pa Ro Pr DK Sh Dr | physical | 351 / `0x204` / B56 | Agility 29, Attack power 39, Stamina 44, Crit rating 19, 120 DPS / 2.80s | — | 28799 / 48716 (native) | weapon proficiency |
| 48718 Repurposed Lava Dredger | Two-hand / 2H mace / Wr Pa DK Sh Dr | physical | 352 / `0x408` / B131 | Agility 68, Armor penetration 45, Stamina 103, Attack power 91, 156 DPS / 2.90s | — | 31265 / 48718 (native) | weapon proficiency |
| 50255 Dread Pirate Ring | Ring / Accessory / All | mixed / general | 371 / `0x40000` / B73 | Crit rating 53, Hit rating 29, Stamina 34 | 71354 | 31657 / 50255 (native) | unique equip |
| 910000 Tattered Dreadmist Mask | Head / Cloth / All | caster / support | 336 / `0x100008` / B131 | Spell power 80, Stamina 52, Intellect 52, Spirit 68, armor 280 | 57353 | 31263 / 16698 Dreadmist Mask (shared) | role fit depends on loadout |
| 910001 Stained Shadowcraft Cap | Head / Leather / Wr Pa Hu Ro DK Sh Dr | physical | 335 / `0x200008` / B131 | Attack power 137, Stamina 103, Hit rating 68, armor 527 | 57353 | 28180 / 16707 Shadowcraft Cap (shared) | role fit depends on loadout |
| 910002 Preened Tribal War Feathers | Head / Leather / Wr Pa Hu Ro DK Sh Dr | caster / support | 334 / `0x200008` / B131 | Spell power 80, Stamina 52, Intellect 52, Spirit 68, armor 527 | 57353 | 31228 / 16720 Wildheart Cowl (shared) | role fit depends on loadout |
| 910003 Tarnished Raging Berserker's Helm | Head / Mail / Wr Pa Hu DK Sh | physical with resource stat | 331 / `0x400008` / B131 | Attack power 137, Agility 68, Stamina 68, Intellect 45, armor 1171 | 57353 | 31410 / 16677 Beaststalker's Cap (shared) | armor transition |
| 910004 Mystical Coif of Elements | Head / Mail / Wr Pa Hu DK Sh | caster / support | 332 / `0x400008` / B131 | Spell power 80, Stamina 52, Intellect 52, Mana per 5 seconds 34, armor 1171 | 57353 | 45174 / 16667 Coif of Elements (shared) | armor transition |
| 910005 Polished Helm of Valor | Head / Plate / Wr Pa DK | physical | 333 / `0x800008` / B131 | Strength 78, Stamina 78, Crit rating 68, armor 2093 | 57353 | 42241 / 16731 Helm of Valor (shared) | armor transition |
| 910006 Pristine Lightforge Helm | Head / Plate / Wr Pa DK | caster / support | 301 / `0x800008` / B131 | Spell power 68, Stamina 87, Mana per 5 seconds 23, Resilience rating 58, armor 2093 | 57353 | 31207 / 16727 Lightforge Helm (shared) | armor transition |
| 910007 Burnished Helm of Might | Head / Plate / Wr Pa DK | defensive or PvP | 300 / `0x800008` / B131 | Strength 68, Stamina 103, Resilience rating 68, armor 2093 | 57353 | 41847 / 16866 Helm of Might (shared) | armor transition |
| 910100 Tattered Dreadmist Leggings | Legs / Cloth / All | caster / support | 336 / `0x100008` / B131 | Spell power 80, Stamina 52, Intellect 52, Spirit 68, armor 280 | 57353 | 29797 / 16699 Dreadmist Leggings (shared) | role fit depends on loadout |
| 910101 Stained Shadowcraft Pants | Legs / Leather / Wr Pa Hu Ro DK Sh Dr | physical | 335 / `0x200008` / B131 | Attack power 137, Stamina 103, Hit rating 68, armor 527 | 57353 | 28161 / 16709 Shadowcraft Pants (shared) | role fit depends on loadout |
| 910102 Preened Wildfeather Leggings | Legs / Leather / Wr Pa Hu Ro DK Sh Dr | caster / support | 334 / `0x200008` / B131 | Spell power 80, Stamina 52, Intellect 52, Spirit 68, armor 527 | 57353 | 29975 / 16719 Wildheart Kilt (shared) | role fit depends on loadout |
| 910103 Champion's Deathdealer Leggings | Legs / Mail / Wr Pa Hu DK Sh | physical with resource stat | 331 / `0x400008` / B131 | Attack power 137, Agility 68, Stamina 68, Intellect 45, armor 1171 | 57353 | 31403 / 16678 Beaststalker's Pants (shared) | armor transition |
| 910104 Mystical Kilt of Elements | Legs / Mail / Wr Pa Hu DK Sh | caster / support | 332 / `0x400008` / B131 | Spell power 80, Stamina 52, Intellect 52, Mana per 5 seconds 34, armor 1171 | 57353 | 31415 / 16668 Kilt of Elements (shared) | armor transition |
| 910105 Polished Legplates of Valor | Legs / Plate / Wr Pa DK | physical | 333 / `0x800008` / B131 | Strength 78, Stamina 78, Crit rating 68, armor 2093 | 57353 | 29963 / 16732 Legplates of Valor (shared) | armor transition |
| 910106 Pristine Lightforge Legplates | Legs / Plate / Wr Pa DK | caster / support | 301 / `0x800008` / B131 | Spell power 68, Stamina 87, Mana per 5 seconds 23, Resilience rating 58, armor 2093 | 57353 | 29972 / 16728 Lightforge Legplates (shared) | armor transition |
| 910107 Burnished Legplates of Might | Legs / Plate / Wr Pa DK | defensive or PvP | 300 / `0x800008` / B131 | Strength 68, Stamina 103, Resilience rating 68, armor 2093 | 57353 | 31023 / 16867 Legplates of Might (shared) | armor transition |
| 910200 Ancient Bloodmoon Cloak | Back / Accessory / All | caster / support | 16 / `0x80001` / B97 | Spell power 59, Stamina 38, Intellect 38, Spirit 51, armor 140 | 71354 | 24073 / 13386 Archivist Cape (shared) | role fit depends on loadout |
| 910201 Inherited Cape of the Black Baron | Back / Accessory / All | physical | 7 / `0x80001` / B97 | Strength 64, Stamina 64, Crit rating 43, armor 140 | 71354 | 24013 / 13340 Cape of the Black Baron (shared) | role fit depends on loadout |
| 910202 Ripped Sandstorm Cloak | Back / Accessory / All | physical | 10 / `0x80001` / B97 | Attack power 140, Hit rating 39, Stamina 46, armor 140 | 71354 | 33814 / 21456 Sandstorm Cloak (shared) | role fit depends on loadout |
| 910203 Worn Stoneskin Gargoyle Cape | Back / Accessory / All | defensive or PvP | 300 / `0x80001` / B97 | Strength 51, Stamina 76, Resilience rating 51, armor 140 | 71354 | 24108 / 13397 Stoneskin Gargoyle Cape (shared) | role fit depends on loadout |
| 910300 Eternal Amulet of the Redeemed | Neck / Accessory / All | caster / support | 334 / `0x40000` / B73 | Spell power 44, Stamina 29, Intellect 29, Spirit 38 | — | 9857 / 5004 Mark of the Kirin Tor (shared) | role fit depends on loadout |
| 910301 Eternal Emberfury Talisman | Neck / Accessory / All | caster / support | 336 / `0x40000` / B73 | Spell power 44, Stamina 29, Intellect 29, Spirit 38 | — | 9658 / 5005 Emberspark Pendant (shared) | role fit depends on loadout |
| 910302 Eternal Horizon Choker | Neck / Accessory / All | physical | 335 / `0x40000` / B73 | Attack power 76, Stamina 57, Hit rating 38 | — | 9657 / 12026 Quicksilver Pendant (shared) | role fit depends on loadout |
| 910303 Eternal Talisman of Evasion | Neck / Accessory / All | defensive or PvP | 300 / `0x40000` / B73 | Strength 38, Stamina 57, Resilience rating 38 | — | 6494 / 1122 Deprecated Amulet of the White Stallion (shared) | role fit depends on loadout |
| 910304 Eternal Will of the Martyr | Neck / Accessory / All | caster / support | 301 / `0x40000` / B73 | Spell power 37, Stamina 48, Mana per 5 seconds 12, Resilience rating 32 | — | 23716 / 15411 Mark of Fordring (shared) | role fit depends on loadout |
| 910305 Eternal Woven Ivy Necklace | Neck / Accessory / All | physical | 333 / `0x40000` / B73 | Strength 43, Stamina 43, Crit rating 38 | — | 31633 / 19159 Woven Ivy Necklace (shared) | role fit depends on loadout |
| 910306 Eternal Amulet of the Moon | Neck / Accessory / All | caster / support | 332 / `0x40000` / B73 | Spell power 44, Stamina 29, Intellect 29, Mana per 5 seconds 19 | — | 9657 / 12026 Quicksilver Pendant (shared) | role fit depends on loadout |
| 910400 Admiral Taylor's Loyalty Ring | Ring / Accessory / All | physical | 333 / `0x40000` / B73 | Strength 43, Stamina 43, Crit rating 38 | 71354 | 31657 / 19140 Cauterizing Band (shared) | unique equip |
| 910401 Captain Sander's Returned Band | Ring / Accessory / All | physical | 335 / `0x40000` / B73 | Attack power 76, Stamina 57, Hit rating 38 | 71354 | 9833 / 6589 Viridian Band (shared) | unique equip |
| 910402 Signet of the Third Fleet | Ring / Accessory / All | caster / support | 336 / `0x40000` / B73 | Spell power 44, Stamina 29, Intellect 29, Spirit 38 | 71354 | 23629 / 13096 Band of the Hierophant (shared) | unique equip |
| 910403 Band of the Roving Scalawag | Ring / Accessory / All | defensive or PvP | 300 / `0x40000` / B73 | Strength 38, Stamina 57, Resilience rating 38 | 71354 | 14438 / 1447 Ring of Saviors (shared) | unique equip |
| 910700 Battered Deflector | Shield / Shield / Wr Pa Sh | physical | 7 / `0x40000` / B73 | Strength 48, Stamina 48, Crit rating 32, armor 6914, block 194 | — | 28811 / 12997 Redbeard Crest | experimental armor/block; static tooltip |
| 910701 Flamescarred Draconian Deflector | Shield / Shield / Wr Pa Sh | physical / PvP | 300 / `0x40000` / B73 | Strength 38, Stamina 57, Resilience rating 38, armor 6914, block 194 | — | 23419 / 12602 Draconian Deflector | experimental armor/block; static tooltip |
| 910702 Weathered Observer's Shield | Shield / Shield / Wr Pa Sh | caster / support | 332 / `0x40000` / B73 | Spell power 44, Stamina 29, Intellect 29, Mana per 5 seconds 19, armor 6914, block 194 | — | 20900 / 18485 Observer's Shield | experimental armor/block; static tooltip |
| 910703 Hellscream's Shield Wall | Shield / Shield / Wr Pa Sh | physical | 333 / `0x40000` / B73 | Strength 43, Stamina 43, Crit rating 38, armor 6914, block 194 | — | 31746 / 18826 High Warlord's Shield Wall | experimental armor/block; static tooltip |
| 910750 Musty Tome of the Lost | Caster off-hand / Held off-hand / All* | caster / support | 334 / `0x40000` / B73 | Spell power 44, Stamina 29, Intellect 29, Spirit 38 | — | 31138 / 18695 Spellbound Tome (shared) | role fit depends on loadout |
| 910751 Hellscream's Tome of Destruction | Caster off-hand / Held off-hand / All* | caster / support | 336 / `0x40000` / B73 | Spell power 44, Stamina 29, Intellect 29, Spirit 38 | — | 36267 / 23462 High Warlord's Tome of Destruction (shared) | role fit depends on loadout |

## Phase 7B.1 mechanical taxonomy

| Dimension | Classification | Example |
|---|---|---|
| Slot | Native equip position and occupancy constraints | Wrist or dual-slot finger |
| Eligibility | Native class/subclass, inventory type, proficiency, item restrictions | Mail training or off-hand usability |
| Purpose | Physical or spell damage, healing, mitigation, avoidance, threat, resource regeneration/efficiency, hybrid, PvP survivability | Physical cloth eligibility alone does not imply useful melee stats |
| Playstyle | Solo, questing, cooperative, dungeon/offensive tanking, dedicated healing, burst/sustain, hybrid, PvP, bot-assisted, viable unconventional builds | A Feral player may value both survivability and solo damage |
| Historical identity | Origin, native source, display, name and authenticity evidence | Shadowcraft model on a new Wayfarer item |
| Scaling | Slot/material or weapon budget, distribution, levels, multiplier and channels | Shared native attributes with a separate server armor curve |

The proposed catalog size is a research snapshot. Add a family when viable
loadouts lack a meaningful choice. The [itemization research](SMALL_ARMOR_ITEMIZATION.md#family-decision)
documents shared roles and asks where a separate mitigation, healing,
resource or PvP profile would add value.

## Phase 7B.2 coverage update

The Phase 7A inventory table is the historical baseline. The experimental
local expansion fills wrists, hands, waist and feet with seven families.
The 30 specialization rows remain the role-gap audit. Extend each eligible
row with the corresponding family from the [representative loadouts](LOCAL_PLAYTEST.md#representative-leveling-loadouts).
Dedicated defensive plate, Feral mitigation, caster hit, PvP-oriented small
armor and a separate Holy throughput profile remain open. The current
gear provides several workable bridges while preserving native proficiency.

## Reusing mechanical profiles

The GM-only [attribute prototypes](ATTRIBUTE_SCALING.md) explore shield
defense, Feral survivability, healing sustain, spell hit and PvP resilience.
The expanded Keeper catalog still has 103 offers. Dedicated plate defense
trades offense for mitigation. Feral defense trades AP and hit for Agility
and survivability. Healing sustain trades spell hit for Intellect and MP5.
Resilience trades throughput for PvP survivability.

Candidate extensions can reuse one Strength physical profile across melee
damage and offensive tank priorities, and an Agility plus general hit profile
across trained melee and ranged users with role-appropriate weights. Avoidance
can share a tank budget while selecting rating channels appropriate for gear
and form. Spell hit and throughput serve offensive casting. Intellect, Spirit
or MP5 allocations can support sustain for healing and hybrid casting after
class-specific testing. Low-level solo play, group roles, unconventional
builds and mixed PvP/PvE loadouts should be tested against native same-slot gear
for measurable tradeoffs before these profiles become catalog choices.
