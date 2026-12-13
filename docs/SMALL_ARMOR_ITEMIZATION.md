# Small-armor itemization evidence

The pinned world templates yielded 361 rare-quality small-slot observations.
Grouping uses **RequiredLevel**, with centers 1, 10, 20, 30, 40, 50, 60, 70,
and 80 and ties assigned to the lower center. ItemLevel is a separate
outlier filter. Counts per bracket are 0, 5, 26, 28, 39, 60, 77, 57 and 69.

The sample includes cloth, leather, mail and plate wrists, hands, waist and
feet. It excludes set pieces, items with template spells, skill, honor or
reputation gates, resilience and old damage-taken ratings, post-68 items
above item level 120 in the 70 bracket, and items above item level 200 in
the 80 bracket. Epic raid and PvP items are outside the rare-quality
cohort. This is a template-screened proxy for typical quest and dungeon
gear. It does not establish provenance for every rare reward or exclude
every rare raid outlier. Ten observations have zero armor, including the
single level-80 cloth wrist observation. Treat those as anomalies for armor
target setting. A high median with a tiny N or zero primary ratings is
evidence of sample composition, not a balance target.

Values below show median and an observed interquartile index range in
brackets. Each grouped stat value is the largest positive listed stat in
that category on an item. Zero means no listed value. Primary attributes,
combat ratings, defensive stats, spell power, attack power and MP5 are
reported separately. Neither the maxima nor the columns are summed into
an interchangeable item score. Stats from armor, spells, sockets,
enchantments, or class conversions require separate analysis.

```bash
python3 tools/audit_small_armor.py ../azerothcore-wotlk/data/sql/base/db_world/item_template.sql
```

| Material | Slot | Required-level bracket | N | Armor | Peak primary | Combat rating | Defense | SP | AP | MP5 |
|---|---|---:|---:|---|---|---|---|---|---|---|
| Cloth | Wrists | 1 | 0 | — | — | — | — | — | — | — |
| Cloth | Wrists | 10 | 0 | — | — | — | — | — | — | — |
| Cloth | Wrists | 20 | 1 | 17 [17–17] | 9 [9–9] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Wrists | 30 | 0 | — | — | — | — | — | — | — |
| Cloth | Wrists | 40 | 2 | 31 [31–31] | 14 [14–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Wrists | 50 | 4 | 35 [35–35] | 4.5 [0–9] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Wrists | 60 | 5 | 39 [39–42] | 17 [0–17] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Wrists | 70 | 3 | 67 [61–68] | 0 [0–12] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Wrists | 80 | 1 | 0 [0–0] | 60 [60–60] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Hands | 1 | 0 | — | — | — | — | — | — | — |
| Cloth | Hands | 10 | 1 | 23 [23–23] | 5 [5–5] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Hands | 20 | 0 | — | — | — | — | — | — | — |
| Cloth | Hands | 30 | 2 | 34 [32–36] | 11 [10–12] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Hands | 40 | 1 | 42 [42–42] | 11 [11–11] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Hands | 50 | 1 | 53 [53–53] | 15 [15–15] | 14 [14–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Hands | 60 | 3 | 55 [55–78] | 7 [0–16] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Hands | 70 | 3 | 97 [88–97] | 0 [0–15] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Hands | 80 | 2 | 178 [175–181] | 50.5 [49–52] | 25 [0–50] | 0 [0–0] | 59 [59–59] | 0 [0–0] | 0 [0–0] |
| Cloth | Waist | 1 | 0 | — | — | — | — | — | — | — |
| Cloth | Waist | 10 | 0 | — | — | — | — | — | — | — |
| Cloth | Waist | 20 | 1 | 23 [23–23] | 8 [8–8] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Waist | 30 | 1 | 30 [30–30] | 10 [10–10] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Waist | 40 | 1 | 0 [0–0] | 13 [13–13] | 13 [13–13] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Waist | 50 | 3 | 43 [43–47] | 17 [13–17] | 0 [0–12] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Waist | 60 | 1 | 70 [70–70] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Waist | 70 | 2 | 83.5 [79–88] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Waist | 80 | 3 | 163 [158–163] | 42 [42–50] | 50 [36–50] | 0 [0–0] | 67 [61–67] | 0 [0–0] | 0 [0–0] |
| Cloth | Feet | 1 | 0 | — | — | — | — | — | — | — |
| Cloth | Feet | 10 | 0 | — | — | — | — | — | — | — |
| Cloth | Feet | 20 | 1 | 29 [29–29] | 4 [4–4] | 0 [0–0] | 0 [0–0] | 8 [8–8] | 0 [0–0] | 0 [0–0] |
| Cloth | Feet | 30 | 1 | 38 [38–38] | 13 [13–13] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Feet | 40 | 1 | 44 [44–44] | 16 [16–16] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Feet | 50 | 4 | 56 [55–57] | 13.5 [13–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Feet | 60 | 2 | 87.5 [86–89] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Feet | 70 | 2 | 102 [102–102] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Cloth | Feet | 80 | 2 | 193 [193–193] | 63.5 [51–76] | 18.5 [0–37] | 0 [0–0] | 60 [60–60] | 0 [0–0] | 0 [0–0] |
| Leather | Wrists | 1 | 0 | — | — | — | — | — | — | — |
| Leather | Wrists | 10 | 0 | — | — | — | — | — | — | — |
| Leather | Wrists | 20 | 3 | 42 [41–43] | 6 [3–8] | 0 [0–6] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Wrists | 30 | 3 | 47 [47–52] | 6 [0–10] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–8] | 0 [0–0] |
| Leather | Wrists | 40 | 5 | 64 [64–64] | 14 [14–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Wrists | 50 | 5 | 71 [69–72] | 10 [7–15] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Wrists | 60 | 8 | 77 [77–82] | 16 [14–17] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Wrists | 70 | 2 | 121.5 [115–128] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Wrists | 80 | 2 | 233.5 [228–239] | 0 [0–0] | 0 [0–0] | 41 [0–82] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Hands | 1 | 0 | — | — | — | — | — | — | — |
| Leather | Hands | 10 | 0 | — | — | — | — | — | — | — |
| Leather | Hands | 20 | 5 | 61 [61–61] | 6 [6–7] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Hands | 30 | 3 | 70 [69–75] | 8 [8–11] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Hands | 40 | 1 | 79 [79–79] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Hands | 50 | 2 | 104 [103–105] | 12 [10–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Hands | 60 | 5 | 149 [141–182] | 18 [0–23] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Hands | 70 | 3 | 178 [164–183] | 0 [0–27] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Hands | 80 | 1 | 329 [329–329] | 56 [56–56] | 38 [38–38] | 0 [0–0] | 0 [0–0] | 92 [92–92] | 0 [0–0] |
| Leather | Waist | 1 | 0 | — | — | — | — | — | — | — |
| Leather | Waist | 10 | 0 | — | — | — | — | — | — | — |
| Leather | Waist | 20 | 4 | 54.5 [54–55] | 8.5 [8–9] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Waist | 30 | 4 | 76 [61–91] | 12 [12–12] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Waist | 40 | 3 | 113 [71–113] | 15 [9–15] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Waist | 50 | 5 | 95 [93–95] | 15 [14–15] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Waist | 60 | 5 | 98 [98–108] | 15 [14–22] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Waist | 70 | 4 | 162 [160–164] | 12.5 [0–25] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Waist | 80 | 2 | 307 [307–307] | 75 [75–75] | 33 [33–33] | 0 [0–0] | 73 [73–73] | 0 [0–0] | 0 [0–0] |
| Leather | Feet | 1 | 0 | — | — | — | — | — | — | — |
| Leather | Feet | 10 | 1 | 0 [0–0] | 8 [8–8] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Feet | 20 | 2 | 67 [63–71] | 9.5 [8–11] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Feet | 30 | 3 | 79 [78–83] | 12 [9–13] | 0 [0–0] | 0 [0–0] | 0 [0–6] | 0 [0–0] | 0 [0–0] |
| Leather | Feet | 40 | 1 | 95 [95–95] | 17 [17–17] | 3 [3–3] | 0 [0–0] | 0 [0–0] | 12 [12–12] | 0 [0–0] |
| Leather | Feet | 50 | 6 | 110.5 [107–114] | 19 [17–20] | 0 [0–5] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Feet | 60 | 5 | 132 [120–163] | 12 [0–13] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Feet | 70 | 5 | 196 [191–196] | 27 [0–27] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Leather | Feet | 80 | 7 | 362 [345–375] | 61 [49–62] | 41 [33–50] | 0 [0–0] | 0 [0–0] | 76 [0–116] | 0 [0–0] |
| Mail | Wrists | 1 | 0 | — | — | — | — | — | — | — |
| Mail | Wrists | 10 | 1 | 78 [78–78] | 4 [4–4] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Wrists | 20 | 4 | 90 [89–91] | 7.5 [7–8] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Wrists | 30 | 1 | 111 [111–111] | 8 [8–8] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Wrists | 40 | 4 | 131 [131–131] | 12.5 [11–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Wrists | 50 | 4 | 147 [146–148] | 10 [8–12] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Wrists | 60 | 6 | 177.5 [162–220] | 11.5 [0–17] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Wrists | 70 | 2 | 271 [257–285] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Wrists | 80 | 2 | 256 [0–512] | 23.5 [0–47] | 17 [0–34] | 0 [0–0] | 0 [0–0] | 32 [0–64] | 0 [0–0] |
| Mail | Hands | 1 | 0 | — | — | — | — | — | — | — |
| Mail | Hands | 10 | 0 | — | — | — | — | — | — | — |
| Mail | Hands | 20 | 2 | 127 [122–132] | 9 [8–10] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Hands | 30 | 3 | 149 [144–149] | 10 [9–13] | 0 [0–7] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Hands | 40 | 0 | — | — | — | — | — | — | — |
| Mail | Hands | 50 | 2 | 208 [198–218] | 4.5 [0–9] | 10.5 [0–21] | 0 [0–0] | 0 [0–0] | 15 [0–30] | 0 [0–0] |
| Mail | Hands | 60 | 4 | 309.5 [308–311] | 13.5 [9–18] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Hands | 70 | 3 | 397 [367–407] | 0 [0–27] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Hands | 80 | 1 | 0 [0–0] | 81 [81–81] | 46 [46–46] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 1 | 0 | — | — | — | — | — | — | — |
| Mail | Waist | 10 | 2 | 104 [104–104] | 6.5 [5–8] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 20 | 1 | 111 [111–111] | 8 [8–8] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 30 | 4 | 128 [128–128] | 11.5 [11–12] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 40 | 4 | 149 [149–149] | 15 [15–15] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 50 | 3 | 199 [199–199] | 12 [12–15] | 0 [0–8] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 60 | 2 | 249.5 [205–294] | 8.5 [0–17] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 70 | 3 | 357 [330–367] | 0 [0–27] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Waist | 80 | 3 | 682 [659–682] | 62 [48–62] | 33 [33–50] | 0 [0–0] | 0 [0–54] | 116 [0–116] | 0 [0–0] |
| Mail | Feet | 1 | 0 | — | — | — | — | — | — | — |
| Mail | Feet | 10 | 0 | — | — | — | — | — | — | — |
| Mail | Feet | 20 | 2 | 131.5 [129–134] | 8 [7–9] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Feet | 30 | 3 | 161 [154–166] | 11 [10–13] | 0 [0–5] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Feet | 40 | 2 | 221.5 [206–237] | 15.5 [13–18] | 3.5 [0–7] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Feet | 50 | 4 | 227 [218–236] | 17 [17–17] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Feet | 60 | 5 | 285 [274–360] | 21 [0–22] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Feet | 70 | 4 | 431.5 [426–437] | 13.5 [0–27] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Mail | Feet | 80 | 5 | 768 [768–833] | 45 [45–57] | 26 [0–47] | 0 [0–0] | 54 [0–71] | 0 [0–0] | 0 [0–0] |
| Plate | Wrists | 1 | 0 | — | — | — | — | — | — | — |
| Plate | Wrists | 10 | 0 | — | — | — | — | — | — | — |
| Plate | Wrists | 20 | 0 | — | — | — | — | — | — | — |
| Plate | Wrists | 30 | 0 | — | — | — | — | — | — | — |
| Plate | Wrists | 40 | 5 | 231 [223–231] | 10 [9–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Wrists | 50 | 3 | 261 [235–261] | 10 [0–15] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Wrists | 60 | 9 | 287 [287–309] | 17 [12–17] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Wrists | 70 | 5 | 497 [484–509] | 19 [0–21] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Wrists | 80 | 9 | 916 [873–948] | 53 [34–64] | 29 [0–35] | 0 [0–30] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Hands | 1 | 0 | — | — | — | — | — | — | — |
| Plate | Hands | 10 | 0 | — | — | — | — | — | — | — |
| Plate | Hands | 20 | 0 | — | — | — | — | — | — | — |
| Plate | Hands | 30 | 0 | — | — | — | — | — | — | — |
| Plate | Hands | 40 | 2 | 300 [300–300] | 13 [10–16] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Hands | 50 | 2 | 379.5 [367–392] | 17.5 [15–20] | 4.5 [0–9] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Hands | 60 | 4 | 573 [564–582] | 21.5 [20–23] | 3 [0–6] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Hands | 70 | 4 | 728 [728–728] | 15 [0–30] | 10 [0–20] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Hands | 80 | 9 | 1354 [1308–1354] | 60 [57–76] | 32 [0–38] | 0 [0–57] | 0 [0–69] | 0 [0–0] | 0 [0–0] |
| Plate | Waist | 1 | 0 | — | — | — | — | — | — | — |
| Plate | Waist | 10 | 0 | — | — | — | — | — | — | — |
| Plate | Waist | 20 | 0 | — | — | — | — | — | — | — |
| Plate | Waist | 30 | 0 | — | — | — | — | — | — | — |
| Plate | Waist | 40 | 5 | 236 [236–236] | 12 [12–15] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Waist | 50 | 8 | 341 [336–353] | 15 [11–18] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Waist | 60 | 6 | 505 [369–524] | 16.5 [11–19] | 0 [0–10] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Waist | 70 | 6 | 655 [655–655] | 26 [0–31] | 0 [0–18] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Waist | 80 | 10 | 1197.5 [1122–1218] | 75 [51–85] | 47 [0–57] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Feet | 1 | 0 | — | — | — | — | — | — | — |
| Plate | Feet | 10 | 0 | — | — | — | — | — | — | — |
| Plate | Feet | 20 | 0 | — | — | — | — | — | — | — |
| Plate | Feet | 30 | 0 | — | — | — | — | — | — | — |
| Plate | Feet | 40 | 2 | 242 [227–257] | 10 [10–10] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Feet | 50 | 4 | 407 [397–417] | 12.5 [11–14] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Feet | 60 | 7 | 600 [438–641] | 19 [0–22] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Feet | 70 | 6 | 780 [760–800] | 29 [0–34] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] | 0 [0–0] |
| Plate | Feet | 80 | 10 | 1489 [1489–1489] | 69.5 [57–84] | 12.5 [0–50] | 0 [0–41] | 0 [0–0] | 0 [0–0] | 0 [0–0] |

## Prototype targets and tradeoffs

| Slot / material | Native attribute budget at 1/20/40/60/80 | Armor target at 1/20/40/60/80 | Rationale |
|---|---|---|---|
| Wrists, cloth | 1/4/8/16/41, ranged attribute bit only | 1/16/30/39/80 | Smallest tested profile. Follow the usable 17, 31 and 39 rare armor anchors conservatively. Extrapolate above the low seventies using the independent 61–68 range because the cap sample is anomalous. |
| Hands, leather | 1/6/11/21/56, one-hand attribute bit only | 3/58/79/141/290 | Below or near the sample medians. At 80 the single sample has 329 armor. Leave margin for ordinary drops. |
| Waist, mail | 1/8/14/28/73, 0x40000 | 5/78/140/230/600 | Below or near rare medians. Higher budget supports caster attributes without copying the 131-point head/leg budget. Compare native leather bridges before mail training. |
| Feet, plate | 1/6/11/21/56, one-hand attribute bit only | 5/90/227/438/1200 | Plate is absent before its proficiency bracket. The early values are provisional and bounded below the first observed plate sample. Cap armor remains under the rare level-80 median. |

Armor is piecewise linear between the documented anchors, rounded to nearest
with ties upward. Native attributes use actual DBC values and integer
truncation. Hands and boots deliberately share an attribute-budget channel
for this pilot. Their armor curves and distribution weights are independent.
Level 1 has no sampled rare gear, and level 10 has five observations in total.
Those early curve values are conservative engineering placeholders. Test
levels 39/40, 59/60 and 69/70 for ordinary progression and armor training.
Tests also need real dungeon and quest comparisons around the expansion
boundaries. The native DBC head/leg armor discontinuity remains a control.
Weapon DPS/speed and shield block remain architectural controls in this
milestone. No prototype uses either channel. Existing weapon masks and
experimental shield armor/block behavior remain independent.

## Family decision

Share general spell power, Intellect and Spirit between low-level cloth
damage and healing while spell hit, mana efficiency or PvP survivability
justify distinct alternatives later. Pair leather physical throughput with
a bear mitigation comparison. Caster leather can bridge Balance and
Restoration, with separate mana or offensive variants only if playtests
show a gap. Mail physical ranged and melee can share an Agility baseline,
but compare hit, Intellect and dual wield. Elemental and Restoration can
share caster mail with different mana and damage breakpoints. Strength and
stamina plate can cover damage and offensive tanking as a bridge.
Dedicated defensive plate needs a separate mitigation/avoidance profile.
Holy plate should remain a distinct mana/healing family. Mixed armor, solo,
hybrid, PvP and bot-assisted play all need comparative loadout checks.
The 30 specializations are a starting point.

The four pilot pieces cover general cloth casting, physical leather,
caster mail and Strength plate. Deferred mechanical families include
dedicated cloth healing/PvP, mitigation and caster leather, physical
mail, dedicated defensive and healing plate, and secondary hybrid/PvP
variants. They remain candidates, with admission based on measured
tradeoffs rather than the initial Phase 7A count.

## Calculated prototype modifiers

Values are raw item modifiers at a 1.000× armor coefficient. No block,
damage, or XP is added by any prototype. Minimum effective curve level
is 1 and the cap is 80. Native training and equipability still apply.
### 910800 Wayfarer's Dreadmist Bracers

Source 16703, display 29795, distribution 336, mask `0x10`, cap 80.

| Level | Armor | Budget | Spell power | Stamina | Intellect | Spirit |
|---|---|---|---|---|---|---|
| 1 | 1 | 1 | 0 | 0 | 0 | 0 |
| 10 | 8 | 2 | 1 | 0 | 0 | 1 |
| 20 | 16 | 4 | 2 | 1 | 1 | 2 |
| 30 | 23 | 6 | 3 | 2 | 2 | 3 |
| 40 | 30 | 8 | 4 | 3 | 3 | 4 |
| 50 | 35 | 10 | 6 | 3 | 3 | 5 |
| 60 | 39 | 16 | 9 | 6 | 6 | 8 |
| 70 | 61 | 28 | 17 | 11 | 11 | 14 |
| 80 | 80 | 41 | 25 | 16 | 16 | 21 |

### 910801 Wayfarer's Shadowcraft Gloves

Source 16712, display 28166, distribution 335, mask `0x4`, cap 80.

| Level | Armor | Budget | Attack power | Stamina | Hit rating |
|---|---|---|---|---|---|
| 1 | 3 | 1 | 1 | 0 | 0 |
| 10 | 28 | 3 | 3 | 2 | 1 |
| 20 | 58 | 6 | 6 | 4 | 3 |
| 30 | 69 | 8 | 8 | 6 | 4 |
| 40 | 79 | 11 | 11 | 8 | 5 |
| 50 | 103 | 13 | 13 | 10 | 6 |
| 60 | 141 | 21 | 22 | 16 | 11 |
| 70 | 164 | 39 | 41 | 30 | 20 |
| 80 | 290 | 56 | 58 | 44 | 29 |

### 910802 Wayfarer's Earthfury Belt

Source 16838, display 31829, distribution 332, mask `0x40000`, cap 80.

| Level | Armor | Budget | Spell power | Stamina | Intellect | Mana per 5 seconds |
|---|---|---|---|---|---|---|
| 1 | 5 | 1 | 0 | 0 | 0 | 0 |
| 10 | 48 | 4 | 2 | 1 | 1 | 1 |
| 20 | 78 | 8 | 4 | 3 | 3 | 2 |
| 30 | 100 | 11 | 6 | 4 | 4 | 2 |
| 40 | 140 | 14 | 8 | 5 | 5 | 3 |
| 50 | 190 | 18 | 11 | 7 | 7 | 4 |
| 60 | 230 | 28 | 17 | 11 | 11 | 7 |
| 70 | 330 | 50 | 30 | 19 | 19 | 13 |
| 80 | 600 | 73 | 44 | 29 | 29 | 19 |

### 910803 Wayfarer's Valor Boots

Source 16734, display 29960, distribution 333, mask `0x4`, cap 80.

| Level | Armor | Budget | Strength | Stamina | Crit rating |
|---|---|---|---|---|---|
| 1 | 5 | 1 | 0 | 0 | 0 |
| 10 | 45 | 3 | 1 | 1 | 1 |
| 20 | 90 | 6 | 3 | 3 | 3 |
| 30 | 135 | 8 | 4 | 4 | 4 |
| 40 | 227 | 11 | 6 | 6 | 5 |
| 50 | 397 | 13 | 7 | 7 | 6 |
| 60 | 438 | 21 | 12 | 12 | 11 |
| 70 | 760 | 39 | 23 | 23 | 20 |
| 80 | 1200 | 56 | 33 | 33 | 29 |


## Phase 7B.2 extension

The four pilot curves stay fixed. Twelve new slot/material combinations
use 80% of each nonzero rare-armor median as provisional sampled anchors.
For unsampled levels interpolate between available anchors, beginning
from the material's 1–4 raw armor seed. Hold the last sampled value where
no later anchor exists and enforce nondecreasing armor. These are conservative
design choices rather than measured low-level values. Native attribute
masks are 0x10 for wrists, 0x4 for hands and feet, and 0x40000 for waist.
The level-80 budgets are 41/56/56/73 respectively, versus 131 for head or legs.
Distribution weights are unchanged. Shared curves mean visual families
with different attributes can deliberately share a material/slot armor
target.

Compare complete sets with ordinary gear around levels 10, 39/40, 59/60,
69/70 and 80. The full four-slot effect can change survivability and
resource efficiency even when individual pieces fall below rare medians.
Hold armor talents, buffs, weapon and accessories constant for numeric
measurements. Validate unmodified-client tooltips separately. See the
[expansion table](EXPANDED_HEIRLOOM_CATALOG.md#phase-7b2-small-armor-catalog).

## Generalized attribute comparisons

Use the table above to set armor independently by material and slot. Its
low-level sample is sparse. The experimental attribute budgets start small
and use closer comparisons around levels 60, 70 and 80, where expansion gear
changes both stat budgets and the value of ratings. The five source appearances
were independently matched against Item.dbc and ItemDisplayInfo.dbc.

The following pinned level-80, item-level-200 templates are comparison
controls. Some are PvP rewards outside the rare leveling sample. Their
bundles illustrate how WotLK gear trades attributes across a slot. They
cannot isolate the marginal cost of each attribute.

| Native item | Selected template values |
|---|---|
| 37620 Bracers of the Herald | 980 armor, 75 Stamina, 32 Defense, 49 Parry, 34 Strength |
| 37409 Gilt-Edged Leather Gauntlets | 353 armor, 57 Stamina, 48 Agility, 66 Hit |
| 40966 Hateful Gladiator's Girdle of Salvation | 1,261 armor, 33 Intellect, 68 Spell power, 18 MP5, 44 Resilience |
| 44899 Titan-Forged Slippers of Dominance | 206 armor, 36 general Hit, 68 Spell power, 44 Resilience |
| 41877 Hateful Gladiator's Cord of Salvation | 169 armor, 44 Resilience, 76 Stamina, 68 Spell power |

The pinned `GetRatingMultiplier` divides the class scalar from
gtOCTClassCombatRatingScalar.dbc by the level divisor from
gtCombatRatings.dbc. Sample divisors from the local client data follow.

| Raw rating channel | Level 10 | Level 60 | Level 70 | Level 80 |
|---|---:|---:|---:|---:|
| Defense skill | 0.750 | 1.500 | 2.365 | 4.918 |
| Dodge | 6.900 | 13.800 | 21.762 | 45.250 |
| Spell hit | 0.308 | 8.000 | 12.615 | 26.232 |
| Melee haste | 0.385 | 10.000 | 15.769 | 32.790 |

For a class scalar of 1, 27 spell hit rating gives about 1.03 percentage
points at 80. Defense converts to skill before affecting derived defenses.
Dodge also depends on class conversions and diminishing returns. Bear form
and talents can alter the armor, Stamina and Agility response. MP5 provides
flat regeneration while Intellect, Spirit and spell coefficients change the
healing and resource payoff by class and spec. Resilience needs controlled
PvP measurements. These effects warrant separate tests against native gear.
The [provisional costs](ATTRIBUTE_SCALING.md#budgets-and-relative-costs) are
design inputs informed by native stat bundle sizes and opportunity costs.
An empirical fit of individual costs, low-level defensive availability,
and the shape of expansion transitions remain balance work.

### Level-80 acceptance controls

The pinned rare templates used in the generalized attribute playtest are
37040 (916 armor, 58 Stamina, 27 Defense and 24 Dodge), 36951 (329 armor,
51 Stamina, 51 Agility and 34 Haste), 37152 (1,218 armor, 43 Stamina,
44 Intellect and 41 Crit), 41985 (193 armor, 60 Spell power, 76 Stamina,
29 Haste and 37 Crit), and 41986 (158 armor, 61 Spell power, 43 Stamina,
50 Intellect and 36 Crit). See the
[playtest matrix](ATTRIBUTE_GAMEPLAY_ACCEPTANCE.md#essential-acceptance)
for matching Wayfarer controls.

The prototypes give up armor against these controls at 80. Bulwark shifts
some budget into Block rating. Feral Guard trades Agility and Haste for
Dodge. Lightforge trades crit and some mana pool for MP5 and spell power.
Spellstrike trades general throughput and stamina for spell hit. Resolute
trades offensive stats for resilience. These are template and calculation
comparisons. Combat, talent synergies and the impact of discrete low-level
rounding still need playtest evidence.
