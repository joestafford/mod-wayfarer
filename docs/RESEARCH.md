# Research backlog

| Question | Evidence required |
|---|---|
| Can vendor-specific pricing be implemented through existing hooks? | At the pinned SHA, listing floors the discounted template price per bundle, and the purchase path floors after multiplying by the order count. The observed list and purchase hooks expose vendor entry or item selection, with no direct gold price parameter. Compare copper amounts, reputation discounts, bundle size, native extended costs, stock, refunds and resale across scoped and unrelated vendors. Unsupported modes stay disabled. |
| Can availability be enforced without removing the spawn? | Trace vendor visibility, cached listings and direct purchases. Test independent merchant, category, collection and item policies with old inventory windows. |
| Do shield deltas survive every modifier lifecycle? | The pinned core uses `BASE_VALUE` for shield armor and calls the proposed hook from two paths. Find a hook boundary that runs once per contribution, then compile and measure armor and block at equip, level change, relog and reset, with armor talents and a negative delta. |
| Which scaling modifiers are safe? | Inspect the per-stat native path. The reference SQL scaling distribution and value tables were reported empty and native scaling was reported DBC-backed. Validate the target loader before proposing any SQL extension. |
| How do XP bonuses compose? | Reference candidates are spells 57353 (10%) and 71354 (5%). Verify effects, stacking, eligible XP sources, rounding and ordering with mod-individual-xp and multiple equipped heirlooms. |
| What is the retail and historical catalog coverage? | Build an era-tagged inventory from cited sources. Document WotLK asset mappings, adaptations and gaps before any completeness claim. |
| What distribution terms apply? | Review the pinned core and module licensing before public release. See [compatibility](COMPATIBILITY.md). |
