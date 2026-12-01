# Requirements

- Target AzerothCore WotLK 3.3.5a with playerbots and mod-individual-xp. Use native client assets and prefer existing server APIs. Client modifications are out of scope.
- Preserve all five merchants, their stable identifiers, exact inventory and world dependencies. Provide global, merchant, category, collection and individual item acquisition controls. Existing ownership and equipment rights survive settings changes.
- Support preserved prices and native extended costs first. Evaluate free merchandise, global and merchant multipliers, fixed gold prices, category and item rules, and heirloom-specific currency requirements. Each enabled mode must agree with the client display and server validation and prevent purchase/resale profit.
- Support native, retail-inspired, historical and Wayfarer-exclusive heirloom collections, equipment categories, individual overrides and configurable XP. Audit collection coverage before making completeness claims.
- Prefer native DBC scaling. Support bounds, profiles and item overrides with global and category factors and independent attribute, armor, block, weapon damage and spell power factors where supported.
- Resolve settings at startup. Keep equipment processing deterministic and symmetric, with no database queries or shared template mutations during gameplay.
- Support repeatable fresh install and adoption with collision checks, scoped writes and transactions where supported. Protect existing items and unrelated world data.
