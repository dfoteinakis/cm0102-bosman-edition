# The fields of the engine's cups (0.7.4, L33)

The cups: Belgian, Danish, Greek, Dutch and Russian cups, Turkish Cup, Emperor's Cup and J.League Cup, each season with an engine row in `tools/seasons/cup_formats/`. The Coppa Italia and the Coppa Italia Serie C have no field here. The code: `season_cup_engine_field` in `season_cup_engine.c` (Cup classes, League classes and rows with groups). The tables: `tools/seasons/cup_fields.tsv`, `cup_field_names.tsv`, `cup_field_clubs.tsv` (`make_cup_fields.py`).

## The rule

1. Every club of the divisions that really enter (`full`), by the division that the club has in the game.
2. The clubs that the page of the edition names, when the game holds a club of the same nation with that long name. A season after the last page takes the names of the last page.
3. The missing places: the other clubs of the nation, the divisions of `near` first, then the division of the highest level.

Second teams and the two clubs with no top-up (0x90db40, 0x90db54) do not enter. With more clubs of steps 1 and 2 than places, the weakest of step 2 and then of step 1 stay out. The list is in the order of the divisions, then of strength, so the strongest enter last. The page's round of entry of a lower club is not used.

The Emperor's Cup of 2020 keeps its entrant rule (`who`). Its 48 amateur places go to the named clubs first.

## How the names were read

The season pages in `cup_field_names.tsv` (column `pages`) were read on 2 December 2026. A program took the two sides of each match, the groups and the brackets of each page, and compared them with the clubs of the nation in each season database: the same name without accents, legal forms (FC, SK and so on) and word order. Where no name was the same, it took a name that differs by at most two letters. It took no name that fits two clubs of a database. Some clubs of the databases have another name (a sponsor, a new name) and were not found, so the counts are low, not high. A wrong match is possible. No person compared each pair by hand.

- The Danish page of 2010/11 and the Belgian pages of 2012/13 to 2015/16 name some clubs only by text. Some Russian pages of 2003/04 to 2011/12 give the early rounds by name in one column.
- The Dutch page of 2016/17 names no preliminary rounds: 41 of its 103 places are filled.
- The Russian page of 2026/27 holds the first rounds only: the names of 2025/26 join its names. The Emperor's Cup of 2026 and the J.League Cup of 2026 have no page: the 2025 names stay.
- The divisions of `full`: the source column of `cup_fields.tsv`. The Russian second division enters in real life but its zones hold 108 clubs in the databases for about 50 to 80 real ones, so it is in `near` and its real clubs are named.
- The second tier of Turkey before 2009/10: no page read says that all its clubs enter. Its named clubs enter, then it fills.

## Not covered

- Seasons that play the class's own form: Danish Cup to 2005/06, Belgian Cup to 2011/12, the Turkish Cup of 2012/13 to 2016/17 (the 0.6.0 group code) and every cup in 2001/02.
- In a game the club moves and the results of the seasons change the divisions, so the counts of a played season differ from the table. No game has run.

## The count of each edition

Computed from the season database of the edition (the latest one at or before it), before the club moves. Real clubs: the row's clubs. Found by name: the clubs of the page that the database holds. Whole divisions, by name and filled: the places of steps 1, 2 and 3. Clubs in the game below the real clubs: every club of the nation that can enter is in the field.

| Cup | Season | Database | Real clubs | Found by name | Of the whole divisions | By name | Filled | Clubs in the game |
|---|---|---|---|---|---|---|---|---|
| `bel_fa_cup` | 2012/13 | September 2012 | 292 | 125 | 68 | 65 | 76 | 209 |
| `bel_fa_cup` | 2013/14 | Autumn 2013 | 286 | 131 | 68 | 68 | 75 | 211 |
| `bel_fa_cup` | 2014/15 | October 2014 | 293 | 112 | 68 | 51 | 30 | 149 |
| `bel_fa_cup` | 2015/16 | October 2015 | 294 | 120 | 68 | 58 | 42 | 168 |
| `bel_fa_cup` | 2016/17 | October 2016 | 312 | 122 | 68 | 61 | 41 | 170 |
| `bel_fa_cup` | 2017/18 | October 2017 | 312 | 132 | 68 | 65 | 44 | 177 |
| `bel_fa_cup` | 2018/19 | October 2018 | 312 | 114 | 68 | 52 | 53 | 173 |
| `bel_fa_cup` | 2019/20 | October 2019 | 311 | 121 | 68 | 59 | 48 | 175 |
| `bel_fa_cup` | 2020/21 | November 2020 | 312 | 124 | 67 | 65 | 42 | 174 |
| `bel_fa_cup` | 2021/22 | October 2021 | 312 | 136 | 68 | 72 | 15 | 155 |
| `bel_fa_cup` | 2022/23 | October 2022 | 314 | 134 | 56 | 81 | 26 | 163 |
| `bel_fa_cup` | 2023/24 | October 2023 | 358 | 142 | 59 | 88 | 19 | 166 |
| `bel_fa_cup` | 2024/25 | October 2024 | 296 | 135 | 59 | 82 | 23 | 164 |
| `bel_fa_cup` | 2025/26 | December 2025 | 301 | 146 | 58 | 90 | 24 | 172 |
| `bel_fa_cup` | 2026/27 | October 2026 | 277 | 144 | 58 | 88 | 28 | 174 |
| `den_cup` | 2006/07 | September 2005 | 102 | 56 | 44 | 23 | 35 | 102 |
| `den_cup` | 2007/08 | November 2007 | 104 | 62 | 44 | 21 | 39 | 104 |
| `den_cup` | 2008/09 | September 2008 | 108 | 62 | 44 | 25 | 39 | 108 |
| `den_cup` | 2009/10 | September 2009 | 107 | 69 | 44 | 31 | 32 | 107 |
| `den_cup` | 2010/11 | September 2010 | 108 | 69 | 44 | 28 | 36 | 108 |
| `den_cup` | 2011/12 | September 2011 | 106 | 68 | 44 | 26 | 36 | 106 |
| `den_cup` | 2012/13 | September 2012 | 108 | 73 | 44 | 34 | 30 | 108 |
| `den_cup` | 2013/14 | Autumn 2013 | 107 | 73 | 44 | 32 | 31 | 107 |
| `den_cup` | 2014/15 | October 2014 | 108 | 76 | 44 | 33 | 19 | 96 |
| `den_cup` | 2015/16 | October 2015 | 108 | 70 | 44 | 28 | 25 | 97 |
| `den_cup` | 2016/17 | October 2016 | 108 | 67 | 44 | 25 | 29 | 98 |
| `den_cup` | 2017/18 | October 2017 | 102 | 67 | 44 | 26 | 32 | 102 |
| `den_cup` | 2018/19 | October 2018 | 102 | 70 | 44 | 27 | 30 | 101 |
| `den_cup` | 2019/20 | October 2019 | 102 | 67 | 43 | 25 | 34 | 102 |
| `den_cup` | 2020/21 | November 2020 | 104 | 67 | 44 | 24 | 22 | 90 |
| `den_cup` | 2021/22 | October 2021 | 104 | 66 | 44 | 23 | 23 | 90 |
| `den_cup` | 2022/23 | October 2022 | 104 | 66 | 44 | 26 | 20 | 90 |
| `den_cup` | 2023/24 | October 2023 | 104 | 68 | 44 | 27 | 31 | 102 |
| `den_cup` | 2024/25 | October 2024 | 104 | 66 | 44 | 24 | 34 | 102 |
| `den_cup` | 2025/26 | December 2025 | 104 | 60 | 44 | 19 | 39 | 102 |
| `gre_cup` | 2002/03 | Original 3.9.68 | 52 | 45 | 32 | 15 | 5 | 52 |
| `gre_cup` | 2003/04 | October 2003 | 52 | 42 | 32 | 14 | 6 | 52 |
| `gre_cup` | 2004/05 | October 2003 | 66 | 46 | 32 | 21 | 13 | 66 |
| `gre_cup` | 2005/06 | September 2005 | 65 | 47 | 32 | 22 | 11 | 65 |
| `gre_cup` | 2006/07 | September 2005 | 67 | 45 | 32 | 20 | 15 | 67 |
| `gre_cup` | 2007/08 | November 2007 | 69 | 60 | 30 | 33 | 6 | 69 |
| `gre_cup` | 2008/09 | September 2008 | 70 | 63 | 30 | 37 | 3 | 70 |
| `gre_cup` | 2009/10 | September 2009 | 70 | 66 | 30 | 39 | 1 | 70 |
| `gre_cup` | 2010/11 | September 2010 | 67 | 57 | 30 | 30 | 7 | 67 |
| `gre_cup` | 2011/12 | September 2011 | 57 | 44 | 30 | 15 | 12 | 57 |
| `gre_cup` | 2012/13 | September 2012 | 62 | 53 | 30 | 26 | 6 | 62 |
| `gre_cup` | 2013/14 | Autumn 2013 | 46 | 45 | 30 | 16 | 0 | 46 |
| `gre_cup` | 2014/15 | October 2014 | 46 | 45 | 30 | 16 | 0 | 46 |
| `gre_cup` | 2015/16 | October 2015 | 34 | 33 | 30 | 4 | 0 | 34 |
| `gre_cup` | 2016/17 | October 2016 | 34 | 31 | 30 | 4 | 0 | 34 |
| `gre_cup` | 2017/18 | October 2017 | 33 | 30 | 30 | 3 | 0 | 33 |
| `gre_cup` | 2018/19 | October 2018 | 73 | 55 | 30 | 28 | 15 | 73 |
| `gre_cup` | 2019/20 | October 2019 | 84 | 71 | 30 | 44 | 10 | 84 |
| `gre_cup` | 2020/21 | November 2020 | 14 | 13 | 14 | 0 | 0 | 14 |
| `gre_cup` | 2021/22 | October 2021 | 119 | 78 | 30 | 51 | 38 | 119 |
| `gre_cup` | 2022/23 | October 2022 | 85 | 50 | 30 | 23 | 32 | 85 |
| `gre_cup` | 2023/24 | October 2023 | 79 | 49 | 30 | 24 | 25 | 79 |
| `gre_cup` | 2024/25 | October 2024 | 80 | 53 | 30 | 28 | 22 | 80 |
| `gre_cup` | 2025/26 | December 2025 | 31 | 26 | 30 | 1 | 0 | 31 |
| `gre_cup` | 2026/27 | October 2026 | 28 | 25 | 27 | 1 | 0 | 28 |
| `hol_cup` | 2003/04 | October 2003 | 88 | 69 | 35 | 38 | 15 | 88 |
| `hol_cup` | 2004/05 | October 2003 | 85 | 63 | 35 | 33 | 17 | 85 |
| `hol_cup` | 2005/06 | September 2005 | 87 | 57 | 35 | 28 | 24 | 87 |
| `hol_cup` | 2006/07 | September 2005 | 88 | 65 | 35 | 34 | 19 | 88 |
| `hol_cup` | 2007/08 | November 2007 | 87 | 73 | 36 | 39 | 12 | 87 |
| `hol_cup` | 2008/09 | September 2008 | 88 | 72 | 36 | 39 | 13 | 88 |
| `hol_cup` | 2009/10 | September 2009 | 88 | 74 | 36 | 41 | 11 | 88 |
| `hol_cup` | 2010/11 | September 2010 | 93 | 82 | 36 | 49 | 8 | 93 |
| `hol_cup` | 2011/12 | September 2011 | 92 | 73 | 36 | 42 | 14 | 92 |
| `hol_cup` | 2012/13 | September 2012 | 92 | 73 | 36 | 42 | 14 | 92 |
| `hol_cup` | 2013/14 | Autumn 2013 | 82 | 66 | 35 | 34 | 13 | 82 |
| `hol_cup` | 2014/15 | October 2014 | 85 | 62 | 34 | 30 | 21 | 85 |
| `hol_cup` | 2015/16 | October 2015 | 85 | 73 | 34 | 40 | 11 | 85 |
| `hol_cup` | 2016/17 | October 2016 | 103 | 61 | 34 | 28 | 41 | 103 |
| `hol_cup` | 2017/18 | October 2017 | 105 | 90 | 33 | 59 | 13 | 105 |
| `hol_cup` | 2018/19 | October 2018 | 107 | 85 | 34 | 53 | 20 | 107 |
| `hol_cup` | 2019/20 | October 2019 | 106 | 85 | 34 | 54 | 18 | 106 |
| `hol_cup` | 2020/21 | November 2020 | 110 | 89 | 34 | 57 | 19 | 110 |
| `hol_cup` | 2021/22 | October 2021 | 90 | 84 | 34 | 52 | 4 | 90 |
| `hol_cup` | 2022/23 | October 2022 | 86 | 82 | 34 | 50 | 2 | 86 |
| `hol_cup` | 2023/24 | October 2023 | 110 | 88 | 34 | 56 | 20 | 110 |
| `hol_cup` | 2024/25 | October 2024 | 110 | 92 | 34 | 60 | 16 | 110 |
| `hol_cup` | 2025/26 | December 2025 | 110 | 94 | 34 | 62 | 14 | 110 |
| `hol_cup` | 2026/27 | October 2026 | 110 | 90 | 34 | 57 | 19 | 110 |
| `jap_emp_cup` | 2003/04 | October 2003 | 80 | 41 | 28 | 17 | 35 | 80 |
| `jap_emp_cup` | 2004/05 | October 2003 | 80 | 43 | 28 | 18 | 34 | 80 |
| `jap_emp_cup` | 2005/06 | September 2005 | 80 | 43 | 28 | 18 | 34 | 80 |
| `jap_emp_cup` | 2006/07 | September 2005 | 80 | 37 | 28 | 14 | 38 | 80 |
| `jap_emp_cup` | 2007/08 | November 2007 | 82 | 38 | 28 | 14 | 40 | 82 |
| `jap_emp_cup` | 2008/09 | September 2008 | 88 | 49 | 28 | 23 | 37 | 88 |
| `jap_emp_cup` | 2009/10 | September 2009 | 88 | 46 | 28 | 20 | 40 | 88 |
| `jap_emp_cup` | 2010/11 | September 2010 | 88 | 50 | 28 | 23 | 37 | 88 |
| `jap_emp_cup` | 2011/12 | September 2011 | 88 | 46 | 28 | 18 | 42 | 88 |
| `jap_emp_cup` | 2012/13 | September 2012 | 88 | 53 | 28 | 26 | 34 | 88 |
| `jap_emp_cup` | 2013/14 | Autumn 2013 | 88 | 60 | 28 | 33 | 27 | 88 |
| `jap_emp_cup` | 2014/15 | October 2014 | 88 | 61 | 28 | 35 | 25 | 88 |
| `jap_emp_cup` | 2015/16 | October 2015 | 88 | 54 | 28 | 28 | 32 | 88 |
| `jap_emp_cup` | 2016/17 | October 2016 | 88 | 54 | 28 | 28 | 32 | 88 |
| `jap_emp_cup` | 2017/18 | October 2017 | 88 | 63 | 28 | 36 | 24 | 88 |
| `jap_emp_cup` | 2018/19 | October 2018 | 88 | 65 | 28 | 37 | 23 | 88 |
| `jap_emp_cup` | 2019/20 | October 2019 | 52 | 21 | 4 (rule) | 19 | 29 | 52 |
| `jap_emp_cup` | 2020/21 | November 2020 | 90 | 69 | 28 | 41 | 21 | 90 |
| `jap_emp_cup` | 2021/22 | October 2021 | 88 | 79 | 28 | 51 | 9 | 88 |
| `jap_emp_cup` | 2022/23 | October 2022 | 88 | 76 | 28 | 48 | 12 | 88 |
| `jap_emp_cup` | 2023/24 | October 2023 | 88 | 74 | 28 | 47 | 13 | 88 |
| `jap_emp_cup` | 2024/25 | October 2024 | 88 | 72 | 28 | 45 | 15 | 88 |
| `jap_j_cup` | 2002/03 | Original 3.9.68 | 16 | 16 | 16 | 0 | 0 | 16 |
| `jap_j_cup` | 2003/04 | October 2003 | 16 | 16 | 16 | 0 | 0 | 16 |
| `jap_j_cup` | 2004/05 | October 2003 | 18 | 17 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2005/06 | September 2005 | 18 | 16 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2006/07 | September 2005 | 18 | 16 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2007/08 | November 2007 | 18 | 14 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2008/09 | September 2008 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2009/10 | September 2009 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2010/11 | September 2010 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2011/12 | September 2011 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2012/13 | September 2012 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2013/14 | Autumn 2013 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2014/15 | October 2014 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2015/16 | October 2015 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2016/17 | October 2016 | 18 | 18 | 16 | 2 | 0 | 18 |
| `jap_j_cup` | 2017/18 | October 2017 | 20 | 19 | 16 | 4 | 0 | 20 |
| `jap_j_cup` | 2018/19 | October 2018 | 20 | 19 | 16 | 3 | 1 | 20 |
| `jap_j_cup` | 2019/20 | October 2019 | 19 | 19 | 16 | 3 | 0 | 19 |
| `jap_j_cup` | 2020/21 | November 2020 | 20 | 22 | 16 | 4 | 0 | 20 |
| `jap_j_cup` | 2021/22 | October 2021 | 20 | 20 | 16 | 4 | 0 | 20 |
| `jap_j_cup` | 2022/23 | October 2022 | 20 | 20 | 16 | 4 | 0 | 20 |
| `jap_j_cup` | 2023/24 | October 2023 | 60 | 57 | 28 | 29 | 3 | 60 |
| `jap_j_cup` | 2024/25 | October 2024 | 60 | 59 | 28 | 32 | 0 | 60 |
| `rus_cup` | 2002/03 | Original 3.9.68 | 144 | 139 | 34 | 106 | 4 | 144 |
| `rus_cup` | 2003/04 | October 2003 | 132 | 86 | 34 | 68 | 30 | 132 |
| `rus_cup` | 2004/05 | October 2003 | 119 | 98 | 34 | 68 | 17 | 119 |
| `rus_cup` | 2005/06 | September 2005 | 115 | 84 | 34 | 65 | 16 | 115 |
| `rus_cup` | 2006/07 | September 2005 | 119 | 87 | 34 | 60 | 25 | 119 |
| `rus_cup` | 2007/08 | November 2007 | 114 | 80 | 34 | 47 | 33 | 114 |
| `rus_cup` | 2008/09 | September 2008 | 123 | 75 | 34 | 45 | 44 | 123 |
| `rus_cup` | 2009/10 | September 2009 | 120 | 76 | 34 | 46 | 40 | 120 |
| `rus_cup` | 2010/11 | September 2010 | 116 | 79 | 34 | 47 | 35 | 116 |
| `rus_cup` | 2011/12 | September 2011 | 114 | 77 | 34 | 44 | 36 | 114 |
| `rus_cup` | 2012/13 | September 2012 | 108 | 100 | 34 | 67 | 7 | 108 |
| `rus_cup` | 2013/14 | Autumn 2013 | 110 | 100 | 34 | 67 | 9 | 110 |
| `rus_cup` | 2014/15 | October 2014 | 105 | 95 | 34 | 62 | 9 | 105 |
| `rus_cup` | 2015/16 | October 2015 | 105 | 89 | 34 | 56 | 15 | 105 |
| `rus_cup` | 2016/17 | October 2016 | 96 | 90 | 34 | 56 | 6 | 96 |
| `rus_cup` | 2017/18 | October 2017 | 96 | 91 | 34 | 59 | 3 | 96 |
| `rus_cup` | 2018/19 | October 2018 | 92 | 86 | 33 | 54 | 5 | 92 |
| `rus_cup` | 2019/20 | October 2019 | 96 | 92 | 34 | 59 | 3 | 96 |
| `rus_cup` | 2020/21 | November 2020 | 90 | 89 | 34 | 55 | 1 | 90 |
| `rus_cup` | 2021/22 | October 2021 | 99 | 95 | 34 | 61 | 4 | 99 |
| `rus_cup` | 2022/23 | October 2022 | 107 | 94 | 33 | 62 | 12 | 107 |
| `rus_cup` | 2023/24 | October 2023 | 107 | 94 | 34 | 60 | 13 | 107 |
| `rus_cup` | 2024/25 | October 2024 | 107 | 92 | 34 | 58 | 15 | 107 |
| `rus_cup` | 2025/26 | December 2025 | 107 | 87 | 34 | 53 | 20 | 107 |
| `rus_cup` | 2026/27 | October 2026 | 107 | 89 | 34 | 55 | 18 | 107 |
| `tur_cup` | 2002/03 | Original 3.9.68 | 48 | 47 | 18 | 29 | 1 | 48 |
| `tur_cup` | 2003/04 | October 2003 | 47 | 44 | 18 | 26 | 3 | 47 |
| `tur_cup` | 2004/05 | October 2003 | 48 | 48 | 18 | 30 | 0 | 48 |
| `tur_cup` | 2005/06 | September 2005 | 54 | 47 | 18 | 29 | 7 | 54 |
| `tur_cup` | 2006/07 | September 2005 | 54 | 50 | 18 | 32 | 4 | 54 |
| `tur_cup` | 2007/08 | November 2007 | 54 | 47 | 18 | 30 | 6 | 54 |
| `tur_cup` | 2008/09 | September 2008 | 54 | 51 | 18 | 34 | 2 | 54 |
| `tur_cup` | 2009/10 | September 2009 | 72 | 66 | 38 | 32 | 2 | 72 |
| `tur_cup` | 2010/11 | September 2010 | 72 | 63 | 38 | 29 | 5 | 72 |
| `tur_cup` | 2011/12 | September 2011 | 57 | 57 | 38 | 19 | 0 | 57 |
| `tur_cup` | 2017/18 | October 2017 | 159 | 134 | 88 | 52 | 19 | 159 |
| `tur_cup` | 2018/19 | October 2018 | 166 | 133 | 88 | 50 | 28 | 166 |
| `tur_cup` | 2019/20 | October 2019 | 160 | 142 | 88 | 58 | 14 | 160 |
| `tur_cup` | 2020/21 | November 2020 | 145 | 143 | 88 | 57 | 0 | 145 |
| `tur_cup` | 2021/22 | October 2021 | 133 | 128 | 88 | 43 | 2 | 133 |
| `tur_cup` | 2022/23 | October 2022 | 148 | 126 | 88 | 43 | 17 | 148 |
| `tur_cup` | 2023/24 | October 2023 | 164 | 132 | 88 | 49 | 27 | 164 |
| `tur_cup` | 2024/25 | October 2024 | 155 | 136 | 88 | 53 | 14 | 155 |
| `tur_cup` | 2025/26 | December 2025 | 155 | 133 | 88 | 50 | 17 | 155 |
| `tur_cup` | 2026/27 | October 2026 | 146 | 119 | 88 | 45 | 13 | 146 |
