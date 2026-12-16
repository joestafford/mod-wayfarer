"""Generate MySQL batch SQL for exact adoption and additive Gear Sage placement."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import re

from migrate_baseline import BASELINE, NATIVE_TERMS, SCOPES, identifier
from migrate_gear_sage import canonical, DEFAULT_POSITION, ENTRY, GUID

PROFILE = BASELINE.parents[1] / 'locations/family.json'
LEDGERS = ('wayfarer_baseline', 'wayfarer_gear_sage', 'wayfarer_locations')


def placements(cities, baseline):
    merchants, sages, names, guids = [], [], set(), set()
    prototype = baseline['creature']['rows'][0]
    for site in cities:
        city, world = site['city'], site['map']
        if not re.fullmatch('[a-z][a-z0-9_]{0,31}', city) or city in names:
            raise ValueError('Invalid or duplicate location')
        names.add(city)
        if type(world) is not int or not 0 <= world <= 65535:
            raise ValueError('Invalid map')
        if any(type(row[1]) is not int for row in site['merchants']):
            raise ValueError('Invalid merchant entry')
        if sorted(row[1] for row in site['merchants']) != list(range(900001, 900006)):
            raise ValueError('Each location needs all five merchants exactly once')
        sage, *position = site['sage']
        for guid, entry, x, y, z, facing in [*site['merchants'], [sage, ENTRY, *position]]:
            if type(guid) is not int or not 0 < guid < 2**32 or guid in guids:
                raise ValueError('Invalid or duplicate GUID')
            guids.add(guid)
            if not all(math.isfinite(v) and abs(v) < 17000 for v in (x, y, z)) or not 0 <= facing <= math.tau:
                raise ValueError('Invalid position')
            row = prototype.copy()
            row[:3] = [guid, entry, world]
            row[8:12] = [x, y, z, facing]
            (sages if entry == ENTRY else merchants).append(row)
    if not cities:
        raise ValueError('No locations')
    # The historical digest refers to all original rows, including the original
    # five placements. City additions must not change what that digest certifies.
    originals = {row[0]: row for row in baseline['creature']['rows']}
    for row in merchants:
        if row[0] in originals:
            original = originals.pop(row[0])
            original[8:12] = list(map(float, original[8:12]))
            if row != original:
                raise ValueError('Original merchant placement drift')
    if originals:
        raise ValueError('Original merchants missing from location profile')
    return merchants, sages


def literal(value):
    if value is None:
        return 'NULL'
    if isinstance(value, str):
        return "CONVERT(X'" + value.encode().hex() + "' USING utf8mb4)"
    if type(value) not in (int, float) or not math.isfinite(value):
        raise ValueError('Invalid SQL value')
    return str(value)


def generate(cities, apply=False, upgrade=None):
    data = json.loads(BASELINE.read_text())
    merchants, sages = placements(cities, data)
    data['creature']['rows'] = merchants
    definitions = canonical(DEFAULT_POSITION)
    ids = ','.join(str(row[0]) for row in merchants + sages)
    sage_ids = ','.join(str(row[0]) for row in sages)
    merchant_ids = ','.join(str(row[0]) for row in merchants)
    sql = []
    emit = sql.append

    def guard(label, condition):
        # Batch mysql stops on the first constraint error. Disconnect rolls back DML.
        emit(f"INSERT INTO wf_guard VALUES (IF(({condition}),1,0),'{label}');")

    def stage(name, table, columns, rows):
        emit(f'CREATE TEMPORARY TABLE {name} LIKE {identifier(table)};')
        projection = ','.join(map(identifier, columns))
        values = ',\n'.join('('+','.join(map(literal, row))+')' for row in rows)
        emit(f'INSERT INTO {name} ({projection}) VALUES\n{values};')

    def matches(table, temp, columns, keys):
        on = ' AND '.join(f'x.{identifier(k)}=y.{identifier(k)}' for k in keys)
        diff = ' AND '.join(f'(CAST(x.{identifier(k)} AS BINARY) <=> CAST(y.{identifier(k)} AS BINARY))'
                            for k in columns)
        return f'SELECT COUNT(*) FROM {temp} x JOIN {table} y ON {on} WHERE {diff}'

    emit("SET SESSION sql_mode=CONCAT_WS(',', NULLIF(@@sql_mode,''),'STRICT_ALL_TABLES');")
    emit("SET SESSION innodb_lock_wait_timeout=10;")
    emit("CREATE TEMPORARY TABLE wf_guard (ok INT NOT NULL CHECK(ok=1), test_name VARCHAR(80));")
    guard('world schema', "DATABASE()='acore_world'")
    if upgrade and apply:
        emit(Path(__file__).with_name('create_shield_ledger.sql').read_text())
    if apply:
        for name in ('baseline', 'gear_sage'):
            emit(Path(__file__).with_name(f'create_{name}_ledger.sql').read_text())
        emit('CREATE TABLE IF NOT EXISTS wayfarer_locations (city VARCHAR(32) CHARACTER SET ascii PRIMARY KEY, '
             'sage_guid INT UNSIGNED NOT NULL UNIQUE, digest CHAR(64) CHARACTER SET ascii NOT NULL) ENGINE=InnoDB;')
    for table, content in data.items():
        stage('wf_'+table, table, content['columns'], content['rows'])
    for table, (columns, row) in definitions.items():
        stage('wf_sage_'+table, table, columns, sages if table == 'creature' else [row])
    terms = json.loads(NATIVE_TERMS.read_text())
    stage('wf_terms', 'item_template', ['entry','BuyCount','BuyPrice','SellPrice','FlagsExtra'], terms)
    emit("CREATE TEMPORARY TABLE wf_sites (city VARCHAR(32) CHARACTER SET ascii PRIMARY KEY, "
         "sage_guid INT UNSIGNED UNIQUE, digest CHAR(64) CHARACTER SET ascii);")
    for site in cities:
        digest = hashlib.sha256(json.dumps(site, sort_keys=True).encode()).hexdigest()
        emit(f"INSERT INTO wf_sites VALUES ('{site['city']}',{site['sage'][0]},'{digest}');")
    emit('SET TRANSACTION ISOLATION LEVEL SERIALIZABLE;')
    emit('START TRANSACTION;')
    # Mirror existing ownership into session-local tables. Dry runs also work before ledger DDL.
    for table, columns in zip(LEDGERS, ('id,digest','id,active','city,sage_guid,digest')):
        check = f"table_schema=DATABASE() AND table_name='{table}'"
        guard(table+' engine', f"NOT EXISTS(SELECT 1 FROM information_schema.tables WHERE {check} AND NOT (engine <=> 'InnoDB'))")
        fallback = ','.join('NULL AS '+k for k in columns.split(','))
        emit(f"SET @stmt=IF(EXISTS(SELECT 1 FROM information_schema.tables WHERE {check}),"
             f"'CREATE TEMPORARY TABLE wf_{table} AS SELECT {columns} FROM {table}',"
             f"'CREATE TEMPORARY TABLE wf_{table} AS SELECT {fallback} WHERE FALSE');")
        emit('PREPARE wf_read FROM @stmt; EXECUTE wf_read; DEALLOCATE PREPARE wf_read;')
    digest = hashlib.sha256(BASELINE.read_bytes()).hexdigest()
    guard('baseline ownership', f"NOT EXISTS(SELECT 1 FROM wf_wayfarer_baseline WHERE id<>1 OR digest<>'{digest}')")
    guard('sage ownership', 'NOT EXISTS(SELECT 1 FROM wf_wayfarer_gear_sage WHERE id<>1 OR active<>1)')
    guard('unknown location or changed position', 'NOT EXISTS(SELECT 1 FROM wf_wayfarer_locations a '
          'LEFT JOIN wf_sites b USING(city,sage_guid,digest) WHERE b.city IS NULL)')
    emit('SET @owned=(SELECT COUNT(*) FROM wf_wayfarer_gear_sage);')
    emit('SET @sites=(SELECT COUNT(*) FROM wf_wayfarer_locations);')
    guard('location ownership', '@owned=1 OR @sites=0')
    # An active original Sage ledger owns only the original Silvermoon GUID.
    emit('SET @legacy=(@owned=1 AND @sites=0);')
    emit('CREATE TEMPORARY TABLE wf_existing AS SELECT sage_guid FROM wf_wayfarer_locations;')
    emit(f'INSERT INTO wf_existing SELECT {GUID} WHERE @legacy;')
    for table, content in data.items():
        keys, predicate = SCOPES[table]
        if table == 'creature':
            predicate = f'guid IN ({merchant_ids}) OR id BETWEEN 900001 AND 900005'
        count = len(content['rows'])
        # After adoption the catalog's experimental item ledgers own their
        # separate ranges. Recheck every legacy item without claiming new ones.
        if table == 'item_template':
            predicate = f'({predicate}) AND (NOT EXISTS(SELECT 1 FROM wf_wayfarer_baseline) OR entry IN (' + ','.join(
                str(row[0]) for row in content['rows']) + '))'
        guard(table+' count', f'(SELECT COUNT(*) FROM {table} WHERE {predicate})={count}')
        guard(table+' values', f"({matches(table,'wf_'+table,content['columns'],keys)})={count}")
    guard('native terms', f"({matches('item_template','wf_terms',['entry','BuyCount','BuyPrice','SellPrice','FlagsExtra'],['entry'])})={len(terms)}")
    checks = {
        'creature_addon': f'guid IN ({ids})',
        'creature_movement_override': f'SpawnId IN ({ids})',
        'creature_multispawn': f'spawnId IN ({ids}) OR entry BETWEEN 900001 AND 900006',
        'creature_template_addon': 'entry BETWEEN 900001 AND 900006',
        'creature_equip_template': 'CreatureID BETWEEN 900001 AND 900006',
        'npc_vendor': 'entry=900006 OR (entry NOT BETWEEN 900001 AND 900005 AND item BETWEEN 910000 AND 910999)',
        'game_event_creature': f'guid IN ({ids})',
        'pool_creature': f'guid IN ({ids})',
        'spawn_group': f'spawnType=0 AND spawnId IN ({ids})',
    }
    for table, predicate in checks.items():
        guard(table+' dependencies',f'NOT EXISTS(SELECT 1 FROM {table} WHERE {predicate})')
    tables = set(checks) | set(data) | {'creature_model_info'}
    guard('engines', f"({len(tables)}=(SELECT COUNT(*) FROM information_schema.tables WHERE table_schema=DATABASE() "
          f"AND engine='InnoDB' AND table_name IN {tuple(sorted(tables))}))")
    guard('triggers', f"NOT EXISTS(SELECT 1 FROM information_schema.triggers WHERE trigger_schema=DATABASE() "
          f"AND event_object_table IN {tuple(definitions)+LEDGERS})")
    guard('display metadata', 'EXISTS(SELECT 1 FROM creature_model_info WHERE DisplayID=21020) AND '
          'NOT EXISTS(SELECT 1 FROM wf_creature_template_model x LEFT JOIN creature_model_info y '
          'ON y.DisplayID=x.CreatureDisplayID WHERE y.DisplayID IS NULL)')
    for table, (columns, _) in definitions.items():
        key = SCOPES[table][0]
        scope = {'creature_template':'entry=900006 OR ScriptName=\'wayfarer_gear_sage\'',
                 'creature_template_model':'CreatureID=900006',
                 'creature':f'guid IN ({sage_ids}) OR id=900006'}[table]
        expected = '@sites+@legacy' if table=='creature' else '@owned'
        guard(table+' Sage count', f'(SELECT COUNT(*) FROM {table} WHERE {scope})={expected}')
        guard(table+' Sage values', f"({matches(table,'wf_sage_'+table,columns,key)})={expected}")
    guard('missing owned Sage', 'NOT EXISTS(SELECT 1 FROM wf_existing x LEFT JOIN creature y '
          'ON x.sage_guid=y.guid AND y.id=900006 WHERE y.guid IS NULL)')
    guard('occupied Sage position', 'NOT EXISTS(SELECT 1 FROM wf_sage_creature x JOIN creature y ON '
          'x.map=y.map AND x.guid<>y.guid AND ABS(x.position_z-y.position_z)<2 AND '
          'POW(x.position_x-y.position_x,2)+POW(x.position_y-y.position_y,2)<2.25)')
    if upgrade:
        upgrade(emit, guard, stage, matches, apply)
    elif apply:
        emit(f"INSERT INTO wayfarer_baseline (id,digest) SELECT 1,'{digest}' WHERE NOT EXISTS(SELECT 1 FROM wf_wayfarer_baseline);")
        for table, (columns, _) in definitions.items():
            projection = ','.join(map(identifier, columns))
            condition = 'guid NOT IN (SELECT sage_guid FROM wf_existing)' if table=='creature' else '@owned=0'
            emit(f'INSERT INTO {table} ({projection}) SELECT {projection} FROM wf_sage_{table} WHERE {condition};')
        emit('INSERT INTO wayfarer_gear_sage (id,active) SELECT 1,1 WHERE @owned=0;')
        emit('INSERT INTO wayfarer_locations (city,sage_guid,digest) SELECT city,sage_guid,digest '
             'FROM wf_sites WHERE city NOT IN (SELECT city FROM wf_wayfarer_locations);')
        guard('final Sage count', f'(SELECT COUNT(*) FROM creature WHERE id=900006)={len(sages)}')
        emit('COMMIT;')
    else:
        emit('ROLLBACK;')
    emit("SELECT 'Location "+('commit' if apply else 'preflight')+" passed' AS result, "
         f"{len(merchants)} AS merchants, {len(sages)} AS target_sages, @sites+@legacy AS previously_owned;")
    return '\n'.join(sql)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--profile', type=Path, default=PROFILE)
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args()
    print(generate(json.loads(args.profile.read_text()), args.apply))
