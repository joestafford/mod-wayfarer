"""Dry-run-first local Gear Sage installation and ownership-safe spawn retirement."""

import argparse
import json
import math

from migrate_baseline import BASELINE, MigrationError, compare_rows, identifier, lock_rows

ENTRY = 900006
GUID = 5300691
LEGACY_DISPLAY = 17870
DISPLAY = 21020
APPEARANCES = {"legacy": (LEGACY_DISPLAY, 1.0), "haramad": (DISPLAY, 0.75)}
LEDGER = "wayfarer_gear_sage"
DEFAULT_POSITION = (530, 10353.2, -6415.78, 38.5316, 3.57878)
SCOPES = {
    "creature_template": ("entry=%s", (ENTRY,), ("entry",)),
    "creature_template_model": ("CreatureID=%s", (ENTRY,), ("CreatureID", "Idx")),
    "creature": ("guid=%s OR id=%s", (GUID, ENTRY), ("guid",)),
}


def canonical(position, appearance="haramad"):
    baseline = json.loads(BASELINE.read_text())
    template = baseline["creature_template"]["rows"][0].copy()
    columns = baseline["creature_template"]["columns"]
    for key, value in {
        "entry": ENTRY, "name": "Wayfarer's Gear Sage", "subname": "Equipment and Adventuring Advisor",
        "npcflag": 1, "ScriptName": "wayfarer_gear_sage",
    }.items():
        template[columns.index(key)] = value
    display, scale = APPEARANCES[appearance]
    model = [ENTRY, 0, display, scale, 1, 12340]
    spawn = [GUID, ENTRY, position[0], 0, 0, 1, 1, 0, *position[1:],
             300, 0, 0, 5342, 0, 0, 0, 0, 0, "", None, 0, None]
    return {table: (baseline[table]["columns"], row)
            for table, row in zip(SCOPES, (template, model, spawn))}


def migrate(connection, cursor, apply=False, retire=False, position=DEFAULT_POSITION, appearance="haramad"):
    tables = canonical(position, appearance)
    display, scale = APPEARANCES[appearance]
    appearance_changed = False
    guards = {
        "creature_template_addon": ("entry=%s", (ENTRY,)),
        "creature_addon": ("guid=%s", (GUID,)),
        "creature_multispawn": ("spawnId=%s OR entry=%s", (GUID, ENTRY)),
        "creature_equip_template": ("CreatureID=%s", (ENTRY,)),
        "npc_vendor": ("entry=%s", (ENTRY,)),
        "game_event_creature": ("guid=%s", (GUID,)),
        "pool_creature": ("guid=%s", (GUID,)),
        "spawn_group": ("spawnType=0 AND spawnId=%s", (GUID,)),
    }
    connection.start_transaction(isolation_level="SERIALIZABLE")
    try:
        ledger_exists = False
        for table in (*tables, *guards, "creature_model_info", LEDGER):
            cursor.execute("SELECT ENGINE FROM information_schema.TABLES "
                           "WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME=%s", (table,))
            engine = cursor.fetchall()
            if table == LEDGER and not engine and not apply:
                continue
            if engine != [("InnoDB",)]:
                raise MigrationError(f"Expected InnoDB for {table}")
            if table == LEDGER:
                ledger_exists = True
        ledger = lock_rows(cursor, LEDGER, "id,active", "id=1") if ledger_exists else []
        installed = bool(ledger)
        active = installed and bool(ledger[0][1])
        if retire and not installed:
            raise MigrationError("No Gear Sage installation to retire")
        if not lock_rows(cursor, "creature_model_info", "DisplayID", "DisplayID=%s", (display,)):
            raise MigrationError("Gear Sage display is missing")
        for table, (predicate, params) in guards.items():
            if lock_rows(cursor, table, "1", predicate, params):
                raise MigrationError(f"Gear Sage collision in {table}")
        for table, (columns, expected) in tables.items():
            projection = ",".join(map(identifier, columns))
            predicate, params, key = SCOPES[table]
            actual = lock_rows(cursor, table, projection, predicate, params)
            should_exist = active if table == "creature" else installed
            if not should_exist:
                if actual:
                    raise MigrationError(f"Unowned Gear Sage collision in {table}")
                continue
            if table == "creature_template_model":
                allowed = {(ENTRY, 0, model, size, 1, 12340) for model, size in APPEARANCES.values()}
                if len(actual) != 1 or actual[0] not in allowed:
                    raise MigrationError("Owned Gear Sage appearance drift")
                appearance_changed = not retire and actual[0] != tuple(expected)
                continue
            cursor.execute(f"CREATE TEMPORARY TABLE wf_sage_expected LIKE {identifier(table)}")
            cursor.execute(f"INSERT INTO wf_sage_expected ({projection}) VALUES "
                           f"({','.join(['%s'] * len(columns))})", expected)
            cursor.execute(f"SELECT {projection} FROM wf_sage_expected")
            normalized = cursor.fetchall()
            cursor.execute("DROP TEMPORARY TABLE wf_sage_expected")
            if not compare_rows(table, key, columns, normalized, actual):
                raise MigrationError(f"Owned Gear Sage record missing in {table}")
        if installed and active != retire and not appearance_changed:
            return "Gear Sage already in requested state"
        if not apply:
            return "Gear Sage dry run passed"
        if retire:
            cursor.execute("DELETE FROM creature WHERE guid=%s AND id=%s", (GUID, ENTRY))
            cursor.execute(f"UPDATE {LEDGER} SET active=0 WHERE id=1")
        else:
            if appearance_changed:
                cursor.execute("UPDATE creature_template_model SET CreatureDisplayID=%s, DisplayScale=%s "
                               "WHERE CreatureID=%s AND Idx=0", (display, scale, ENTRY))
            for table, (columns, expected) in tables.items():
                if installed and (table != "creature" or active):
                    continue
                projection = ",".join(map(identifier, columns))
                cursor.execute(f"INSERT INTO {identifier(table)} ({projection}) VALUES "
                               f"({','.join(['%s'] * len(columns))})", expected)
            if installed:
                cursor.execute(f"UPDATE {LEDGER} SET active=1 WHERE id=1")
            else:
                cursor.execute(f"INSERT INTO {LEDGER} VALUES (1,1)")
        connection.commit()
        return "Gear Sage state committed; restart worldserver"
    finally:
        if connection.in_transaction:
            connection.rollback()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("database")
    parser.add_argument("--option-file", required=True)
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--retire", action="store_true")
    parser.add_argument("--appearance", choices=APPEARANCES, default="haramad")
    parser.add_argument("--position", type=float, nargs=5, metavar=("MAP", "X", "Y", "Z", "O"),
                        default=DEFAULT_POSITION)
    args = parser.parse_args()
    map_id, *coords = args.position
    if (not all(map(math.isfinite, args.position)) or int(map_id) != map_id or
            not 0 <= map_id <= 65535 or any(abs(value) > 17000 for value in coords[:3]) or
            not 0 <= coords[3] <= math.tau):
        parser.error("invalid map or coordinates")
    import mysql.connector
    try:
        with mysql.connector.connect(option_files=args.option_file, option_groups=["client"],
                                     database=args.database, autocommit=True) as connection:
            with connection.cursor() as cursor:
                print(migrate(connection, cursor, args.apply, args.retire, (int(map_id), *coords), args.appearance))
    except (MigrationError, mysql.connector.Error) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
