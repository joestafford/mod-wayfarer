# Restwow in-place adoption runbook

The November 30, 2026 export is the reviewed reference baseline. Adoption compares the existing deployment and records ownership in `wayfarer_baseline`. It preserves all five merchant IDs, exact spawns and model assignments, vendor selections, custom templates and player-owned items. Keep previously deployed Consortium SQL in place. Use matching core and module binaries with the default Standard policy on the unmodified fork. Standard rejects restrictions unless diagnostics are explicitly requested.

## 1. Back up and rehearse

- Schedule a maintenance window and appoint an administrator to approve changes. Capture the deployed core and module revisions, binaries, enabled modules, effective configuration, world update state, and expected backup and restore times.
- Take a consistent, restorable snapshot of the world and character schemas at the same maintenance point. Include auth, playerbots and any instance-specific schemas needed to restore the deployment. Quiesce writes for a coordinated snapshot and record binlog coordinates or the equivalent recovery point. Preserve the current binaries and configuration separately.
- Encrypt the backup, restrict access and verify integrity. Restore it into isolated staging, keeping production endpoints and credentials out of staging configuration. Exercise the restore before approval. Do not commit backups, character records, credentials or private endpoints.
- In staging, select an existing test character that already possesses a custom heirloom. Record the character, item instance GUID, template entry, owner, bag, slot, stack and any enchantments privately. Record one equipped and one stored copy where available. Capture the test character's starting equipment state in game.

## 2. Run the preflight

Capture the effective `Wayfarer.*` values in a sanitized local INI file under `[worldserver]`, including any environment or service overrides. The distributed config is the default approved policy and preserves all registered offers. Supply a separately approved snapshot with `--approved-config` only when an administrator has reviewed an intentional policy difference. Review any server-wide pricing, XP, vendor event, condition and module settings separately. The tool compares the supplied snapshot and does not read the service's process environment.

Run the following first on the restored staging database and repeat on the explicitly selected production world schema during the maintenance window. Omit `--apply` for preflight. Use a protected MySQL option file outside the repository.

```bash
python3 tools/migrate_baseline.py adopt "$WORLD_SCHEMA" \
  --option-file "$WORLD_CLIENT_OPTIONS" \
  --effective-config "$WAYFARER_EFFECTIVE_CONFIG" \
  --review-native-terms
```

Expect `Adopt check passed` or `Baseline already recorded and verified`. The audit checks schema, reserved IDs, live merchant records and exact managed content. It compares shared native bundle size, buy/sell price and price-relevant flags against the scoped reference export. It reports drifting settings or record identifiers and stops. Record the reviewed command, target, configuration and output. Require an administrator to investigate conflicts. For intentional existing content differences, review and produce a separate baseline revision or migration with exact preconditions. The adoption tool has no overwrite or force option.

If an administrator approves keeping intentionally different shared native prices, supply `--approved-native-terms` with a reviewed snapshot of the deployed terms covering all 278 IDs. Use the same file for dry run and apply. This approval records which price terms to preserve. It does not change them. The snapshot format is an array of integer rows ordered as item entry, buy count, buy price, sell price and extra flags. [Reference snapshot](../data/baseline/native-price-terms-2026-11-30.json)

Treat any proposed reconciliation of shared native prices as a separate, reviewed, reversible migration after merchant-specific pricing is validated end to end. Keep the production item templates and prior SQL changes intact during adoption.

## 3. Apply only after approval

With the server stopped or writes quiesced, have the authorized administrator create the ownership ledger if needed and rerun the same preflight with `--apply`.

```bash
mysql --defaults-file="$WORLD_CLIENT_OPTIONS" "$WORLD_SCHEMA" < tools/create_baseline_ledger.sql
python3 tools/migrate_baseline.py adopt "$WORLD_SCHEMA" \
  --option-file "$WORLD_CLIENT_OPTIONS" \
  --effective-config "$WAYFARER_EFFECTIVE_CONFIG" \
  --review-native-terms --apply
```

The migration locks and verifies the current content again. It inserts only the ownership record. A rejected or failed transaction leaves the managed content intact. Ledger setup is a separate DDL action. Once adoption succeeds, start the reviewed module build and configuration.

## 4. Verify before reopening

- Repeat the dry-run command and expect the recorded baseline to verify. Check the ledger digest against the approved baseline file.
- Verify five merchant templates, five model assignments, five exact spawns, 311 offers (71, 37, 31, 101, 71), 33 custom templates, 278 native dependencies and zero shields. Compare native price terms and spot-check unrelated vendors.
- Verify the same character retains the same heirloom instances, item IDs, owner, equipment and bag slots. Log in to the staged character and check that the equipped item remains usable and the stored item is present. Keep the character details private. The automated MySQL acceptance case verifies the database records; the login check verifies gameplay.
- Run the Wayfarer status and merchant diagnostics and confirm the expected enforcement backend. Check startup logs and fail deployment if managed content or ownership differs.

## 5. Roll back

Stop the new server build. Revert the module binary and configuration to the captured pre-adoption versions and restart the earlier build after verifying the world content and character inventories. Existing Consortium rows remain in place. The ledger can remain as an inert record of the adoption attempt. If an administrator requires removing that metadata, first verify the exact recorded digest and back up the ledger. Remove only that matching record in a transaction and retain the reviewed run evidence.

If something outside this adoption transaction changed world or character data, use the rehearsed, consistent restore or point-in-time recovery plan for those changes. Preserve post-backup player activity where possible through controlled recovery. Avoid restoring only half of a coordinated world/character recovery point.

## Phase 3B rehearsal scope

Phase 3B used only the scoped reference export. That disposable MySQL rehearsal restores the scoped reference content, creates a local character with progression and equipped and bagged heirlooms, exercises in-place CLI adoption, and rolls back only the matching ledger record. It compares existing world and character rows after the checks. Data from the real Restwow character, auth and playerbots schemas, and recovery from a coordinated production snapshot, require the backup rehearsal above.

## Isolated production-snapshot rehearsal

A verified Restwow backup subsequently became available. All nine checksum entries passed. Four disposable MySQL 8.4.13 restores were used: a combined-dump verification copy, an independent four-archive restore, an adoption working copy and a fresh complete restore after rollback. The four schema table counts matched the inventory metadata. MySQL table integrity checks and exact per-table counts and checksums matched across all 487 original tables.

The managed-content and reviewed native-price dry runs both passed against the November 30 baseline. The rehearsal used the proposed Standard configuration, since the backup did not capture effective running settings. There was no automatic content conflict resolution. Applying and replaying adoption added only the ledger record. Removing that exact record left the ledger empty. A repeated dry run passed after rollback. All original world, character, auth and playerbot table counts and checksums matched the pre-adoption working copy after both operations. The private ownership check confirmed existing equipped and stored custom heirlooms were covered. Full character table comparisons also covered progression, bags and guild records. The separate four-archive restore and the complete post-rollback restore matched the combined verification copy exactly.

The database step is rehearsed. A production change still requires an administrator to validate the real effective settings, rehearse the matching module stack and approve the maintenance window. The [compatibility record](COMPATIBILITY.md#restwow-snapshot-rehearsal) tracks runtime parity. Shared native prices, shield templates and experimental pricing were outside this rehearsal.

The recorded core initialized the adopted working copy with the nine locally available recorded modules. An isolated loopback probe received the native authentication challenge without using a player account. Three recorded modules and the real effective service configuration remain prerequisites for a full production-parity sign-off. Post-start console readiness and gameplay were not established for this restored stack. Existing character login and gameplay checks remain separate from the database ownership proof.
