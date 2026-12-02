# Portugal's third tier after its series (0.7.4 slices 12 and 12b)

Spec: `docs/specs/2026-12-01-release-0.7.4-spec.md`, slice 12 (issue 173). Items P22 to P25, S12 and S13 of `docs/research/2026-12-01-format-items.tsv`. Code: `src/recomp_rt/win/season_por_third.c` and `season_por_third_plan.c`, ctest `season_por_third_plan`. Slice 12b (2 December 2026) plays every form in full: the real group sizes, the relegation groups, the finals, one meeting and neutral grounds, and 2019/20 under L22.

## Real life and the game

The rows of `docs/research/rules-0.6.0/por.tsv` (por_second and por_second_b) give the real formats. The season pages of en.wikipedia.org (Segunda Divisão 2007/08 to 2009/10, Campeonato Nacional de Seniores 2013/14, Campeonato de Portugal 2016/17, 2019/20 and 2020/21, Liga 3 2021/22 and 2023/24, LigaPro 2019/20; read 2 December 2026) give the groups, the points taken in, the legs, the venues and the clubs that went up and down.

The game holds the tier as PorSecondB: three zones of up to 20 clubs to 2020/21 (the class's own table and stage slots 0 and 1), and two groups from 2021/22 with the Portuguese extra division (`season_divisions.c`). The real tier had 3, 4, 5 or 8 series. New zones are out of scope (items O15 to O30), so each season plays the real kind of its second stage, in the real group sizes, with the clubs of the zones.

| Seasons | Real form | The game |
|---|---|---|
| 2001/02 to 2003/04 (P24) | 16th of each zone in a play-out of three, one meeting at neutral grounds; 2 down in 2001/02, the last club down in 2002/03 and 2003/04 | the place above the direct places of each zone in a play-out group of three, one meeting at neutral grounds (venue flag 4); 2 or 1 down by the row's text |
| 2004/05 (P25) | lowest Açores club v the Açores champion of the Terceira Divisão | accepted under L5: the Terceira Divisão is not in the game |
| 2005/06, 2006/07 (S13) | 4 series winners, two-leg semi-finals, final of one match at a neutral ground; the finalists go up | 3 zone winners and the best runner-up in one knockout of four: two-leg semi-finals, final of one match at a neutral ground |
| 2007/08 (S12) | top 6 of each series in a promotion group of 6 (half their points, rounded up); the other 8 in two relegation groups of 4 (half points), the last two of each and the worse of the two runners-up down; the 4 group winners in two-leg semi-finals, final at Pombal (22 June 2008) | the top 6 of each zone in a promotion group of 6 (half points); the other 14 of each zone in four relegation groups of 4 or 3 (half points), the last two of a group of 4 and the last of a group of 3 down, and the worse of the runners-up of the two groups of 4; the 3 group winners and the best runner-up in the knockout of four |
| 2008/09 (S12) | top 6 in a promotion group of 6; the other 6 in a relegation group, 4th to 6th down; semi-finals and final (Águeda, 5 May 2009) | the top 6 of each zone in a promotion group; the other 14 in two relegation groups of 7 (half points), the last three down; the knockout of four |
| 2009/10 to 2011/12 (S13) | the 3 zone winners in a group, home and away; the first two go up | the same, points from 0 (2009/10: the season page names a weighting of the standings but its final table, Arouca 6, Moreirense 5, União da Madeira 5 after four matches, equals the match points: 2 wins; 1 win and 2 draws each) |
| 2013/14 to 2015/16 (S12) | top 2 of 8 series in two promotion groups of 8 (points from 0); winners up and a final at Fontelo, Viseu; runners-up play off over two legs; the other 8 of each series in a relegation group of 8 (half points), 7th and 8th down, the 6ths in two-leg play-outs (one round to 2014/15, two from 2015/16) | the top 5 of each zone and the best 6th in two promotion groups of 8, North and South (the north zone North, the south zone South, the middle zone split by latitude); winners up and a final at a neutral ground; runners-up two legs (the South runner-up at home first in 2013/14 and 2015/16, the North in 2014/15); the other 14 or 15 of each zone in two relegation groups of 7 or 8 (half points), the last two down; the third last of each of the six groups in three two-leg play-outs, and from 2015/16 the two worse of the three winners play again; the losers go down |
| 2016/17 (S12, P22) | as 2015/16, but the runners-up play the Segunda Liga's 17th and 18th over two legs; relegation groups keep 25% of the points | the same groups; the 17th hosts the North runner-up first and the South runner-up hosts the 18th first, two legs; relegation groups with a quarter of the points (rounded up); the play-outs of two rounds |
| 2017/18, 2018/19 (S13) | knockout of 8, two-leg quarter-finals and semi-finals, final at the Estádio Nacional; the semi-final winners go up | top 2 of each zone and the best two 3rds: four two-leg quarter-finals, then one knockout of four (two-leg semi-finals, final at a neutral ground) |
| 2019/20 (S13, L22) | stopped on 8 April 2020: Vizela and Arouca (the most points of all series) up, none down, no play-off | the season in full, then the two clubs with the most points a match of all zones up, none down, no play-off (row por-165) |
| 2020/21 (S13) | the 8 series winners in two promotion series of 4, home and away; the winners go up and meet in a final (Coimbra, 6 June 2021); the 2nd to 5th of each series in eight Liga 3 qualification series of 4, the top 2 of each to Liga 3 | the top 2 of each zone and the best two 3rds in two groups of 4, a final at a neutral ground; the next 32 clubs of the zones (place by place) in eight qualification groups of 4 (a snake); the six other promotion clubs and the 16 qualifiers stay for Liga 3, the other clubs of the zones leave the tier. With no Liga 3 in the next season (no extra division) there are no qualification groups |
| 2021/22, 2022/23 (S12, P23) | top 4 of each series in two promotion series of 4 (points from 0); winners up and a final at the Estádio Nacional (14 May 2022); the runners-up play over two legs; the winner plays Liga Portugal 2's 16th over two legs; the 5th to 12th in four relegation series of 4 with bonus points (5th 8 to 12th 1), the last of each down (2022/23: the last two, 8 down) | the same: promotion series 1A 2B 3B 4A and 1B 2A 3A 4B, relegation series 5A 7A 9A 11A, 6A 8A 10A 12A and the same of B (the "Format" tables of both season pages) |
| 2023/24 on (S12, P23) | top 4 of each series in one promotion series of 8; the first two go up; the 3rd plays Liga Portugal 2's 16th over two legs (first leg at the Liga 3 club); the 5th to 10th of each series in a relegation series of 6 with bonus points (2023/24: 5th 6 to 10th 1; from 2024/25 also 1, 2 or 3 more from 15, 20 and 25 points, and 0 below 10 points), the last two down; first leg of the tie at the 16th in 2025/26 | the same (2026/27 and 2027/28 as 2025/26: no source yet) |

A reserve side that may not go up into the division above (`season_playoffs_barred`, as the play-off kind) leaves the promotion places to the next club.

## Time

The zones have 38 rounds (PorSecondB::create_schedule 0x7d1c40: 29 August to 11 June), so they end 8 days before the update day of the Portuguese entry (day 170, 19 June). The entry waits for the second stage as for a play-off (`season_playoffs_hold`, at most 60 days after the update day). A phase is built only when it ends at least 2 days before the end of that wait.

The days that each form needs after the zones' last round (`season_por_third_need_days`: groups weekly, the first round at most 9 days after; knockouts from `season_po_knockout_days`):

| Form | Need |
|---|---|
| play-out of three, one meeting | 23 |
| group of 3, two meetings | 30 |
| knockout of four | 13 |
| 2007/08: groups of 6, knockout of four | 85 |
| 2008/09: groups of 6 and of 7, knockout of four | 113 |
| 2013/14, 2014/15: groups of 8, tie and final | 109 |
| 2015/16, 2016/17: groups of 8, two rounds of ties | 118 |
| knockout of 8 | 22 |
| 2020/21: groups of 4, final | 49 |

The class's dates leave 8 + 60 = 68 days. In the first season of a new game the tier is in no entry yet when its dates are made, so the update day comes from Portugal's league table entry (entry 26: key_nation_build_table 0x667150 writes Portugal's nation at 0xb644b0 = 0xb63d60 + 26 x 0x48, `docs/research/data-map/key_nation.cpp.md`). The forms of 2007/08, 2008/09 and 2013/14 to 2016/17 need more, so in those seasons the zones play earlier, as the real seasons played their second stage from February or March to May or June: the wrap of 0x7d1c40 moves the zones' dates so that the second stage ends by the update day (`season_por_third_zone_dates`: the class's dates on or before the target stay; the others become Wednesdays in the weekly gaps and up to 4 earlier starts, as the league sizes engine adds rounds). In 2015/16 the zones then end about 19 February.

## Decisions

Lead decisions of slices 12 and 12b (Max, 13 November and 1 December 2026: decide with the recommended answer and act; no cuts).

1. The game keeps three zones; each form plays the real kind and the real group sizes with the zones' clubs (table above).
2. A club ranks by points a match (zones of different sizes). Seeds play 1 v 4 and 2 v 3, or 1 v 8, 4 v 5, 2 v 7 and 3 v 6; the lower seed is at home first. The groups of 4 of 2020/21 take their clubs in a snake. The groups of 8 of 2013/14 to 2016/17 are North and South.
3. The promotion groups of 8 take the top 5 of each zone and the best 6th (16 clubs, as the real 16). Every other club of a zone plays a relegation group, as every real club did (review round 1: a club with no second stage from February to the season change is a stage left out). A zone of 20 holds the clubs of two or three real series, so its 14 or 15 clubs below the promotion places play in a fixed number of groups near the real size, in a snake by place: 2007/08 four groups (3, 3, 4 and 4; real 4, one of 3 in Série B), 2008/09 two of 7 (real 6, one of 5), 2013/14 to 2016/17 two of 7 or 8 (real 8). The real rule of each group decides who goes down: about a quarter to a third of the tier, as in the real seasons (2007/08: 21 of 60, real 20 of 55; 2013/14: 15 of 60, real 20 of 80). In 2007/08 the snake puts the 19th and 20th in the groups of 4, which relegate two (and one runner-up), and the groups of 3 relegate one.
4. The play-outs of 2013/14 to 2016/17: the third last of each of the six relegation groups (the 6th of a group of 8) play three two-leg ties (real: eight 6ths in four ties): groups 1 v 6, 2 v 5 and 3 v 4 from north to south, the northern at home first, as the page of 2013/14 pairs series A v H, B v G, C v F and D v E; in 2014/15 the neighbours 2 v 1, 4 v 3 and 6 v 5, as D v B, A v C, F v E and H v G. The pages of 2015/16 (D v G, E v H, C v B, A v F) and 2016/17 give no rule: as 2013/14. From 2015/16 the two worse of the three winners play a second round (real: the four winners in two ties). Each loser goes down (2015/16: 4 of 6, real 6 of 8).
5. Points taken into a group: half, rounded up, in 2007/08 and 2008/09 (the season pages' tables: Ribeirão 44 to 22, Penafiel 50 to 25) and in the relegation groups of 2013/14 to 2015/16 (Fafe 33 to 17); a quarter, rounded up, in 2016/17 ("25% of the first-stage points"); Liga 3's bonus points by place; 0 elsewhere. Checked against every start point of the season pages: 2007/08 54 of 55, 2008/09 45 of 47, 2013/14 62 of 64, 2014/15 63 of 63, 2015/16 64 of 64 (half, rounded up), 2016/17 62 of 64 (a quarter, rounded up). The others differ by one or two points or name a club twice.
6. Finals of one match at a neutral ground: venue flag 4 of the round (as EngFirst's final), which Stadium::set_fixture_venue 0x85c260 gives the nation's stadium or a free venue of the nation. A final between group winners decides the title only.
7. 2019/20 (L22, "play in full"): the season plays in full; then the two clubs with the most points a match of all zones go up and none go down (row por-165; the zones are of one size, so points a match orders as points). LigaPro's own row keeps its 2 down: its reprieve came from the licence refusals of Vitória de Setúbal and Aves, outside the game.
8. 2020/21: the qualification groups take the clubs below the eight promotion clubs place by place (the 3rd that is not in, then the 4ths and so on) until 32. With the extra division on, the six other promotion clubs and the 16 qualifiers stay, and every other club of the zones leaves the tier at the change, so Liga 3 starts with 24 (with the two clubs down from LigaPro). With the extra division off there is no Liga 3, so no qualification groups.
9. The tie of the Liga 3 club and Liga Portugal 2's 16th, and the two ties of 2016/17, wait for the Segunda Liga's table. Liga Portugal 2's 16th (17th and 18th in 2016/17) holds a relegation play-off place (+0xc0) from the Segunda Liga's set_up_rules.
10. Liga 3's start points from 2024/25: the place's 6 to 1 of the FPF's format of 2023/24 (point 15), and 1, 2 or 3 more from 15, 20 and 25 points of the first stage, 0 in all below 10 points. The rule gives all 24 start points of 2024/25 and 2025/26 (Anadia's 19 points of 2024/25 are in the table of the Portuguese page; the English page has 22). 30 points and more were not seen. The FPF's own documents of 2024/25 on were not readable (HTTP 403).
11. Away goals (`tools/seasons/tie_rules.tsv`, file por_second_b): off in 2005/06 and 2007/08 (two level ties with unequal away goals went to penalties), on in 2017/18 and 2018/19 (ties decided on them), off in 2024/25 (a level tie with unequal away goals went to extra time). A season without such a tie takes the rule of the same competition: the Segunda Divisão to 2008/09 off, the Campeonato Nacional de Seniores and Campeonato de Portugal on, Liga 3 off. The caller passes the rule to `season_po_knockout_make_rules`; the other callers of the builder keep away goals on.

## Real and played numbers (the zones)

The game's databases hold the clubs: each database of a start to 2020/21 has 60 clubs in the three zones and 143 to 274 more Portuguese clubs outside the top two divisions (Third Division, A Lower Division), and a name match of the season pages finds the real clubs of the tier in the season's own database (2013/14 74 of 80, 2015/16 79 of 80, 2016/17 78 of 80, 2017/18 77 of 80, 2018/19 62 of 72, 2019/20 68 of 72, 2020/21 85 of 96; some of the rest are other spellings). The tier's class plays three zones of 20 (PorSecondB::create_table 0x7d2400 stores 20 at 0x7d2412, the zone builder 0x7d2870 wants 20 at 0x7d2965, the chain 0x7cfbf0 reads slots 0 and 1), and the club lists of a new game hold no list for the tier (`2026-10-17-club-moves-and-names.md`: series that do not match the three database zones). The real series are not built yet:

| Season | Real series | Real clubs | Played | Entrants of the second stage: real, played | Down: real, played |
|---|---|---|---|---|---|
| 2002/03, 2003/04, 2004/05 | 3 (20, 20 and 19) | 59 | 3 of 20 (60) | the same | 11, 12 and the play-out (2004/05 none) |
| 2005/06 | 4 (14, 14, 14, 16) | 58 | 3 of 20 (60) | 4 winners, 3 winners and the best 2nd | 14, 12 |
| 2006/07 | 4 of 14 | 56 | 60 | as 2005/06 | 12, 12 |
| 2007/08 | 4 (14, 13, 14, 14) | 55 | 60 | 4 groups of 6, 3 of 6; 4 winners, 3 winners and the best 2nd | 20 (row; the page's infobox says 19), 21 |
| 2008/09 | 4 (12, 12, 11, 12) | 47 | 60 | as 2007/08 | 12 (row; the page shows 15), 18 |
| 2009/10 | 3 (15, 16, 16) | 47 | 60 | the same | 14, 12 |
| 2010/11, 2011/12 | 3 of 16 | 48 | 60 | the same | 14, 12 |
| 2012/13 | 3 of 16 | 48 | 60 | none | 6, 12 |
| 2013/14, 2014/15 | 8 of 10 | 80 | 60 | top 2 of 8; top 5 of 3 and the best 6th. Relegation groups 8 of 8; 6 of 7 or 8 | 20 (4 play-out losers), 15 (3) |
| 2015/16, 2016/17 | 8 of 10 | 80 | 60 | the same; 2016/17 also the swap of 7th to 10th between neighbouring series (not played) | 22 (6 play-out losers), 16 (4) |
| 2017/18 | 5 of 16 | 80 | 60 | 5 winners and the best 3 runners-up; top 2 of 3 and the best two 3rds | 30, 12 |
| 2018/19 | 4 of 18 | 72 | 60 | top 2 of 4; as 2017/18 | 20, 12 |
| 2019/20 | 4 of 18 | 72 | 60 | none (L22) | 0, 0 |
| 2020/21 | 8 of 12 | 96 | 60 | 8 winners; top 2 of 3 and the best two 3rds. Qualification: 2nd to 5th of 8; the next 32 clubs | 72 leave with 22 that stay; 36 leave |

## The format table

The notes of each form (`season_shape.h`): play-out `playout:3`; play-off of four `ladder:4`; knockout of 8 `ladder:8`; group of the zone winners `group:3`; 2007/08 and 2008/09 the structure `groups` with `ladder:4`; 2013/14 to 2016/17 `groups` with `ladder:2` and `playout:6`; 2020/21 `group:4`; Liga 3 `ladder:1`; and the Segunda Liga `playout:1` (2021/22 on) or `playout:2` (2016/17). Row por-174 (2020/21) gives `group:4`: `tools/seasons/encode_leagues.py` reads "N promotion series of M" as promotion groups of M (po_other `group:M`) and a "qualification series" as no promotion play-off. Row por-165 (2019/20) gives `table` (no play-off, L22).
