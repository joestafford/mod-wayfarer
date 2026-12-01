# Reference merchant catalog

Verified November 30, 2026 against the reconciled reference world export.

| NPC ID | Name | Role | Native | Custom | Total |
|---:|---|---|---:|---:|---:|
| 900001 | Keeper of Legacies | Heirlooms | 38 | 33 | 71 |
| 900002 | Wayfarer's Quartermaster | Adventuring supplies | 37 | 0 | 37 |
| 900003 | Wayfarer's Artisan | Profession supplies | 31 | 0 | 31 |
| 900004 | Wayfarer's Stablekeeper | Mounts and companions | 101 | 0 | 101 |
| 900005 | Expedition Provisioner | Expedition supplies | 71 | 0 | 71 |
| | Total | | 278 | 33 | 311 |

The Keeper retains all 38 original WotLK heirlooms and offers all 33 exported custom item templates. The Expedition Provisioner has 71 verified offers. Any additions require evidence.

Each merchant has one spawn and one model assignment. All five are stationary ethereals at level 80, faction 35, with `npcflag=128`, `unit_class=1` and `unit_flags=2`. All 311 vendor rows use zero stock limit, restock interval and extended cost. The curated [baseline](../data/baseline/2026-11-30.json) preserves each row, including vendor slots, display IDs, spawn GUIDs and coordinates.
