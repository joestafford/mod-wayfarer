"""One-time family v1 to v2 migration. Preview by default, MySQL batch only."""
import argparse
import hashlib
import json

from deploy_locations import BASELINE, PROFILE, generate, placements
from migrate_shields import definitions, TEMPLATE_PROJECTION


def upgrade(emit, guard, stage, matches, apply):
    cities = json.loads(PROFILE.read_text())
    old = json.loads(PROFILE.with_name('family-v1.json').read_text())
    data = json.loads(BASELINE.read_text())
    merchants, sages = placements(cities, data)
    rows = [r for r in merchants + sages if r[2] == 0]
    if (cities[0] != old[0] or len(cities) != 2 or cities[1]['city'] != 'ironforge'
            or {r[0]: r[1] for r in rows} != {r[0]: r[1] for r in old[1]['merchants']} | {5300698: 900006}):
        raise ValueError('Unexpected change to deployment scope')
    digest = hashlib.sha256(json.dumps(cities[1], sort_keys=True).encode()).hexdigest()
    guard('adopted cities', '@sites=2 AND @owned=1 AND EXISTS(SELECT 1 FROM wf_wayfarer_baseline)')
    stage('wf_move', 'creature', data['creature']['columns'], rows)
    for table in ('creature', 'gameobject'):
        guard(table+' clearance', f'NOT EXISTS(SELECT 1 FROM wf_move m JOIN {table} t ON m.map=t.map '
              'AND ABS(m.position_z-t.position_z)<3 AND '
              'POW(m.position_x-t.position_x,2)+POW(m.position_y-t.position_y,2)<6.25)')
    guard('shield ids', 'NOT EXISTS(SELECT 1 FROM item_template WHERE entry BETWEEN 910700 AND 910703)')
    guard('shield offers', 'NOT EXISTS(SELECT 1 FROM npc_vendor WHERE item BETWEEN 910700 AND 910703)')
    scope = "table_schema=DATABASE() AND table_name='wayfarer_shield_offer'"
    if apply:
        guard('shield ledger', f"EXISTS(SELECT 1 FROM information_schema.tables WHERE {scope} AND engine='InnoDB') "
              "AND NOT EXISTS(SELECT 1 FROM wayfarer_shield_offer)")
    else:
        guard('first shield install', f'NOT EXISTS(SELECT 1 FROM information_schema.tables WHERE {scope})')
    guard('shield triggers', "NOT EXISTS(SELECT 1 FROM information_schema.triggers WHERE trigger_schema=DATABASE() "
          "AND event_object_table IN ('item_template','wayfarer_shield_offer'))")
    emit('CREATE TEMPORARY TABLE wf_shields LIKE item_template;')
    for item, source, display, distribution, name in definitions():
        emit(f"INSERT INTO wf_shields ({TEMPLATE_PROJECTION}) SELECT {item},4,6,X'{name.encode().hex()}',"
             f"{display},7,134221824,1,1,14,{distribution},262144,100,2,1,Material,sheath "
             f"FROM item_template WHERE entry={source} AND class=4 AND subclass=6 AND InventoryType=14 AND displayid={display};")
    guard('four verified sources', '(SELECT COUNT(*) FROM wf_shields)=4')
    if apply:
        emit('UPDATE creature c JOIN wf_move m USING(guid,id,map) SET c.position_x=m.position_x,'
             'c.position_y=m.position_y,c.position_z=m.position_z,c.orientation=m.orientation;')
        guard('six moved', 'ROW_COUNT()=6')
        emit(f"UPDATE wayfarer_locations SET digest='{digest}' WHERE city='ironforge' AND sage_guid=5300698;")
        guard('one location', 'ROW_COUNT()=1')
        emit('INSERT INTO item_template SELECT * FROM wf_shields;')
        emit('INSERT INTO wayfarer_shield_offer (item,slot,active) SELECT entry,entry-910700+71,1 FROM wf_shields;')
        guard('four offers', 'ROW_COUNT()=4')
        emit('COMMIT;')
    else:
        emit('ROLLBACK;')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--apply', action='store_true')
    args = parser.parse_args()
    print(generate(json.loads(PROFILE.with_name('family-v1.json').read_text()), args.apply, upgrade))
