/* The Eredivisie's European play-offs by season (0.7.4 item P26), on the European play-off shape (season_europe_po.h).
 *
 * Real life (the season pages of en.wikipedia.org "20xx-yy Eredivisie" and nl.wikipedia.org "Eredivisie 20xx/yy",
 * section play-offs; the KNVB rules of 1 August 2026, art. 2, for 2026/27):
 * - 2005/06 and 2006/07: places 2 to 5 played for a Champions League place, 6 to 9 for a UEFA Cup place and 10 to 13
 *   for an Intertoto Cup place, all ties two legs.
 * - 2007/08: places 2 to 5 for the Champions League place, then places 6 to 10 less the cup winner (Feyenoord, 6th) for
 *   the UEFA Cup and Intertoto places, two legs.
 * - 2008/09 to 2018/19: four clubs below the direct European places for one Europa League place (6 to 9, 5 to 8 or
 *   4 to 7 by season), semi-finals best v 4th and 2nd v 3rd, two legs, the better placed club at home in the second leg;
 *   a cup winner among them does not play and the next club does (2016/17: 4, 6, 8 and 9 played).
 * - 2019/20: abandoned, no play-off.
 * - 2020/21: as before, one match a round at the better placed club, for a Conference League place.
 * - 2021/22 and 2022/23: two legs.
 * - From 2023/24: one match a round. 2026/27 (KNVB): places 4 to 7, or 5 to 8 when the cup winner finishes 1st to 3rd;
 *   a cup winner 4th to 7th does not play and the 8th does.
 *
 * Lead decisions (0.7.4 slice 3):
 * - From 2008/09 the first entrant is the club after the direct league places of the coming access list (first 0), so
 *   the play-off decides the Netherlands' last league place in the game's own access list: the real rule of every
 *   season, while the real places (5 to 8 or 6 to 9) moved with the real coefficient rank.
 * - 2005/06 to 2007/08 keep the real places. The cross-bracket ties of those seasons are not played: the UEFA Cup
 *   final's loser in the Intertoto bracket (2005/06, 2006/07) and the play-off of the two losing Champions League
 *   semi-finalists (2007/08); those clubs take the places of their table order. Each bracket is four clubs.
 * - The cup winner never plays in any season (2007/08 is the evidence for the early seasons). */
#include "season_europe_po.h"

static int ned_europe_form(int season, SeasonEuropeForm *f)
{
    if (season < 2005 || season == 2019) return 0;
    *f = (SeasonEuropeForm){0};
    f->skip_cup_winner = 1;
    int legs = season <= 2018 || season == 2021 || season == 2022 ? 2 : 1;
    if (season <= 2007) {
        f->brackets = season <= 2006 ? 3 : 2;
        f->first = 2;
    } else {
        f->brackets = 1;
        f->first = 0;
    }
    for (int b = 0; b < f->brackets; b++) f->b[b] = (SeasonEuropeBracket){4, legs, legs};
    return 1;
}

SEASON_EUROPE_PO("hol_prm", ned_europe_form)
