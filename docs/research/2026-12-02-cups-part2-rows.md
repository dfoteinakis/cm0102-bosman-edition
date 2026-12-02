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

## Third part (slice 24c)

Sources read on 2 December 2026. No game has run.

- C17 and C18, the bonus point: the season pages of the Scottish League Cup (2016-17 to 2026-27) and the EFL Trophy (2016-17 to 2026-27) give 3 points for a win, 1 for a draw and 1 more for the winner of the penalties after a level match. A group is made with match flags 0x1 (argument 18 of League_Stage 0x68b100, +0xab at 0x68b23a). `League_Stage`'s points function (vtable 0x96d0f0 +0x90, 0x68aad0) gives the winner of the penalties +0xc3 (1) and the loser none, so `season_cup_groups_result` gives both one more.
- C17, the rest of the form: level clubs by goal difference and goals (group stage pages, class_rules). The byes and the best group winners are the seeds of the last 16. North and South groups in 2016/17 to 2021/22, none from 2022/23 ("the group stage was not regionalised"). The sections are the clubs by the latitude of their city (inference: the pages name the sections, not the rule).
- C18: "Academies play all group matches away from home" (every page): a fixed match list (`season_cup_guest_matches`). Groups in two sections. The last 32 is regional, from 2017/18 the last 16 too, from 2023/24 the quarter-finals too (sections and rules of the season pages; EFL Trophy rules 2025/26, 5.1.2 to 5.1.4). Level clubs by goal difference and goals (rules, (x)).
- C19, the National League Cup 2024/25 to 2026/27: four groups of eight, four National League clubs and four under-21 sides, each National League club hosts each under-21 side of its group, penalties and the bonus point, the top two to the quarter-finals, winners against runners-up of other groups. The final of 2026 went to penalties after 90 minutes. Dates: the day of most matches of each match day (2024/25: the first four; the pages spread them). 2026/27 has no knockout dates: those of 2025/26. The 16 clubs are the best of the division by last place, not the invited ones. The groups are not regional in the rules (the page states no rule), so they are drawn by chance. The under-21 sides are found by name; a database with none fills as the EFL Trophy does (L33).
- C13, 2004 to 2006: one table, single round robin, no final (Korean League Cup pages 2004 to 2006; match days: rsssf skor04, skor05, skor06; a postponed match keeps its round's day). Tie rule of 2004: points, wins, goal difference, goals (rsssf): the game has no wins rule here, so goal difference, then goals.
- C20, 2019 to 2021: fi.wikipedia "Jalkapallon Suomen Cup 2019", "2020" and "2021", en.wikipedia "2019", "2020" and "2021 Finnish Cup". 2019 and 2020: two Veikkausliiga groups of six (four through), two Ykkonen groups of five in 2019 and of six in 2020 (two through), and four clubs of the Kakkonen Cup and the Regions' Cup (separate competitions: their finalists enter the last 16). Every last-16 tie put a Veikkausliiga club away to one of the others. 2021: three and three groups of four; the Veikkausliiga winners go to the quarter-finals; the runners-up, the Ykkonen winners, the two best Ykkonen runners-up and two Kakkonen clubs play five ties. The match days are the class's months (April to November), not January to March: FinCup starts its season in the year (0x592510, first round on 29 April).
- C20, 2018 stays open (X19-s24): the rounds are 4, 20, 10 and 4 ties (fi.wikipedia 2018), and two third-round winners go past the fourth round to the groups. The engine has no bye of winners in a row with groups.
- X22-s24, Irish Cup: 2004/05 to 2007/08 add up (season pages, the ties in `cup_ties.tsv`). 2002/03 and 2003/04 stay open: winners of the first and second round join two rounds later while new clubs enter, and a round of the engine holds byes or new clubs, not both. The replays of the semi-finals in 2005/06 and 2006/07 are not on the pages: played as one match (inference).
- X20-s24, Copa del Rey 2005/06, stays open: 18 two-leg preliminary ties and 10 single ties of the Second Division run side by side, then 17 ties. It needs a round that holds new clubs and byes of winners, and two knockouts side by side.
- C15: the early rounds are drawn within North and South (by latitude, half and half): the first three rounds of 2014/15 to 2018/19, four rounds in 2019/20 and from 2021/22 (season pages; 2014/15 and 2015/16 state no rule, their ties do). Open: the wildcards of English leagues (Cardiff City, Swansea City, Newport County, Merthyr Town in 2023/24 to 2025/26) are not taken.
- C21, 2025/26: the North section has 12 clubs and the South 18, three pots each (season page); each section is drawn by itself. 2026/27: no pots on the page, one draw. The one table of a season is named "League Phase".
- The date test: `tests/seasons/cup_class_dates.h` holds the round dates of 18 classes for 2002 to 2032, read by running the class's own function (`tools/seasons/make_cup_class_dates.py`). ctest `season_cups` plans each engine row on them.

### season_cup_engine_more (slices 5 and 23)

- It filled with clubs of the nation of the first club of the list, by club nation. A foreign club of the divisions in the first place would have given the wrong nation. It now takes the nation of most clubs, by the nation of the division (or of the club with no division): FC Andorra in Spain is a club of the Copa del Rey, Cardiff City none of the Welsh League Cup. This is the real entry rule (the pyramid of the association).
- No club above the strongest division of the list: right for every engine cup of slices 5, 23 and 24. The Coppa Italia Serie C and the Challenge Cup hold no top-division club in real life. Every other class list holds the top division, so the rule leaves nothing out there.
- The order (highest division first) is L33's "nearest to the real entry level", because the class lists start from the top.
