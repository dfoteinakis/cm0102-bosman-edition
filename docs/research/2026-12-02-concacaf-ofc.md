# North American and Oceanian competitions (0.7.4 slice 28, items C29, C30, C32, C33 and the OFC part of C35, issue 193)

Spec: `docs/specs/2026-12-01-release-0.7.4-spec.md`, slice 28. Rows: `docs/research/rules-0.6.0/continental.tsv` (comp_file `con_champ`, `oceania_club_champ`, `oceania_nations`). Code: `season_club_chain_rows.c` (the forms and dates), `season_con_champ.c`, `season_ofc_champ.c`, `season_intl_ofc.c` in `src/recomp_rt/win/`. The engine is the chain of slice 27 (`2026-12-02-afc-conmebol-cups.md`). Addresses are of the original 3.9.68. "Inference" marks a statement that the sources or the code do not prove.

## 1. Additions to the chain

| Word | Meaning |
|---|---|
| rule `S` | the first half of the clubs by reputation against the rest, not two clubs of one nation, the seed at home in the second leg |
| rule `D` | the first half of the sources against the rest, not two clubs of one nation, at home by chance |
| rule `t` with no zones | the first source against the last, the second against the last but one |
| rules `P`, `U` (groups) | the pots are the sources in order; `U` also keeps clubs of Mexico and the United States apart |
| `pen`, `nag` | penalties with no extra time (`p` in the form); no away goals (`a` in the form) |
| source `<l` | the losers of a phase (a third place match; `l` in the form) |
| source `<b` in a step with no zones | the best clubs of that place over all groups |

The form piece of the format-row check is slice 27's (`form:TEXT`). The table side reads "Form (0.7.4 slice 28): TEXT." in the notes of a row. A nearer form gives another text: another count of ties or groups, one leg in place of two, a missing stage, another draw rule, a missing third place.

## 2. CONCACAF Champions Cup (C29)

Sources, read on 2 December 2026 (wikitext of en.wikipedia.org): the page of each edition, 2002 to 2008 (CONCACAF Champions' Cup), 2008-09 to 2016-17 and 2018 to 2023 (CONCACAF Champions League), 2024 to 2027 (CONCACAF Champions Cup), and the page CONCACAF Champions Cup.

| Editions | Form | Where the pages give it |
|---|---|---|
| 2002, 2003 | 16 clubs, 8 of North America against 6 of Central America and 2 of the Caribbean, two legs, final of one match in 2002 | qualified teams, match lists |
| 2004 to 2008 | 8 clubs, two legs, Mexico and the United States against the rest in the first round | match lists |
| 2008-09 to 2011-12 | preliminary round of 16 (pots A and B), 4 groups of 4 (pots A and B, and the 8 winners), group winners at home in the second leg of the quarter-finals | format and pot tables |
| 2012-13 to 2016-17 | 8 groups of 3 from three pots, no group with two clubs of Mexico and the United States, quarter-finals by record (1 v 8), semi-finals 1-8 against 4-5 and 2-7 against 3-6 | format of 2012-13 |
| 2018 to 2023 | 16 clubs, pots 1 and 2, no tie of one association in the first round, penalties with no extra time before the final | format, draw |
| 2022 | 15 clubs played: a club went to the quarter-finals with no opponent | page of the edition |
| 2024 on | 27 clubs, 11 ties, 5 byes, two legs, final of one match at the club with the better record | qualification, draw |

Decisions:

- Dates: where a page gives two or three days, the first. Rounds with several weeks (2002 and 2003, the first round; round one from 2024) take the days of one tie.
- 2020: the original days and the two-legged form (Q277). 2021: the second legs of the semi-finals on their original days.
- 2027: no page gives days. The weeks of 2026. 2028: the rule of the last row stays (Q248).
- Entrants: each nation's places of the edition. The clubs of a nation come by league order, the MLS and US Open Cup winners first, and by reputation for a nation with no league in the game. The places of the CONCACAF League and of the Central American and Caribbean cups go to clubs of Central America and the Caribbean by reputation (Q288), those of the Leagues Cup to the next MLS clubs (Q333).
- The seeding by the club index is the order of reputation (the game has no index).
- Round of 16 from 2024: the bracket keeps the five clubs with byes and the three best clubs of round one apart, as the draw does; their order in the bracket is an inference.

Not real yet (C29 stays open):

- The club with the better record of the earlier rounds is at home in the second leg (or the one match) of the semi-finals and the final of 2018 to 2023, and from the quarter-finals on from 2024. The game takes the order of the bracket.
- The bracket places of the byes and of the unseeded ties of round one from 2024 are fixed here and drawn in real life.
- The clubs of the CONCACAF League, the Central American Cup and the Caribbean Cup are chosen by reputation, and a place of a nation with too few clubs goes to another club of its region.

## 3. Oceania club competition (C30)

Sources, read on 2 December 2026: en.wikipedia.org, the page of each edition from 2005 to 2026, the group, qualifying and knockout pages of 2018 to 2020 and 2022 to 2026 that exist; rsssf.org oceacup07 and oceacup08 (the days of 2007 and 2007-08). Each row names its pages.

The class is a League object. The chain's stages are its stages, and its own table holds no club. The class facts and addresses: head comment of `season_ofc_champ.c`.

Decisions:

- The national play-offs of 2022 to 2024 and the qualifying stages are played.
- 2022 and 2026: the whole edition at the normal time of the season (Q277): the days of 2023 and of 2025.
- 2020: the knockout on its original days (Q273, Q277). 2021: not held.
- 2005: the five preliminary ties of February to April play on the days of one tie. 2017 to 2020: the four groups play on the days of one group.
- 2027 and 2028: the form of 2026 stays (the pages give no rounds).
- Entrants by nation and league or reputation. A place of a nation with no club in the database goes to the Oceania club of the highest reputation (L5, logged).

## 4. OFC Nations Cup (C35, the OFC part)

The editions of 8 (2002, 2012, 2016, 2024), of 6 (2004) and of 4 (2008) are in the game since 0.6.2 (`season_intl_ofc.c`). This slice gives the note of the form on the draw day, and drops the third place match of 2016, which the edition's page does not give.

## 5. Not built

C32 (CONCACAF Nations League League A from 2023-24) and C33 (the Gold Cups of 2002 and 2003, the qualifying through the Nations League, the guests). Notes for the build:

- C32. `season_nl.c` takes +0x2c as the group count (`held_groups`), so a quarter-final stage needs a stage slot of its own there. The two groups of 6 need the fixed match list of League +0xea (`season_uefa_league_fixed`) and +0xa7 = 4. The page of 2026-27 gives the opponents by pot: 1 home to 2 and 4, away to 2 and 5; 2 home to 1 and 3, away to 1 and 6; 3 home to 4 and 6, away to 2 and 4; 4 home to 3 and 5, away to 1 and 3; 5 home to 1 and 6, away to 4 and 6; 6 home to 2 and 5, away to 3 and 5. In 2026-27 the fourth of the four pre-seeded nations meets the best group winner, the third the other, the second the best runner-up and the first the other. In 2023-24 the first four of each group went through.
- C33. The class `copa_america` builds groups of 4 (0x5e0946, 0x5e11ee). The Gold Cup object has a vtable copy, so it can play a chain as the Oceania League object does.
