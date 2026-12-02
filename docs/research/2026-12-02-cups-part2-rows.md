# The engine rows of slice 24: cups part 2 (0.7.4, items C13 to C21 and C23)

The rows are in `tools/seasons/cup_formats/` (`nir.tsv`, `sco.tsv`, `spa.tsv`, `wel.tsv`, `pol.tsv`, `kor.tsv`, `fin.tsv`). The ties of each round come from the season pages named in `tools/seasons/cup_ties.tsv` (ctest `season_cup_ties`). An entry is 2 x the ties of the round less the winners of the round before. No game has run with these rows: the dates that the engine gives each extra round are not proved.

## Rows and sources

- Irish Cup 2008/09 to 2026/27 (C16): ties of the season pages. 2014/15 counts 40 ties, because three clubs of the draw withdrew (page text). 2016/17 and 2021/22 have a bye in the second round (page text). 2022/23 counts the 37 ties that the page lists. 2017/18 plays "Round 2A" (one tie) as a 42nd tie of the first round. Replays in the fifth round, the sixth round and the quarter-finals (page text 2012/13). Replayed semi-finals to 2011/12 rest on the replay of 2008/09 (inference). Extra time in the early rounds of 2008/09 to 2013/14 and of 2021/22 on is an inference. 2002/03 to 2007/08 keep the class form: their pages do not add up to a list of rounds.
- Scottish Cup 2007/08 to 2026/27 (C23). 2002/03 to 2006/07: the class's 50 clubs and seven rounds (8, 10, 16, 8, 4, 2, 1 ties) are the pages'. 2018/19 has a bye (Selkirk withdrew, page text). Replays in 2022/23 in the preliminary round only (three on the page). One replay of 2025/26 is not played.
- Copa del Rey 2002/03 to 2026/27 (C23). 2005/06 is open: its rounds ran in parallel (18 preliminary ties, then Second Division ties), and the row of 2002 plays. The prelims of 2002/03 to 2004/05 and of 2025/26 on have two legs (pages).
- Welsh League Cup (C15). 2002/03: rsssf walcup03 (two preliminary ties, legs to the semi-finals). 2003/04: rsssf walcup04 names the same rounds. 2004/05: the page names 20 clubs but its ties give 18. 2006/07: four groups, home and away, the top two to one-match quarter-finals. 2007/08 to 2009/10: the class's six groups. 2013/14: four clubs enter in the third round. From 2019/20 the real draws are regional (north and south): the engine draws one field. 2026/27 has no page: the row of 2025 stays.
- Ekstraklasa Cup 2006/07 to 2008/09 (C14): four groups of four home and away, two-leg quarter-finals and semi-finals, one final (pl.wikipedia "Puchar Ekstraklasy (2006/2007)", "(2007/2008)", "(2008/2009)"). The away goals rule of the two-leg ties is the class's (inference).
- Korean League Cup (C13). 2007 and 2008: two groups of six, the runners-up against the two AFC clubs, the winners in the semi-finals (`early=1`). 2009: groups of six and five, two-leg knockout, no away goals (Busan v Seongnam ended 3-3 on aggregate and went to penalties, page 2009). 2010: three groups of five, the two best thirds go through. 2011: two groups of six and four AFC clubs. The AFC clubs are the strongest clubs, not those of the Asian competition. 2004 to 2006 (one table, no final) are open.
- Finnish Cup (C20). 2017 (real 2016/17): five early rounds (6, 31, 16, 8, 4 ties), five groups of six, the five winners and the winners of three play-off ties of the runners-up and the best third to the quarter-finals. The same row plays 2018; its early rounds (4, 20, 10, 4 ties) differ: open. 2019 to 2021: open, the class form (the Kakkonen path of 2019 and 2020 has no source; 2021 needs groups of two divisions).
- Scottish Challenge Cup (C21). 2025/26: one table of 30 clubs, six matches each, the first 22 join the ten Championship clubs. The three pots are by strength, two opponents of each, one at home (the page gives three pots and regional sections; the two-per-pot rule is an inference). 2026/27: 40 clubs. No database holds a Scottish B team, so ten clubs of the leagues below enter.
- EFL Trophy (C18): `season_cup_groups.c` `academy_sides`, `tools/seasons/make_academy_table.py` from `rules-0.6.0/eng-academy.tsv`. The 16 sides of the season by the second-team records of the database. A 2016 or older start holds none, so the class's eight Conference clubs and eight more English clubs fill. The sides may play at home and a level match has no shoot-out (open).

## The classes

The addresses are in the head comments of `season_cup_engine.c` (WelLgeCup, KorLeagueCup) and `season_kind_cups.c` (NirCup, PolLgeCup, FinCup, ScoChalCup).

## Shape changes (for the lead)

- `league=6`: a league phase, one League_Stage with a fixed match list (`season_cup_league_draw`, 12 to 40 clubs).
- `early=1`: the byes enter before the group winners.
- A row that starts with a group stage plays with fewer clubs when the nation has too few.
- `season_cup_engine_more` takes no club of another nation's division (record +0x5d).

## Entrants by name

`run-logs/0.7.4-s24b/entrants-by-name.tsv`: cup, edition, database, real size, found by name, filled. A match by name is not proof: some are false, and a page's links can hold clubs that did not enter. The game takes the strongest clubs of the nation, not the named ones. The Irish databases hold 37 to 95 clubs, so the first rounds of the Irish Cup are smaller there.

## Dates

The `dates` column gives the dates of a row (`season_cup_row_dates`). A class's own dates do not fit the Korean, Welsh, Ekstraklasa and Challenge Cup rows and the Copa del Rey rows of 2006/07 to 2018/19 (two legs of the last 32 meet the last 16, 0x84d410, 0x84d4b3).

- From the pages: Korean finals of 2010 and 2011 and first days; Welsh 2002/03 (rsssf), 2005/06, 2010/11, 2012/13, 2021/22; Copa del Rey 2011/12 and 2012/13; Challenge Cup league and knockout days of 2025/26; the Ekstraklasa knockout of 2006/07.
- Inference: the Korean group days and the knockout of 2007 and 2009 except the first day and the final; the Welsh group days of 2006/07 from the seventh on, and 2013/14, 2014/15, 2019/20 and 2024/25 before the quarter-finals, and the rest of 2025/26; Copa del Rey 2006/07 before the semi-finals; the Ekstraklasa group days; the Challenge Cup league days of 2026/27 between the first and the last, and its final.
