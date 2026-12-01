# Wayfarer's Consortium

Wayfarer's Consortium (`mod-wayfarer`) is an in-development AzerothCore module for the WotLK 3.3.5a client. It aims to preserve five existing merchants and their inventories while giving administrators control over acquisition, prices, heirloom XP and equipment scaling. The target includes the playerbots fork and compatibility with mod-individual-xp. The design uses native client assets and prefers existing AzerothCore hooks.

The November 30, 2026 reference export verifies 311 vendor entries, including 33 deployed custom heirlooms. A staging migration tool supports fresh installation and adoption of that baseline. The C++ foundation includes startup configuration and standalone scaling. Phase 3 adds merchant classification, startup availability rules and administrator diagnostics. Standard uses native vendors. Enhanced enforces availability through the optional [core extension](docs/patches/README.md).

- [Requirements](docs/REQUIREMENTS.md) and [architecture](ARCHITECTURE.md)
- [Merchant catalog](docs/MERCHANT_CATALOG.md) and [item catalog](docs/ITEM_CATALOG.md) and [inventory classification](docs/INVENTORY_CLASSIFICATION.md)
- [Installation status](docs/INSTALLATION.md), [migration and export procedure](docs/MIGRATION.md), [production adoption runbook](docs/PRODUCTION_ADOPTION.md) and [configuration](docs/CONFIGURATION.md)
- [Target discovery and compatibility](docs/COMPATIBILITY.md), [research questions](docs/RESEARCH.md) and [acceptance tests](docs/ACCEPTANCE_TESTS.md)
- [Economy design and configuration](docs/ECONOMY.md) and [native price audit](docs/NATIVE_PRICE_AUDIT.md)
- [Heirloom scaling and shield staging](docs/HEIRLOOM_SCALING.md) and [production parity inputs](docs/PRODUCTION_PARITY.md)
- [Roadmap](ROADMAP.md), [changelog](CHANGELOG.md) and [repository instructions](AGENTS.md)
