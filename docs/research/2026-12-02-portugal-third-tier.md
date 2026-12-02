# Portugal's third tier after its series (0.7.4 slice 12)

Spec: `docs/specs/2026-12-01-release-0.7.4-spec.md`, slice 12 (issue 173). Items P22 to P25, S12 and S13 of `docs/research/2026-12-01-format-items.tsv`. Code: `src/recomp_rt/win/season_por_third.c` and `season_por_third_plan.c`, ctest `season_por_third_plan`.

## Real life and the game

The rows of `docs/research/rules-0.6.0/por.tsv` (por_second and por_second_b) give the real formats. The season pages of en.wikipedia.org for the seasons 2005/06 to 2025/26 (Segunda Divisão, Campeonato Nacional de Seniores, Campeonato de Portugal, Liga 3 and Liga Portugal 2; read 2 December 2026) give the legs, the venues and the clubs that went up.

The game holds the tier as PorSecondB: three zones of up to 20 clubs to 2020/21 (the class's own table and stage slots 0 and 1), and two groups from 2021/22 with the Portuguese extra division (`season_divisions.c`). The real tier had 3, 4, 5 or 8 series. New zones are out of scope (items O15 to O30), so each season plays the real kind of its second stage with the clubs of the zones.

| Seasons | Real form | The game |
|---|---|---|
| 2001/02 to 2003/04 (P24) | 16th of each zone in a play-out of three at neutral grounds; 2 down in 2001/02, the last club down in 2002/03 and 2003/04 | play-out group of the place above the direct places of each zone, home and away; 2 or 1 down by the row's text |
| 2004/05 (P25) | lowest Açores club v the Açores champion of the Terceira Divisão | accepted under L5: the Terceira Divisão is not in the game |
| 2005/06, 2006/07 (S13) | 4 series winners, two-leg semi-finals, final at a neutral ground; the finalists go up | 3 zone winners and the best runner-up, two-leg semi-finals, final of one match |
| 2007/08, 2008/09 (S12) | top 6 of each series in a promotion group; the group winners in two-leg semi-finals; final | a promotion group of the top 4 of each zone; the 3 group winners and the best runner-up in two-leg semi-finals; final |
| 2009/10 to 2011/12 (S13) | the 3 zone winners in a group, home and away; the first 2 go up | the same |
| 2013/14 to 2015/16 (S12) | top 2 of 8 series in two promotion groups of 8; winners up; runners-up play off over two legs; relegation groups with play-outs | top 2 of each zone and the best two 3rds in two groups of 4 (a snake); winners up; runners-up play off over two legs; a play-out group of three |
| 2016/17 (S12, P22) | as 2015/16, but the runners-up play the Segunda Liga's 17th and 18th over two legs | the same groups; each runner-up plays the Segunda Liga's 17th or 18th over two legs |
| 2017/18 to 2019/20 (S13) | knockout of 8, two-leg quarter-finals and semi-finals, final at the Estádio Nacional; the semi-final winners go up | knockout of 8: top 2 of each zone and the best two 3rds |
| 2020/21 (S13) | the 8 series winners in two promotion series of 4, home and away; the winners go up | two groups of 4: top 2 of each zone and the best two 3rds |
| 2021/22, 2022/23 (S12, P23) | top 4 of each series in two promotion series of 4; winners up; the runners-up play over two legs; the winner plays Liga Portugal 2's 16th over two legs; relegation series | the same |
| 2023/24 on (S12, P23) | top 4 of each series in one promotion series of 8; the first two go up; the 3rd plays Liga Portugal 2's 16th over two legs (first leg at the Liga 3 club); relegation series of 6 | the same |

A reserve side that may not go up into the division above (`season_playoffs_barred`, as the play-off kind) leaves the promotion places to the next club.

## Time

The zones have 38 rounds, so they end a few days before the update day of the Portuguese entry (day 170, 19 June). The entry waits for the second stage as for a play-off (`season_playoffs_hold`, at most 60 days after the update day). A phase is built only when it ends at least 2 days before the end of that wait.

Days left when the zones were complete, and the days each form needs (format-row check runs of 2 December 2026, `recomp: por third` lines):

| Season | Days left (with the wait) | Need |
|---|---|---|
| 2001/02 | 71 | play-out group of 3: about 30 |
| 2007/08 | 71 | groups of 4 (6 rounds, 42 days) + semi-finals 9 + final 5 = 56; groups of 6 (10 rounds) need 71 + 14 = 85 |
| 2016/17 | 65 | groups of 4 (38 to 42 days) + ties 9 = 51; groups of 8 (14 rounds) need about 99 |
| 2021/22 | 159 | promotion series 42, relegation series of 8 98 |
| 2023/24 | 143 (no wait needed) | promotion series of 8 98 + tie 9 |

So the promotion groups of 6 (2007/08, 2008/09) and of 8 (2013/14 to 2016/17) cannot be played after zones of 38 rounds, and groups of 4 are played. The relegation groups of those seasons are not played: the zones' places relegate, and 2013/14 to 2016/17 keep a play-out group of three.

## Decisions

Lead decisions of slice 12 (Max, 13 November and 1 December 2026: decide with the recommended answer and act).

1. The game keeps three zones; each form plays the real kind with the zones' clubs (table above).
2. A club ranks by points a match (zones of different sizes). Seeds play 1 v 4 and 2 v 3, or 1 v 8, 4 v 5, 2 v 7 and 3 v 6; the lower seed is at home first. Two groups take the eight in a snake (ranks 1, 4, 5, 8 and 2, 3, 6, 7).
3. Groups of 4 where the real groups of 6 or 8 do not fit (Time).
4. The play-off group of slice 4 meets home and away and has no neutral ground, so the play-out of 2001/02 to 2003/04 meets home and away, and a final is one match at the better seed's ground.
5. Points start from 0 in each second-stage group (the 2023/24 to 2025/26 tables have 14 matches a club and their totals match; the relegation series rules give no carried points that we know of).
6. The two promotion series of Liga 3 in 2021/22 and 2022/23 take the top 4 of each series (inference).
7. 2019/20 plays the row's format: the game plays the season to its end (the pandemic items X10 and X11 are other nations').
8. 2020/21: the Liga 3 qualification series of the 2nd to 5th of each series is not played; the club moves of `season_divisions.c` form Liga 3 by table place.
9. The tie of the Liga 3 club and Liga Portugal 2's 16th, and the two ties of 2016/17, wait for the Segunda Liga's table. Liga Portugal 2's 16th (17th and 18th in 2016/17) holds a relegation play-off place (+0xc0) from the Segunda Liga's set_up_rules.

## The format table

The notes of each form (`season_shape.h`): play-out `playout:3`; play-off of four `ladder:4`; knockout of 8 `ladder:8`; group of the zone winners `group:3`; the promotion groups of 2007/08 to 2016/17 the structure `groups` with `ladder:4` (2007/08, 2008/09) or `ladder:2` and `playout:3`; Liga 3 `ladder:1`; and the Segunda Liga `playout:1` (2021/22 on) or `playout:2` (2016/17). Row por-174 (2020/21) gives `ladder:4`: the encoder reads "2 promotion series of 4" as four play-off places. The game plays two groups of 4 and notes `ladder:4`. A reading of "promotion series of N" as groups is a change of `tools/seasons/encode_leagues.py` (shared), so it is left to the lead.
