"""Plan a separate, review-only native item price reconciliation."""
import argparse
import json
from pathlib import Path

from tools.migrate_baseline import NATIVE_TERMS, MigrationError


UPSTREAM = NATIVE_TERMS.with_name("native-price-pinned-upstream.json")


def price_transition(item_id, current, restwow, upstream, rollback=False):
    """Return an exact mutation plan without writing a database."""
    before = restwow.get(item_id)
    after = upstream.get(item_id)
    if before is None or after is None:
        raise MigrationError(f"{item_id}: missing authoritative price evidence")
    if before[0] != after[0] or before[3] != after[3]:
        raise MigrationError(f"{item_id}: BuyCount or FlagsExtra differs; price-only plan is ambiguous")
    if before == after:
        raise MigrationError(f"{item_id}: no known price change")
    count, old_buy, _, _ = before
    post_sell = after[2]
    if not count or min(old_buy, after[1], post_sell) < 0:
        raise MigrationError(f"{item_id}: invalid native terms")
    if post_sell * count > old_buy * 4 // 5:
        raise MigrationError(f"{item_id}: preserving the Wayfarer quote could create a resale gain")

    expected, proposed = (after, before) if rollback else (before, after)
    if current.get(item_id) != expected:
        raise MigrationError(f"{item_id}: live price terms differ from the reviewed starting values")
    return {
        "item": item_id,
        "expected": {"BuyCount": expected[0], "BuyPrice": expected[1], "SellPrice": expected[2],
                     "FlagsExtra": expected[3]},
        "proposed": {"BuyPrice": proposed[1], "SellPrice": proposed[2]},
        "wayfarer_base_copper_to_preserve": old_buy,
    }


def index_terms(rows):
    terms = {}
    for row in rows:
        if (not isinstance(row, list) or len(row) != 5 or any(type(value) is not int for value in row) or
                row[0] in terms):
            raise MigrationError("Price evidence requires unique five-integer rows")
        terms[row[0]] = tuple(row[1:])
    return terms


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("current", type=Path, help="reviewed current snapshot with reference field order")
    parser.add_argument("--item", type=int, action="append", required=True, help="exact item ID to plan")
    parser.add_argument("--rollback", action="store_true", help="preview inverse updates")
    args = parser.parse_args()

    try:
        actual = index_terms(json.loads(args.current.read_text()))
        restwow = index_terms(json.loads(NATIVE_TERMS.read_text()))
        upstream = index_terms(json.loads(UPSTREAM.read_text())["terms"])
        plan = [price_transition(item, actual, restwow, upstream, args.rollback)
                for item in sorted(set(args.item))]
    except (MigrationError, KeyError, OSError, ValueError) as error:
        parser.exit(1, f"Price review stopped: {error}\n")
    print(json.dumps({"dry_run": True, "direction": "rollback" if args.rollback else "reconcile",
                      "rows": plan}, indent=2))


if __name__ == "__main__":
    main()
