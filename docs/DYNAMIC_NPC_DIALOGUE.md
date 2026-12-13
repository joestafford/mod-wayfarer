# Dynamic NPC dialogue

Phase 7B.2A.3 is an opt-in native-client protocol experiment. The owner confirmed the Haramad appearance and initial ordinary-text
presentation on the stock client. Formatting and broader interaction checks
remain open.

## Pinned protocol

AzerothCore's `PlayerMenu::SendGossipMenu` sends `SMSG_GOSSIP_MESSAGE`
(0x17D). The packet includes the NPC GUID, menu ID, NPC text ID, separately
serialized options, and quests. The body is referenced by ID. When the
client requests it, `CMSG_NPC_TEXT_QUERY` (0x17F) carries the text ID and
speaker GUID. `WorldSession::HandleNpcTextQueryOpcode` replies with
`SMSG_NPC_TEXT_UPDATE` (0x180), echoing the ID and eight alternatives.
Each alternative has a probability, two NUL-terminated strings, a language
value, and three pairs of emote timings and IDs. The prototype uses a
single weighted alternative with identical text for both variants.

The native `npc_text` schema supports eight pairs of UTF-8 text variants,
broadcast text IDs, weights, language and emotes. ObjectMgr loads these
into shared storage. The normal handler applies broadcast text and
`npc_text_locale` lookup. Dynamic Sage text uses the current English
formatters and does not participate in that database localization path.
The database's LONGTEXT field does not establish a client display limit.

## Decision

| Approach | Finding |
|---|---|
| Existing scripting API | The pinned gossip helpers accept a text ID and dynamic option labels. No existing helper supplies a private body to the subsequent NPC text query. |
| Module-only packet | A direct update packet would depend on client packet ordering, unsolicited updates and cache behavior. The normal query path would still look up the ID in shared storage. |
| Generic core extension | The Enhanced patch attaches one bounded body to the active PlayerMenu. The normal query/response path serves it after validating the requested ID, current speaker and NPC interactability. |
| Native fallback | Standard builds, disabled experiments and rejected bodies use short information rows plus actions. The native option icon is a visual aid only, and fallback information rows are selectable. |

The patch lives in the disposable core build. It changes player menu and NPC
text handling only. The packet handler is scheduled with world-thread
gossip selection to validate the current interaction. Existing static
NPC text retains the database path. Issued IDs avoid loaded static records.
There are no new SQL tables, shared body records or client dependencies.

## Lifecycle and caching

Send the menu first with a freshly allocated ID. Serve the body on the
matching query. Retries for the same active page return the same body.
The ID space is finite (0x00D00000 through 0x00EFFFFF), with a process-wide
sequence and a randomized start after restart. Long-running wraparound or
a restarted process can eventually reuse an ID. Cache capacity, persistence,
query behavior, wrapping, and scrolling on the unmodified client require
manual verification. No preemptive packet or cache deletion is required by
the implementation.

Only one body of up to 1,024 bytes is held per PlayerMenu. Server-side menu
replacement, menu clearing, close, and session destruction invalidate it.
The query checks that the NPC can still be interacted with, rejecting
out-of-range and despawned speakers. A client-only window close can leave
the latest bounded snapshot until the next server-side menu transition.
Unexpected or stale dynamic queries receive no body. Other sessions have
their own PlayerMenu and cannot retrieve another session's body.

The module's reusable dialogue model assembles heading, introduction and
information separately from server-owned action rows and navigation context.
Sage inspection and comparison share the authoritative calculations with
chat, and both presentation modes use the same recommendation results.
Pages use plain line breaks with small information sections. Long bodies
fall back intact to the option-row display. The server cap is an engineering
budget, not a verified client layout limit.

## Local validation

Use the `gear-sage-dialogue` profile with the Enhanced patch. The normal
`gear-sage` profile disables the experiment, providing a restart-only
fallback. See the [manual test sequence](ACCEPTANCE_TESTS.md#phase-7b2a3-native-dialogue)
for updating bodies without restarting or clearing the client cache.
An optional future addon can offer richer formatting and accessibility
without changing the calculation or recommendation services.

## Presentation standards

The project owner confirmed the Haramad appearance and ordinary,
non-clickable informational bodies in the unmodified client. This is
initial human-client acceptance. Exhaustive cache behavior, concurrent
players, equipment lifecycle and generalized attribute mechanics remain
open.

Use plain headings, one value per line, and a blank line between the
heading and body. Keep related values together and put the item name and
page number on each equipment detail page. Use explicit plus or minus signs
for changes and separate increases from decreases. Relevance depends on
the adventurer's goal. Omit irrelevant fields and identify unknown results
where the player needs them. Keep detailed technical information in the
optional chat report.

The pinned packet writer transmits ordinary text bytes, including literal
line feeds. It supplies no markup or layout contract. The renderer uses
no color escapes, emphasis markup, tabs, fixed-width tables or rich links.
Blank-line appearance, automatic wrapping, long UTF-8 names, scrolling,
and how much text fits above the options are stock-client layout checks.
The 1,024-byte transport budget bounds the server body and does not
establish a practical client reading limit. Equipment sections have at
most six content lines per page. Localization of the new English wording
remains future work.

The owner's follow-up playtest also approved the refined layout and
readability in Phase 7B.2A.4. The accepted presentation is the local
baseline for subsequent attribute testing. Broader multiplayer and cache
acceptance remain separate.
