#!/usr/bin/env python3
"""Run the baseline migration against a fresh, disposable MySQL Docker container."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import secrets
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory
import time

import migrate_baseline as migration
from migrate_shields import migrate_shields
from migrate_gear_sage import ENTRY as SAGE_ENTRY, GUID as SAGE_GUID, migrate as migrate_gear_sage
from migrate_small_armor import migrate as migrate_small_armor


CORE_SHA = "45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8"
DATABASE = "wayfarer_staging"
CHARACTERS = "wayfarer_staging_characters"
BASE_TABLES = (*migration.SCOPES, "creature_template_addon", "creature_addon",
               "creature_model_info", "creature_equip_template", "game_event_creature", "pool_creature", "spawn_group")
REFERENCE_FILES = ("01_creature_template", "02_creature_template_model", "04_creature_spawns",
                   "06_npc_vendor", "07_custom_item_template")


def docker(*args, payload=None):
    return subprocess.check_output(["docker", *args], input=payload)


def load_sql(container, payload, database=DATABASE):
    docker("exec", "-i", container, "sh", "-c",
           'MYSQL_PWD="$MYSQL_ROOT_PASSWORD" mysql --user=root "$1"',
           "mysql", database, payload=payload)


def adoption_rows(reference):
    for file in REFERENCE_FILES:
        table = {"04_creature_spawns": "creature", "07_custom_item_template": "item_template"}.get(file, file[3:])
        pattern = re.compile(rb"INSERT INTO `" + table.encode() + rb"` \(.+\) VALUES \(.+\);")
        lines = (reference / f"{file}.sql").read_bytes().splitlines()
        rows = [line for line in lines if line.startswith(b"INSERT")]
        if not rows or any(not pattern.fullmatch(line) for line in rows):
            raise RuntimeError(f"Unexpected reference SQL format in {file}")
        yield b"\n".join(rows) + b"\n"


def run_cases(mysql, container, connector_options, reference):
    payload = migration.BASELINE.read_bytes()
    baseline = json.loads(payload)
    digest = hashlib.sha256(payload).hexdigest()

    def execute(sql, args=()):
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            cursor.execute(sql, args)
            return cursor.fetchall() if cursor.with_rows else None

    def run(mode, apply=True, before_migrate=None, reviewed_terms=None):
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            migration.prepare(cursor, baseline)
            if before_migrate:
                before_migrate()
            return migration.migrate(connection, cursor, baseline, digest, mode, apply, reviewed_terms)

    def expect_error(mode, message, error=migration.MigrationError, before_migrate=None, reviewed_terms=None):
        try:
            run(mode, before_migrate=before_migrate, reviewed_terms=reviewed_terms)
        except error as exc:
            assert message in str(exc), str(exc)
        else:
            raise AssertionError(f"{mode} unexpectedly succeeded")

    def world_snapshot(unrelated=False):
        snapshots = {}
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            for table, (keys, predicate) in migration.SCOPES.items():
                projection = ", ".join(map(migration.identifier, keys))
                where = f"WHERE NOT ({predicate})" if unrelated else ""
                cursor.execute(f"SELECT * FROM `{table}` {where} ORDER BY {projection}")
                digest = hashlib.sha256()
                for row in cursor:
                    digest.update(repr(row).encode("utf-8"))
                    digest.update(b"\n")
                snapshots[table] = digest.hexdigest()
        return snapshots

    initial = world_snapshot()
    unrelated = world_snapshot(unrelated=True)
    assert run("fresh", apply=False) == "Fresh check passed"
    assert world_snapshot() == initial
    expect_error("adopt", "Adoption requires every baseline row")

    for insert, delete in (
        ("INSERT INTO creature_template (entry) VALUES (900001)",
         "DELETE FROM creature_template WHERE entry = 900001"),
        ("INSERT INTO creature (guid, id) VALUES (5300684, 1)",
         "DELETE FROM creature WHERE guid = 5300684"),
        ("INSERT INTO item_template (entry) VALUES (910700)",
         "DELETE FROM item_template WHERE entry = 910700"),
        ("INSERT INTO npc_vendor (entry, item, ExtendedCost) VALUES (900001, 1, 0)",
         "DELETE FROM npc_vendor WHERE entry = 900001 AND item = 1 AND ExtendedCost = 0"),
    ):
        execute(insert)
        expect_error("fresh", "differs from the baseline")
        execute(delete)

    offers = baseline["npc_vendor"]
    item_index = offers["columns"].index("item")
    item_id = next(row[item_index] for row in offers["rows"] if row[item_index] < 910000)
    execute("RENAME TABLE item_template TO fixture_saved_items")
    execute("CREATE TABLE item_template LIKE fixture_saved_items")
    execute("INSERT INTO item_template SELECT * FROM fixture_saved_items WHERE entry <> %s", (item_id,))
    expect_error("fresh", "Missing native vendor item templates")
    execute("DROP TABLE item_template")
    execute("RENAME TABLE fixture_saved_items TO item_template")

    execute("ALTER TABLE creature ADD COLUMN fixture_extra INTEGER")
    expect_error("fresh", "Column mismatch for creature")
    execute("ALTER TABLE creature DROP COLUMN fixture_extra")

    # The database rejects a late vendor insert after earlier managed tables
    # have been written within the same real InnoDB transaction.
    expect_error("fresh", "fixture_rollback", mysql.Error, before_migrate=lambda: execute(
        "ALTER TABLE npc_vendor ADD CONSTRAINT fixture_rollback CHECK (entry <> 900001)"))
    execute("ALTER TABLE npc_vendor DROP CHECK fixture_rollback")
    assert world_snapshot() == initial
    assert not execute("SELECT * FROM wayfarer_baseline")

    assert run("fresh") == "Fresh migration committed"
    assert run("fresh") == "Baseline already recorded and verified"
    installed = world_snapshot()
    for table, expected_count in (
        ("creature_template", 5), ("creature_template_model", 5), ("creature", 5),
        ("npc_vendor", 311), ("item_template", 33),
    ):
        predicate = migration.SCOPES[table][1]
        assert execute(f"SELECT COUNT(*) FROM `{table}` WHERE {predicate}") == [(expected_count,)]
    assert execute("SELECT COUNT(*) FROM npc_vendor WHERE entry = 900001") == [(71,)]
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910700 AND 910703") == [(0,)]
    custom_index = baseline["item_template"]["columns"].index("entry")
    assert execute("SELECT entry FROM item_template WHERE entry BETWEEN 910000 AND 910999 ORDER BY entry") == [
        (entry,) for entry in sorted(row[custom_index] for row in baseline["item_template"]["rows"])
    ]
    assert execute("SELECT COUNT(DISTINCT v.item) FROM npc_vendor v JOIN item_template i ON i.entry = v.item "
                   "WHERE v.entry BETWEEN 900001 AND 900005 AND i.entry NOT BETWEEN 910000 AND 910999") == [(278,)]
    assert execute("SELECT id, digest FROM wayfarer_baseline") == [(1, digest)]
    assert world_snapshot(unrelated=True) == unrelated

    # Clear only this container's managed rows, then reconstruct the existing
    # deployment independently using the scoped reference export.
    for table, (_, predicate) in reversed(migration.SCOPES.items()):
        execute(f"DELETE FROM `{table}` WHERE {predicate}")
    execute("DELETE FROM wayfarer_baseline WHERE id = 1")
    for rows in adoption_rows(reference):
        load_sql(container, rows)
    # An existing character already owns an equipped and a bagged heirloom.
    execute(f"INSERT INTO {CHARACTERS}.characters (guid, account, name, race, class, level, xp, money, taximask, innTriggerId) "
            "VALUES (42, 1, 'Wayfarer', 1, 8, 40, 789, 12345, '', 0)")
    execute(f"INSERT INTO {CHARACTERS}.item_instance (guid, itemEntry, owner_guid, enchantments, flags) "
            "VALUES (120, 910750, 42, '0 0 0', 1), (121, 910751, 42, '0 0 0', 1)")
    execute(f"INSERT INTO {CHARACTERS}.character_inventory (guid, bag, slot, item) "
            "VALUES (42, 0, 16, 120), (42, 0, 23, 121)")
    def ownership():
        return tuple(execute(f"SELECT * FROM {CHARACTERS}.{table} ORDER BY {key}") for table, key in
                     (("characters", "guid"), ("item_instance", "guid"), ("character_inventory", "item")))

    owned_before = ownership()
    approved_terms = execute("SELECT entry, BuyCount, BuyPrice, SellPrice, FlagsExtra "
                             "FROM item_template WHERE entry = %s", (item_id,))
    execute("UPDATE item_template SET BuyPrice = BuyPrice + 1 WHERE entry = %s", (item_id,))
    expect_error("adopt", "Reviewed native price terms differ", reviewed_terms=approved_terms)
    assert not execute("SELECT * FROM wayfarer_baseline")
    assert ownership() == owned_before
    execute("UPDATE item_template SET BuyPrice = BuyPrice - 1 WHERE entry = %s", (item_id,))

    existing = world_snapshot()
    assert existing == installed
    expect_error("fresh", "vacant scope")
    terms_ids = [row[0] for row in migration.read_reviewed_terms(migration.NATIVE_TERMS)]
    placeholders = ", ".join(["%s"] * len(terms_ids))
    expected_terms = execute("SELECT entry, BuyCount, BuyPrice, SellPrice, FlagsExtra "
                             f"FROM item_template WHERE entry IN ({placeholders})", terms_ids)
    with TemporaryDirectory() as tmp:
        client_file = Path(tmp) / "client.cnf"
        client_file.write_text("[client]\n" + "".join(f"{key}={connector_options[key]}\n"
                               for key in ("host", "port", "user", "password")), encoding="utf-8")
        client_file.chmod(0o600)
        terms_file = Path(tmp) / "reviewed-prices.json"
        terms_file.write_text(json.dumps(expected_terms), encoding="utf-8")
        command = [sys.executable, str(Path(migration.__file__)), "adopt", DATABASE,
                   "--option-file", str(client_file), "--effective-config", str(migration.DEFAULT_CONFIG),
                   "--review-native-terms", "--approved-native-terms", str(terms_file)]

        dry_run = subprocess.check_output(command, text=True)
        assert "Adopt check passed" in dry_run
        assert not execute("SELECT * FROM wayfarer_baseline")
        assert ownership() == owned_before
        assert "Adopt migration committed" in subprocess.check_output([*command, "--apply"], text=True)
        assert "Baseline already recorded and verified" in subprocess.check_output(command, text=True)
    assert world_snapshot() == existing
    assert ownership() == owned_before
    assert execute("SELECT id, digest FROM wayfarer_baseline") == [(1, digest)]
    assert world_snapshot(unrelated=True) == unrelated
    # Roll back only the exact ledger record as in the adoption runbook.
    execute("DELETE FROM wayfarer_baseline WHERE id = 1 AND digest = %s", (digest,))
    assert not execute("SELECT * FROM wayfarer_baseline")
    assert run("adopt", apply=False, reviewed_terms=approved_terms) == "Adopt check passed"
    assert world_snapshot() == existing and ownership() == owned_before
    print("Ownership-only rollback preserved the reference deployment and character progression.")
    print("MySQL migration checks passed. Verified 5/5/5 merchant rows, 311 offers, "
          "71 Keeper offers, 33 custom templates, 278 native dependencies, and zero shields.")
    print("Adoption preserved both existing custom item instances, owner, slots, and full character records.")


    # Exercise the separate migration last. The previous checks prove the base
    # and adoption remain shield-free.
    load_sql(container, Path(__file__).with_name("create_shield_ledger.sql").read_bytes())

    def shields(apply=False, retire=False):
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            return migrate_shields(connection, cursor, apply, retire)

    assert shields() == "Experimental shield dry run passed"
    execute("INSERT INTO item_template (entry) VALUES (910700)")
    try:
        shields(apply=True)
    except migration.MigrationError as error:
        assert "shield templates differs" in str(error)
    else:
        raise AssertionError("Shield identifier collision accepted")
    execute("DELETE FROM item_template WHERE entry=910700")
    assert shields(apply=True).startswith("Experimental shield offer state committed")
    assert shields(apply=True) == "Experimental shields already in the requested state"
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910700 AND 910703") == [(4,)]
    assert execute("SELECT COUNT(*) FROM npc_vendor WHERE item BETWEEN 910700 AND 910703") == [(0,)]
    assert execute("SELECT COUNT(*) FROM wayfarer_shield_offer WHERE active=1") == [(4,)]
    execute(f"INSERT INTO {CHARACTERS}.item_instance (guid,itemEntry,owner_guid,enchantments) VALUES (122,910700,42,'')")
    execute(f"INSERT INTO {CHARACTERS}.character_inventory (guid,bag,slot,item) VALUES (42,0,24,122)")
    shield_owner = ownership()
    assert shields(apply=True, retire=True).startswith("Experimental shield offer state committed")
    assert shields(apply=True, retire=True) == "Experimental shields already in the requested state"
    assert execute("SELECT COUNT(*) FROM wayfarer_shield_offer WHERE active=1") == [(0,)]
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910700 AND 910703") == [(4,)]
    assert ownership() == shield_owner
    print("Experimental shield migration passed dry run, collision, repeat, and ownership-preserving retirement.")


    def small_armor(apply=False, retire=False):
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            return migrate_small_armor(connection, cursor, apply, retire)

    assert small_armor() == "Small armor dry run passed"
    load_sql(container, Path(__file__).with_name("create_small_armor_ledger.sql").read_bytes())
    execute("INSERT INTO item_template (entry) VALUES (910800)")
    try:
        small_armor(apply=True)
    except migration.MigrationError as error:
        assert "small armor templates differs" in str(error)
    else:
        raise AssertionError("Small armor identifier collision accepted")
    execute("DELETE FROM item_template WHERE entry=910800")
    assert small_armor(apply=True).startswith("Small armor state committed")
    assert small_armor(apply=True) == "Small armor already in requested state"
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910800 AND 910803") == [(4,)]
    assert execute("SELECT COUNT(*) FROM npc_vendor WHERE item BETWEEN 910800 AND 910803") == [(0,)]
    execute(f"INSERT INTO {CHARACTERS}.item_instance (guid,itemEntry,owner_guid,enchantments) VALUES (123,910800,42,'')")
    execute(f"INSERT INTO {CHARACTERS}.character_inventory (guid,bag,slot,item) VALUES (42,0,25,123)")
    prototype_owner = ownership()
    assert small_armor(retire=True) == "Small armor dry run passed"
    assert small_armor(apply=True, retire=True).startswith("Small armor state committed")
    assert small_armor(apply=True, retire=True) == "Small armor already in requested state"
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910800 AND 910803") == [(4,)]
    assert ownership() == prototype_owner
    print("Small armor passed dry run, collision refusal, replay and ownership-safe retirement.")


    def expanded(apply=False, retire=False):
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            return migrate_small_armor(connection, cursor, apply, retire, expansion=True)

    assert expanded() == "Small armor dry run passed"
    load_sql(container, Path(__file__).with_name("create_small_armor_expansion_ledger.sql").read_bytes())
    execute("INSERT INTO item_template (entry) VALUES (910804)")
    try:
        expanded(apply=True)
    except migration.MigrationError as error:
        assert "small armor templates differs" in str(error)
    else:
        raise AssertionError("Expansion identifier collision accepted")
    execute("DELETE FROM item_template WHERE entry=910804")
    assert expanded(apply=True).startswith("Small armor state committed")
    assert expanded(apply=True) == "Small armor already in requested state"
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910800 AND 910827") == [(28,)]
    assert execute("SELECT COUNT(*) FROM npc_vendor WHERE item BETWEEN 910800 AND 910827") == [(0,)]
    assert ownership() == prototype_owner
    execute(f"INSERT INTO {CHARACTERS}.item_instance (guid,itemEntry,owner_guid,enchantments) VALUES (124,910804,42,'')")
    execute(f"INSERT INTO {CHARACTERS}.character_inventory (guid,bag,slot,item) VALUES (42,0,26,124)")
    expansion_owner = ownership()
    assert expanded(apply=True, retire=True).startswith("Small armor state committed")
    assert expanded(apply=True, retire=True) == "Small armor already in requested state"
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910800 AND 910827") == [(28,)]
    assert ownership() == expansion_owner
    print("Expanded small armor passed dry run, collision refusal, replay and ownership-safe retirement.")


    def attribute_prototypes(apply=False, retire=False):
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            return migrate_small_armor(connection, cursor, apply, retire, attributes=True)

    assert attribute_prototypes() == "Small armor dry run passed"
    load_sql(container, Path(__file__).with_name("create_attribute_prototype_ledger.sql").read_bytes())
    execute("INSERT INTO item_template (entry) VALUES (910830)")
    try:
        attribute_prototypes(apply=True)
    except migration.MigrationError as error:
        assert "small armor templates differs" in str(error)
    else:
        raise AssertionError("Attribute prototype identifier collision accepted")
    execute("DELETE FROM item_template WHERE entry=910830")
    assert attribute_prototypes(apply=True).startswith("Small armor state committed")
    assert attribute_prototypes(apply=True) == "Small armor already in requested state"
    execute(f"INSERT INTO {CHARACTERS}.item_instance (guid,itemEntry,owner_guid,enchantments) VALUES (125,910830,42,'')")
    execute(f"INSERT INTO {CHARACTERS}.character_inventory (guid,bag,slot,item) VALUES (42,0,27,125)")
    attribute_owner = ownership()
    assert attribute_prototypes(apply=True, retire=True).startswith("Small armor state committed")
    assert attribute_prototypes(apply=True, retire=True) == "Small armor already in requested state"
    assert execute("SELECT COUNT(*) FROM item_template WHERE entry BETWEEN 910830 AND 910834") == [(5,)]
    assert execute("SELECT COUNT(*) FROM npc_vendor WHERE item BETWEEN 910830 AND 910834") == [(0,)]
    assert ownership() == attribute_owner
    print("Attribute prototypes passed dry run, collision refusal, replay and ownership-safe retirement.")

    load_sql(container, Path(__file__).with_name("create_gear_sage_ledger.sql").read_bytes())

    def sage(apply=False, retire=False, appearance="haramad"):
        with mysql.connect(**connector_options) as connection, connection.cursor() as cursor:
            return migrate_gear_sage(connection, cursor, apply, retire, appearance=appearance)

    vendors = execute("SELECT * FROM npc_vendor ORDER BY entry, item, ExtendedCost")
    assert "dry run" in sage()
    assert not execute("SELECT entry FROM creature_template WHERE entry=%s", (SAGE_ENTRY,))
    execute("INSERT INTO creature_template (entry,name) VALUES (%s,'Collision')", (SAGE_ENTRY,))
    try:
        sage(apply=True)
    except migration.MigrationError as error:
        assert "collision" in str(error).lower()
    else:
        raise AssertionError("Sage migration accepted an unowned entry")
    assert execute("SELECT name FROM creature_template WHERE entry=%s", (SAGE_ENTRY,)) == [("Collision",)]
    execute("DELETE FROM creature_template WHERE entry=%s", (SAGE_ENTRY,))
    native = execute("SELECT * FROM creature_template WHERE entry IN (19674,19675) ORDER BY entry")
    native_models = execute("SELECT * FROM creature_template_model WHERE CreatureID IN (19674,19675) ORDER BY CreatureID,Idx")
    displays = execute("SELECT * FROM creature_model_info WHERE DisplayID IN (17870,21020) ORDER BY DisplayID")
    assert native[0][0] == 19674 and native_models[0][2] == 21020 and len(displays) == 2
    assert "committed" in sage(apply=True, appearance="legacy")
    def model():
        return execute("SELECT CreatureDisplayID,DisplayScale FROM creature_template_model WHERE CreatureID=%s", (SAGE_ENTRY,))
    assert model() == [(17870, 1)]
    assert "dry run" in sage()
    assert model() == [(17870, 1)]
    spawn = execute("SELECT * FROM creature WHERE guid=%s", (SAGE_GUID,))
    assert "committed" in sage(apply=True)
    assert "already" in sage(apply=True)
    assert model() == [(21020, 0.75)]
    execute("UPDATE creature_template_model SET DisplayScale=0.5 WHERE CreatureID=%s", (SAGE_ENTRY,))
    try:
        sage(apply=True, appearance="legacy")
    except migration.MigrationError as error:
        assert "appearance drift" in str(error)
    else:
        raise AssertionError("Gear Sage migration accepted appearance drift")
    assert model() == [(21020, 0.5)]
    execute("UPDATE creature_template_model SET DisplayScale=0.75 WHERE CreatureID=%s", (SAGE_ENTRY,))
    assert "committed" in sage(apply=True, appearance="legacy")
    assert model() == [(17870, 1)]
    assert "committed" in sage(apply=True)
    assert execute("SELECT * FROM creature WHERE guid=%s", (SAGE_GUID,)) == spawn
    assert execute("SELECT npcflag FROM creature_template WHERE entry=%s", (SAGE_ENTRY,)) == [(1,)]
    assert execute("SELECT * FROM creature_template WHERE entry IN (19674,19675) ORDER BY entry") == native
    assert execute("SELECT * FROM creature_template_model WHERE CreatureID IN (19674,19675) ORDER BY CreatureID,Idx") == native_models
    assert execute("SELECT * FROM creature_model_info WHERE DisplayID IN (17870,21020) ORDER BY DisplayID") == displays
    assert "dry run" in sage(retire=True)
    assert "committed" in sage(apply=True, retire=True)
    assert not execute("SELECT id FROM creature WHERE guid=%s", (SAGE_GUID,))
    assert "committed" in sage(apply=True)
    assert execute("SELECT * FROM npc_vendor ORDER BY entry, item, ExtendedCost") == vendors
    print("Gear Sage passed dry run, collision refusal, replay, retirement and vendor isolation.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("core", type=Path, help="local pinned AzerothCore checkout")
    parser.add_argument("reference", type=Path, help="local scoped November 30 reference export")
    args = parser.parse_args()
    if not shutil.which("docker"):
        parser.exit(1, "Docker CLI and a running local Docker daemon are required.\n")
    try:
        import mysql.connector
    except ImportError:
        parser.exit(1, "Install mysql-connector-python in the test environment.\n")
    commit = subprocess.check_output(["git", "-C", str(args.core), "rev-parse", "HEAD"], text=True).strip()
    if commit != CORE_SHA:
        parser.error(f"Expected AzerothCore commit {CORE_SHA}")
    # Read committed SQL even if the checkout has unrelated working-tree changes.
    def core_sql(path):
        return subprocess.check_output(["git", "-C", str(args.core), "show", f"{CORE_SHA}:{path}"])

    list(adoption_rows(args.reference))
    password = secrets.token_hex(24)
    container = docker("run", "--detach", "--rm", "--publish", "127.0.0.1::3306",
                       "--env", f"MYSQL_ROOT_PASSWORD={password}", "--env", "MYSQL_ROOT_HOST=%",
                       "--env", f"MYSQL_DATABASE={DATABASE}", "mysql:8.4").decode().strip()
    try:
        port = int(docker("port", container, "3306/tcp").decode().strip().rsplit(":", 1)[1])
        options = dict(host="127.0.0.1", port=port, user="root", password=password, database=DATABASE,
                       autocommit=True, connection_timeout=3)
        for attempt in range(90):
            try:
                with mysql.connector.connect(**options) as connection:
                    print(f"MySQL staging server {connection.server_info}")
                break
            except mysql.connector.Error:
                if attempt == 89:
                    raise
                time.sleep(1)
        for table in BASE_TABLES:
            load_sql(container, core_sql(f"data/sql/base/db_world/{table}.sql"))
        load_sql(container, core_sql("data/sql/updates/db_world/2026_06_16_00.sql"))
        load_sql(container, f"CREATE DATABASE {CHARACTERS}".encode())
        for table in ("characters", "item_instance", "character_inventory"):
            load_sql(container, core_sql(f"data/sql/base/db_characters/{table}.sql"), CHARACTERS)
        # Schema-only prerequisite is applied outside the transaction.
        load_sql(container, Path(__file__).with_name("create_baseline_ledger.sql").read_bytes())
        run_cases(mysql.connector, container, options, args.reference)
    finally:
        subprocess.run(["docker", "stop", container], check=True, stdout=subprocess.DEVNULL)


if __name__ == "__main__":
    main()
