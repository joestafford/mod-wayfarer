# Migration and scoped export

## Verified reference baseline

The November 30, 2026 export contains five templates, five model assignments, five spawns, zero template or spawn addons, 311 vendor rows, 33 custom item templates, 278 native item templates, schema definitions and a manifest. The scoped inventory records reconcile with the manifest. Both caster off-hands are deployed. The export uses `creature.id`. The [curated baseline](../data/baseline/2026-11-30.json) contains only managed records with explicit columns. It excludes raw SQL, schema dumps and shared native templates.

For Restwow production, follow the [in-place adoption runbook](PRODUCTION_ADOPTION.md).

## Staging migration

Use an offline, disposable MySQL 8.4 staging world database on the updated core schema. Use a dedicated client option file outside the repository. Install `mysql-connector-python` into the local Python environment. The migration account needs reads and locking reads on the checked tables, temporary table creation, and insert access to the managed content and ownership ledger when applying. Review target triggers and dependencies before applying. The native item and creature model dependency checks verify existence. Compare shared native item definitions, event or condition rules, and DBC assets on staging when validating behavior.

```bash
# Check one mode against the staging schema. Omit --apply for verification.
python3 tools/migrate_baseline.py fresh staging_world --option-file /path/to/staging-client.cnf
python3 tools/migrate_baseline.py adopt staging_world --option-file /path/to/staging-client.cnf \
  --effective-config /path/to/staging-wayfarer-effective.conf

# Prepare the ledger once before applying the appropriate mode.
mysql --defaults-file=/path/to/staging-client.cnf staging_world < tools/create_baseline_ledger.sql
python3 tools/migrate_baseline.py fresh staging_world --option-file /path/to/staging-client.cnf --apply
```

For an existing deployment, apply with `adopt` instead of `fresh`. Fresh requires an empty managed scope, including the reserved item range and spawn GUIDs. Adoption requires an exact match and only records ownership. Either mode verifies a previously recorded baseline and exits without writes on replay. If the tool reports divergent or missing rows, review them against the export before changing the staging data. Content and ledger inserts share an InnoDB transaction. The ledger setup is separate so DDL cannot implicitly commit content. The migration runs outside AzerothCore's automatic SQL updater.

## Repeating MySQL validation

Run the test with a running local Docker daemon, Python 3 and `mysql-connector-python`. The scoped November 30 export stays in the ignored `reference/` directory.

```bash
python3 -m venv .venv
. .venv/bin/activate
python3 -m pip install mysql-connector-python
python3 tools/test_mysql_staging.py ../azerothcore-wotlk reference/wayfarer-export
```

The runner boots a disposable MySQL 8.4 container bound to a random loopback port. It loads the actual affected core world tables from the pinned Git commit and runs the core spawn schema update. It checks fresh install, replay, exact row counts, collision detection, missing native dependencies, incompatible schema, ownership and unchanged rows outside the managed scope. An InnoDB constraint makes a late vendor write fail to test rollback. For adoption, the runner reconstructs the deployment from the managed INSERT statements in the reference export inside the disposable container and compares it with the installed baseline. Docker stops and removes the container after the suite.

Local Docker validation passed on MySQL 8.4.13. It verified five merchant templates, five model assignments, five spawns, 311 offers including 71 Keeper offers, 33 custom templates, 278 native dependencies, and zero deployed shields. It also verified exact adoption and rollback after a late insert rejection. The expanded MySQL suite also exercised the production adoption CLI in dry-run, apply and replay modes and preserved two existing custom heirloom instances, with the original owner and equipment and bag slots. The SQLite fixtures and standalone adoption preflight checks pass. See [compatibility](COMPATIBILITY.md) for build and runtime status.

## Refreshing the reference export

Have the administrator use a SELECT-only account against a frozen staging copy or read-only snapshot of the world database. The commands below run separate sessions, so the source needs to stay at the same revision during the export. Use an existing protected client option file outside the repository. Share only reviewed, scoped records and sanitized metadata privately. Exclude authentication, character and account databases.

First inspect the server version and relevant `SHOW CREATE TABLE` output for table engines, columns and keys. The following Bash block assumes the public schema with `creature.id` and `creature_multispawn`. For an older fork, match all present spawn entry columns (such as `id1`, `id2`, `id3`) and follow display overrides and template model columns as defined in that revision. A schema mismatch requires adapting the queries before sending the export. [Spawn schema](https://www.azerothcore.org/wiki/creature) · [Multi-spawn schema](https://www.azerothcore.org/wiki/creature_multispawn) · [Model assignments](https://www.azerothcore.org/wiki/creature_template_model) · [Model metadata](https://www.azerothcore.org/wiki/creature_model_info)

Set `WAYFARER_WORLD_DB` to the snapshot schema and `WAYFARER_CLIENT_OPTIONS` to the existing option-file path. This example uses Oracle MySQL's `mysqldump`. Review the flags for the selected client version. The files contain evidence for migration review.

```bash
set -eu
umask 077
: "${WAYFARER_WORLD_DB:?set the snapshot world schema}"
: "${WAYFARER_CLIENT_OPTIONS:?set the protected client option-file path}"
export_dir=$(mktemp -d "${TMPDIR:-/tmp}/wayfarer-export.XXXXXXXX")
printf 'Export directory: %s\n' "$export_dir"
merchant_ids='900001,900002,900003,900004,900005'
spawn_ids="SELECT guid FROM creature WHERE id IN ($merchant_ids)
           OR guid IN (SELECT spawnId FROM creature_multispawn WHERE entry IN ($merchant_ids))"
display_ids="SELECT CreatureDisplayID FROM creature_template_model WHERE CreatureID IN ($merchant_ids)"

dump_rows() {
    local table=$1 predicate=$2
    mysqldump --defaults-file="$WAYFARER_CLIENT_OPTIONS" --skip-opt \
        --single-transaction --no-tablespaces --set-gtid-purged=OFF \
        --no-create-info --skip-triggers --complete-insert --hex-blob \
        --default-character-set=utf8mb4 --skip-lock-tables \
        --where="$predicate" "$WAYFARER_WORLD_DB" "$table" > "$export_dir/$table.sql"
}

dump_rows creature_template "entry IN ($merchant_ids)"
dump_rows npc_vendor "entry IN ($merchant_ids)"
dump_rows creature "id IN ($merchant_ids)
                    OR guid IN (SELECT spawnId FROM creature_multispawn WHERE entry IN ($merchant_ids))"
dump_rows creature_multispawn "spawnId IN ($spawn_ids)"
dump_rows creature_template_model "CreatureID IN ($merchant_ids)"
dump_rows creature_model_info "DisplayID IN ($display_ids)
    OR DisplayID IN (SELECT m.DisplayID_Other_Gender FROM creature_model_info AS m
                     WHERE m.DisplayID IN ($display_ids) AND m.DisplayID_Other_Gender <> 0)"
dump_rows creature_template_addon "entry IN ($merchant_ids)"
dump_rows creature_addon "guid IN ($spawn_ids)"
dump_rows creature_equip_template "CreatureID IN ($merchant_ids)"
dump_rows item_template "entry BETWEEN 910000 AND 910999
    OR entry IN (SELECT item FROM npc_vendor WHERE entry IN ($merchant_ids) AND item > 0)"
printf 'Primary export complete: %s\n' "$export_dir"
```

Reconcile every vendor row against the [reference counts](MERCHANT_CATALOG.md) using `SELECT entry, COUNT(*) FROM npc_vendor WHERE entry IN (900001,900002,900003,900004,900005) GROUP BY entry ORDER BY entry`. Check each merchant template, its expected spawns, all model references and the presence of every deployed custom item. Verify that both deployed off-hands, IDs 910750–910751, remain present in the templates and vendor rows. Flag missing templates, negative vendor item references and reserved IDs with unexpected provenance for review. Check the target loader for reference-list semantics. If supported and used, export only the referenced lists and their item templates recursively. Keep all exact vendor keys and values, including native extended-cost IDs. Follow only linked dependencies such as conditions, events, spawn groups, locales, alternate model metadata, equipment items, waypoint paths and extended-cost definitions if present in SQL. Record native DBC references as IDs. Use explicit keys derived from the scoped rows for each additional export.

The export is complete after review of counts, dependencies and row contents, and after all commands exit successfully. Discard incomplete export directories. Record the pinned core revision, schema/version, row counts and file checksums in a sanitized manifest. Review free-text fields for private information. Shared native records are evidence for dependency verification and should only be read during migration.

## Future baseline updates

1. Verify target schema, transactional engines, required native records, and the entire reserved range. Preflight all managed keys including spawn GUIDs, related record keys and any existing vendor rows for the five entries. A matching ID by itself does not prove ownership.
2. On fresh install, insert the reviewed canonical rows only into vacant keys. On adoption, compare the existing deployment to the canonical baseline and record ownership of matching managed rows. Abort on unexpected rows or differences until reviewed and mapped explicitly. Preserve adopted IDs, prices and behavior.
3. Apply managed content and ownership changes in one DML transaction where supported, with preconditions enforced again inside the transaction. Stage schema DDL separately, accounting for implicit commits. Use exact keys and verified prior row values for updates. Stop and roll back on conflicts or incomplete dependency checks.
4. Replay both paths on staging and verify the second run has no effective changes. Confirm a forced mid-run error leaves no partial content. Recovery uses the staging backup and reviewed owned keys, with existing items retained.
