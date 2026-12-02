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
    /* P53. J2 2012 to 2015 (rows aus-jap-kor-227 to -230, seasons 2011/12 to 2014/15): 3rd to 6th, one-match
     * semi-finals 3rd v 6th and 4th v 5th at the higher place, a one-match final at a neutral ground (National Stadium
     * 2012 and 2013, Ajinomoto Stadium 2014, Yanmar Stadium Nagai 2015, the ground of the 4th, not of the 3rd); a level
     * match sends the higher place through with no extra time (en.wikipedia "2012 J.League Division 2", "2013 J.League
     * Division 2", "2014 J.League Division 2", "2015 J2 League"). */
    {"jap_j2", 2011, 2014, "3rd to 6th: single-match semi-finals", 4, 3, 1, LADDER_NEUTRAL, HIGH, HIGH, HIGH, 0, 0, 0,
     NULL, -1, 0},
    /* P53. J2 2016 and 2017 (rows aus-jap-kor-231, -232, seasons 2015/16, 2016/17): the same, the final at the higher
     * place (the rows' text; the 2016 final was at Cerezo Osaka, 4th, against Fagiano Okayama, 6th). */
    {"jap_j2", 2015, 2016, "3rd to 6th: single-match semi-finals", 4, 3, 1, LADDER_AT_HIGHER, HIGH, HIGH, HIGH, 0, 0,
     0, NULL, -1, 0},
    /* J2 2023 (row aus-jap-kor-238, season 2022/23): the final at Japan National Stadium ("2023 J2 League"). Not played
     * yet (item X19): J1 sends 1 down and takes 3 up that year (it grows to 20), and season_ladder_rules acts only when
     * the division above relegates the direct places and one more, so the game plays the play-off of four. */
    {"jap_j2", 2022, 2022, "a final at a neutral ground", 4, 3, 1, LADDER_NEUTRAL, HIGH, HIGH, HIGH, 0, 0, 0, NULL, -1,
     0},
    /* P53. J2 2024, 2025 and 2026/27 (rows aus-jap-kor-239, -240, -242): the final at the higher place (2024 Okayama,
     * 5th, hosted Sendai, 6th; 2025 at JEF United, 3rd; "2024 J2 League", "2025 J2 League"). The 2025/26 row (the
     * special season, S05) has another text and plays no ladder; the 2027/28 row's texts are unknown. */
    {"jap_j2", 2023, 2024, "3rd to 6th play-off, single matches; winner promoted", 4, 3, 1, LADDER_AT_HIGHER, HIGH,
     HIGH, HIGH, 0, 0, 0, NULL, -1, 0},
    {"jap_j2", 2026, 2026, "3rd to 6th play-off, single matches; winner promoted", 4, 3, 1, LADDER_AT_HIGHER, HIGH,
     HIGH, HIGH, 0, 0, 0, NULL, -1, 0},
};

const int season_ladder_row_count = (int)(sizeof season_ladder_rows / sizeof season_ladder_rows[0]);
