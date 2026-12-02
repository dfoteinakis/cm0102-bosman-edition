/* The plan of the European play-off shape (season_europe_po.h): which clubs play and in which order. Pure C, no game
 * memory, so the ctest season_europe_po links it alone (tests/seasons/test_season_europe_po.c). */
#include "season_europe_po.h"

int season_europe_po_valid(const SeasonEuropeForm *f)
{
    if (!f || f->brackets < 1 || f->brackets > SEASON_EUROPE_PO_MAX_BRACKETS || f->first < 0) return 0;
    for (int b = 0; b < f->brackets; b++) {
        const SeasonEuropeBracket *k = &f->b[b];
        if (k->clubs != 2 && k->clubs != 4) return 0;
        if (k->clubs == 4 && k->legs != 1 && k->legs != 2) return 0;
        if (k->final_legs != 1 && k->final_legs != 2) return 0;
    }
    return 1;
}

int season_europe_po_clubs(const SeasonEuropeForm *f)
{
    int n = 0;
    for (int b = 0; f && b < f->brackets && b < SEASON_EUROPE_PO_MAX_BRACKETS; b++) n += f->b[b].clubs;
    return n;
}

int season_europe_po_first_row(const SeasonEuropeForm *f, int direct, int cup_row, int rows)
{
    if (!f || rows <= 0) return -1;
    if (f->first > 0) return f->first - 1 < rows ? f->first - 1 : -1;
    if (direct < 0) return -1;
    /* The direct league places go to the best placed clubs in turn; the club that takes the cup place takes none. */
    int row = 0;
    for (int placed = 0; placed < direct && row < rows; row++)
        if (row != cup_row) placed++;
    return row < rows ? row : -1;
}

int season_europe_po_pick(const SeasonEuropeForm *f, int first, int cup_row, int rows,
                          int out[SEASON_EUROPE_PO_MAX_BRACKETS][SEASON_EUROPE_PO_MAX_CLUBS])
{
    if (!season_europe_po_valid(f) || first < 0 || rows > SEASON_EUROPE_PO_MAX_ROWS) return 0;
    int row = first;
    for (int b = 0; b < f->brackets; b++)
        for (int k = 0; k < f->b[b].clubs; k++) {
            if (f->skip_cup_winner && row == cup_row) row++;
            if (row >= rows) return 0;
            out[b][k] = row++;
        }
    return 1;
}

void season_europe_po_order(int clubs, int legs, int order[SEASON_EUROPE_PO_MAX_CLUBS])
{
    static const int two_legs[4] = {3, 0, 2, 1}, one_match[4] = {0, 3, 1, 2};
    static const int final_two[2] = {1, 0}, final_one[2] = {0, 1};
    const int *o = clubs == 2 ? (legs == 2 ? final_two : final_one) : (legs == 2 ? two_legs : one_match);
    for (int i = 0; i < clubs && i < SEASON_EUROPE_PO_MAX_CLUBS; i++) order[i] = o[i];
}
