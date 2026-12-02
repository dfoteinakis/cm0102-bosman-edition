/* The divisions that play a play-off ladder or a play-out (0.7.4 slice 2, season_ladder.h), one row a line. A nation
 * slice adds its rows here, each on a line of its own, with the rules table rows and sources that give the form.
 *
 * Columns: file, first and last season of the rules rows (last 0: every later row), a part of the playoffs text,
 * clubs, first place, semi-final legs, final, level rule of the preliminary ties, semi-finals and final, points gap,
 * points window, direct relegation places below the play-out (0: none), a part of the down text, play-out points gap,
 * re-seeding of each round by place (1) or a fixed bracket (0). */
#include "season_ladder.h"

#include <stddef.h>

#define PEN LADDER_PENALTIES
#define HIGH LADDER_HIGHER_PLACE
#define ETH LADDER_ET_HIGHER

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
    /* P10, P12. Serie B 2013/14 to 2016/17 (rows ita-207 to ita-258): 3rd to 8th, but only the clubs within 14 points
     * of the 3rd; one-match preliminary ties 5th v 8th and 6th v 7th at the higher place, then two-leg semi-finals with
     * the 3rd and the 4th and a two-leg final. Not held when the 3rd leads the 4th by more than 9 points. Level ties as
     * the rows of 2017/18 on (it.wikipedia "Serie B 2019-2020", Spareggi: the preliminary tie extra time, then the
     * better place with no penalties; the semi-finals and the final the better place on a level aggregate, with no
     * extra time; inference for these seasons from the rows' "aggregate tie goes to the better-placed club"). The
     * play-out as P09's. */
    {"ita_ser_b", 2013, 2016, "only clubs within 14 points of the 3rd", 6, 3, 2, LADDER_TWO_LEGS, ETH, HIGH, HIGH, 9,
     14, 3, "play-out 4th-last v 5th-last (two legs; not held if gap over 4 points)", 4, 0},
    /* P11, P12. Serie B from 2017/18 (rows ita-275 to ita-445): 3rd to 8th whatever the points, the same rounds and
     * level ties (it.wikipedia "Serie B 2019-2020": the final Frosinone 0-1 Spezia, Spezia 0-1 Frosinone, Spezia up as
     * the better place with no extra time). Not held when the 3rd leads the 4th by more than 14 points ("15 or more").
     * The play-out: the 4th-last v the 5th-last over two legs, the better place stays on a level aggregate ("Serie B
     * 2019-2020": the 16th at home in the second leg, "si salva la squadra ... miglior piazzamento"), 3 direct places
     * below it (2018/19: the 15th v the 16th of 19). The rows give the gap of 4 points; the row of 2018/19 names none
     * and keeps it (inference). The texts of the down column differ by season; each holds "+ play-out". */
    {"ita_ser_b", 2017, 0, "3rd to 8th regardless of the points gap", 6, 3, 2, LADDER_TWO_LEGS, ETH, HIGH, HIGH, 14, 0,
     3, "+ play-out", 4, 0},
};

const int season_ladder_row_count = (int)(sizeof season_ladder_rows / sizeof season_ladder_rows[0]);
