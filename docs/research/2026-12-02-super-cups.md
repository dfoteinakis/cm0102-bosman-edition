# The super cups of 0.7.4 slice 25

Spec: `docs/specs/2026-12-01-release-0.7.4-spec.md`, slice 25, decisions L9 and L16. Items O03, O07, O08, O09, O12, O13 and O14 of `2026-12-01-format-items.tsv`.

Each cup is a new competition of the 0.6.0 new-cup code (`season_comps.h`, `season_new_cups.c`): an object of the class ItaSuper (constructor 0x65f670) with its own vtable copy, made only in a season game. The formats are rows of `new_cups` in `season_cups_more.c`. The clubs come from `super_clubs` in `season_new_cups.c`.

## The cups

| Item | File | Entry | Record | Rows | Clubs |
|---|---|---|---|---|---|
| O09 | `new_ger_super` | 17 | new, like "German Cup" | `ger.tsv` Supercup, 2008/09 on | Bundesliga champion v DFB-Pokal winner; 2008 the cup runner-up on a double, from 2009 the league runner-up |
| O07 | `new_bra_super` | 11 | new, like "Brazilian Cup" | `bra.tsv` Supercopa do Brasil, 2019/20 on | Série A champion v Copa do Brasil winner; the Série A runner-up on a double |
| O08 | `new_swe_super` | 31 | new, like "Swedish Cup" | `swe.tsv` super cup (Svenska Supercupen), 2006/07 to 2014/15 | Allsvenskan champion v Svenska Cupen winner; the league runner-up on a double |
| O12 | `new_cro_super` | 12 | the data's "Croatian Super Cup" (key id 0x9cf940, no object of the original) | `cro.tsv` super cup, 2001/02 on | Prva HNL champion v Croatian Cup winner; not played on a double |
| O13 | `new_den_super` | 13 | new, like "Danish Cup" | `den.tsv` super cup (Danish Super Cup), 2001/02 to 2004/05 | Superliga champion v Danish Cup winner; the cup runner-up on a double |
| O14 | `new_ita_c2_super` | 21 | new, like "Italian Serie C Cup" | `ita.tsv` Supercoppa di Lega di Seconda Divisione, 2005/06 to 2013/14 | the winners of Serie C2 groups A, B and C (a triangular) to 2010/11; from 2011/12 the winners of groups A and B, two legs |
| O03 | `new_arg_super` | 8 | new, like "Argentine Premier Division" | `arg.tsv` Supercopa Argentina, 2011/12 on | Primera champion v Copa Argentina winner; from 2024/25 the Trofeo de Campeones winner v the Copa Argentina winner |
| O03 | `new_arg_trofeo` | 8 | new | `arg.tsv` Trofeo de Campeones, 2018/19 on | Primera champion v Copa de la Liga winner; from 2024/25 the winners of the last two titles of the Primera (Apertura and Clausura) |
| O03 | `new_arg_intl` | 8 | new | `arg.tsv` Supercopa Internacional, 2021/22 on | Primera champion v Trofeo de Campeones winner |

Entries: the creators of `key_nation_create_all_comps` 0x669180 in code order (`create_argentine_comps` 0x832100 to `create_swedish_comps` 0x8379f0), less the two first calls. The same rule gives the entries of 0.6.0 (England 14, Ireland 20, Italy 21, Norway 24, Russia 27, Turkey 32). The run logs name the entry of each object (`recomp: new competition ... (entry N, ...)`).

The three Argentine super cups had the one comp "super cup" in `arg.tsv`. Their comp is now the cup's name, so each has its own file. The Svenska Supercupen and the Danish Super Cup had the comp "cup", the comp of their national cups (swe_cup, den_cup), so the names kind gave the Svenska Supercupen the name "Svenska Cupen": their comp is now "super cup". The rows of the Supercoppa di Serie C2 had the name "Supercoppa di Lega di Seconda Divisione (Serie C2 to 2008)", which the game cut at 50 characters: they now give "Supercoppa di Lega di Serie C2" to 2007/08 and "Supercoppa di Lega di Seconda Divisione" from 2008/09, when Serie C2 became the Lega Pro Seconda Divisione.

Each club comes from the latest history row of a record (`comp_util_get_latest_placed_club` 0x4afd80). The first source must be a competition that the game holds (its object in g_comp_object_table [0xadadfc]). A second source with no winner in the game gives its place to the first source's runner-up. A first source whose latest history row has no runner-up (an Argentine half season) gives that place to the champion of the title before, or its runner-up when that is the champion; for a league of one table a season that is the champion of the season before. Each cup picks its clubs again on the draw day of its first round, so a cup after the season (the Svenska Supercupen of November, the Supercoppa di Serie C2) takes the titles of that season. A cup whose clubs the season does not give (a double with "not played", or a division that the game does not hold) is not played that season: the before hook of its start_new_season skips it.

## Dates and tie rules

Sources: English Wikipedia (DFL-Supercup, Supercopa do Brasil, Svenska Supercupen, Croatian Football Super Cup, Danish Super Cup, Supercopa Argentina, Trofeo de Campeones de la Liga Profesional, Supercopa Internacional, Supercoppa di Lega di Seconda Divisione) and RSSSF (duitsupcuphist, zwedsupcuphist, kroasupcuphist, densupcuphist), read 2 December 2026.

- DFL-Supercup: the real date of each edition, 2008 to 2026 (23 July 2008, 20 July 2009, 7 August 2010 (the 2010 match page; the cup page gives 8 August), 23 July 2011, 12 August 2012, 27 July 2013, 13 August 2014, 1 August 2015, 14 August 2016, 5 August 2017, 12 August 2018, 3 August 2019, 30 September 2020, 17 August 2021, 30 July 2022, 12 August 2023, 17 August 2024, 16 August 2025, 22 August 2026). Penalties after 90 minutes (the row). Later editions keep the date of 2026.
- Supercopa do Brasil: no dates found. Inference: 2 February of the edition year. The row of 2026/27 gives 24 January 2027. Penalties after 90 minutes (the row).
- Svenska Supercupen: 8 November 2015 found. Inference: 7 March for the editions of 2007 to 2012 (the rows: March, before the season). The editions of 2013 to 2015 pair the titles of that season (the rows: November, after the season): the game plays them on 21 November, with the draw and the clubs on 11 November. With the draw of 30 October (run formats2, 2010 start, 2013 edition) the pick still gave Elfsborg, the 2012 champion; the pick at the season change of about 28 December gave the 2013 champion. So the game's Allsvenskan ended between the end of October and late December. That it ends before 11 November is checked in run formats4, and the real final days (9 and 10 November, 8 November 2015) lie a week after the real last round. Extra time then penalties (2014 went to extra time).
- Croatian Super Cup: the real dates of 2002 to 2006, 2010, 2013, 2014, 2019, 2022 and 2023, all in July. Inference: 14 July for the other editions. Extra time then penalties (the row). Not played in 2001/02 (the clubs did not agree the rules, as in 2000) and 2020/21 (postponed, never played): the double rule alone would play both. The real editions of 2007 to 2009, 2011, 2012, 2015 to 2018, 2021, 2024 and 2025 were not played because one club won the double: the game plays or skips each season by its own results.
- Danish Super Cup: 7 October 2001, 23 July 2002 and 20 July 2004. Not played in 2003.
- Supercoppa di Serie C2: no dates found. Inference: the triangular on 20 and 27 May and 3 June after the season (draw 15 May), each pair once; the two legs of 2011/12 to 2013/14 on 20 and 27 May.
- Argentine super cups: two dates found (Supercopa Argentina 7 November 2012 and 31 January 2014, Trofeo de Campeones 18 December 2021). The real editions often fell in the next season. Inference: each edition plays inside its own row's season, in February to April of its second year, which lies in the season both before and after the calendar move of Argentina (O31, slice 22): the Supercopa Argentina on 15 February (from 2024/25 on 12 April, after the Trofeo), the Trofeo de Campeones on 1 March, the Supercopa Internacional on 29 March.

## Lead decisions

- The Copa Argentina and the Copa de la Liga are new cups of slice 26 (O01, O02). This slice reads them by the files `new_arg_cup` and `new_arg_lge_cup`. Until those exist, their place goes to the Primera runner-up.
- The Supercoppa di Serie C2 triangular is one group of 3 of the 0.6.0 group code with no knockout (`ko_clubs` 1): the group's first wins the cup (`season_cup_groups.c`).
- The Trofeo de Campeones of 2019/20 is not played: its final was never played (row arg-usa-127).
- The first source of the Supercopa Argentina from 2024/25 is the Trofeo de Campeones; with no Trofeo winner yet (a game that starts in 2024 or 2025) the Primera takes its place.
- A winner of a new cup counts only from a history row of the season before the edition or later.
- With changing rules off no season hook runs, so a cup cannot skip a season. There a Croatian double gives the league runner-up, as the other cups do.
