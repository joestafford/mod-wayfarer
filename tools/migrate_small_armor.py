"""Install or retire the local GM-only small armor prototypes."""
import argparse
from pathlib import Path
import re

from migrate_baseline import MigrationError, compare_rows, lock_rows

DEFINITIONS = Path(__file__).resolve().parents[1] / 'src/scaling/SmallArmorDefinitions.inc'


def definitions():
    rows = []
    for line in DEFINITIONS.read_text().splitlines():
        if line.startswith('//'):
            continue
        match = re.fullmatch(r'WAYFARER_SMALL_ARMOR\((\d+), (\d+), (\d+), (\d+), (\d+), (\d+), (\d+), "([^"]+)"\)', line)
        if not match:
            raise MigrationError('Unexpected small armor declaration')
        rows.append((*map(int, match.groups()[:-1]), match[8]))
    if [row[0] for row in rows] != list(range(910800, 910828)):
        raise MigrationError('Unexpected prototype IDs')
    return rows


def attribute_definitions():
    path = DEFINITIONS.with_name("AttributePrototypes.inc")
    pattern = r'WAYFARER_ATTRIBUTE_ITEM\((\d+), (\d+), (\d+), (\d+), (\d+), (0), (0), "([^"]+)", [A-Za-z]+\)'
    rows = []
    for line in path.read_text().splitlines():
        if line.startswith("//"):
            continue
        match = re.fullmatch(pattern, line)
        if not match:
            raise MigrationError("Unexpected attribute prototype declaration")
        rows.append((*map(int, match.groups()[:7]), match[8]))
    if [row[0] for row in rows] != list(range(910830, 910835)):
        raise MigrationError("Unexpected attribute prototype IDs")
    return rows


def migrate(connection, cursor, apply=False, retire=False, expansion=False, attributes=False):
    if attributes and expansion:
        raise MigrationError("Select a single catalog")
    if attributes:
        table = "wayfarer_attribute_prototypes"
        records = attribute_definitions()
    else:
        table = "wayfarer_small_armor_expansion" if expansion else "wayfarer_small_armor"
        records = definitions()[4:] if expansion else definitions()[:4]
    first, last = records[0][0], records[-1][0]
    scope = f'BETWEEN {first} AND {last}'
    connection.start_transaction(isolation_level='REPEATABLE READ')
    try:
        cursor.execute("SELECT TABLE_NAME,ENGINE FROM information_schema.TABLES WHERE TABLE_SCHEMA=DATABASE() "
                       "AND TABLE_NAME IN ('item_template','npc_vendor',%s)", (table,))
        engines = dict(cursor.fetchall())
        if any(engines.get(table) != 'InnoDB' for table in ('item_template', 'npc_vendor')):
            raise MigrationError('Expected InnoDB world tables')
        ledger_engine = engines.get(table)
        if (ledger_engine or apply) and ledger_engine != 'InnoDB':
            raise MigrationError('Initialize the small armor ledger before applying')
        if apply:
            cursor.execute("SELECT COUNT(*) FROM information_schema.TRIGGERS WHERE TRIGGER_SCHEMA=DATABASE() "
                           "AND EVENT_OBJECT_TABLE IN ('item_template',%s)", (table,))
            if cursor.fetchone()[0]:
                raise MigrationError('Review triggers before applying')
        if lock_rows(cursor, 'npc_vendor', 'entry,item', f"item {scope}"):
            raise MigrationError('Colliding persistent prototype offers')
        actual = lock_rows(cursor, 'item_template', '*', f"entry {scope} ORDER BY entry")
        columns = [col[0] for col in cursor.description]
        ledger = lock_rows(cursor, table, 'id,active', '1') if ledger_engine else []
        if ledger not in ([], [(1, 0)], [(1, 1)]):
            raise MigrationError('Unexpected prototype ledger rows')
        cursor.execute('CREATE TEMPORARY TABLE expected_small_armor LIKE item_template')
        for item, source, display, material, slot, dist, mask, name in records:
            asset = lock_rows(cursor, 'item_template', '`class`,subclass,InventoryType,displayid', 'entry=%s', (source,))
            if asset != [(4, material, slot, display)]:
                raise MigrationError(f'Source item {source} drift')
            cursor.execute("INSERT INTO expected_small_armor "
                           "(entry,`class`,subclass,name,displayid,Quality,Flags,InventoryType,ItemLevel,RequiredLevel,"
                           "ScalingStatDistribution,ScalingStatValue,armor,stackable,bonding) "
                           "VALUES (%s,4,%s,%s,%s,7,134221824,%s,1,1,%s,%s,1,1,1)",
                           (item, material, name, display, slot, dist, mask))
        cursor.execute('SELECT * FROM expected_small_armor ORDER BY entry')
        matches = compare_rows('small armor templates', ('entry',), columns, cursor.fetchall(), actual)
        if matches != bool(ledger):
            raise MigrationError('Prototype template ownership collision')
        if retire and not ledger:
            raise MigrationError('No prototype installation to retire')
        desired = int(not retire)
        if ledger == [(1, desired)]:
            return 'Small armor already in requested state'
        if not apply:
            return 'Small armor dry run passed'
        if not ledger:
            cursor.execute('INSERT INTO item_template SELECT * FROM expected_small_armor')
            cursor.execute(f'INSERT INTO {table} VALUES (1,1)')
        else:
            cursor.execute(f'UPDATE {table} SET active=%s WHERE id=1', (desired,))
        connection.commit()
        return 'Small armor state committed; restart worldserver'
    finally:
        if connection.in_transaction:
            connection.rollback()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('database')
    parser.add_argument('--option-file', required=True)
    parser.add_argument('--apply', action='store_true')
    parser.add_argument('--retire', action='store_true')
    catalog = parser.add_mutually_exclusive_group()
    catalog.add_argument("--expansion", action="store_true")
    catalog.add_argument("--attributes", action="store_true")
    args = parser.parse_args()
    import mysql.connector
    try:
        with mysql.connector.connect(option_files=args.option_file, option_groups=['client'],
                                     database=args.database, autocommit=True) as connection:
            with connection.cursor() as cursor:
                cursor.execute("SET SESSION sql_mode=CONCAT_WS(',',NULLIF(@@sql_mode,''),'STRICT_ALL_TABLES')")
                print(migrate(connection, cursor, args.apply, args.retire, args.expansion, args.attributes))
    except (MigrationError, mysql.connector.Error) as error:
        parser.exit(1, f'{error}\n')


if __name__ == '__main__':
    main()
