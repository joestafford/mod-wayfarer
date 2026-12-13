# Wayfarer's Gear Sage

The Sage is an original Wayfarer advisor. Creature entry **900006** uses
Nexus-Prince Haramad's regal Ethereal appearance. The usual local spawn
is GUID **5300691**, on map **530** at **10353.2, -6415.78, 38.5316**,
facing **3.57878**, beside the Keeper of Legacies. The Sage is separate
from the five merchants and has no vendor menu.

## Appearance evidence

The pinned source has Nexus-Prince Haramad entries **19674** and **19675**
with display **21020** at native SQL display scale 1.0. The separate
projection, entry **20084**, uses display **21019**. The live in-world
source uses 21020 and gives the Sage the approved visual identity.
The extracted 3.3.5a CreatureDisplayInfo and CreatureModelData records
resolve to model **2542**, `Creature\EtherialRobe\EtherialRobe.mdx`,
and texture variation `EtherialSkinRobeBBlack`. The DBC display scale is
2.0 and the model-data scale is 1.0. The Sage uses **0.75** for its own SQL display scale, a 25% reduction
from Haramad's spawn scale to reduce obstruction beside the Keeper.

The original NPC, model mappings and shared display metadata retain their
native values. The Sage keeps its own placement, scripts, gossip and
behavior; it inherits no Haramad movement or emote overrides. The local
DBC extraction verifies the shipped asset references. The archive contents,
idle and talk animations, and actual in-client height have yet to be
checked visually in the unmodified client. No supplemental data is needed.

## Conversation

- **Help me find equipment for my playstyle** opens goals and in-window
  recommendations. Select an item to see matching stats, eligibility,
  acquisition and raw contributions. Compare with currently equipped
  armor where a same-slot replacement exists. Return to results or
  change preferences without starting over.
- **Inspect my equipped equipment** lists managed items by slot. Choose
  one to see its raw contribution, then optionally preview another level.
  Broken equipment is identified separately from intact preview values.
- **Discover available armor by slot** lists public offers, six per page.
  Each item opens the same detail view.
- **Explain scaling and tooltips** describes how to read the numbers.
- **Farewell** closes the conversation.

Item and comparison pages display six rows at a time. Where there are more
rows, use **Previous page** and **Next page**. Anchor previews cover levels
1, 10, 20, 30, 40, 50, 60, 70 and 80. **Send a detailed report to chat**
is optional and follows the chat-command enable setting. The chat commands
also support arbitrary valid preview levels. The initial interactions were
manually confirmed before this refinement. The new layout is pending client
acceptance.

The pinned core sends a fixed NPC text ID as the greeting and serializes
dynamic menu options as strings with option icons. Its menu container
defines 32 rows. Sage pages stay below 16 rows to fit the older client.
The stock scripting path supplies a fixed title ID and dynamic option rows.
The experimental Enhanced dialogue path serves the description as ordinary
NPC text and keeps only meaningful actions selectable. With the experiment
disabled, information is available in selectable fallback rows. Reliable
item links and rich formatting are outside the current native presentation.
See [dynamic dialogue](DYNAMIC_NPC_DIALOGUE.md) for the protocol and pending
client cache and layout checks.

The owner confirmed the Haramad appearance with the Sage at 75% of
Haramad's spawn scale and confirmed the earlier in-window option-row
presentation. Initial ordinary-text rendering passed in the owner’s client. Multiplayer
behavior and exhaustive cache refresh still need acceptance.

## Recommendations

A candidate must be in the live Keeper cache and pass the Wayfarer offer
policy, class/race/faction, level, skill and learned proficiency checks.
Where enabled, a higher required level can be shown as future for already
known armor proficiencies. Future recommendations are conditional on
restrictions still applying when reached. The recommendation scan skips
admin prototypes, unique-equippable items and item-limit groups. It considers
the currently equipped item in the replacement slot and ranks matching
attributes by coverage of the selected priority. Ties use entry ID, with
eligible-now items first. Unrelated amounts such as MP5 and Stamina are
never added into a gear score. The result shows matching raw stats and a
slot comparison where configured. An empty result is a catalog coverage gap.

| Priority | Example and tradeoff |
|---|---|
| `survival` | Solo Mage or Hunter can look for Stamina instead of prioritizing throughput. |
| `threat` | Offensive Warrior tank can request Strength, Hit or Expertise; the report also shows defenses traded away versus current armor. |
| `feral` | Solo Feral can look for Agility, Stamina or Dodge; Bear Form changes derived stats. |
| `ranged` | Hunter can look for Agility, Hit, Crit or AP; ranged weapons are outside recommendation scope. |
| `casting` | Spell hit or Spell power may favor dungeon offense or throughput; hit does not increase healing throughput. |
| `sustain` | Priest can seek Intellect, Spirit and MP5 for sustained healing; verify class-specific regen in play. |
| `hybrid` | Paladin can seek healing power and Stamina for mixed damage, healing and durability. |
| `pvp` | Durability or Resilience may help with PvP; Stamina alone does not replace Resilience. |
| `mitigation` | Tanks can look separately for Defense, Dodge, Parry and Block rating. |
| `leveling` | Questing or group leveling players can opt into XP-granting heirlooms. |

These are evaluation examples, with actual suggestions determined from a
character's eligible catalog. Cooperative, dungeon, raid, casual,
exploration, PvP and Playerbot-assisted players can select any of the
mechanical goals. Dedicated activity weighting and separate talent, burst,
resource-efficiency and hybrid role models are deferred. The catalog has
gaps for specialized mitigation, PvP and mana sustain; the GM-only prototypes
remain separate. Complete loadouts, rings, trinkets and weapon pairing are
deferred because independent rankings cannot resolve off-hand eligibility,
two-hand occupancy, item-limit groups and coherent set bonuses. Armor
suggestions are advisory and do not simulate full character performance.

## Configuration

All settings apply on startup.

| Key | Shipped default | Effect |
|---|---:|---|
| `Wayfarer.GearInspector.Enable` | 1 | Enables the shared player-facing service. |
| `Wayfarer.GearInspector.Commands.Enable` | 1 | Enables chat commands independently of gossip. |
| `Wayfarer.GearSage.Enable` | 0 | Enables interaction with the separately installed advisor. |
| `Wayfarer.GearSage.Dialogue.Experimental` | 0 | Uses ordinary dialogue bodies on the Enhanced build. The local experiment needs stock-client rendering acceptance. |
| `Wayfarer.GearSage.Recommendations.Enable` | 1 | Enables recommendation commands and menu. |
| `Wayfarer.GearSage.Recommendations.MaximumResults` | 5 | Limits recommendations to 1–5. |
| `Wayfarer.GearSage.Recommendations.IncludeFutureEquipment` | 1 | Shows items requiring a higher level when known proficiency permits. |
| `Wayfarer.GearSage.Recommendations.CompareEquipped` | 1 | Shows a same-slot comparison for recommendations. |

See [Local playtest](LOCAL_PLAYTEST.md#gear-sage-profile) for the
checkpoint, migration, profile and rollback commands.

### Refined equipment dialogue

The owner approved the Haramad appearance and confirmed that information
appears as ordinary dialogue in the unmodified client. Inspection now
uses separate pages for identity and levels, effective attributes, effects
and XP, assessment where relevant, and availability. Comparisons separate
attribute increases and decreases, followed by other considerations.
Signed values and headings carry the meaning without color. Recommendations
show the selected goal, the reasons for each suggestion and any future
level requirement. **Next page** and **Previous page** move through long
results; **Send a detailed report to chat** keeps the technical view available.

The owner approved the refined formatting, native ordinary dialogue,
inspection workflow and separation of information from clickable actions.
This closes initial human-client presentation and the initial Sage
development cycle. Simultaneous players and exhaustive cache behavior
remain open. Sage gossip excludes the five GM-only prototypes even for
administrators. The Gear Inspector and attribute commands provide the
authorized diagnostic route.
