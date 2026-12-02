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
| 2007/08 (S12) | top 6 of each series in a promotion group of 6 (half their points, rounded up); the other 8 in two relegation groups of 4 (half points), the last two of each and the worse of the two runners-up down; the 4 group winners in two-leg semi-finals, final at Pombal (22 June 2008) | the top 6 of each zone in a promotion group of 6 (half points); the bottom 8 of each zone in two relegation groups of 4 (half points), the last two of each and the worse of the two runners-up down; the 3 group winners and the best runner-up in the knockout of four |
| 2008/09 (S12) | top 6 in a promotion group of 6; the other 6 in a relegation group, 4th to 6th down; semi-finals and final (Águeda, 5 May 2009) | the top 6 of each zone in a promotion group; the bottom 6 in a relegation group of 6 (half points), 4th to 6th down; the knockout of four |
| 2009/10 to 2011/12 (S13) | the 3 zone winners in a group, home and away; the first two go up | the same (the weights of 2009/10's start points are not on the season page: points from 0) |
| 2013/14 to 2015/16 (S12) | top 2 of 8 series in two promotion groups of 8 (points from 0); winners up and a final at Fontelo, Viseu; runners-up play off over two legs; the other 8 of each series in a relegation group of 8 (half points), 7th and 8th down, the 6ths in two-leg play-outs (one round to 2014/15, two from 2015/16) | the top 5 of each zone and the best 6th in two promotion groups of 8 (a snake); winners up and a final at a neutral ground; runners-up two legs; the bottom 8 of each zone in a relegation group of 8 (half points), 7th and 8th down; the two worse 6ths play a two-leg play-out, and from 2015/16 its winner plays the best 6th; the losers go down |
| 2016/17 (S12, P22) | as 2015/16, but the runners-up play the Segunda Liga's 17th and 18th over two legs; relegation groups keep 25% of the points | the same groups; each runner-up plays the Segunda Liga's 17th or 18th over two legs; relegation groups with a quarter of the points (rounded up) |
| 2017/18, 2018/19 (S13) | knockout of 8, two-leg quarter-finals and semi-finals, final at the Estádio Nacional; the semi-final winners go up | top 2 of each zone and the best two 3rds: four two-leg quarter-finals, then one knockout of four (two-leg semi-finals, final at a neutral ground) |
| 2019/20 (S13, L22) | stopped on 8 April 2020: Vizela and Arouca (the most points of all series) up, none down, no play-off | the season in full, then the two clubs with the most points a match of all zones up, none down, no play-off (row por-165) |
| 2020/21 (S13) | the 8 series winners in two promotion series of 4, home and away; the winners go up and meet in a final (Coimbra, 6 June 2021); the 2nd to 5th of each series in eight Liga 3 qualification series of 4, the top 2 of each to Liga 3 | the top 2 of each zone and the best two 3rds in two groups of 4, a final at a neutral ground; the next 32 clubs of the zones (place by place) in eight qualification groups of 4 (a snake); the six other promotion clubs and the 16 qualifiers stay for Liga 3, the other clubs of the zones leave the tier. With no Liga 3 in the next season (no extra division) there are no qualification groups |
| 2021/22, 2022/23 (S12, P23) | top 4 of each series in two promotion series of 4 (points from 0); winners up and a final at the Estádio Nacional (14 May 2022); the runners-up play over two legs; the winner plays Liga Portugal 2's 16th over two legs; the 5th to 12th in four relegation series of 4 with bonus points (5th 8 to 12th 1), the last of each down (2022/23: the last two, 8 down) | the same; the relegation series take the 5th of series 1, the 5th of series 2, the 6th of series 1 and so on in a snake |
| 2023/24 on (S12, P23) | top 4 of each series in one promotion series of 8; the first two go up; the 3rd plays Liga Portugal 2's 16th over two legs (first leg at the Liga 3 club); the 5th to 10th of each series in a relegation series of 6 with bonus points (5th 6 to 10th 1), the last two down | the same |

A reserve side that may not go up into the division above (`season_playoffs_barred`, as the play-off kind) leaves the promotion places to the next club.

## Time

The zones have 38 rounds (PorSecondB::create_schedule 0x7d1c40: 29 August to 11 June), so they end 8 days before the update day of the Portuguese entry (day 170, 19 June). The entry waits for the second stage as for a play-off (`season_playoffs_hold`, at most 60 days after the update day). A phase is built only when it ends at least 2 days before the end of that wait.

The days that each form needs after the zones' last round (`season_por_third_need_days`: groups weekly, the first round at most 9 days after; knockouts from `season_po_knockout_days`):

| Form | Need |
|---|---|
| play-out of three, one meeting | 23 |
| group of 3, two meetings | 30 |
| knockout of four | 13 |
| 2007/08, 2008/09: groups of 6, knockout of four | 85 |
| 2013/14, 2014/15: groups of 8, tie and final | 109 |
| 2015/16, 2016/17: groups of 8, two rounds of ties | 118 |
| knockout of 8 | 22 |
| 2020/21: groups of 4, final | 49 |

The class's dates leave 8 + 60 = 68 days. The forms of 2007/08, 2008/09 and 2013/14 to 2016/17 need more, so in those seasons the zones play earlier, as the real seasons played their second stage from February or March to May or June: the wrap of 0x7d1c40 moves the zones' dates so that the second stage ends by the update day (`season_por_third_zone_dates`: the class's dates on or before the target stay; the others become Wednesdays in the weekly gaps and up to 4 earlier starts, as the league sizes engine adds rounds). In 2015/16 the zones then end about 19 February.

## Decisions

Lead decisions of slices 12 and 12b (Max, 13 November and 1 December 2026: decide with the recommended answer and act; no cuts).

1. The game keeps three zones; each form plays the real kind and the real group sizes with the zones' clubs (table above).
2. A club ranks by points a match (zones of different sizes). Seeds play 1 v 4 and 2 v 3, or 1 v 8, 4 v 5, 2 v 7 and 3 v 6; the lower seed is at home first. Groups take their clubs in a snake (two groups of 8: ranks 1, 4, 5, 8, 9, 12, 13, 16 and 2, 3, 6, 7, 10, 11, 14, 15).
3. The promotion groups of 8 take the top 5 of each zone and the best 6th (16 clubs, as the real 16). The relegation groups take the bottom places of each zone in the real group sizes (2007/08: the bottom 8 in two groups of 4; 2008/09: the bottom 6; 2013/14 to 2016/17: the bottom 8); the clubs between the promotion and the relegation groups play no more.
4. The play-outs of 2013/14 to 2016/17: the real tier had eight 6ths and the game has three. The two worse 6ths (points a match in their groups) play two legs; from 2015/16 the winner then plays the best 6th. Each loser goes down (2013/14: 1 of 3, real 4 of 8; 2015/16: 2 of 3, real 6 of 8).
5. Points taken into a group: half, rounded up, in 2007/08 and 2008/09 (the season pages' tables: Ribeirão 44 to 22, Penafiel 50 to 25) and in the relegation groups of 2013/14 to 2015/16 (Fafe 33 to 17); a quarter, rounded up, in 2016/17 ("25% of the first-stage points"); Liga 3's bonus points by place; 0 elsewhere. The 2008/09 rule and the rounding of 2016/17 are inferences from the tables.
6. Finals of one match at a neutral ground: venue flag 4 of the round (as EngFirst's final), which Stadium::set_fixture_venue 0x85c260 gives the nation's stadium or a free venue of the nation. A final between group winners decides the title only.
7. 2019/20 (L22, Max 3 December): the season plays in full; then the two clubs with the most points a match of all zones go up and none go down (row por-165). LigaPro's own row keeps its 2 down: its reprieve came from the licence refusals of Vitória de Setúbal and Aves, outside the game.
8. 2020/21: the qualification groups take the clubs below the eight promotion clubs place by place (the 3rd that is not in, then the 4ths and so on) until 32. With the extra division on, the six other promotion clubs and the 16 qualifiers stay, and every other club of the zones leaves the tier at the change, so Liga 3 starts with 24 (with the two clubs down from LigaPro). With the extra division off there is no Liga 3, so no qualification groups.
9. The tie of the Liga 3 club and Liga Portugal 2's 16th, and the two ties of 2016/17, wait for the Segunda Liga's table. Liga Portugal 2's 16th (17th and 18th in 2016/17) holds a relegation play-off place (+0xc0) from the Segunda Liga's set_up_rules.
10. The two promotion series of Liga 3 in 2021/22 and 2022/23 take the top 4 of each series; the relegation series of 2021/22 and 2022/23 take the 5th of series 1, the 5th of series 2, the 6th of series 1 and so on, in a snake over four series (the real draw is not known).

## The format table

The notes of each form (`season_shape.h`): play-out `playout:3`; play-off of four `ladder:4`; knockout of 8 `ladder:8`; group of the zone winners `group:3`; 2007/08 and 2008/09 the structure `groups` with `ladder:4`; 2013/14 to 2016/17 `groups` with `ladder:2` and `playout:2` (2013/14, 2014/15) or `playout:3`; 2020/21 `group:4`; Liga 3 `ladder:1`; and the Segunda Liga `playout:1` (2021/22 on) or `playout:2` (2016/17). Row por-174 (2020/21) gives `group:4`: `tools/seasons/encode_leagues.py` reads "N promotion series of M" as promotion groups of M (po_other `group:M`) and a "qualification series" as no promotion play-off. Row por-165 (2019/20) gives `table` (no play-off, L22).
