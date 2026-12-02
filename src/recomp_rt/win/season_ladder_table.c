/* The divisions that play a play-off ladder or a play-out (0.7.4 slice 2, season_ladder.h), one row a line. A nation
 * slice adds its rows here, each on a line of its own, with the rules table rows and sources that give the form.
 *
 * Columns: file, first and last season of the rules rows (last 0: every later row), a part of the playoffs text,
 * clubs, first place, semi-final legs, final, level rule of the preliminary ties, semi-finals and final, points gap,
 * points window, direct relegation places below the play-out (0: none), a part of the down text, play-out points gap. */
#include "season_ladder.h"

#include <stddef.h>

#define PEN LADDER_PENALTIES
#define HIGH LADDER_HIGHER_PLACE

const SeasonLadder season_ladder_rows[] = {
    /* P01. EFL Championship from 2026/27 (rows eng-279, eng-289): 3rd to 8th, one-match eliminators 5th v 8th and 6th v
     * 7th at the higher place, semi-finals of two legs with the 3rd and the 4th, a one-match final at Wembley. The
     * eliminator winners meet the 3rd (6th v 7th) and the 4th (5th v 8th) as in a bracket; the semi-finals and the
     * final keep the 0.7.3 rules (extra time and penalties). Source: the EFL decision of 2025, the rows' links. */
    {"eng_first", 2026, 0, "5v8 and 6v7 single-leg eliminators", 6, 3, 2, LADDER_NEUTRAL, PEN, PEN, PEN, 0, 0, 0, NULL,
     -1},
    /* P09. Serie B 2004/05 to 2012/13 (rows ita-54 to ita-190): 3rd to 6th, semi-finals 3rd v 6th and 4th v 5th and a
     * final, all of two legs; a level aggregate sends the better place through; not held when the 3rd leads the 4th
     * by more than 9 points (the 3rd goes up). The play-out of the same rows (P12 in these seasons): the 4th-last v the
     * 5th-last over two legs, the better place stays on a level aggregate, not held over a 4-point gap (the 4th-last
     * goes down), with 3 direct places below it. */
    {"ita_ser_b", 2004, 2012, "3rd to 6th, semi-finals and final over two legs", 4, 3, 2, LADDER_TWO_LEGS, HIGH, HIGH,
     HIGH, 9, 0, 3, "play-out 4th-last v 5th-last (two legs; not held if gap over 4 points)", 4},
};

const int season_ladder_row_count = (int)(sizeof season_ladder_rows / sizeof season_ladder_rows[0]);
