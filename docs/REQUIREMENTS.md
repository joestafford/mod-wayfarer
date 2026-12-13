# Requirements

## Guiding design principle

Wayfarer's Consortium provides a cohesive heirloom equipment ecosystem.
Every class and specialization should have access to a viable, coherent
leveling loadout that respects its mechanics, gameplay role, and progression
requirements. Measure success by the quality, completeness, flexibility, and
coherence of those loadouts.

- **Completeness before redundancy.** Fill meaningful equipment gaps before adding cosmetic alternatives or duplicate profiles.
- **Specialization identity.** Assess each specialization's mechanics, role, and loadout needs alongside armor and weapon proficiency.
- **Freedom of progression.** Support players who change specializations or gameplay roles throughout leveling.
- **Historical identity.** Use recognizable appearances, history, and cultural references from Azeroth where practical. Document adaptations and uncertain provenance.
- **Meaningful choices.** Give alternatives distinct advantages and tradeoffs. Check for options that dominate every intended loadout.
- **Mechanical integrity.** Deliberately design and empirically validate attributes, scaling, armor, weapon damage, and XP contributions.
- **Administrator autonomy.** Preserve controls for availability, acquisition costs, XP bonuses, and progression difficulty.
- **Native compatibility.** Protect existing possessions and unrelated game systems. Use the unmodified client.
- **Sustainable extensibility.** Reuse scaling, acquisition, and XP systems across the catalog.
- **Gameplay before governance.** Prioritize functional, enjoyable gameplay during private development. Public release requires safety, compatibility, and economic governance checks.

For any proposed addition, identify the class, specialization, role, slot and
level range it serves. Compare it with existing equipment in a complete
loadout, document the mechanical or progression gap it fills, and specify
the gameplay evidence needed to validate it.

### Playstyle inclusivity and player agency

Support solo, cooperative, group, PvP, casual, competitive, hybrid, and
Playerbot-assisted play. A specialization can support multiple legitimate
equipment priorities, including unconventional builds that work within native
class identities, equipment restrictions, and gameplay mechanics.

Organize equipment families and scaling profiles around mechanical purpose.
Evaluate each family across the classes, specializations, and playstyles that
can use it. Preserve distinct advantages and tradeoffs, and check whether a
new option would obsolete an existing one or introduce unnecessary power
creep. Keep equipment progression accessible and coherent as players change
roles or continue with their preferred playstyle.

**Every path deserves a legacy.**

## Technical requirements

- Target AzerothCore WotLK 3.3.5a with playerbots and mod-individual-xp. Use native client assets for foundational gameplay and prefer existing server APIs. Optional enhancements follow the progressive client enhancement requirements below.
- Preserve all five merchants, their stable identifiers, exact inventory and world dependencies. Provide global, merchant, category, collection and individual item acquisition controls. Existing ownership and equipment rights survive settings changes.
- Support preserved prices and native extended costs first. Evaluate free merchandise, global and merchant multipliers, fixed gold prices, category and item rules, and heirloom-specific currency requirements. Each enabled mode must agree with the client display and server validation and prevent purchase/resale profit.
- Support native, retail-inspired, historical and Wayfarer-exclusive heirloom collections, equipment categories, individual overrides and configurable XP. Audit collection coverage before making completeness claims.
- Prefer native DBC scaling. Support bounds, profiles and item overrides with global and category factors and independent attribute, armor, block, weapon damage and spell power factors where supported.
- Resolve settings at startup. Keep equipment processing deterministic and symmetric, with no database queries or shared template mutations during gameplay.
- Support repeatable fresh install and adoption with collision checks, scoped writes and transactions where supported. Protect existing items and unrelated world data.

## Progressive client enhancement

- Verify foundational gameplay, equipment progression, merchant access, and existing character progression on a clean, unmodified 3.3.5a client.
- Identify and independently configure features that require a Lua addon or supplemental client data archive. Verify baseline access with those features enabled and with their client components absent.
- Keep mechanics, equipment calculations, acquisition, eligibility, and character state server-authoritative in every mode.
- Document supported versions, installation, removal, and coexistence with compatible modifications. Verify that removing each enhancement preserves baseline access and character progression.

## Immersive interaction

- Keep information from an NPC conversation in its native interaction window wherever practical. Provide detailed chat reports as an explicit choice and preserve independent inspection commands.
- Prioritize readable pages, relevant context, clear navigation, and recovery from stale selections. Keep player-specific results isolated, including when multiple adventurers consult the same NPC.
