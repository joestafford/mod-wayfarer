# Equipment recommendations

The Gear Sage and `.wayfarer recommend` use the same candidate filter,
relevance logic and deterministic ordering. This refinement keeps the
existing weights and stat formulas. It changes which details players see
first and how they reach those details.

1. Select a mechanical goal. The goal represents the player's choice,
   including unconventional priorities for their class.
2. Consider public Keeper armor that matches an eligible single slot and
   the player's learned armor proficiency. Administrative test items are
   excluded. Future options obey the existing configuration.
3. Order eligible-now candidates first, then sort by the number of relevant
   positive stat channels (or the item XP contribution for leveling), with
   entry ID breaking ties. The list is bounded by the configured maximum.
4. Open an item's in-window details for the matching stats, acquisition
   source and current equipment requirements. Compare it with the piece
   already in that slot where enabled. Signed stat deltas show gains and
   losses. Armor, XP and speed or block values appear when applicable.

A low-level Feral Druid may favor stamina and agility for solo durability.
A Paladin can seek a hybrid of healing and survivability, and a Warrior may
choose threat over mitigation. These are test scenarios, and the eligible
catalog can have gaps. Recommendations preserve player choice and make no
claim about complete loadouts or simulated character performance.

See [Gear Sage](GEAR_SAGE.md) for goal names, configuration and interaction
limits. Use the [acceptance matrix](ACCEPTANCE_TESTS.md#phase-7b2a2-sage-conversation-and-appearance)
to validate the same choices in gossip and chat.

In the experimental ordinary dialogue profile, the explanation and gaps
are dialogue text. Item names remain selectable when they open an item
page. Changing a goal regenerates the explanation and alternatives without
changing the ranking or scaling rules.

The Sage labels the selected goal as **Your chosen path**. The current
goal menu combines activity, role, and priority where applicable into a
single choice. The dialogue reflects that choice and does not infer
additional preferences. Recommendations retain their existing ranking.
