# Wayfarer's Gear Inspector

The inspector gives players read-only equipment facts and comparisons in
the native 3.3.5a client. It uses the Keeper's active vendor cache, Wayfarer
availability policy and in-memory item templates. It performs no per-request
SQL and does not change character level, inventory or equipped modifiers.

## Commands

| Command | Access and result |
|---|---|
| `.wayfarer inspect <entry> [level]` | Players can inspect public catalog items and their own managed gear, including items in the bank. Administrator-only attribute prototypes stay private. Console defaults to level 80. |
| `.wayfarer compare <entry-a> <entry-b> [level]` | Same visibility rules. Compares the second item against the first at one level, with current eligibility reported separately. |
| `.wayfarer equipped` | Lists the caller's visible managed equipment by character slot, with broken-item status. |
| `.wayfarer recommend <priority> [slot]` | Shows matching public armor alternatives. Omit the slot for several independent suggestions or use the equipment slot number from `equipped` plus 1 to narrow results. |
| `.wayfarer attributes <entry> <level>` | Administrator and console diagnostic for active generalized attribute prototypes. |

Use numeric item entries. The level defaults to the caller's level and supports
1–80. For anchor previews repeat at 1, 10, 20, 30, 40, 50, 60, 70 and 80.
Invalid input and inaccessible IDs produce no item data. One command accepts
at most two item IDs. Equipped output is bounded by the native equipment slots.
Native command parsing, chat handling and gossip interaction checks apply.

## What the values mean

The Enhanced preview patch shares the native DBC budget and weapon damage
calculations with the runtime. Custom armor, shield block, and generalized
attribute rows use the same module resolvers as equipment application.
XP uses the live policy where the contribution can be resolved independently.
Hand-specific configured weapon XP and character-wide XP after caps need
equipped context. Template spell IDs and trigger types identify item effects.
They do not predict proc rates, stacking, healing or damage. Armor bonus
modifiers, ambiguous DBC combinations, and missing Standard preview
capabilities can produce indeterminate fields. Standard can still inspect
static templates and use supported armor recommendations.

The native client tooltip is populated from the template. It may show
static armor or omit custom attributes. Raw contributions exclude talents,
forms, buffs, enchants, gems, actor-specific spell effects, native or module
equipment eligibility rules evaluated at equip time, and combat conversions.
Where available, inspection includes the display ID and historical appearance
source. Family context is documented in the
[coverage matrix](HEIRLOOM_COVERAGE.md). For the five prototype purposes and
all nine anchor tables, see [Attribute scaling](ATTRIBUTE_SCALING.md).

## Optional addon milestone

The pinned WotLK chat handler recognizes `LANG_ADDON` traffic for supported
native chat channels. A future optional addon could exchange versioned
requests and bounded responses using a namespaced addon-message prefix after
validating the transport on the pinned client and core. Use an explicit
protocol version, request IDs, capability negotiation and short structured
responses with separate availability and unknown-value fields. Treat addon
requests as untrusted, recheck visibility and rate-limit the endpoint. Player
and console commands plus native gossip provide the supported interfaces today.


Sage gossip uses the same calculations and ranking as the commands.
In-window detail pages fit bounded native options; the player can select
a full chat report. A future optional addon could offer searchable
collections, linked tooltips, richer comparisons and flexible previews
with the same server-authoritative results.

The [experimental Sage dialogue renderer](DYNAMIC_NPC_DIALOGUE.md) consumes
the same inspection and comparison values as these commands. Body text,
available actions, navigation and explicit chat reports are presented
separately. Standard builds retain the fallback gossip presentation.

For the five GM-only attribute prototypes, use both
`.wayfarer attributes <entry> <level>` and
`.wayfarer inspect <entry> <level>`. The attribute command remains the
reference for explicit zero stat values. The Inspector omits zero stat
rows. Use public gear for the Sage comparison and preview cross-checks.
