#!/usr/bin/env python3
"""Check, install, or retire experimental shield offers on an isolated world."""
import argparse
from pathlib import Path
import re

from migrate_baseline import MigrationError, compare_rows, lock_rows


DEFINITIONS = Path(__file__).resolve().parents[1] / "src/heirlooms/ShieldDefinitions.inc"
TABLE = "wayfarer_shield_offer"
TEMPLATE_FIELDS = ("entry", "class", "subclass", "name", "displayid", "Quality", "Flags", "ItemLevel",
                   "RequiredLevel", "InventoryType", "ScalingStatDistribution", "ScalingStatValue",
                   "armor", "block", "bonding", "Material", "sheath")
TEMPLATE_PROJECTION = ", ".join(f"`{column}`" for column in TEMPLATE_FIELDS)


def definitions():
    pattern = r'WAYFARER_SHIELD\((\d+), (\d+), (\d+), (\d+), "([^"]+)"\)'
    rows = []
    for line in DEFINITIONS.read_text().splitlines():
        if line.startswith("//"):
            continue
        match = re.fullmatch(pattern, line)
        if not match:
            raise MigrationError("Unexpected shield definition format")
        item, source, display, distribution = map(int, match.groups()[:4])
        rows.append((item, source, display, distribution, match[5]))
    if [row[0] for row in rows] != list(range(910700, 910704)):
        raise MigrationError("Unexpected experimental shield IDs")
    return rows


def migrate_shields(connection, cursor, apply=False, retire=False):
    records = definitions()
    connection.start_transaction(isolation_level="REPEATABLE READ")
    try:
        for table in ("item_template", "npc_vendor", "creature_template"):
            cursor.execute("SELECT ENGINE FROM information_schema.TABLES "
                           "WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME=%s", (table,))
            if cursor.fetchall() != [("InnoDB",)]:
                raise MigrationError(f"Expected compatible InnoDB {table}")
        cursor.execute("SELECT ENGINE FROM information_schema.TABLES "
                       "WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME=%s", (TABLE,))
        engine = cursor.fetchall()
        if (engine or apply) and engine != [("InnoDB",)]:
            raise MigrationError("Initialize the experimental shield ledger before applying")
        if apply:
            cursor.execute("SELECT EVENT_OBJECT_TABLE FROM information_schema.TRIGGERS "
                           "WHERE TRIGGER_SCHEMA=DATABASE() AND EVENT_OBJECT_TABLE IN (%s,%s)",
                           ("item_template", TABLE))
            if cursor.fetchall():
                raise MigrationError("Review target triggers before applying")

        if not lock_rows(cursor, "creature_template", "entry", "entry=900001 AND npcflag & 128"):
            raise MigrationError("Install or adopt the Keeper of Legacies baseline first")
        if lock_rows(cursor, "npc_vendor", "entry, item", "item BETWEEN 910700 AND 910703"):
            raise MigrationError("Conflicting persistent shield vendor offers. No rows were changed.")
        actual = lock_rows(cursor, "item_template", "*", "entry BETWEEN 910700 AND 910703 ORDER BY entry")
        columns = [column[0] for column in cursor.description]
        ledger = lock_rows(cursor, TABLE, "item, slot, active", "1 ORDER BY item") if engine else []

        templates = []
        for item, source, display, distribution, name in records:
            matching = lock_rows(cursor, "item_template",
                                 "`class`, `subclass`, InventoryType, displayid, Material, sheath",
                                 "entry=%s", (source,))
            if len(matching) != 1 or matching[0][:4] != (4, 6, 14, display):
                raise MigrationError(f"Source shield asset {source} does not match the reviewed definition")
            templates.append((item, 4, 6, name, display, 7, 134221824, 1, 1,
                              14, distribution, 262144, 100, 2, 1, *matching[0][4:]))

        # Compare all columns to the values implicitly assigned by the actual schema.
        cursor.execute("CREATE TEMPORARY TABLE expected_shield_template LIKE item_template")
        placeholders = ", ".join(["%s"] * len(TEMPLATE_FIELDS))
        cursor.executemany(f"INSERT INTO expected_shield_template ({TEMPLATE_PROJECTION}) VALUES ({placeholders})",
                           templates)
        cursor.execute("SELECT * FROM expected_shield_template ORDER BY entry")
        expected = cursor.fetchall()
        matches = compare_rows("shield templates", ("entry",), columns, expected, actual)
        expected_slots = [(record[0], slot) for slot, record in enumerate(records, 71)]
        if ledger and ([row[:2] for row in ledger] != expected_slots or
                       len({row[2] for row in ledger}) != 1):
            raise MigrationError("Shield ledger has conflicting or partial ownership records")
        if matches != bool(ledger):
            raise MigrationError("Existing shield IDs or ownership records require explicit review")
        if retire and not ledger:
            raise MigrationError("No experimental shield installation to retire")

        next_state = int(not retire)
        if ledger and ledger[0][2] == next_state:
            return "Experimental shields already in the requested state"
        if not apply:
            return "Experimental shield dry run passed"
        if not ledger:
            cursor.execute("INSERT INTO item_template SELECT * FROM expected_shield_template")
            cursor.executemany(f"INSERT INTO {TABLE} (item,slot,active) VALUES (%s,%s,%s)",
                               [(*row, next_state) for row in expected_slots])
        else:
            cursor.execute(f"UPDATE {TABLE} SET active = %s WHERE item BETWEEN 910700 AND 910703", (next_state,))
        connection.commit()
        return "Experimental shield offer state committed; restart to apply"
    finally:
        if connection.in_transaction:
            connection.rollback()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("database")
    parser.add_argument("--option-file", required=True)
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--retire", action="store_true", help="retire acquisition and retain all templates")
    args = parser.parse_args()
    import mysql.connector

    try:
        with mysql.connector.connect(option_files=args.option_file, option_groups=["client"],
                                     database=args.database, charset="utf8mb4", autocommit=True) as connection:
            with connection.cursor() as cursor:
                cursor.execute("SELECT DATABASE()")
                if cursor.fetchall() != [(args.database,)]:
                    raise MigrationError("Connected schema differs from the requested staging schema")
                cursor.execute("SET SESSION sql_mode=CONCAT_WS(',',NULLIF(@@sql_mode,''),'STRICT_ALL_TABLES')")
                print(migrate_shields(connection, cursor, args.apply, args.retire))
    except (MigrationError, mysql.connector.Error, OSError) as error:
        parser.exit(1, f"Shield migration stopped: {error}\n")


if __name__ == "__main__":
    main()
