# Wayfarer Development playtest

Use a WotLK 3.3.5a client, build 12340. The example below uses the default loopback binding. Back up the client's active locale file, for example `Data/enUS/realmlist.wtf`, and set its realm line to:

```text
set realmlist 127.0.0.1
```

Log in as `WAYFARERDEVUSER` for normal gameplay and use `WAYFARERDEVADMIN` for setup and diagnostics. The administrator has GM level 3. Open the private password file locally:

```bash
open -t "$HOME/.local/share/wayfarer-development/secrets/client-accounts.txt"
```

Select **Wayfarer Development**. Authentication uses `127.0.0.1:3724`. The realm advertises `127.0.0.1:8085`. MySQL has no host port.

### Connect from another laptop

On the Mac running Docker, substitute the Mac’s private LAN IPv4 address in this command. It updates the realm advertisement, saves the selected address locally and restarts both game services.

```bash
tools/playtest/realm listen <mac-lan-ip>
tools/playtest/realm verify
```

On the other laptop, connect to the same LAN and set `realmlist.wtf` to `set realmlist <mac-lan-ip>`. Use the ordinary playtest account. Auth and world are available on ports 3724 and 8085 on that interface. If the Mac’s LAN address changes, rerun the command with its new address. To return to same-host testing, run `tools/playtest/realm listen 127.0.0.1`. Checkpoints capture the realm address in the database. If a restore reports an address mismatch, rerun `listen` with the desired address.

The restored accounts' SRP salts and verifiers were replaced with independent random values, their login sessions and TOTP values cleared, and their accounts locked in the local copy. Original character ownership remains associated with those dormant accounts. Create new characters on the two dedicated accounts. Any later login test with an existing restored character requires a separately prepared local copy of that character on an authorized playtest account. Do not use a production password or import production account verifiers.

## Operator commands

Run these from the module repository. Use the Compose project `wayfarer-development` with its persistent `wayfarer-development_mysql` volume.

```bash
cd ~/repos/mod-wayfarer
tools/playtest/realm status
tools/playtest/realm start
tools/playtest/realm verify
tools/playtest/realm diagnostics
tools/playtest/realm logs auth world
tools/playtest/realm console
tools/playtest/realm restart
tools/playtest/realm stop
```

Use **Ctrl-P, Ctrl-Q** to detach from the console, and omit the leading dot in console commands. Stop log following with Ctrl-C. `verify` performs a local SRP login with both dedicated accounts and checks the realm advertisement and initial world listener response. It does not log into a character. The operator directory `~/.local/share/wayfarer-development` holds `bin/`, `config/`, `secrets/`, and `checkpoints/`. The mounted client assets come from `~/repos/azerothcore-wotlk/env/dist/bin` and are read-only. Preserve the Compose volume across stops and container updates.

### Checkpoints and rebuilding

```bash
tools/playtest/realm checkpoint before-shield-testing
tools/playtest/realm start

# Restore replaces all four schemas in the local volume and discards later local gameplay.
tools/playtest/realm restore before-shield-testing --replace-local
tools/playtest/realm profile baseline
tools/playtest/realm start
tools/playtest/realm verify

# Recompile changes using the retained Enhanced build container and pinned objects.
tools/playtest/realm rebuild
tools/playtest/realm restart
tools/playtest/realm diagnostics
```

A checkpoint stops auth and world and captures all four databases together. It writes a SHA-256 sidecar and leaves both servers stopped. Keep checkpoints private. They contain restored player data and local account authentication material. Use only local checkpoints generated after authentication isolation. A database checkpoint does not include config files. Select the intended profile before restarting. The rebuild command atomically updates the world binary and keeps current config. Its retained build cache is `wayfarer-phase3-build`. If that cache is removed, reconstruct the pinned Enhanced checkout and exact module set before rebuilding.

## Profiles

Each profile starts from the distributed defaults and replaces only the listed settings. The prefix is `Wayfarer.` for every key below. Selecting a profile writes `config/modules/mod_wayfarer.conf` outside Git. Restart worldserver to load it. The compatibility profiles in this table use Native runtime XP. The live XP profiles are listed separately.

| Profile | Overrides | Expected result |
|---|---|---|
| `baseline` | None | All five merchants, 311 persistent offers, 71 Keeper offers, Preserve economy, native scaling and XP. |
| `availability` | `Inventory.Item.910750.Enable = 0` | 910750 is suppressed in Keeper lists and purchases. Other offers and owned copies remain available according to native rules. |
| `pricing` | `Economy.Enable = 1`, `Economy.Experimental = 1`, `Economy.Offer.900001.910751.0.Mode = Fixed`, `Economy.Offer.900001.910751.0.Copper = 5000` | Exact Keeper quote of 5,000 copper before buyer discount. Check the diagnostic and actual transaction independently. |
| `shields` | `Scaling.Enable = 1`, `Scaling.Experimental = 1` | After explicit installation, 75 Keeper offers in memory and 311 persistent offers. |
| `native-xp` | None | Same rules as baseline, intended for the native XP cases. |
| `xp-preview` | Shield scaling enabled, `Heirlooms.XP.Mode = Configured`, `Heirlooms.XP.DiagnosticOnly = 1`, `Heirlooms.XP.Slot.Head = 10`, `Heirlooms.XP.Slot.Finger = 5`, `Heirlooms.XP.MaximumBonusPercent = 15` | Head plus two distinct eligible rings previews 15% after the cap. Native awards still apply. Edit local overlay `Mode = Disabled` with `DiagnosticOnly = 1` to test that preview separately. |
| `combined` | All availability, pricing, shield and XP preview overrides above | Separate item IDs for availability and pricing. Shield install is still explicit. No XP replacement. |

```bash
tools/playtest/realm profile availability
tools/playtest/realm restart
tools/playtest/realm diagnostics
```

### Shield prerequisites

Checkpoint first. The maintenance service joins only the internal database network and reads a local MySQL option file. Use the reviewed migration with world stopped:

```bash
tools/playtest/realm checkpoint pre-shields
tools/playtest/realm shields
tools/playtest/realm sql acore_world < tools/create_shield_ledger.sql
tools/playtest/realm shields --apply
tools/playtest/realm profile shields
tools/playtest/realm start
tools/playtest/realm diagnostics
```

Switching to baseline removes the offers on restart. To retire acquisition while retaining experimental stats on equipped shields, stop world, run `tools/playtest/realm shields --retire`, then `tools/playtest/realm shields --retire --apply`, and start with the shields profile. Installed templates and owned instances remain. To return to the exact pre-install data, restore the pre-shields checkpoint. Shared native price reconciliation is outside this playtest.

## GM commands

These Wayfarer commands are read-only and available at GM level 3. Use the administrator to create and equip disposable test characters, and the ordinary account to verify native restrictions.

```text
.wayfarer status
.wayfarer merchants
.wayfarer inventory 900001
.wayfarer economy
.wayfarer price 900001 910751
.wayfarer scaling
.wayfarer scaling-item 910700 80
.wayfarer xp
.wayfarer xp-item 910000
.wayfarer xp-equipment
.go creature id 900001
.modify money 100000
.additem 910000 1
.character level <test-character> 60
.xp view
.xp set 2
.ip get <test-character>
```

Use `.wayfarer xp-equipment` in game with the test character selected. The Keeper and other vendor template IDs are 900001 through 900005. `.modify money` uses copper. Direct item grants are setup only and do not exercise vendor validation. For companion-module cases use the exact module defaults installed under `config/modules/`; settings such as `IndividualXp.Enabled`, `IndividualProgression.Enable`, and `Playerbots.RandomBotXPRate` are separate from Wayfarer. Keep random bot autologin off until the dedicated bot test and checkpoint first. The separate Playerbots command-server port is disabled.

## Gameplay acceptance

Capture the profile, level, source or vendor, test item IDs, before/after counters, and packet or character-sheet evidence where relevant. Use test characters only. Keep account credentials and restored player details out of reports.

| Case | Procedure and evidence |
|---|---|
| Vendor baseline | Log in as the ordinary account and visit all five merchants. Compare eligible offers and native prices. Buy one normal item and an eligible heirloom. Record listed price, bundle size, gold, quantity and inventory change. |
| Availability and denial | Restart on `availability`. Check 910750 absent and 910751 present on an eligible caster. Confirm an owned 910750 remains usable. Test direct stale purchases with a trusted local harness only. Record unchanged money, currency, stock and delivery on rejection. |
| Pricing and extended cost | Use `pricing`. Compare the 910751 list price, charged copper, quantity and discount, then try insufficient gold. The baseline has zero extended costs and unlimited stock. Use a separate checkpoint and dedicated limited-stock extended-cost fixture, as described in [vendor acceptance](ACCEPTANCE_TESTS.md#economy-gameplay-matrix). |
| Shield stats | Install under `shields` and use a shield-proficient character. Capture bare and equipped character-sheet armor/block at levels 1, 10, 20, 30, 40, 50, 60, 70 and 80. Repeat swap, unequip, relog, level change, talent change and repair. At 80 the raw configured contribution is 6,914 armor and 194 block before talents. Record tooltip differences and watch for drift. |
| Native XP and rings | On `native-xp`, compare equal non-gray kills and equivalent quest turn-ins with no gear, one 57353 piece, two such pieces, mixed 57353/71354 and two different rings. Record actual XP and aura sources. Test equip swap, relog and level change. Explore and do one battleground objective separately. |
| Rested and individual XP | Compare equal kills with no rest and with a recorded rest pool. Record awarded base/bonus and pool change. Repeat with the ordinary character at `.xp set 1` and `.xp set 2`. Compare quest behavior and rounding. |
| Progression | Check a locked test character at level 60 and again at 70 with the matching progression stage. With gear and 2x individual rate, require zero player XP for both kills and quests while locked. Capture eligible controls and track pet XP separately. |
| Playerbots | Use a dedicated local bot or a disposable checkpoint with random bots. Compare an eligible headless bot at 1x versus configured random-bot rate, then add a human group member. Check equipment changes and a supported vendor purchase separately. Restore the checkpoint after bot testing. |
| XP previews and combined | On `xp-preview`, compare the capped diagnostic with actual Native awards. Repeat the vendor rejection, successful priced offer, shield swap and locked XP cases together on `combined`. |

Client character login and the gameplay matrix are administrator tests. Server diagnostics and SRP checks validate infrastructure readiness only. See the source-derived [XP expectations](EXPERIENCE.md) and the [complete gameplay matrices](ACCEPTANCE_TESTS.md).

## Snapshot and stack

The local volume uses MySQL 8.4.13. The source is the checksum-verified Restwow snapshot dated November 30, 2026. The development core is `45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`, with the reviewed vendor authorization, vendor quote, and armor/block patches. Restwow recorded core `be923cbc45c3f1fab657f91d51fda999f6b81cc5`. The local build includes all twelve recorded module revisions, including Playerbots, Guildhouse, Individual Progression and Individual XP, alongside the current Phase 6 Wayfarer module. Effective Restwow service settings are still unavailable. The local config uses reviewed staging overrides plus the public module defaults.

The first isolated boot exposed that Playerbots can provision its default accounts even with autologin disabled. The working copy was restored again from the verified original. Local Playerbots settings now point to the identified snapshot pool, with 100 existing bot accounts, 50 AddClass account slots, a 10-bot runtime target and autologin off. Automatic core and playerbot schema updates and automatic character retention cleanup are disabled. Do not reset the pool prefix to the distributed default on this restored realm.

To replay the adoption dry run against the local baseline, first stop worldserver and verify the active Wayfarer settings match the baseline profile. This maintenance command uses the distributed baseline settings as its approved and effective input after that check.

```bash
tools/playtest/realm compose stop world
tools/playtest/realm profile baseline
tools/playtest/realm compose run --rm -T --no-deps maintenance \
  /source/tools/migrate_baseline.py adopt acore_world \
  --option-file /secrets/client.cnf \
  --effective-config /source/conf/mod_wayfarer.conf.dist --review-native-terms
tools/playtest/realm start
```

A new verified baseline copy requires `tools/playtest/realm sql acore_world < tools/create_baseline_ledger.sql` followed by the same adoption command with `--apply`, only after a passing dry run. Stop on drift and compare the reference rather than replacing conflicting records. The provisioner has 71 offers. No shield ledger is required for the initial profile.


## Local verification

The corrected startup matched 451 of 464 original world, character and bot table checksums against a second offline restore. The merchant definitions and templates, item instances, inventory/equipment slots, quest progression, guild tables and playerbot account assignments matched. All character records remained present and the only changed character column was the runtime online flag. The core updated time-dependent auction, mail, respawn, instance, quest pool and world state tables and its version record. Playerbots reset active login markers and removed orphaned pet rows. The original snapshot remains the complete pre-start record.

Both dedicated accounts passed native SRP authentication, the authserver advertised the loopback endpoint, and the worldserver returned the native authentication challenge. The console confirmed the Enhanced baseline, native prices and XP, and inactive shield acquisition. The shield dry run passed without installing templates.

The pre-test checkpoint is `~/.local/share/wayfarer-development/checkpoints/baseline-adopted.sql.gz`. Its checksum and an offline restore passed, recovering 311 offers, the adoption ledger, both local accounts and the original bot pool. The earlier startup investigation checkpoint is retained separately and is outside the supported playtest baseline. Startup checks refuse a realm that advertises a different endpoint or contains another enabled account.

## Phase 6C shield tests

Use the ordinary account to create three new characters through the client:
Warrior, Paladin and Shaman. Reserve those characters for shield tests. Character
creation and gear setup are operator steps. Start each at level 1 with no
talents, buffs or enchants. Keep a single plain main-hand weapon throughout
each A/B comparison.

Log in separately as the GM and select the test character. Use
`.additem 36 1` for Worn Mace when they can use one-handed maces,
or `.additem 25 1` for Worn Shortsword when they can use one-handed swords.
Use the character's plain starter weapon if neither is learned yet.
`.additem 2362 1` supplies Worn Wooden Shield as the native control.
`.modify money 100000` supplies test funds. Travel to the Keeper with
`.go creature id 900001` on the GM, then summon the selected ordinary test
character with `.summon <test-character>`. Buy the four experimental shields
as the ordinary player. Warrior covers physical/tank profiles, Paladin covers
physical/caster profiles, and Shaman covers caster and off-hand transitions.
Keep existing characters as independent controls.

### Expected and observed values

Use the GM with the online test character selected. The field indexes below are
from the pinned core. The second argument to `getvalue` selects integer output.

```text
.wayfarer scaling
.wayfarer scaling-item 910700 10
.wayfarer xp-item 910700
.debug getvalue 54 1
.debug getvalue 315 1
.debug getvalue 84 1
.debug getvalue 103 1
.debug getvalue 1039 1
.character level <test-character> 10
```

The fields report level, visible off-hand entry, Strength, derived armor and
derived shield block value, in that order. Run the scaling command for the
actual off-hand ID and reported level. It provides the theoretical replacement
armor and block. The [expected-stat tables](HEIRLOOM_EXPECTED_STATS.md) give the
distribution, native attributes, static template values and XP spell.
Subtract 100 armor and 2 block from the expected replacement values to get the
expected hook adjustment. For the observed contribution, measure the same
character before and after equip. Strength adds 0.5 per point to derived block
before its percentage multiplier and integer truncation. The core clamps
negative derived block to zero. Keep talents and armor effects constant, and
record them when comparing character deltas. This build has no per-hook
runtime trace. These commands read the resulting server fields and do not
log modifier calls. Game client tooltips can still show the static values.

For a dedicated online local playerbot, the pinned commands accept
`.playerbots exec <bot> equip <item-link>` and
`.playerbots exec <bot> unequip <item-link>`. Put the test item in the bot's
inventory first and confirm the off-hand entry after each operation. Use only
dedicated local test characters and bots.

### Retirement and recovery

The Phase 6C checkpoints are `phase6c-pre-shields.sql.gz` and
`phase6c-config.tar.gz` under the private `checkpoints/` directory.
The configuration archive contains private service settings. Its checksum and
the running worldserver binary digest are stored alongside it.

```bash
tools/playtest/realm compose stop world
tools/playtest/realm shields --retire
tools/playtest/realm shields --retire --apply
tools/playtest/realm start
tools/playtest/realm diagnostics
```

Retirement closes acquisition and keeps item templates and ownership. Keep the
`shields` profile to retain experimental equipped scaling. Select
`tools/playtest/realm profile baseline` and restart for native behavior with
owned shields retained at the template's raw 100 armor and 2 block.
Reactivation uses `tools/playtest/realm shields --apply` with world stopped,
followed by the `shields` profile and a restart.

Use `tools/playtest/realm restore phase6c-pre-shields --replace-local` only
to return to the exact pre-shield gameplay checkpoint. This replaces later
local character progress and discards shields bought after the checkpoint.
For a config recovery, verify the private `phase6c-config.sha256` from the
state directory before unpacking the private config archive there.

## Phase 6D economy profiles

Every `economy-*` overlay keeps
the installed shields active and uses Native XP. Native economy leaves the
restored price terms in force. All changes are local configuration and require
a worldserver restart. The baseline remains 311 persistent vendor entries.
The enabled shield cache adds four Keeper offers. Availability filters affect
which offers can be acquired, while registered counts remain 315 effective
and 75 in the Keeper cache.

| Profile | Overrides beyond the shields profile |
|---|---|
| `economy-native` | Economy disabled, default Preserve. |
| `economy-merchant` | `Merchants.Stablekeeper.Enable = 0`. |
| `economy-category` | `Merchants.Quartermaster.Category.Potions.Enable = 0`. |
| `economy-item` | `Inventory.Item.910750.Enable = 0`. |
| `economy-fixed` | `Economy.Enable = 1`, `Economy.Experimental = 1`. Fixed rules for `Economy.Offer.900001.910751.0` at 5000c, `Economy.Offer.900002.118.0` at 201c and `Economy.Offer.900004.11023.0` at 15000c. Lower priority `Economy.Item.118` is Fixed at 300c. Each Fixed rule sets `.Mode = Fixed` and `.Copper`. |
| `economy-multiplier` | Economy Enable and Experimental are 1. `Economy.Offer.900003.3371.0` sets `.Mode = Multiplier`, `.Copper = 201`, `.Multiplier = 1.500`. `Economy.Offer.900005.159.0` sets `.Mode = Multiplier`, `.Multiplier = 2.000` and uses the native base. |
| `economy-free` | Economy Enable and Experimental are 1. The exact Artisan 900003/2678, Quartermaster 900002/118, Stablekeeper 900004/11023, and Provisioner 900005/159 rules use `.Mode = Free` and `.ExtendedCost = Preserve`. The last three are resale-guard controls. |
| `economy-extended` | `Economy.Enable = 1`, `Economy.Default.Mode = Preserve`. The native external control vendors retain their original currencies. |

Prefix every key in the table with `Wayfarer.`. The [Phase 6D matrix](ACCEPTANCE_TESTS.md#phase-6d-merchant-economy-gameplay-matrix)
contains the exact vendor/item pairs, expected purchases and pass criteria.

```bash
tools/playtest/realm profile economy-fixed
tools/playtest/realm restart
tools/playtest/realm diagnostics

# Return to shield testing with native pricing and keep current progress
tools/playtest/realm profile shields
tools/playtest/realm restart
```

In game, use `.wayfarer economy`, `.wayfarer price 900002 118`,
`.wayfarer price 900004 11023`, and `.wayfarer economy-audit` as GM to
check policy. Reopen the merchant window using the ordinary account to see
the client quote. A diagnostic reports a 1.0 buyer discount. It cannot
establish the price actually charged.

The pre-economy database snapshot is
`$HOME/.local/share/wayfarer-development/checkpoints/phase6d-pre-economy.sql.gz`.
The protected config archive is `phase6d-config.tar.gz` in the same directory.
Use `tools/playtest/realm restore phase6d-pre-economy --replace-local` only
when intentionally discarding subsequent local progress. Follow it with the
desired profile and `tools/playtest/realm start`.

### Self-service economy test setup

On the local realm, `WAYFARERDEVUSER` can run
`.wayfarer self-money 201` to add 201 copper or
`.wayfarer self-level 10` to set the logged-in character to level 10.
Both commands use the current character regardless of the selected target.
Changing level resets XP progress toward the next level. Use dedicated test
characters when adjusting levels. The account remains a normal player for
vendor and equipment checks.

The development worldserver config enables this for a single account with
`Wayfarer.Playtest.SelfSetupAccount = "WAYFARERDEVUSER"`. The option is
disabled by default. It lives in the private worldserver configuration so
switching Wayfarer playtest profiles preserves the setting.


## Phase 6E live XP profiles

The local Enhanced build includes the optional equipment XP hook. All XP
profiles preserve native prices and keep the installed shields available.
Native is the shipped default. The current local playtest profile is
`xp-configured`.

| Profile | Runtime behavior |
|---|---|
| `xp-native` | Native aura behavior, with no replacement. |
| `xp-disabled` | Suppress the managed gear XP contribution. Unrelated active effects remain native. |
| `xp-configured` | Built-in equipment defaults and a 55% aggregate cap. |
| `xp-capped` | Configured defaults with a 15% aggregate cap. |
| `xp-preview` | Diagnostic only, with native awards. |

```bash
tools/playtest/realm profile xp-configured
tools/playtest/realm restart
tools/playtest/realm diagnostics
```

Substitute any profile in the table and restart between conditions. Compare
`.wayfarer xp`, `.wayfarer xp-item 910000` and
`.wayfarer xp-equipment` with actual character XP using the
[low-level, group, rested and bot procedures](ACCEPTANCE_TESTS.md#phase-6e-live-equipment-xp).
To change just the head item, add `Wayfarer.Heirlooms.XP.Item.910000 = 8` to
the local `config/modules/mod_wayfarer.conf` after profile selection and
restart. Profile selection regenerates the overlay and clears manual edits.

Set `xp-native` and restart to return to native equipment XP without touching
character progression. The private pre-integration checkpoints are
`phase6e-pre-xp.sql.gz` and `phase6e-config.tar.gz`, with SHA-256 sidecars
under the state directory's `checkpoints/`.

## Phase 7B.1 small-armor tests

The local `small-armor` profile enables experimental armor on the existing
Enhanced hook and keeps shields enabled with native prices and Native XP.
Four templates are GM-only. The persistent vendor rows and runtime vendor
counts stay at 311 and 315, including 75 Keeper offers. The shipped default
keeps `Wayfarer.SmallArmor.Experimental` off. The optional integer
`Wayfarer.SmallArmor.ArmorMultiplier` uses thousandths and defaults to 1000.

On the GM account, select a dedicated online test character and use:

```text
.wayfarer prototype-grant 910800
.wayfarer prototype 910800 20
.wayfarer prototype-grant 910801
.wayfarer prototype 910801 20
.wayfarer prototype-grant 910802
.wayfarer prototype 910802 40
.wayfarer prototype-grant 910803
.wayfarer prototype 910803 40
```

Use a Priest/Mage for cloth, a Rogue/Druid for leather, a Shaman for mail
after training, and a Warrior/Paladin for plate after training. These are
test characters, not artificial class restrictions. On the ordinary
account use `.wayfarer self-level <level>` to set each test band. For
early mail/plate record the native equip result without forcing
proficiency. Compare the [full raw values](SMALL_ARMOR_ITEMIZATION.md#calculated-prototype-modifiers)
with the same character wearing no other items in that slot and no buffs
or talents that change armor or stats. Record measured naked armor
as the control, not zero. GM `.debug getvalue 103 1` reads derived armor.
Record attributes and derived health, ratings, attack/spell values separately.
The client may display static 1 armor and native DBC attributes. Capture the
tooltip alongside server values.

Run ten equip/remove cycles with the same baseline, swap to a native
item and back, change level with the item equipped, relog, and restart with
it equipped. Compare every state with a fresh equip control and require no
residue on removal. Use the asset source or a comparable ordinary item
from the same level range as the native control. Run the additional
lifecycle and bot tests in the [matrix](ACCEPTANCE_TESTS.md#phase-7b1-prototype-gameplay-gates).

The private recovery files are `phase7b1-pre-armor.sql.gz` and
`phase7b1-config.tar.gz` in `checkpoints/`. To repeat install or retire:

```bash
tools/playtest/realm compose stop world
tools/playtest/realm small-armor
tools/playtest/realm sql acore_world < tools/create_small_armor_ledger.sql
tools/playtest/realm small-armor --apply
tools/playtest/realm profile small-armor
tools/playtest/realm start

# Retire grants while preserving owned templates and scaling
tools/playtest/realm compose stop world
tools/playtest/realm small-armor --retire
tools/playtest/realm small-armor --retire --apply
tools/playtest/realm start
```

Retirement disables the module's grant command. It keeps all owned instances
and active-profile armor. The built-in unrestricted GM item command is a
separate administrator capability. To turn off experimental armor, select
the `shields` profile and restart. Owned prototypes keep their native DBC
attributes and fall back to 1 armor. Restore the pre-prototype database
checkpoint only when intentionally rolling back subsequent local progress.

## Phase 7B.2 broader small armor playtest

Use the ordinary test account and visit Keeper 900001. The realm uses
`small-armor-expanded`, with shields available, Native XP and native price
terms. The small armor templates currently cost zero copper and no currency.
Browse the [catalog](EXPANDED_HEIRLOOM_CATALOG.md#phase-7b2-small-armor-catalog)
for individual entries and use the loadouts below as starting points.

### Representative leveling loadouts

The family specifies all four small pieces. Complete the rest of each
loadout with the head/shoulder/chest/leg set, accessories and weapons below.
Use native drops for gated or empty slots, including relics. Before mail or
plate training, compare a lower-armor bridge. Use only weapons your
character can train and equip.

- **Caster accessories:** 910200 cloak, 910300 neck, 910402 and 50255 rings,
  42992 caster trinket and 42991 or a faction-eligible PvP insignia.
- **Physical accessories:** 910201 or 910202 cloak, 910302 or 910305 neck,
  910401 and 910400 rings, 42991 and an ordinary role trinket or insignia.
- **Defensive alternative:** 910203 cloak, 910303 neck, 910403 ring, and
  a native mitigation trinket where available. Resilience pieces are
  survivability bridges and should be compared with PvE defense drops.
- **Core armor (head/shoulders/chest/legs):** Dreadmist
  910000/42985/48691/910100; Shadowcraft 910001/42952/48689/910101;
  Wildheart 910002/42984/48687/910102; Beaststalker physical bridge
  910003/42950/48677/910103; Earthfury caster bridge
  910004/42951/48683/910104; Valor 910005/42949/48685/910105;
  Lightforge 910006/44100/48685/910106, with a native Holy chest or
  cloth caster chest preferred if the Valor chest does not suit healing.

| Class | Family, accessories and weapon choices |
|---|---|
| Warrior | Valor/physical with 42943 for Arms, 48716 plus trained flexible offhand for Fury, or defensive accessories, 42945 and 910700 for Protection. |
| Paladin | Valor/physical and 42943 for Retribution. Valor/defensive and 42945/910700 for Protection. Lightforge/caster with 42948/910702 for Holy. |
| Hunter | Beaststalker/physical with 42946 or 44093 ranged and 42943 as a trained melee bridge. For burst/sustain compare bow and gun at equal level. |
| Rogue | Shadowcraft/physical with 42944/44091 for dagger builds or 42945 and a compatible flexible offhand for Combat. Try a PvP insignia for control-heavy play. |
| Priest | Dreadmist/caster and 42948/910750 for healing or 42947 for caster damage. Fill wand slot from native drops. |
| Death Knight | Valor/physical and 42943 for Blood or Unholy, defensive accessories for tanking, or 48716 dual wield once trained for Frost. Fill sigil from native drops. |
| Shaman | Beaststalker/physical and 48716 for Enhancement once trained. Earthfury/caster and 42948/910702 for Elemental or Restoration. Use a native totem. |
| Mage | Dreadmist/caster and 42947. Compare 44095 for survivability or PvP, and fill wand from native drops. |
| Warlock | Dreadmist/caster and 42947 or 44095. Compare staff and learned dagger/off-hand for pet-assisted solo and group caster play. |
| Druid | Shadowcraft/physical and 48718 for Feral. For bear, use defensive accessories and a native mitigation control. Wildheart/caster and 42947 or 42948/910750 for Balance/Restoration. Use native idols. |

### Report a leveling session

Use the character normally through one meaningful level band or several
encounters. Swap an heirloom with an ordinary same-slot drop and record the
change. A short report can use these fields:

```text
Class/spec and level:
Equipment IDs and native comparison item:
Playstyle (solo/group/PvP/hybrid/bot/etc.):
Survivability:
Damage or healing:
Resource efficiency:
Balance and meaningful alternatives:
Tooltip or eligibility discrepancies:
Missing attributes or unexpected scaling:
```

The GM can inspect any item with `.wayfarer prototype <entry> <level>`.
See the [engineering checks](ACCEPTANCE_TESTS.md#phase-7b2-expanded-armor-acceptance)
for raw modifier tracking. Keep reports free of restored character identities.

### Acquisition policy and recovery

`Wayfarer.SmallArmor.Experimental = 1` enables armor curves.
`Wayfarer.SmallArmor.VendorOffers = 1` additionally enables eligible runtime
Keeper offers with an active ledger and Enhanced capability. Set
`Wayfarer.Heirlooms.Category.Wrists.Enable = 0` to close wrist offers
(or use Hands, Waist, Feet). Use
`Wayfarer.Inventory.Item.910800.Enable = 0` or
`Wayfarer.Inventory.Offer.900001.910800.0.Enable = 0` for scoped controls.
Merchant and Expanded collection gates still apply. Restart after changes.

```bash
tools/playtest/realm compose stop world
tools/playtest/realm small-armor --expansion --retire
tools/playtest/realm small-armor --expansion --retire --apply
tools/playtest/realm start
```

Retirement removes all 28 small-armor offers while preserving templates,
ownership and active-profile modifiers. It does not retire the original
pilot's GM grant route, which is controlled by its own ledger. Reactivate with
`small-armor --expansion --apply` while stopped and restart. The pre-expansion
checkpoint is `phase7b2-pre-expansion.sql.gz`.

## Phase 7B.2A GM-only attribute prototypes

The `attribute-prototypes` profile enables `Wayfarer.Attributes.Experimental = 1`
and keeps the expanded Keeper catalog, experimental shields, native-preserving
prices and Native XP. The startup-only key
`Wayfarer.Attributes.Item.<entry>.Multiplier` accepts integer factors of 0–2000
in thousandths and defaults to 1000. It scales the attribute budget only.
The Enhanced worldserver needs the item armor/block and equipment attribute
patches. Use the existing local Docker build container and leave the reference
checkout intact.

For a new local installation, with the worldserver stopped and the local DB
running, run the dry run first. The migration adds templates and a separate
grant ledger with zero vendor rows.

```bash
tools/playtest/realm checkpoint phase7b2a-pre-attributes
tools/playtest/realm small-armor --attributes
tools/playtest/realm sql acore_world < tools/create_attribute_prototype_ledger.sql
tools/playtest/realm small-armor --attributes --apply
tools/playtest/realm profile attribute-prototypes
tools/playtest/realm start
```

The persistent realm already has the verified checkpoint
`phase7b2a-pre-attributes.sql.gz` and installed templates. On a dedicated
local test character select yourself, then use the local administrator
to run `.wayfarer attribute-grant 910830` and
`.wayfarer attributes 910830 80`. Substitute 910831–910834 for the other
profiles. Native equip restrictions and armor proficiency apply. Follow the
[manual matrix](ACCEPTANCE_TESTS.md#phase-7b2a-attribute-prototypes) and
[expected contribution tables](ATTRIBUTE_SCALING.md#expected-item-contributions).

To close the grant route while retaining equipped scaling, take a new local
checkpoint to stop auth and world while leaving the database running, then run `tools/playtest/realm small-armor --attributes --retire`, and start with
the same profile. Owned prototypes remain usable. To return to expanded
catalog testing with prototypes' static fallback, select
`tools/playtest/realm profile small-armor-expanded` and restart worldserver.
Re-select `attribute-prototypes` and restart to restore prototype scaling.
Reapply the migration while stopped if the grant ledger was retired.

The current local listener is `192.168.1.161` on the existing playtest LAN.
Use `set realmlist 192.168.1.161` on the WotLK client, with auth on 3724 and
world on 8085. Use the current dedicated local account password. The automated
protocol probe rejected the stored playtest credentials during this rehearsal.
Realm registration and the worldserver console were verified independently.

## Gear Sage profile

The `gear-sage` profile preserves all Phase 7B.2A gameplay settings and
enables advisor gossip. The owner has confirmed authentication and client
entry with their current local password. The earlier automated login result
does not require an account change.

The Sage stands beside the Keeper on map 530. A local GM can navigate there
with `.go xyz 10353.2 -6415.78 38.5316 530`. Ordinary players can interact
normally and use `.wayfarer inspect 910000 10`,
`.wayfarer compare 910000 910001 80`, `.wayfarer equipped` and
`.wayfarer recommend survival`. Prototype inspection requires the local
administrator. Follow the [manual acceptance steps](ACCEPTANCE_TESTS.md#phase-7b2a1-gear-inspector-and-gear-sage).

For a first install into the isolated realm:

```bash
tools/playtest/realm checkpoint phase7b2a1-pre-gear-sage
tools/playtest/realm gear-sage
tools/playtest/realm sql acore_world < tools/create_gear_sage_ledger.sql
tools/playtest/realm gear-sage --apply
tools/playtest/realm profile gear-sage
tools/playtest/realm start
```

Use `--position MAP X Y Z O` with the same exact arguments for dry run,
apply, replay and retirement if placing the Sage elsewhere. The active
spawn location is validated on replay and retirement. To move the Sage,
stop worldserver with `tools/playtest/realm compose stop world`, dry-run
and apply `gear-sage --retire` with the current location, then dry-run and
apply at the new location before starting. Retirement removes only the
exact owned spawn and retains the template and model ownership.
For a reversible configuration-only switch, select `attribute-prototypes`
and restart. This disables advisor interaction and leaves Inspector commands
available. The [Sage guide](GEAR_SAGE.md#configuration) lists all keys.

### Refined Sage appearance and conversation

Use the existing `gear-sage` profile. Find the Sage next to the Keeper
on map 530. A GM can use `.go xyz 10353.2 -6415.78 38.5316 530`.
The local test realm remains on `192.168.1.161` with auth on 3724 and
world on 8085. Use the existing local accounts and current passwords.

To upgrade an existing local installation while preserving its current spawn:

```bash
tools/playtest/realm checkpoint phase7b2a2-pre-sage-refinement
tools/playtest/realm gear-sage --appearance haramad
tools/playtest/realm gear-sage --appearance haramad --apply
tools/playtest/realm start
```

Use the configured `--position MAP X Y Z O` on both migration commands if
the spawn was previously moved. The migration verifies the owned template,
model and spawn before editing the Sage model row. Repeating the apply is
safe. To roll back the appearance, stop worldserver, dry-run and apply the
same commands with `--appearance legacy`, and start again. This rollback
leaves the new gossip UI and existing character progression in place.

The [conversation test](ACCEPTANCE_TESTS.md#phase-7b2a2-sage-conversation-and-appearance)
covers the ordinary account first, then the administrator and simultaneous
sessions.

### Experimental ordinary dialogue

The local `gear-sage-dialogue` profile sets
`Wayfarer.GearSage.Dialogue.Experimental = 1`. Log in using the existing
local account and visit the Sage at the same location beside the Keeper.
No client or installation changes are required for this test.

```bash
tools/playtest/realm profile gear-sage-dialogue
tools/playtest/realm restart
```

To return to the earlier in-window option rows, use
`tools/playtest/realm profile gear-sage` and restart. Both profiles preserve
the catalog, native prices, Native XP and the approved Haramad appearance.
Follow the [stock-client acceptance sequence](ACCEPTANCE_TESTS.md#phase-7b2a3-native-dialogue).

## Accepted Gear Sage checkpoint and attribute playtest

The private checkpoint is
`~/.local/share/wayfarer-development/checkpoints/phase7b2a5-gear-sage-accepted.sql.gz`.
Its checksum and a manifest with repository revision, working-tree state,
pinned core, worldserver digest, selected settings and migration preflight
results are alongside it. The checkpoint remains outside Git.

The active `gear-sage-dialogue` profile already combines the accepted
dialogue with experimental shields, expanded armor, the five GM-only
attribute prototypes, native prices and Native XP. Use
[the test guide](ATTRIBUTE_GAMEPLAY_ACCEPTANCE.md) from the existing local
accounts. On this realm the Sage is currently at map 530 near
`10337 -6413.65 38.5318`. A GM may use
`.go xyz 10337 -6413.65 38.5318 530`. The default installer coordinates
documented above apply to new installs.
