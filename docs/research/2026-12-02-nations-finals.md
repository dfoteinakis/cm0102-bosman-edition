# Nations League ties and international finals (0.7.4 slice 29, items C31, C34, C36 and the Copa América part of C35, issue 193)

Spec: `docs/specs/2026-12-01-release-0.7.4-spec.md`, slice 29. Addresses are of the original 3.9.68. Every page was read on 2 December 2026 as wikitext of en.wikipedia.org. "Inference" marks a statement that the sources or the code do not prove. No game was run (L30).

The table side of the form key for an international competition is `tools/seasons/comp_forms.tsv` (file or `new:<comp>`, seasons, form, source), read by `make_format_table.py`.

## 1. UEFA Nations League (C31)

Code: `season_nl_rules.c` (`season_nl_ties`, `season_nl_tie_result`, no game memory), `season_nl.c` (the stages), `make_nl.py` (`FINALS`). Days: `rules-0.6.0/nations-league-dates.tsv` (events `qf1`, `qf2`, `po1`, `po2`, `late1`, `late2`). Test: ctest `season_nl`.

| Edition | Played | Page |
|---|---|---|
| 2018-19 | finals of four with a third place match (extra time) | 2021 UEFA Nations League Finals (names the change from 2019) |
| 2020-21 | March 2022 (24 and 29): the four fourths of League C by the ranking, 1 v 4 and 2 v 3, the losers go down | 2020–21 UEFA Nations League C |
| 2022-23 | March 2024 (21 and 26): the two lowest fourths of League C, the loser goes down | 2022–23 UEFA Nations League C |
| 2024-25 | March 2025 (20 and 23): quarter-finals, A thirds v B runners-up, B thirds v C runners-up. March 2026 (26 and 31): the two best C fourths v D runners-up | 2024–25 UEFA Nations League, its League A page and its promotion/relegation play-offs page |
| 2026-27 | March 2027 (25 and 28): quarter-finals, the two worst A thirds and the two best A fourths v B runners-up, B fourths v C runners-up | 2026–27 UEFA Nations League and its League A page |

- Two legs, the higher side at home in the second leg, extra time and penalties, no away goals, in every tie. The page of 2020-21 League C says that the away goals rule was abolished before March 2022.
- Quarter-finals: a group winner meets the runner-up of another group, by draw. Play-offs: a draw within each pair of leagues. The finals: an open draw of the semi-finals.
- Third place match from 2021: penalties with no extra time.
- The late ties are cancelled when one of their sides plays the European play-offs of the same days. Then the lowest of League C go down (2020-21 and 2022-23), or nobody moves (2024-25).
- The next edition is drawn when the late ties are over (30 March 2022, 27 March 2024, 1 April 2026). The real draws came before them and used placeholders, which the game's draw cannot hold (moved date, decision).
- The friendlies of June 2022 in Europe are kept free for the 2022-23 league phase, which is now drawn less than 12 weeks before it (`season_nl_late_window`).
- The 2026-27 ties are on two days (25 and 27 March, 28 and 30 March). All play on the first of them (decision).
- A save of 0.7.3 or older that has drawn the 2024-25 edition plays it with no March stage.

Stages: the quarter-finals and the play-offs are two Cup_Stages after the groups, then the finals, then the late ties. The head comment of `held_groups` in `season_nl.c` gives the layout and why the save needs no field. `League::update_for_date` gives the end of the competition when +0x30 is the last stage (0x6849d1 to 0x684a9e), so the late stage is added on 1 December, after the winner is known. A result of a two-leg stage gives no news item: the handler at vtable +0x44 returns -1 (0x519711).

Not real:

- X21: the game draws the European qualifying of the 2026 World Cup and of Euro 2028 in March of the campaign year (Date 0x549f70 with 10 March at 0x57e983 for the Euro class). In real life the draw came after the Nations League phase, and a nation of the March ties played in a group of four or rested in March. So a March tie can meet a matchday of a group of five, and the game then moves a match.
- X22: a game that starts in 2025/26 holds no 2024-25 edition, so it plays no C/D play-offs in March 2026.
- The qualifying for the 2028-29 edition (three leagues of 18) is after the table. The 2026-27 sizes stay (Q248).
- CONCACAF: League A from 2023-24 and its quarter-finals are C32 (slice 28). `march_stages` takes two more stages for the two March stages, so a quarter-final stage alone needs its own case there.

## 2. Asian Cup of 16 (C34)

Built in 0.6.2 (`season_intl_cups.c`, `asian16`). The knockout brackets of the four pages (2004, 2007, 2011, 2015 AFC Asian Cup) agree with the code: 2004 1A-2C and 1B-2D in one half, 1D-2B and 1C-2A in the other, later editions 1A-2B and 1C-2D, 1B-2A and 1D-2C. All four have a third place match. This slice adds the form note. The entrants are C36.

## 3. Copa América 2020 (C35)

Pages: 2021 Copa América (revision 944012462 of 5 March 2020) and 2021 Copa América knockout stage (revision 943988557 of 5 March 2020), the state before the move to 2021 (Q277). Two zones of 6 (A: Argentina, Australia, Bolivia, Uruguay, Chile, Paraguay. B: Colombia, Brazil, Qatar, Venezuela, Ecuador, Peru), five matchdays from 12, 16, 20, 25 and 30 June, the top four go through, A1-B4 and A2-B3, B2-A3 and B1-A4. Quarter-finals straight to penalties, then extra time. Code and addresses: head comment of `season_intl_copa.c`.

Not real: the pairs of each matchday come from the League scheduler, not from the page's list. The rules row int-continental-209 said that only the final has extra time. The page of March 2020 gives extra time in the semi-finals, the third place match and the final, so the row is corrected. The form note is made at the draw, so it does not hold the level rules of the knockout.

## 4. Africa Cup of Nations and Asian Cup qualifying (C36, open)

Not built. Each edition is a chain of rounds and groups on records that the game does not have, so it needs the chain engine of slice 27 (`season_club_chain*.c`, branch `claude/s074-27b-afc-conmebol`) with national teams as sources, and two new records (`season_comps.h`, `like`). Five editions share their first rounds with the World Cup sections. The forms from the pages:

| Edition | Form (page "<year> Africa Cup of Nations qualification") |
|---|---|
| 2004 | 46 teams, 7 groups of 4 and 6 of 3: the winners and the best runner-up of the groups of 4. Hosts and holders direct |
| 2006 | Joint with the 2006 World Cup (rules row int-continental-51: the top three of 5 groups). The page was not found |
| 2008 | 11 groups of 4 and 1 of 3: the winners and the 3 best runners-up of the groups of 4 |
| 2010 | Joint with the 2010 World Cup (rules row int-continental-95). The page was not found |
| 2012 | 11 groups (44 teams, Togo added to group K as a fifth): the winners, the runner-up of K and the 2 best other runners-up |
| 2013 | Preliminary round of 4, first round of 28 and second round of 30, two legs, away goals, then penalties with no extra time |
| 2015 | Preliminary rounds, 7 groups of 4: the top two and the best third |
| 2017 | 12 groups of 4 and 1 of 3 (the host plays no counting match): the winners and the 2 best runners-up |
| 2019 | Preliminary round of 6, 12 groups of 4: the top two |
| 2021 | Preliminary round of 8, 12 groups of 4: the top two, the host plays in its group |
| 2023 | Preliminary round of 12, 12 groups of 4: the top two, the host plays in its group |
| 2025 | Preliminary round of 8, 12 groups of 4 |
| 2027 | Preliminary round of 12, 12 groups of 4, the hosts play in the groups |

| Edition | Form (page "<year> AFC Asian Cup qualification") |
|---|---|
| 2004 | Preliminary: 6 groups of 3 and one of 2, then 7 groups of 4: the top two. Host and holder direct |
| 2007 | A play-off of two legs, 6 groups of 4: the top two. Four hosts direct |
| 2011 | A play-off of two legs (Lebanon and Maldives), 5 groups of 4: the top two. Six direct |
| 2015 | 5 groups of 4: the top two and the best third. Five direct |
| 2019 | Joint first and second rounds (8 groups of 5), two play-off rounds, 6 groups of 4 |
| 2023 | Joint first and second rounds (8 groups of 5), a play-off round, 6 groups of 4 in one round |
| 2027 | Joint first and second rounds (9 groups of 4), a play-off round, 6 groups of 4: the winners |
