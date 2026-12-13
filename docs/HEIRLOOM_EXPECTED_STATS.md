# Expected custom heirloom modifiers

The tables give raw per-item modifiers at the AzerothCore development pin
`45aabaa60ce2ec7f545a01ca5f5cc85ebcc958b8`. They use
`ScalingStatDistribution.dbc` and `ScalingStatValues.dbc` from the extracted client
data and the scoped item templates. Regenerate from the module root:

```bash
python3 tools/report_expected_heirloom_stats.py reference/wayfarer-export \
  ../azerothcore-wotlk/env/dist/bin/dbc > docs/HEIRLOOM_EXPECTED_STATS.md
```

The core clamps the DBC row to the distribution cap, chooses the first supported
budget and armor bits in its native priority order, and divides each
`budget × weight` by 10,000 using integer truncation. Zero values contribute
nothing. The first-nonzero figures scan every level through 80. A separate
spell-power mask is added when present. Spell 57353 has nominal 10% kill/quest
XP and 71354 has nominal 5%. Their actual stacking is a gameplay test.

Shield armor and block are the Enhanced profile values with 1.000× multipliers
and a 1–80 clamp. Each is interpolated separately and rounded to nearest,
with ties upward. Native shield attributes use the 262144 DBC budget. Shields
have no XP spell. With scaling disabled, installed shields have 100 raw armor
and 2 raw block at every level.

These are predictions at the server modifier boundary. Armor and block on the
character sheet include base stats, strength, talents and auras. Tooltip
rendering can omit zero attributes or show static shield values. A Restwow
client retest at level 9 showed custom SQL heirloom attributes. Numerical
verification of equipped-character deltas remains required.

## 910000 — Tattered Dreadmist Mask

Distribution 336, cap 80, mask `0x100008` (1048584). Static armor / block 3 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 1), Stamina 3997/10000 (level 1), Intellect 3997/10000 (level 1), Spirit 5259/10000 (level 1).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 13 | 0 | 1 | 1 | 1 | 1 |
| 2 | 3 | 16 | 0 | 1 | 1 | 1 | 1 |
| 3 | 4 | 17 | 0 | 2 | 1 | 1 | 2 |
| 4 | 4 | 19 | 0 | 2 | 1 | 1 | 2 |
| 5 | 5 | 21 | 0 | 3 | 1 | 1 | 2 |
| 6 | 5 | 23 | 0 | 3 | 1 | 1 | 2 |
| 7 | 6 | 25 | 0 | 3 | 2 | 2 | 3 |
| 8 | 7 | 27 | 0 | 4 | 2 | 2 | 3 |
| 9 | 7 | 29 | 0 | 4 | 2 | 2 | 3 |
| 10 | 8 | 31 | 0 | 4 | 3 | 3 | 4 |
| 20 | 14 | 43 | 0 | 8 | 5 | 5 | 7 |
| 30 | 20 | 51 | 0 | 12 | 7 | 7 | 10 |
| 40 | 26 | 65 | 0 | 15 | 10 | 10 | 13 |
| 50 | 31 | 79 | 0 | 19 | 12 | 12 | 16 |
| 60 | 49 | 117 | 0 | 30 | 19 | 19 | 25 |
| 70 | 90 | 221 | 0 | 55 | 35 | 35 | 47 |
| 80 | 131 | 280 | 0 | 80 | 52 | 52 | 68 |

## 910001 — Stained Shadowcraft Cap

Distribution 335, cap 80, mask `0x200008` (2097160). Static armor / block 19 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Attack power 10518/10000 (level 1), Stamina 7888/10000 (level 1), Hit rating 5259/10000 (level 1).

| Level | Budget | Armor | Block | Attack power | Stamina | Hit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 3 | 2 | 1 |
| 2 | 3 | 47 | 0 | 3 | 2 | 1 |
| 3 | 4 | 52 | 0 | 4 | 3 | 2 |
| 4 | 4 | 56 | 0 | 4 | 3 | 2 |
| 5 | 5 | 60 | 0 | 5 | 3 | 2 |
| 6 | 5 | 64 | 0 | 5 | 3 | 2 |
| 7 | 6 | 68 | 0 | 6 | 4 | 3 |
| 8 | 7 | 72 | 0 | 7 | 5 | 3 |
| 9 | 7 | 75 | 0 | 7 | 5 | 3 |
| 10 | 8 | 76 | 0 | 8 | 6 | 4 |
| 20 | 14 | 95 | 0 | 14 | 11 | 7 |
| 30 | 20 | 112 | 0 | 21 | 15 | 10 |
| 40 | 26 | 133 | 0 | 27 | 20 | 13 |
| 50 | 31 | 157 | 0 | 32 | 24 | 16 |
| 60 | 49 | 225 | 0 | 51 | 38 | 25 |
| 70 | 90 | 416 | 0 | 94 | 70 | 47 |
| 80 | 131 | 527 | 0 | 137 | 103 | 68 |

## 910002 — Preened Tribal War Feathers

Distribution 334, cap 80, mask `0x200008` (2097160). Static armor / block 19 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 1), Stamina 3997/10000 (level 1), Intellect 3997/10000 (level 1), Spirit 5259/10000 (level 1).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 1 | 1 | 1 | 1 |
| 2 | 3 | 47 | 0 | 1 | 1 | 1 | 1 |
| 3 | 4 | 52 | 0 | 2 | 1 | 1 | 2 |
| 4 | 4 | 56 | 0 | 2 | 1 | 1 | 2 |
| 5 | 5 | 60 | 0 | 3 | 1 | 1 | 2 |
| 6 | 5 | 64 | 0 | 3 | 1 | 1 | 2 |
| 7 | 6 | 68 | 0 | 3 | 2 | 2 | 3 |
| 8 | 7 | 72 | 0 | 4 | 2 | 2 | 3 |
| 9 | 7 | 75 | 0 | 4 | 2 | 2 | 3 |
| 10 | 8 | 76 | 0 | 4 | 3 | 3 | 4 |
| 20 | 14 | 95 | 0 | 8 | 5 | 5 | 7 |
| 30 | 20 | 112 | 0 | 12 | 7 | 7 | 10 |
| 40 | 26 | 133 | 0 | 15 | 10 | 10 | 13 |
| 50 | 31 | 157 | 0 | 19 | 12 | 12 | 16 |
| 60 | 49 | 225 | 0 | 30 | 19 | 19 | 25 |
| 70 | 90 | 416 | 0 | 55 | 35 | 35 | 47 |
| 80 | 131 | 527 | 0 | 80 | 52 | 52 | 68 |

## 910003 — Tarnished Raging Berserker's Helm

Distribution 331, cap 80, mask `0x400008` (4194312). Static armor / block 30 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Attack power 10518/10000 (level 1), Agility 5258/10000 (level 1), Stamina 5259/10000 (level 1), Intellect 3506/10000 (level 1).

| Level | Budget | Armor | Block | Attack power | Agility | Stamina | Intellect |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 3 | 1 | 1 | 1 |
| 2 | 3 | 47 | 0 | 3 | 1 | 1 | 1 |
| 3 | 4 | 52 | 0 | 4 | 2 | 2 | 1 |
| 4 | 4 | 56 | 0 | 4 | 2 | 2 | 1 |
| 5 | 5 | 60 | 0 | 5 | 2 | 2 | 1 |
| 6 | 5 | 64 | 0 | 5 | 2 | 2 | 1 |
| 7 | 6 | 68 | 0 | 6 | 3 | 3 | 2 |
| 8 | 7 | 72 | 0 | 7 | 3 | 3 | 2 |
| 9 | 7 | 75 | 0 | 7 | 3 | 3 | 2 |
| 10 | 8 | 76 | 0 | 8 | 4 | 4 | 2 |
| 20 | 14 | 95 | 0 | 14 | 7 | 7 | 4 |
| 30 | 20 | 112 | 0 | 21 | 10 | 10 | 7 |
| 40 | 26 | 273 | 0 | 27 | 13 | 13 | 9 |
| 50 | 31 | 328 | 0 | 32 | 16 | 16 | 10 |
| 60 | 49 | 491 | 0 | 51 | 25 | 25 | 17 |
| 70 | 90 | 927 | 0 | 94 | 47 | 47 | 31 |
| 80 | 131 | 1171 | 0 | 137 | 68 | 68 | 45 |

## 910004 — Mystical Coif of Elements

Distribution 332, cap 80, mask `0x400008` (4194312). Static armor / block 30 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 1), Stamina 3997/10000 (level 1), Intellect 3997/10000 (level 1), Mana per 5 seconds 2629/10000 (level 3).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Mana per 5 seconds |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 1 | 1 | 1 | 0 |
| 2 | 3 | 47 | 0 | 1 | 1 | 1 | 0 |
| 3 | 4 | 52 | 0 | 2 | 1 | 1 | 1 |
| 4 | 4 | 56 | 0 | 2 | 1 | 1 | 1 |
| 5 | 5 | 60 | 0 | 3 | 1 | 1 | 1 |
| 6 | 5 | 64 | 0 | 3 | 1 | 1 | 1 |
| 7 | 6 | 68 | 0 | 3 | 2 | 2 | 1 |
| 8 | 7 | 72 | 0 | 4 | 2 | 2 | 1 |
| 9 | 7 | 75 | 0 | 4 | 2 | 2 | 1 |
| 10 | 8 | 76 | 0 | 4 | 3 | 3 | 2 |
| 20 | 14 | 95 | 0 | 8 | 5 | 5 | 3 |
| 30 | 20 | 112 | 0 | 12 | 7 | 7 | 5 |
| 40 | 26 | 273 | 0 | 15 | 10 | 10 | 6 |
| 50 | 31 | 328 | 0 | 19 | 12 | 12 | 8 |
| 60 | 49 | 491 | 0 | 30 | 19 | 19 | 12 |
| 70 | 90 | 927 | 0 | 55 | 35 | 35 | 23 |
| 80 | 131 | 1171 | 0 | 80 | 52 | 52 | 34 |

## 910005 — Polished Helm of Valor

Distribution 333, cap 80, mask `0x800008` (8388616). Static armor / block 45 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Strength 5996/10000 (level 1), Stamina 5996/10000 (level 1), Crit rating 5258/10000 (level 1).

| Level | Budget | Armor | Block | Strength | Stamina | Crit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 85 | 0 | 1 | 1 | 1 |
| 2 | 3 | 93 | 0 | 1 | 1 | 1 |
| 3 | 4 | 101 | 0 | 2 | 2 | 2 |
| 4 | 4 | 111 | 0 | 2 | 2 | 2 |
| 5 | 5 | 119 | 0 | 2 | 2 | 2 |
| 6 | 5 | 127 | 0 | 2 | 2 | 2 |
| 7 | 6 | 135 | 0 | 3 | 3 | 3 |
| 8 | 7 | 143 | 0 | 4 | 4 | 3 |
| 9 | 7 | 151 | 0 | 4 | 4 | 3 |
| 10 | 8 | 159 | 0 | 4 | 4 | 4 |
| 20 | 14 | 201 | 0 | 8 | 8 | 7 |
| 30 | 20 | 235 | 0 | 11 | 11 | 10 |
| 40 | 26 | 480 | 0 | 15 | 15 | 13 |
| 50 | 31 | 577 | 0 | 18 | 18 | 16 |
| 60 | 49 | 873 | 0 | 29 | 29 | 25 |
| 70 | 90 | 1656 | 0 | 53 | 53 | 47 |
| 80 | 131 | 2093 | 0 | 78 | 78 | 68 |

## 910006 — Pristine Lightforge Helm

Distribution 301, cap 80, mask `0x800008` (8388616). Static armor / block 45 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 5200/10000 (level 1), Stamina 6666/10000 (level 1), Mana per 5 seconds 1776/10000 (level 7), Resilience rating 4444/10000 (level 1).

| Level | Budget | Armor | Block | Spell power | Stamina | Mana per 5 seconds | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 85 | 0 | 1 | 1 | 0 | 1 |
| 2 | 3 | 93 | 0 | 1 | 1 | 0 | 1 |
| 3 | 4 | 101 | 0 | 2 | 2 | 0 | 1 |
| 4 | 4 | 111 | 0 | 2 | 2 | 0 | 1 |
| 5 | 5 | 119 | 0 | 2 | 3 | 0 | 2 |
| 6 | 5 | 127 | 0 | 2 | 3 | 0 | 2 |
| 7 | 6 | 135 | 0 | 3 | 3 | 1 | 2 |
| 8 | 7 | 143 | 0 | 3 | 4 | 1 | 3 |
| 9 | 7 | 151 | 0 | 3 | 4 | 1 | 3 |
| 10 | 8 | 159 | 0 | 4 | 5 | 1 | 3 |
| 20 | 14 | 201 | 0 | 7 | 9 | 2 | 6 |
| 30 | 20 | 235 | 0 | 10 | 13 | 3 | 8 |
| 40 | 26 | 480 | 0 | 13 | 17 | 4 | 11 |
| 50 | 31 | 577 | 0 | 16 | 20 | 5 | 13 |
| 60 | 49 | 873 | 0 | 25 | 32 | 8 | 21 |
| 70 | 90 | 1656 | 0 | 46 | 59 | 15 | 39 |
| 80 | 131 | 2093 | 0 | 68 | 87 | 23 | 58 |

## 910007 — Burnished Helm of Might

Distribution 300, cap 80, mask `0x800008` (8388616). Static armor / block 45 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Strength 5259/10000 (level 1), Stamina 7888/10000 (level 1), Resilience rating 5258/10000 (level 1).

| Level | Budget | Armor | Block | Strength | Stamina | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 85 | 0 | 1 | 2 | 1 |
| 2 | 3 | 93 | 0 | 1 | 2 | 1 |
| 3 | 4 | 101 | 0 | 2 | 3 | 2 |
| 4 | 4 | 111 | 0 | 2 | 3 | 2 |
| 5 | 5 | 119 | 0 | 2 | 3 | 2 |
| 6 | 5 | 127 | 0 | 2 | 3 | 2 |
| 7 | 6 | 135 | 0 | 3 | 4 | 3 |
| 8 | 7 | 143 | 0 | 3 | 5 | 3 |
| 9 | 7 | 151 | 0 | 3 | 5 | 3 |
| 10 | 8 | 159 | 0 | 4 | 6 | 4 |
| 20 | 14 | 201 | 0 | 7 | 11 | 7 |
| 30 | 20 | 235 | 0 | 10 | 15 | 10 |
| 40 | 26 | 480 | 0 | 13 | 20 | 13 |
| 50 | 31 | 577 | 0 | 16 | 24 | 16 |
| 60 | 49 | 873 | 0 | 25 | 38 | 25 |
| 70 | 90 | 1656 | 0 | 47 | 70 | 47 |
| 80 | 131 | 2093 | 0 | 68 | 103 | 68 |

## 910100 — Tattered Dreadmist Leggings

Distribution 336, cap 80, mask `0x100008` (1048584). Static armor / block 3 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 1), Stamina 3997/10000 (level 1), Intellect 3997/10000 (level 1), Spirit 5259/10000 (level 1).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 13 | 0 | 1 | 1 | 1 | 1 |
| 2 | 3 | 16 | 0 | 1 | 1 | 1 | 1 |
| 3 | 4 | 17 | 0 | 2 | 1 | 1 | 2 |
| 4 | 4 | 19 | 0 | 2 | 1 | 1 | 2 |
| 5 | 5 | 21 | 0 | 3 | 1 | 1 | 2 |
| 6 | 5 | 23 | 0 | 3 | 1 | 1 | 2 |
| 7 | 6 | 25 | 0 | 3 | 2 | 2 | 3 |
| 8 | 7 | 27 | 0 | 4 | 2 | 2 | 3 |
| 9 | 7 | 29 | 0 | 4 | 2 | 2 | 3 |
| 10 | 8 | 31 | 0 | 4 | 3 | 3 | 4 |
| 20 | 14 | 43 | 0 | 8 | 5 | 5 | 7 |
| 30 | 20 | 51 | 0 | 12 | 7 | 7 | 10 |
| 40 | 26 | 65 | 0 | 15 | 10 | 10 | 13 |
| 50 | 31 | 79 | 0 | 19 | 12 | 12 | 16 |
| 60 | 49 | 117 | 0 | 30 | 19 | 19 | 25 |
| 70 | 90 | 221 | 0 | 55 | 35 | 35 | 47 |
| 80 | 131 | 280 | 0 | 80 | 52 | 52 | 68 |

## 910101 — Stained Shadowcraft Pants

Distribution 335, cap 80, mask `0x200008` (2097160). Static armor / block 19 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Attack power 10518/10000 (level 1), Stamina 7888/10000 (level 1), Hit rating 5259/10000 (level 1).

| Level | Budget | Armor | Block | Attack power | Stamina | Hit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 3 | 2 | 1 |
| 2 | 3 | 47 | 0 | 3 | 2 | 1 |
| 3 | 4 | 52 | 0 | 4 | 3 | 2 |
| 4 | 4 | 56 | 0 | 4 | 3 | 2 |
| 5 | 5 | 60 | 0 | 5 | 3 | 2 |
| 6 | 5 | 64 | 0 | 5 | 3 | 2 |
| 7 | 6 | 68 | 0 | 6 | 4 | 3 |
| 8 | 7 | 72 | 0 | 7 | 5 | 3 |
| 9 | 7 | 75 | 0 | 7 | 5 | 3 |
| 10 | 8 | 76 | 0 | 8 | 6 | 4 |
| 20 | 14 | 95 | 0 | 14 | 11 | 7 |
| 30 | 20 | 112 | 0 | 21 | 15 | 10 |
| 40 | 26 | 133 | 0 | 27 | 20 | 13 |
| 50 | 31 | 157 | 0 | 32 | 24 | 16 |
| 60 | 49 | 225 | 0 | 51 | 38 | 25 |
| 70 | 90 | 416 | 0 | 94 | 70 | 47 |
| 80 | 131 | 527 | 0 | 137 | 103 | 68 |

## 910102 — Preened Wildfeather Leggings

Distribution 334, cap 80, mask `0x200008` (2097160). Static armor / block 19 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 1), Stamina 3997/10000 (level 1), Intellect 3997/10000 (level 1), Spirit 5259/10000 (level 1).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 1 | 1 | 1 | 1 |
| 2 | 3 | 47 | 0 | 1 | 1 | 1 | 1 |
| 3 | 4 | 52 | 0 | 2 | 1 | 1 | 2 |
| 4 | 4 | 56 | 0 | 2 | 1 | 1 | 2 |
| 5 | 5 | 60 | 0 | 3 | 1 | 1 | 2 |
| 6 | 5 | 64 | 0 | 3 | 1 | 1 | 2 |
| 7 | 6 | 68 | 0 | 3 | 2 | 2 | 3 |
| 8 | 7 | 72 | 0 | 4 | 2 | 2 | 3 |
| 9 | 7 | 75 | 0 | 4 | 2 | 2 | 3 |
| 10 | 8 | 76 | 0 | 4 | 3 | 3 | 4 |
| 20 | 14 | 95 | 0 | 8 | 5 | 5 | 7 |
| 30 | 20 | 112 | 0 | 12 | 7 | 7 | 10 |
| 40 | 26 | 133 | 0 | 15 | 10 | 10 | 13 |
| 50 | 31 | 157 | 0 | 19 | 12 | 12 | 16 |
| 60 | 49 | 225 | 0 | 30 | 19 | 19 | 25 |
| 70 | 90 | 416 | 0 | 55 | 35 | 35 | 47 |
| 80 | 131 | 527 | 0 | 80 | 52 | 52 | 68 |

## 910103 — Champion's Deathdealer Leggings

Distribution 331, cap 80, mask `0x400008` (4194312). Static armor / block 30 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Attack power 10518/10000 (level 1), Agility 5258/10000 (level 1), Stamina 5259/10000 (level 1), Intellect 3506/10000 (level 1).

| Level | Budget | Armor | Block | Attack power | Agility | Stamina | Intellect |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 3 | 1 | 1 | 1 |
| 2 | 3 | 47 | 0 | 3 | 1 | 1 | 1 |
| 3 | 4 | 52 | 0 | 4 | 2 | 2 | 1 |
| 4 | 4 | 56 | 0 | 4 | 2 | 2 | 1 |
| 5 | 5 | 60 | 0 | 5 | 2 | 2 | 1 |
| 6 | 5 | 64 | 0 | 5 | 2 | 2 | 1 |
| 7 | 6 | 68 | 0 | 6 | 3 | 3 | 2 |
| 8 | 7 | 72 | 0 | 7 | 3 | 3 | 2 |
| 9 | 7 | 75 | 0 | 7 | 3 | 3 | 2 |
| 10 | 8 | 76 | 0 | 8 | 4 | 4 | 2 |
| 20 | 14 | 95 | 0 | 14 | 7 | 7 | 4 |
| 30 | 20 | 112 | 0 | 21 | 10 | 10 | 7 |
| 40 | 26 | 273 | 0 | 27 | 13 | 13 | 9 |
| 50 | 31 | 328 | 0 | 32 | 16 | 16 | 10 |
| 60 | 49 | 491 | 0 | 51 | 25 | 25 | 17 |
| 70 | 90 | 927 | 0 | 94 | 47 | 47 | 31 |
| 80 | 131 | 1171 | 0 | 137 | 68 | 68 | 45 |

## 910104 — Mystical Kilt of Elements

Distribution 332, cap 80, mask `0x400008` (4194312). Static armor / block 30 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 1), Stamina 3997/10000 (level 1), Intellect 3997/10000 (level 1), Mana per 5 seconds 2629/10000 (level 3).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Mana per 5 seconds |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 43 | 0 | 1 | 1 | 1 | 0 |
| 2 | 3 | 47 | 0 | 1 | 1 | 1 | 0 |
| 3 | 4 | 52 | 0 | 2 | 1 | 1 | 1 |
| 4 | 4 | 56 | 0 | 2 | 1 | 1 | 1 |
| 5 | 5 | 60 | 0 | 3 | 1 | 1 | 1 |
| 6 | 5 | 64 | 0 | 3 | 1 | 1 | 1 |
| 7 | 6 | 68 | 0 | 3 | 2 | 2 | 1 |
| 8 | 7 | 72 | 0 | 4 | 2 | 2 | 1 |
| 9 | 7 | 75 | 0 | 4 | 2 | 2 | 1 |
| 10 | 8 | 76 | 0 | 4 | 3 | 3 | 2 |
| 20 | 14 | 95 | 0 | 8 | 5 | 5 | 3 |
| 30 | 20 | 112 | 0 | 12 | 7 | 7 | 5 |
| 40 | 26 | 273 | 0 | 15 | 10 | 10 | 6 |
| 50 | 31 | 328 | 0 | 19 | 12 | 12 | 8 |
| 60 | 49 | 491 | 0 | 30 | 19 | 19 | 12 |
| 70 | 90 | 927 | 0 | 55 | 35 | 35 | 23 |
| 80 | 131 | 1171 | 0 | 80 | 52 | 52 | 34 |

## 910105 — Polished Legplates of Valor

Distribution 333, cap 80, mask `0x800008` (8388616). Static armor / block 45 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Strength 5996/10000 (level 1), Stamina 5996/10000 (level 1), Crit rating 5258/10000 (level 1).

| Level | Budget | Armor | Block | Strength | Stamina | Crit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 85 | 0 | 1 | 1 | 1 |
| 2 | 3 | 93 | 0 | 1 | 1 | 1 |
| 3 | 4 | 101 | 0 | 2 | 2 | 2 |
| 4 | 4 | 111 | 0 | 2 | 2 | 2 |
| 5 | 5 | 119 | 0 | 2 | 2 | 2 |
| 6 | 5 | 127 | 0 | 2 | 2 | 2 |
| 7 | 6 | 135 | 0 | 3 | 3 | 3 |
| 8 | 7 | 143 | 0 | 4 | 4 | 3 |
| 9 | 7 | 151 | 0 | 4 | 4 | 3 |
| 10 | 8 | 159 | 0 | 4 | 4 | 4 |
| 20 | 14 | 201 | 0 | 8 | 8 | 7 |
| 30 | 20 | 235 | 0 | 11 | 11 | 10 |
| 40 | 26 | 480 | 0 | 15 | 15 | 13 |
| 50 | 31 | 577 | 0 | 18 | 18 | 16 |
| 60 | 49 | 873 | 0 | 29 | 29 | 25 |
| 70 | 90 | 1656 | 0 | 53 | 53 | 47 |
| 80 | 131 | 2093 | 0 | 78 | 78 | 68 |

## 910106 — Pristine Lightforge Legplates

Distribution 301, cap 80, mask `0x800008` (8388616). Static armor / block 45 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Spell power 5200/10000 (level 1), Stamina 6666/10000 (level 1), Mana per 5 seconds 1776/10000 (level 7), Resilience rating 4444/10000 (level 1).

| Level | Budget | Armor | Block | Spell power | Stamina | Mana per 5 seconds | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 85 | 0 | 1 | 1 | 0 | 1 |
| 2 | 3 | 93 | 0 | 1 | 1 | 0 | 1 |
| 3 | 4 | 101 | 0 | 2 | 2 | 0 | 1 |
| 4 | 4 | 111 | 0 | 2 | 2 | 0 | 1 |
| 5 | 5 | 119 | 0 | 2 | 3 | 0 | 2 |
| 6 | 5 | 127 | 0 | 2 | 3 | 0 | 2 |
| 7 | 6 | 135 | 0 | 3 | 3 | 1 | 2 |
| 8 | 7 | 143 | 0 | 3 | 4 | 1 | 3 |
| 9 | 7 | 151 | 0 | 3 | 4 | 1 | 3 |
| 10 | 8 | 159 | 0 | 4 | 5 | 1 | 3 |
| 20 | 14 | 201 | 0 | 7 | 9 | 2 | 6 |
| 30 | 20 | 235 | 0 | 10 | 13 | 3 | 8 |
| 40 | 26 | 480 | 0 | 13 | 17 | 4 | 11 |
| 50 | 31 | 577 | 0 | 16 | 20 | 5 | 13 |
| 60 | 49 | 873 | 0 | 25 | 32 | 8 | 21 |
| 70 | 90 | 1656 | 0 | 46 | 59 | 15 | 39 |
| 80 | 131 | 2093 | 0 | 68 | 87 | 23 | 58 |

## 910107 — Burnished Legplates of Might

Distribution 300, cap 80, mask `0x800008` (8388616). Static armor / block 45 / 0. XP spell 57353.

Distribution weights and first nonzero levels. Strength 5259/10000 (level 1), Stamina 7888/10000 (level 1), Resilience rating 5258/10000 (level 1).

| Level | Budget | Armor | Block | Strength | Stamina | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 3 | 85 | 0 | 1 | 2 | 1 |
| 2 | 3 | 93 | 0 | 1 | 2 | 1 |
| 3 | 4 | 101 | 0 | 2 | 3 | 2 |
| 4 | 4 | 111 | 0 | 2 | 3 | 2 |
| 5 | 5 | 119 | 0 | 2 | 3 | 2 |
| 6 | 5 | 127 | 0 | 2 | 3 | 2 |
| 7 | 6 | 135 | 0 | 3 | 4 | 3 |
| 8 | 7 | 143 | 0 | 3 | 5 | 3 |
| 9 | 7 | 151 | 0 | 3 | 5 | 3 |
| 10 | 8 | 159 | 0 | 4 | 6 | 4 |
| 20 | 14 | 201 | 0 | 7 | 11 | 7 |
| 30 | 20 | 235 | 0 | 10 | 15 | 10 |
| 40 | 26 | 480 | 0 | 13 | 20 | 13 |
| 50 | 31 | 577 | 0 | 16 | 24 | 16 |
| 60 | 49 | 873 | 0 | 25 | 38 | 25 |
| 70 | 90 | 1656 | 0 | 47 | 70 | 47 |
| 80 | 131 | 2093 | 0 | 68 | 103 | 68 |

## 910200 — Ancient Bloodmoon Cloak

Distribution 16, cap 80, mask `0x80001` (524289). Static armor / block 1 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 1), Stamina 3996/10000 (level 2), Intellect 3997/10000 (level 2), Spirit 5258/10000 (level 1).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 2 | 7 | 0 | 1 | 0 | 0 | 1 |
| 2 | 3 | 8 | 0 | 1 | 1 | 1 | 1 |
| 3 | 3 | 9 | 0 | 1 | 1 | 1 | 1 |
| 4 | 3 | 9 | 0 | 1 | 1 | 1 | 1 |
| 5 | 4 | 11 | 0 | 2 | 1 | 1 | 2 |
| 6 | 4 | 11 | 0 | 2 | 1 | 1 | 2 |
| 7 | 4 | 13 | 0 | 2 | 1 | 1 | 2 |
| 8 | 5 | 13 | 0 | 3 | 1 | 1 | 2 |
| 9 | 5 | 15 | 0 | 3 | 1 | 1 | 2 |
| 10 | 6 | 15 | 0 | 3 | 2 | 2 | 3 |
| 20 | 10 | 21 | 0 | 6 | 3 | 3 | 5 |
| 30 | 15 | 25 | 0 | 9 | 5 | 5 | 7 |
| 40 | 19 | 33 | 0 | 11 | 7 | 7 | 9 |
| 50 | 24 | 39 | 0 | 14 | 9 | 9 | 12 |
| 60 | 37 | 59 | 0 | 22 | 14 | 14 | 19 |
| 70 | 67 | 111 | 0 | 41 | 26 | 26 | 35 |
| 80 | 97 | 140 | 0 | 59 | 38 | 38 | 51 |

## 910201 — Inherited Cape of the Black Baron

Distribution 7, cap 80, mask `0x80001` (524289). Static armor / block 1 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Strength 6666/10000 (level 1), Stamina 6666/10000 (level 1), Crit rating 4445/10000 (level 2).

| Level | Budget | Armor | Block | Strength | Stamina | Crit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 2 | 7 | 0 | 1 | 1 | 0 |
| 2 | 3 | 8 | 0 | 1 | 1 | 1 |
| 3 | 3 | 9 | 0 | 1 | 1 | 1 |
| 4 | 3 | 9 | 0 | 1 | 1 | 1 |
| 5 | 4 | 11 | 0 | 2 | 2 | 1 |
| 6 | 4 | 11 | 0 | 2 | 2 | 1 |
| 7 | 4 | 13 | 0 | 2 | 2 | 1 |
| 8 | 5 | 13 | 0 | 3 | 3 | 2 |
| 9 | 5 | 15 | 0 | 3 | 3 | 2 |
| 10 | 6 | 15 | 0 | 3 | 3 | 2 |
| 20 | 10 | 21 | 0 | 6 | 6 | 4 |
| 30 | 15 | 25 | 0 | 9 | 9 | 6 |
| 40 | 19 | 33 | 0 | 12 | 12 | 8 |
| 50 | 24 | 39 | 0 | 15 | 15 | 10 |
| 60 | 37 | 59 | 0 | 24 | 24 | 16 |
| 70 | 67 | 111 | 0 | 44 | 44 | 29 |
| 80 | 97 | 140 | 0 | 64 | 64 | 43 |

## 910202 — Ripped Sandstorm Cloak

Distribution 10, cap 80, mask `0x80001` (524289). Static armor / block 1 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Attack power 14532/10000 (level 1), Hit rating 4106/10000 (level 2), Stamina 4789/10000 (level 2).

| Level | Budget | Armor | Block | Attack power | Hit rating | Stamina |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 2 | 7 | 0 | 2 | 0 | 0 |
| 2 | 3 | 8 | 0 | 4 | 1 | 1 |
| 3 | 3 | 9 | 0 | 4 | 1 | 1 |
| 4 | 3 | 9 | 0 | 4 | 1 | 1 |
| 5 | 4 | 11 | 0 | 5 | 1 | 1 |
| 6 | 4 | 11 | 0 | 5 | 1 | 1 |
| 7 | 4 | 13 | 0 | 5 | 1 | 1 |
| 8 | 5 | 13 | 0 | 7 | 2 | 2 |
| 9 | 5 | 15 | 0 | 7 | 2 | 2 |
| 10 | 6 | 15 | 0 | 8 | 2 | 2 |
| 20 | 10 | 21 | 0 | 14 | 4 | 4 |
| 30 | 15 | 25 | 0 | 21 | 6 | 7 |
| 40 | 19 | 33 | 0 | 27 | 7 | 9 |
| 50 | 24 | 39 | 0 | 34 | 9 | 11 |
| 60 | 37 | 59 | 0 | 53 | 15 | 17 |
| 70 | 67 | 111 | 0 | 97 | 27 | 32 |
| 80 | 97 | 140 | 0 | 140 | 39 | 46 |

## 910203 — Worn Stoneskin Gargoyle Cape

Distribution 300, cap 80, mask `0x80001` (524289). Static armor / block 1 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Strength 5259/10000 (level 1), Stamina 7888/10000 (level 1), Resilience rating 5258/10000 (level 1).

| Level | Budget | Armor | Block | Strength | Stamina | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 2 | 7 | 0 | 1 | 1 | 1 |
| 2 | 3 | 8 | 0 | 1 | 2 | 1 |
| 3 | 3 | 9 | 0 | 1 | 2 | 1 |
| 4 | 3 | 9 | 0 | 1 | 2 | 1 |
| 5 | 4 | 11 | 0 | 2 | 3 | 2 |
| 6 | 4 | 11 | 0 | 2 | 3 | 2 |
| 7 | 4 | 13 | 0 | 2 | 3 | 2 |
| 8 | 5 | 13 | 0 | 2 | 3 | 2 |
| 9 | 5 | 15 | 0 | 2 | 3 | 2 |
| 10 | 6 | 15 | 0 | 3 | 4 | 3 |
| 20 | 10 | 21 | 0 | 5 | 7 | 5 |
| 30 | 15 | 25 | 0 | 7 | 11 | 7 |
| 40 | 19 | 33 | 0 | 9 | 14 | 9 |
| 50 | 24 | 39 | 0 | 12 | 18 | 12 |
| 60 | 37 | 59 | 0 | 19 | 29 | 19 |
| 70 | 67 | 111 | 0 | 35 | 52 | 35 |
| 80 | 97 | 140 | 0 | 51 | 76 | 51 |

## 910300 — Eternal Amulet of the Redeemed

Distribution 334, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 2), Stamina 3997/10000 (level 5), Intellect 3997/10000 (level 5), Spirit 5259/10000 (level 2).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 3 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 4 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 8 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 9 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 10 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 20 | 8 | 0 | 0 | 4 | 3 | 3 | 4 |
| 30 | 11 | 0 | 0 | 6 | 4 | 4 | 5 |
| 40 | 14 | 0 | 0 | 8 | 5 | 5 | 7 |
| 50 | 18 | 0 | 0 | 11 | 7 | 7 | 9 |
| 60 | 28 | 0 | 0 | 17 | 11 | 11 | 14 |
| 70 | 50 | 0 | 0 | 30 | 19 | 19 | 26 |
| 80 | 73 | 0 | 0 | 44 | 29 | 29 | 38 |

## 910301 — Eternal Emberfury Talisman

Distribution 336, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 2), Stamina 3997/10000 (level 5), Intellect 3997/10000 (level 5), Spirit 5259/10000 (level 2).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 3 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 4 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 8 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 9 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 10 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 20 | 8 | 0 | 0 | 4 | 3 | 3 | 4 |
| 30 | 11 | 0 | 0 | 6 | 4 | 4 | 5 |
| 40 | 14 | 0 | 0 | 8 | 5 | 5 | 7 |
| 50 | 18 | 0 | 0 | 11 | 7 | 7 | 9 |
| 60 | 28 | 0 | 0 | 17 | 11 | 11 | 14 |
| 70 | 50 | 0 | 0 | 30 | 19 | 19 | 26 |
| 80 | 73 | 0 | 0 | 44 | 29 | 29 | 38 |

## 910302 — Eternal Horizon Choker

Distribution 335, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Attack power 10518/10000 (level 1), Stamina 7888/10000 (level 2), Hit rating 5259/10000 (level 2).

| Level | Budget | Armor | Block | Attack power | Stamina | Hit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 1 | 0 | 0 |
| 2 | 2 | 0 | 0 | 2 | 1 | 1 |
| 3 | 2 | 0 | 0 | 2 | 1 | 1 |
| 4 | 2 | 0 | 0 | 2 | 1 | 1 |
| 5 | 3 | 0 | 0 | 3 | 2 | 1 |
| 6 | 3 | 0 | 0 | 3 | 2 | 1 |
| 7 | 3 | 0 | 0 | 3 | 2 | 1 |
| 8 | 4 | 0 | 0 | 4 | 3 | 2 |
| 9 | 4 | 0 | 0 | 4 | 3 | 2 |
| 10 | 4 | 0 | 0 | 4 | 3 | 2 |
| 20 | 8 | 0 | 0 | 8 | 6 | 4 |
| 30 | 11 | 0 | 0 | 11 | 8 | 5 |
| 40 | 14 | 0 | 0 | 14 | 11 | 7 |
| 50 | 18 | 0 | 0 | 18 | 14 | 9 |
| 60 | 28 | 0 | 0 | 29 | 22 | 14 |
| 70 | 50 | 0 | 0 | 52 | 39 | 26 |
| 80 | 73 | 0 | 0 | 76 | 57 | 38 |

## 910303 — Eternal Talisman of Evasion

Distribution 300, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Strength 5259/10000 (level 2), Stamina 7888/10000 (level 2), Resilience rating 5258/10000 (level 2).

| Level | Budget | Armor | Block | Strength | Stamina | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 1 | 1 |
| 3 | 2 | 0 | 0 | 1 | 1 | 1 |
| 4 | 2 | 0 | 0 | 1 | 1 | 1 |
| 5 | 3 | 0 | 0 | 1 | 2 | 1 |
| 6 | 3 | 0 | 0 | 1 | 2 | 1 |
| 7 | 3 | 0 | 0 | 1 | 2 | 1 |
| 8 | 4 | 0 | 0 | 2 | 3 | 2 |
| 9 | 4 | 0 | 0 | 2 | 3 | 2 |
| 10 | 4 | 0 | 0 | 2 | 3 | 2 |
| 20 | 8 | 0 | 0 | 4 | 6 | 4 |
| 30 | 11 | 0 | 0 | 5 | 8 | 5 |
| 40 | 14 | 0 | 0 | 7 | 11 | 7 |
| 50 | 18 | 0 | 0 | 9 | 14 | 9 |
| 60 | 28 | 0 | 0 | 14 | 22 | 14 |
| 70 | 50 | 0 | 0 | 26 | 39 | 26 |
| 80 | 73 | 0 | 0 | 38 | 57 | 38 |

## 910304 — Eternal Will of the Martyr

Distribution 301, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Spell power 5200/10000 (level 2), Stamina 6666/10000 (level 2), Mana per 5 seconds 1776/10000 (level 14), Resilience rating 4444/10000 (level 5).

| Level | Budget | Armor | Block | Spell power | Stamina | Mana per 5 seconds | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 1 | 0 | 0 |
| 3 | 2 | 0 | 0 | 1 | 1 | 0 | 0 |
| 4 | 2 | 0 | 0 | 1 | 1 | 0 | 0 |
| 5 | 3 | 0 | 0 | 1 | 1 | 0 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 0 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 0 | 1 |
| 8 | 4 | 0 | 0 | 2 | 2 | 0 | 1 |
| 9 | 4 | 0 | 0 | 2 | 2 | 0 | 1 |
| 10 | 4 | 0 | 0 | 2 | 2 | 0 | 1 |
| 20 | 8 | 0 | 0 | 4 | 5 | 1 | 3 |
| 30 | 11 | 0 | 0 | 5 | 7 | 1 | 4 |
| 40 | 14 | 0 | 0 | 7 | 9 | 2 | 6 |
| 50 | 18 | 0 | 0 | 9 | 11 | 3 | 7 |
| 60 | 28 | 0 | 0 | 14 | 18 | 4 | 12 |
| 70 | 50 | 0 | 0 | 26 | 33 | 8 | 22 |
| 80 | 73 | 0 | 0 | 37 | 48 | 12 | 32 |

## 910305 — Eternal Woven Ivy Necklace

Distribution 333, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Strength 5996/10000 (level 2), Stamina 5996/10000 (level 2), Crit rating 5258/10000 (level 2).

| Level | Budget | Armor | Block | Strength | Stamina | Crit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 1 | 1 |
| 3 | 2 | 0 | 0 | 1 | 1 | 1 |
| 4 | 2 | 0 | 0 | 1 | 1 | 1 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 |
| 8 | 4 | 0 | 0 | 2 | 2 | 2 |
| 9 | 4 | 0 | 0 | 2 | 2 | 2 |
| 10 | 4 | 0 | 0 | 2 | 2 | 2 |
| 20 | 8 | 0 | 0 | 4 | 4 | 4 |
| 30 | 11 | 0 | 0 | 6 | 6 | 5 |
| 40 | 14 | 0 | 0 | 8 | 8 | 7 |
| 50 | 18 | 0 | 0 | 10 | 10 | 9 |
| 60 | 28 | 0 | 0 | 16 | 16 | 14 |
| 70 | 50 | 0 | 0 | 29 | 29 | 26 |
| 80 | 73 | 0 | 0 | 43 | 43 | 38 |

## 910306 — Eternal Amulet of the Moon

Distribution 332, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 2), Stamina 3997/10000 (level 5), Intellect 3997/10000 (level 5), Mana per 5 seconds 2629/10000 (level 8).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Mana per 5 seconds |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 0 | 0 | 0 |
| 3 | 2 | 0 | 0 | 1 | 0 | 0 | 0 |
| 4 | 2 | 0 | 0 | 1 | 0 | 0 | 0 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 | 0 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 | 0 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 | 0 |
| 8 | 4 | 0 | 0 | 2 | 1 | 1 | 1 |
| 9 | 4 | 0 | 0 | 2 | 1 | 1 | 1 |
| 10 | 4 | 0 | 0 | 2 | 1 | 1 | 1 |
| 20 | 8 | 0 | 0 | 4 | 3 | 3 | 2 |
| 30 | 11 | 0 | 0 | 6 | 4 | 4 | 2 |
| 40 | 14 | 0 | 0 | 8 | 5 | 5 | 3 |
| 50 | 18 | 0 | 0 | 11 | 7 | 7 | 4 |
| 60 | 28 | 0 | 0 | 17 | 11 | 11 | 7 |
| 70 | 50 | 0 | 0 | 30 | 19 | 19 | 13 |
| 80 | 73 | 0 | 0 | 44 | 29 | 29 | 19 |

## 910400 — Admiral Taylor's Loyalty Ring

Distribution 333, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Strength 5996/10000 (level 2), Stamina 5996/10000 (level 2), Crit rating 5258/10000 (level 2).

| Level | Budget | Armor | Block | Strength | Stamina | Crit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 1 | 1 |
| 3 | 2 | 0 | 0 | 1 | 1 | 1 |
| 4 | 2 | 0 | 0 | 1 | 1 | 1 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 |
| 8 | 4 | 0 | 0 | 2 | 2 | 2 |
| 9 | 4 | 0 | 0 | 2 | 2 | 2 |
| 10 | 4 | 0 | 0 | 2 | 2 | 2 |
| 20 | 8 | 0 | 0 | 4 | 4 | 4 |
| 30 | 11 | 0 | 0 | 6 | 6 | 5 |
| 40 | 14 | 0 | 0 | 8 | 8 | 7 |
| 50 | 18 | 0 | 0 | 10 | 10 | 9 |
| 60 | 28 | 0 | 0 | 16 | 16 | 14 |
| 70 | 50 | 0 | 0 | 29 | 29 | 26 |
| 80 | 73 | 0 | 0 | 43 | 43 | 38 |

## 910401 — Captain Sander's Returned Band

Distribution 335, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Attack power 10518/10000 (level 1), Stamina 7888/10000 (level 2), Hit rating 5259/10000 (level 2).

| Level | Budget | Armor | Block | Attack power | Stamina | Hit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 1 | 0 | 0 |
| 2 | 2 | 0 | 0 | 2 | 1 | 1 |
| 3 | 2 | 0 | 0 | 2 | 1 | 1 |
| 4 | 2 | 0 | 0 | 2 | 1 | 1 |
| 5 | 3 | 0 | 0 | 3 | 2 | 1 |
| 6 | 3 | 0 | 0 | 3 | 2 | 1 |
| 7 | 3 | 0 | 0 | 3 | 2 | 1 |
| 8 | 4 | 0 | 0 | 4 | 3 | 2 |
| 9 | 4 | 0 | 0 | 4 | 3 | 2 |
| 10 | 4 | 0 | 0 | 4 | 3 | 2 |
| 20 | 8 | 0 | 0 | 8 | 6 | 4 |
| 30 | 11 | 0 | 0 | 11 | 8 | 5 |
| 40 | 14 | 0 | 0 | 14 | 11 | 7 |
| 50 | 18 | 0 | 0 | 18 | 14 | 9 |
| 60 | 28 | 0 | 0 | 29 | 22 | 14 |
| 70 | 50 | 0 | 0 | 52 | 39 | 26 |
| 80 | 73 | 0 | 0 | 76 | 57 | 38 |

## 910402 — Signet of the Third Fleet

Distribution 336, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 2), Stamina 3997/10000 (level 5), Intellect 3997/10000 (level 5), Spirit 5259/10000 (level 2).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 3 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 4 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 8 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 9 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 10 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 20 | 8 | 0 | 0 | 4 | 3 | 3 | 4 |
| 30 | 11 | 0 | 0 | 6 | 4 | 4 | 5 |
| 40 | 14 | 0 | 0 | 8 | 5 | 5 | 7 |
| 50 | 18 | 0 | 0 | 11 | 7 | 7 | 9 |
| 60 | 28 | 0 | 0 | 17 | 11 | 11 | 14 |
| 70 | 50 | 0 | 0 | 30 | 19 | 19 | 26 |
| 80 | 73 | 0 | 0 | 44 | 29 | 29 | 38 |

## 910403 — Band of the Roving Scalawag

Distribution 300, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell 71354.

Distribution weights and first nonzero levels. Strength 5259/10000 (level 2), Stamina 7888/10000 (level 2), Resilience rating 5258/10000 (level 2).

| Level | Budget | Armor | Block | Strength | Stamina | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 1 | 1 |
| 3 | 2 | 0 | 0 | 1 | 1 | 1 |
| 4 | 2 | 0 | 0 | 1 | 1 | 1 |
| 5 | 3 | 0 | 0 | 1 | 2 | 1 |
| 6 | 3 | 0 | 0 | 1 | 2 | 1 |
| 7 | 3 | 0 | 0 | 1 | 2 | 1 |
| 8 | 4 | 0 | 0 | 2 | 3 | 2 |
| 9 | 4 | 0 | 0 | 2 | 3 | 2 |
| 10 | 4 | 0 | 0 | 2 | 3 | 2 |
| 20 | 8 | 0 | 0 | 4 | 6 | 4 |
| 30 | 11 | 0 | 0 | 5 | 8 | 5 |
| 40 | 14 | 0 | 0 | 7 | 11 | 7 |
| 50 | 18 | 0 | 0 | 9 | 14 | 9 |
| 60 | 28 | 0 | 0 | 14 | 22 | 14 |
| 70 | 50 | 0 | 0 | 26 | 39 | 26 |
| 80 | 73 | 0 | 0 | 38 | 57 | 38 |

## 910750 — Musty Tome of the Lost

Distribution 334, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 2), Stamina 3997/10000 (level 5), Intellect 3997/10000 (level 5), Spirit 5259/10000 (level 2).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 3 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 4 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 8 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 9 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 10 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 20 | 8 | 0 | 0 | 4 | 3 | 3 | 4 |
| 30 | 11 | 0 | 0 | 6 | 4 | 4 | 5 |
| 40 | 14 | 0 | 0 | 8 | 5 | 5 | 7 |
| 50 | 18 | 0 | 0 | 11 | 7 | 7 | 9 |
| 60 | 28 | 0 | 0 | 17 | 11 | 11 | 14 |
| 70 | 50 | 0 | 0 | 30 | 19 | 19 | 26 |
| 80 | 73 | 0 | 0 | 44 | 29 | 29 | 38 |

## 910751 — Hellscream's Tome of Destruction

Distribution 336, cap 80, mask `0x40000` (262144). Static armor / block 0 / 0. XP spell none.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 2), Stamina 3997/10000 (level 5), Intellect 3997/10000 (level 5), Spirit 5259/10000 (level 2).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Spirit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 3 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 4 | 2 | 0 | 0 | 1 | 0 | 0 | 1 |
| 5 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 6 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 7 | 3 | 0 | 0 | 1 | 1 | 1 | 1 |
| 8 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 9 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 10 | 4 | 0 | 0 | 2 | 1 | 1 | 2 |
| 20 | 8 | 0 | 0 | 4 | 3 | 3 | 4 |
| 30 | 11 | 0 | 0 | 6 | 4 | 4 | 5 |
| 40 | 14 | 0 | 0 | 8 | 5 | 5 | 7 |
| 50 | 18 | 0 | 0 | 11 | 7 | 7 | 9 |
| 60 | 28 | 0 | 0 | 17 | 11 | 11 | 14 |
| 70 | 50 | 0 | 0 | 30 | 19 | 19 | 26 |
| 80 | 73 | 0 | 0 | 44 | 29 | 29 | 38 |

## 910700 — Battered Deflector

Distribution 7, cap 80, mask `0x40000` (262144). Static armor / block 100 / 2. XP spell none.

Distribution weights and first nonzero levels. Strength 6666/10000 (level 2), Stamina 6666/10000 (level 2), Crit rating 4445/10000 (level 5).

| Level | Budget | Armor | Block | Strength | Stamina | Crit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 100 | 2 | 0 | 0 | 0 |
| 2 | 2 | 141 | 3 | 1 | 1 | 0 |
| 3 | 2 | 182 | 4 | 1 | 1 | 0 |
| 4 | 2 | 224 | 5 | 1 | 1 | 0 |
| 5 | 3 | 265 | 6 | 1 | 1 | 1 |
| 6 | 3 | 306 | 6 | 1 | 1 | 1 |
| 7 | 3 | 347 | 7 | 1 | 1 | 1 |
| 8 | 4 | 389 | 8 | 2 | 2 | 1 |
| 9 | 4 | 430 | 9 | 2 | 2 | 1 |
| 10 | 4 | 471 | 10 | 2 | 2 | 1 |
| 20 | 8 | 613 | 12 | 5 | 5 | 3 |
| 30 | 11 | 1031 | 19 | 7 | 7 | 4 |
| 40 | 14 | 1690 | 29 | 9 | 9 | 6 |
| 50 | 18 | 1973 | 36 | 11 | 11 | 8 |
| 60 | 28 | 3235 | 70 | 18 | 18 | 12 |
| 70 | 50 | 5126 | 134 | 33 | 33 | 22 |
| 80 | 73 | 6914 | 194 | 48 | 48 | 32 |

## 910701 — Flamescarred Draconian Deflector

Distribution 300, cap 80, mask `0x40000` (262144). Static armor / block 100 / 2. XP spell none.

Distribution weights and first nonzero levels. Strength 5259/10000 (level 2), Stamina 7888/10000 (level 2), Resilience rating 5258/10000 (level 2).

| Level | Budget | Armor | Block | Strength | Stamina | Resilience rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 100 | 2 | 0 | 0 | 0 |
| 2 | 2 | 141 | 3 | 1 | 1 | 1 |
| 3 | 2 | 182 | 4 | 1 | 1 | 1 |
| 4 | 2 | 224 | 5 | 1 | 1 | 1 |
| 5 | 3 | 265 | 6 | 1 | 2 | 1 |
| 6 | 3 | 306 | 6 | 1 | 2 | 1 |
| 7 | 3 | 347 | 7 | 1 | 2 | 1 |
| 8 | 4 | 389 | 8 | 2 | 3 | 2 |
| 9 | 4 | 430 | 9 | 2 | 3 | 2 |
| 10 | 4 | 471 | 10 | 2 | 3 | 2 |
| 20 | 8 | 613 | 12 | 4 | 6 | 4 |
| 30 | 11 | 1031 | 19 | 5 | 8 | 5 |
| 40 | 14 | 1690 | 29 | 7 | 11 | 7 |
| 50 | 18 | 1973 | 36 | 9 | 14 | 9 |
| 60 | 28 | 3235 | 70 | 14 | 22 | 14 |
| 70 | 50 | 5126 | 134 | 26 | 39 | 26 |
| 80 | 73 | 6914 | 194 | 38 | 57 | 38 |

## 910702 — Weathered Observer's Shield

Distribution 332, cap 80, mask `0x40000` (262144). Static armor / block 100 / 2. XP spell none.

Distribution weights and first nonzero levels. Spell power 6153/10000 (level 2), Stamina 3997/10000 (level 5), Intellect 3997/10000 (level 5), Mana per 5 seconds 2629/10000 (level 8).

| Level | Budget | Armor | Block | Spell power | Stamina | Intellect | Mana per 5 seconds |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 100 | 2 | 0 | 0 | 0 | 0 |
| 2 | 2 | 141 | 3 | 1 | 0 | 0 | 0 |
| 3 | 2 | 182 | 4 | 1 | 0 | 0 | 0 |
| 4 | 2 | 224 | 5 | 1 | 0 | 0 | 0 |
| 5 | 3 | 265 | 6 | 1 | 1 | 1 | 0 |
| 6 | 3 | 306 | 6 | 1 | 1 | 1 | 0 |
| 7 | 3 | 347 | 7 | 1 | 1 | 1 | 0 |
| 8 | 4 | 389 | 8 | 2 | 1 | 1 | 1 |
| 9 | 4 | 430 | 9 | 2 | 1 | 1 | 1 |
| 10 | 4 | 471 | 10 | 2 | 1 | 1 | 1 |
| 20 | 8 | 613 | 12 | 4 | 3 | 3 | 2 |
| 30 | 11 | 1031 | 19 | 6 | 4 | 4 | 2 |
| 40 | 14 | 1690 | 29 | 8 | 5 | 5 | 3 |
| 50 | 18 | 1973 | 36 | 11 | 7 | 7 | 4 |
| 60 | 28 | 3235 | 70 | 17 | 11 | 11 | 7 |
| 70 | 50 | 5126 | 134 | 30 | 19 | 19 | 13 |
| 80 | 73 | 6914 | 194 | 44 | 29 | 29 | 19 |

## 910703 — Hellscream's Shield Wall

Distribution 333, cap 80, mask `0x40000` (262144). Static armor / block 100 / 2. XP spell none.

Distribution weights and first nonzero levels. Strength 5996/10000 (level 2), Stamina 5996/10000 (level 2), Crit rating 5258/10000 (level 2).

| Level | Budget | Armor | Block | Strength | Stamina | Crit rating |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 100 | 2 | 0 | 0 | 0 |
| 2 | 2 | 141 | 3 | 1 | 1 | 1 |
| 3 | 2 | 182 | 4 | 1 | 1 | 1 |
| 4 | 2 | 224 | 5 | 1 | 1 | 1 |
| 5 | 3 | 265 | 6 | 1 | 1 | 1 |
| 6 | 3 | 306 | 6 | 1 | 1 | 1 |
| 7 | 3 | 347 | 7 | 1 | 1 | 1 |
| 8 | 4 | 389 | 8 | 2 | 2 | 2 |
| 9 | 4 | 430 | 9 | 2 | 2 | 2 |
| 10 | 4 | 471 | 10 | 2 | 2 | 2 |
| 20 | 8 | 613 | 12 | 4 | 4 | 4 |
| 30 | 11 | 1031 | 19 | 6 | 6 | 5 |
| 40 | 14 | 1690 | 29 | 8 | 8 | 7 |
| 50 | 18 | 1973 | 36 | 10 | 10 | 9 |
| 60 | 28 | 3235 | 70 | 16 | 16 | 14 |
| 70 | 50 | 5126 | 134 | 29 | 29 | 26 |
| 80 | 73 | 6914 | 194 | 43 | 43 | 38 |

## Manual checks

A Blood Elf Paladin measured 910702 at +430 armor and +9 block at level 9 and
+6,914 armor and +194 block at level 80, with level-9 attributes matching the
table. For 910703 at level 80, equipped armor and block were 7,098 and 279, and
the armor contribution matched 6,914. The 279 is a derived equipped total.
Independent Strength and block measurements are still needed.
[Acceptance evidence](ACCEPTANCE_TESTS.md#interim-manual-results)
