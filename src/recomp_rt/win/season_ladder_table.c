/* The divisions that play a play-off ladder or a play-out (0.7.4 slice 2, season_ladder.h), one row a line. A nation
 * slice adds its rows here, each on a line of its own, with the rules table rows and sources that give the form.
 *
 * Columns: file, first and last season of the rules rows (last 0: every later row), a part of the playoffs text,
 * clubs, first place, semi-final legs, final, level rule of the preliminary ties, semi-finals and final, points gap,
 * points window, direct relegation places below the play-out (0: none), a part of the down text, play-out points gap,
 * re-seeding of each round by place (1) or a fixed bracket (0); then, by name, the days between the legs of a two-leg
 * final (.final_gap; none: EngFirst's 4). */
#include "season_ladder.h"

#include <stddef.h>

#define PEN LADDER_PENALTIES
#define HIGH LADDER_HIGHER_PLACE
#define ETH LADDER_ET_HIGHER
#define SPA_PO "3rd to 6th (reserve teams excluded, next club moves up) play off for 1 place"

const SeasonLadder season_ladder_rows[] = {
    /* P01. EFL Championship from 2026/27 (rows eng-279, eng-289): 3rd to 8th, one-match eliminators 5th v 8th and 6th v
     * 7th at the higher place, semi-finals of two legs with the 3rd and the 4th (the second leg at the higher place), a
     * one-match final at Wembley. The semi-finals re-seed: the 3rd plays the lowest-placed club left, the 4th the other
     * (en.wikipedia "EFL Championship play-offs", a link of the rows). Level ties: extra time and penalties, as the 0.7.3
     * semi-finals and final; the page gives no rule for the eliminators, so they take the same (inference). */
    {"eng_first", 2026, 0, "5v8 and 6v7 single-leg eliminators", 6, 3, 2, LADDER_NEUTRAL, PEN, PEN, PEN, 0, 0, 0, NULL,
     -1, 1},
    /* P09. Serie B 2004/05 to 2012/13 (rows ita-54 to ita-190): 3rd to 6th, semi-finals 3rd v 6th and 4th v 5th and a
     * final, all of two legs. A level aggregate sends the better place through, in the final after extra time
     * (it.wikipedia "Serie B 2004-2005": goal difference, extra time in the final, then the better-placed club;
     * "Serie B 2010-2011": a semi-final won on the better place after 2-2; the final's extra time in the later seasons
     * is an inference from 2004/05). Not held when the 3rd leads the 4th by more than 9 points (the 3rd goes up). The
     * play-out of the same rows (item P12 in these seasons): the 4th-last v the 5th-last over two legs, the better place
     * stays on a level aggregate ("Serie B 2010-2011": the play-out loser down on the worse place after 0-0 and 2-2), not
     * held over a 4-point gap (the 4th-last goes down), with 3 direct places below it. */
    {"ita_ser_b", 2004, 2012, "3rd to 6th, semi-finals and final over two legs", 4, 3, 2, LADDER_TWO_LEGS, HIGH, HIGH,
     ETH, 9, 0, 3, "play-out 4th-last v 5th-last (two legs; not held if gap over 4 points)", 4, 0},
    /* P18. Segunda División from 2010/11 (rows spa-75 to spa-211): 3rd to 6th (a reserve side passed over), semi-finals
     * 3rd v 6th and 4th v 5th and a final, all of two legs, the higher place at home in the second leg.
     * The level rule. 2010/11: away goals, extra time and penalties (en.wikipedia "2011 Segunda División play-offs": the
     * final Granada v Elche 0-0 and 1-1, Granada on away goals; the semi-final Granada v Celta on penalties). From
     * 2011/12: away goals, extra time (away goals count in it), then the club higher in the table, no penalties
     * (marca.com 6 July 2011: "se decidirá el equipo clasificado por su mejor posición"; RFEF circular 4 of 2015/16,
     * disposición séptima: "no se resolverán por el sistema de lanzamientos desde el punto de penal"; the 2014 final
     * Córdoba over Las Palmas on away goals). From 2021/22 no away goals and no penalties: extra time, then the higher
     * place (RFEF normas 2021/22 of Primera and Segunda; es.wikipedia "Promoción de ascenso a Primera División": "Desde
     * la temporada 2021-22 no se aplica la regla del gol de visitante ni existe la tanda de penaltis"). The away goals
     * rule of each season is a row of tools/seasons/tie_rules.tsv (spa_second 2010 yes, 2021 no), which the play-off's
     * stage takes (season_ties.c).
     * The days between the legs of the final (en.wikipedia "2011 Segunda División play-offs" to "2020 ...", the match
     * listings): 3 in 2010/11 to 2013/14 (15 and 18 June 2011, 13 and 16 June 2012, 19 and 22 June 2013, 19 and 22 June
     * 2014), 4 in 2014/15 (17 and 21 June 2015), 3 in 2015/16 to 2019/20 (15 and 18 June 2016, 21 and 24 June 2017, 13
     * and 16 June 2018 (laliga.com; the page's lead says 17), 20 and 23 June 2019, 20 and 23 August 2020), then 13 and
     * 20 June 2021 (7), 11 and 19 June 2022 (8, es.wikipedia "Segunda División de España 2021-22"), 11 and 17 June 2023
     * (6), 16 and 23 June 2024 (7), 15 and 21 June 2025 (6), 14 and 20
     * June 2026 (6; es.wikipedia "Promoción de ascenso a Primera División de España" and the season pages); from 2026/27
     * 6 (inference). The semi-finals keep EngFirst's 4 days (real: 3 or 4). */
    {"spa_second", 2010, 2010, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, PEN, PEN, PEN, 0, 0, 0, NULL, -1, 0,
     .final_gap = 3},
    {"spa_second", 2011, 2013, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 3},
    {"spa_second", 2014, 2014, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 4},
    {"spa_second", 2015, 2019, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 3},
    {"spa_second", 2020, 2020, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 7},
    {"spa_second", 2021, 2021, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 8},
    {"spa_second", 2022, 2022, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 6},
    {"spa_second", 2023, 2023, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 7},
    {"spa_second", 2024, 0, SPA_PO, 4, 3, 2, LADDER_TWO_LEGS, ETH, ETH, ETH, 0, 0, 0, NULL, -1, 0,
     .final_gap = 6},
};

const int season_ladder_row_count = (int)(sizeof season_ladder_rows / sizeof season_ladder_rows[0]);
