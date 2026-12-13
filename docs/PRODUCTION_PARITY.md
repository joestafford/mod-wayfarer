# Remaining Restwow parity inputs

The isolated database rehearsal passed previously. The recorded core is present locally and predates the Wayfarer development pin. Nine recorded modules were locally available and built at their recorded revisions. The following public repositories are recorded for the modules missing at the original rehearsal. Phase 6 retrieved and inspected the exact Individual XP and Individual Progression revisions using temporary public-source checkouts. Phase 6B also retrieved Guildhouse and built all twelve exact module revisions into the [local playtest stack](LOCAL_PLAYTEST.md). Effective production service configuration remains outstanding.

| Module | Recorded repository | Branch | Commit | Expected checkout under the staging core |
|---|---|---|---|---|
| Guildhouse | [azerothcore/mod-guildhouse](https://github.com/azerothcore/mod-guildhouse.git) | `master` | `0b3cc14e947a859f8a7751a10676107d6316275b` | `modules/mod-guildhouse/` |
| Individual progression | [ZhengPeiRu21/mod-individual-progression](https://github.com/ZhengPeiRu21/mod-individual-progression.git) | `master` | `e1795553d381e561ab5f37585566c22e23cdff73` | `modules/mod-individual-progression/` |
| Individual XP | [azerothcore/mod-individual-xp](https://github.com/azerothcore/mod-individual-xp.git) | `master` | `1e7640aac09a62a5ca521456aff71e45fa915155` | `modules/mod-individual-xp/` |

Use the exact recorded commits in a separate staging tree. Verify each with `git -C <module-checkout> rev-parse HEAD` before building. These public references were read from the local metadata. The XP and progression source review is recorded in the [XP audit](EXPERIENCE.md). The local realm uses the newer development core pin and local settings. Gameplay parity remains open.

## Administrator export

The backup does not include effective service configuration. On the administrator side, locate the active worldserver config path from the service's launch arguments. Identify its installed `worldserver.conf.dist` and `worldserver.conf`, and the installed defaults and overlays under the active `modules/` config directory for playerbots, AutoBalance, guildhouse, individual progression, individual XP and Wayfarer if present. Use the actual registered module filenames from that installation. File locations and names can vary by install prefix and module build.

Run the allowlisted exporter locally on the administrator side. Replace `conf_root` and `world_pid` with the active path and PID. Pass files in load order, defaults before their corresponding overrides. Review the output before supplying it privately.

```bash
umask 077
conf_root=/absolute/path/to/active/configs
world_pid=12345  # PID of the active worldserver service
exporter=/absolute/path/to/export_compat_config.py
shopt -s nullglob
python3 "$exporter" --process-id "$world_pid" \
  "$conf_root/worldserver.conf.dist" "$conf_root/worldserver.conf" \
  "$conf_root"/modules/*.conf.dist "$conf_root"/modules/*.conf \
  > "$HOME/wayfarer-compatibility-settings.ini"
```

The exporter reads the process environment locally on Linux and emits only recognized numeric settings and fixed mode tokens. It omits database strings, paths, URLs, credentials and all raw environment output. Supply names and branch/commit metadata for modules with effective progression, XP or equipment behavior unavailable in the export. Review omitted settings locally and separately describe relevant behavior without sharing connection strings, account information, service secrets or private endpoints. The export is evidence for comparison, not an installable config. No production connection was used for this assessment.
