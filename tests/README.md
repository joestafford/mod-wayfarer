# Planned tests

See the [acceptance matrix](../docs/ACCEPTANCE_TESTS.md) for integration, economy and scaling cases.

Run the local migration fixture with `python3 -m unittest discover -s tests/integration -v`. It exercises the transaction decisions with SQLite and requires no world database. Run the MySQL staging checks in the acceptance matrix to verify the connector, target schema, locking and exact row round-trip.

Run `bash tools/test_foundation.sh` for the C++20 startup configuration and scaling tests plus the six SQLite migration fixture tests. The experimental curve is defined in `tests/unit/foundation.cpp`. For real MySQL coverage, use the [disposable staging runner](../docs/MIGRATION.md#repeating-mysql-validation).

The availability test covers all default offers, independent gates, override precedence, invalid and duplicate keys, and a cached offer checked against a new startup policy. The catalog consistency test compares all 311 exact offer keys and native/custom tags with the unchanged SQL migration baseline. Protocol and in-game enforcement cases require an approved vendor hook build.

The [two-mode workflow](../.github/workflows/foundation.yml) builds Standard and Enhanced with the pinned playerbots module. The [patch setup](../docs/patches/README.md) includes a source check for native authorization and purchase side-effect ordering. Full gameplay acceptance uses the [client or harness matrix](../docs/ACCEPTANCE_TESTS.md#enhanced-gameplay-matrix).
