#!/usr/bin/env python3
"""Check, install, or adopt the verified Wayfarer world baseline."""
import argparse
import configparser
import hashlib
import json
from pathlib import Path
import re
import sys


BASELINE = Path(__file__).resolve().parents[1] / "data/baseline/2026-11-30.json"
NATIVE_TERMS = BASELINE.with_name("native-price-terms-2026-11-30.json")
DEFAULT_CONFIG = BASELINE.parents[2] / "conf/mod_wayfarer.conf.dist"
LEDGER = "wayfarer_baseline"
MERCHANTS = "900001,900002,900003,900004,900005"
SPAWNS = "5300684,5300687,5300688,5300689,5300690"
SCOPES = {
    "creature_template": (("entry",), f"`entry` IN ({MERCHANTS})"),
    "creature_template_model": (("CreatureID", "Idx"), f"`CreatureID` IN ({MERCHANTS})"),
    "creature": (("guid",), f"`guid` IN ({SPAWNS}) OR `id` IN ({MERCHANTS})"),
    "item_template": (("entry",), "`entry` BETWEEN 910000 AND 910999"),
    "npc_vendor": (("entry", "item", "ExtendedCost"), f"`entry` IN ({MERCHANTS})"),
}
EMPTY_SCOPES = {
    "creature_template_addon": f"`entry` IN ({MERCHANTS})",
    "creature_addon": f"`guid` IN ({SPAWNS})",
    "creature_multispawn": f"`spawnId` IN ({SPAWNS}) OR `entry` IN ({MERCHANTS})",
    "creature_equip_template": f"`CreatureID` IN ({MERCHANTS})",
    "npc_vendor": f"`entry` NOT IN ({MERCHANTS}) AND `item` BETWEEN 910000 AND 910999",
}


class MigrationError(Exception):
    pass


def identifier(value):
    if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", value):
        raise MigrationError("Invalid baseline SQL identifier")
    return f"`{value}`"


def lock_rows(cursor, table, projection, predicate, args=()):
    cursor.execute(
        f"SELECT {projection} FROM {identifier(table)} WHERE {predicate} FOR UPDATE", args
    )
    return cursor.fetchall()


def prepare(cursor, baseline):
    checked_tables = (*SCOPES, *EMPTY_SCOPES, "creature_model_info")
    for table in dict.fromkeys(checked_tables):
        cursor.execute(
            "SELECT ENGINE FROM information_schema.TABLES "
            "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = %s", (table,)
        )
        if cursor.fetchall() != [("InnoDB",)]:
            raise MigrationError(f"Expected an InnoDB table for {table}")
    for table, data in baseline.items():
        cursor.execute(f"SHOW COLUMNS FROM {identifier(table)}")
        if {column[0] for column in cursor.fetchall()} != set(data["columns"]):
            raise MigrationError(f"Column mismatch for {table}")
        cursor.execute(f"SHOW INDEX FROM {identifier(table)} WHERE Key_name = 'PRIMARY'")
        actual_key = tuple(row[4] for row in sorted(cursor.fetchall(), key=lambda row: row[3]))
        if actual_key != SCOPES[table][0]:
            raise MigrationError(f"Primary key mismatch for {table}")

        # Normalize values with the target column types before comparing. Staging
        # tables are session-local and never populated from raw dump statements.
        stage = identifier(f"baseline_{table}")
        cursor.execute(f"CREATE TEMPORARY TABLE {stage} LIKE {identifier(table)}")
        columns = ", ".join(map(identifier, data["columns"]))
        placeholders = ", ".join(["%s"] * len(data["columns"]))
        cursor.executemany(
            f"INSERT INTO {stage} ({columns}) VALUES ({placeholders})", data["rows"]
        )


def check_dependencies(cursor):
    vendor = "baseline_npc_vendor"
    cursor.execute(
        f"SELECT DISTINCT v.item FROM {vendor} AS v "
        "LEFT JOIN baseline_item_template AS c ON c.entry = v.item "
        "WHERE c.entry IS NULL ORDER BY v.item"
    )
    native_ids = [row[0] for row in cursor.fetchall()]
    placeholders = ", ".join(["%s"] * len(native_ids))
    native = lock_rows(cursor, "item_template", "`entry`", f"`entry` IN ({placeholders})", native_ids)
    missing = set(native_ids) - {row[0] for row in native}
    if missing:
        raise MigrationError(f"Missing native vendor item templates: {sorted(missing)}")

    cursor.execute("SELECT CreatureDisplayID FROM baseline_creature_template_model")
    display_ids = [row[0] for row in cursor.fetchall()]
    placeholders = ", ".join(["%s"] * len(display_ids))
    models = lock_rows(
        cursor, "creature_model_info", "`DisplayID`", f"`DisplayID` IN ({placeholders})", display_ids
    )
    missing = set(display_ids) - {row[0] for row in models}
    if missing:
        raise MigrationError(f"Missing native creature model metadata: {sorted(missing)}")


def config_snapshot(path):
    parser = configparser.ConfigParser(interpolation=None, inline_comment_prefixes=("#",))
    parser.optionxform = str
    with path.open(encoding="utf-8") as source:
        parser.read_file(source)
    return {key: value.strip().strip('"') for key, value in parser.items("worldserver")
            if key.startswith("Wayfarer.")}


def check_adoption_config(effective, approved):
    actual = config_snapshot(DEFAULT_CONFIG) | config_snapshot(effective)
    expected = config_snapshot(DEFAULT_CONFIG) | config_snapshot(approved)
    drift = sorted(key for key in actual.keys() | expected.keys() if actual.get(key) != expected.get(key))
    if drift:
        raise MigrationError(f"Unreviewed Wayfarer configuration drift: {', '.join(drift)}")


def read_reviewed_terms(path):
    baseline = json.loads(NATIVE_TERMS.read_text(encoding="utf-8"))
    rows = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(rows, list) or any(
            not isinstance(row, list) or len(row) != 5 or any(type(value) is not int for value in row)
            for row in rows):
        raise MigrationError("Reviewed price terms must contain integer rows with five fields")
    if len(rows) != len(baseline) or {row[0] for row in rows} != {row[0] for row in baseline}:
        raise MigrationError("Reviewed price terms must cover all 278 native dependency IDs exactly once")
    return rows


def check_native_terms(cursor, reviewed_terms):
    item_ids = [row[0] for row in reviewed_terms]
    placeholders = ", ".join(["%s"] * len(item_ids))
    actual = lock_rows(cursor, "item_template", "entry, BuyCount, BuyPrice, SellPrice, FlagsExtra",
                       f"entry IN ({placeholders})", item_ids)
    expected_by_id = {row[0]: tuple(row) for row in reviewed_terms}
    actual_by_id = {row[0]: row for row in actual}
    changed = sorted(item_id for item_id in expected_by_id
                     if expected_by_id[item_id] != actual_by_id.get(item_id))
    if changed:
        raise MigrationError(f"Reviewed native price terms differ for item IDs: {changed}")


def compare_rows(table, keys, columns, expected_rows, actual_rows):
    indices = [columns.index(key) for key in keys]

    def indexed(rows):
        return {tuple(row[index] for index in indices): row for row in rows}

    expected, actual = indexed(expected_rows), indexed(actual_rows)
    if not actual:
        return False
    extra = actual.keys() - expected.keys()
    missing = expected.keys() - actual.keys()
    changed = {key for key in actual.keys() & expected.keys() if actual[key] != expected[key]}
    if extra or missing or changed:
        raise MigrationError(
            f"{table} differs from the baseline (extra: {sorted(extra)}, "
            f"missing: {sorted(missing)}, changed: {sorted(changed)})"
        )
    return True


def migrate(connection, cursor, baseline, digest, mode, apply, reviewed_terms=None):
    # Use locking reads and repeatable-read gap locks for scope checks. DDL for
    # the ownership ledger is a separate, explicit prerequisite.
    connection.start_transaction(isolation_level="REPEATABLE READ")
    try:
        cursor.execute(
            "SELECT ENGINE FROM information_schema.TABLES "
            "WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = %s", (LEDGER,)
        )
        engine = cursor.fetchall()
        if (apply or engine) and engine != [("InnoDB",)]:
            raise MigrationError(f"Initialize the InnoDB {LEDGER} ledger before applying")
        if apply:
            write_tables = (LEDGER, *SCOPES) if mode == "fresh" else (LEDGER,)
            placeholders = ", ".join(["%s"] * len(write_tables))
            cursor.execute(
                "SELECT EVENT_OBJECT_TABLE FROM information_schema.TRIGGERS "
                f"WHERE TRIGGER_SCHEMA = DATABASE() AND EVENT_OBJECT_TABLE IN ({placeholders})",
                write_tables,
            )
            triggers = cursor.fetchall()
            if triggers:
                raise MigrationError(f"Review target triggers before applying: {triggers}")
        recorded = lock_rows(cursor, LEDGER, "digest", "id = 1") if engine else []
        if recorded and recorded != [(digest,)]:
            raise MigrationError("The ownership ledger records a different baseline")

        check_dependencies(cursor)
        if reviewed_terms is not None:
            check_native_terms(cursor, reviewed_terms)
        for table, predicate in EMPTY_SCOPES.items():
            if lock_rows(cursor, table, "1", predicate):
                raise MigrationError(f"Unexpected scoped records in {table}")

        populated = []
        for table, (keys, predicate) in SCOPES.items():
            columns = baseline[table]["columns"]
            projection = ", ".join(map(identifier, columns))
            cursor.execute(f"SELECT {projection} FROM {identifier(f'baseline_{table}')}")
            expected = cursor.fetchall()
            actual = lock_rows(cursor, table, projection, predicate)
            populated.append(compare_rows(table, keys, columns, expected, actual))

        if recorded:
            if not all(populated):
                raise MigrationError("The recorded baseline is incomplete")
            return "Baseline already recorded and verified"
        if mode == "adopt" and not all(populated):
            raise MigrationError("Adoption requires every baseline row to exist")
        if mode == "fresh" and any(populated):
            raise MigrationError("Fresh install requires a vacant scope. Review adoption instead.")
        if not apply:
            return f"{mode.capitalize()} check passed"

        if mode == "fresh":
            for table in SCOPES:
                columns = ", ".join(map(identifier, baseline[table]["columns"]))
                cursor.execute(
                    f"INSERT INTO {identifier(table)} ({columns}) "
                    f"SELECT {columns} FROM {identifier(f'baseline_{table}')}"
                )
        cursor.execute(f"INSERT INTO {LEDGER} (id, digest) VALUES (1, %s)", (digest,))
        connection.commit()
        return f"{mode.capitalize()} migration committed"
    finally:
        if connection.in_transaction:
            connection.rollback()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=("fresh", "adopt"))
    parser.add_argument("database", help="name of the explicitly selected world schema")
    parser.add_argument("--option-file", required=True, help="protected client option file")
    parser.add_argument("--apply", action="store_true", help="commit after successful checks")
    parser.add_argument("--effective-config", type=Path,
                        help="adoption preflight: sanitized snapshot of effective Wayfarer settings")
    parser.add_argument("--approved-config", type=Path, default=DEFAULT_CONFIG,
                        help="reviewed Wayfarer snapshot (default: distributed baseline)")
    parser.add_argument("--review-native-terms", action="store_true",
                        help="compare shared native price terms to the verified reference export")
    parser.add_argument("--approved-native-terms", type=Path, default=NATIVE_TERMS,
                        help="administrator-reviewed native terms to preserve in place")
    args = parser.parse_args()
    if args.approved_native_terms != NATIVE_TERMS and not args.review_native_terms:
        parser.error("--approved-native-terms requires --review-native-terms")
    if args.mode != "adopt" and (args.effective_config or args.review_native_terms or args.approved_config != DEFAULT_CONFIG):
        parser.error("Adoption review options apply only to adopt mode")
    if args.mode == "adopt" and not args.effective_config:
        parser.error("adopt requires --effective-config for configuration drift checks")

    try:
        import mysql.connector
    except ImportError:
        parser.exit(1, "Install mysql-connector-python in your local Python environment.\n")

    try:
        if args.effective_config:
            check_adoption_config(args.effective_config, args.approved_config)
        reviewed_terms = read_reviewed_terms(args.approved_native_terms) if args.review_native_terms else None
        payload = BASELINE.read_bytes()
        baseline = json.loads(payload)
        if set(baseline) != set(SCOPES):
            raise MigrationError("The baseline contains unexpected tables")
        digest = hashlib.sha256(payload).hexdigest()
        with mysql.connector.connect(
            option_files=args.option_file, option_groups=["client"], database=args.database,
            charset="utf8mb4", autocommit=True,
        ) as connection:
            # Fail on coercion or truncation while normalizing baseline rows.
            with connection.cursor() as cursor:
                cursor.execute("SELECT DATABASE()")
                if cursor.fetchall() != [(args.database,)]:
                    raise MigrationError("Connected schema differs from the requested staging schema")
                cursor.execute(
                    "SET SESSION sql_mode = CONCAT_WS(',', NULLIF(@@sql_mode, ''), 'STRICT_ALL_TABLES')"
                )
                prepare(cursor, baseline)
                print(migrate(connection, cursor, baseline, digest, args.mode, args.apply, reviewed_terms))
    except (MigrationError, mysql.connector.Error, configparser.Error, OSError, ValueError) as error:
        print(f"Migration stopped: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
