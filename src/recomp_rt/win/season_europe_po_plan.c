/* The plan of the European play-off shape (season_europe_po.h): which clubs play and in which order. Pure C, no game
 * memory, so the ctest season_europe_po links it alone (tests/seasons/test_season_europe_po.c). */
#include "season_europe_po.h"

static int is_table(const SeasonEuropeBracket *k) { return k->from[0].what == SEASON_EUROPE_TABLE; }

/* 1 when a source of bracket b names an earlier bracket of the right size, or a table place. */
static int source_ok(const SeasonEuropeForm *f, int b, const SeasonEuropeFrom *s)
{
    if (s->what == SEASON_EUROPE_PLACE) return s->n >= 1 && s->n <= SEASON_EUROPE_PO_MAX_ROWS;
    if (s->what < SEASON_EUROPE_WINNER || s->what > SEASON_EUROPE_SEMI_LOSERS || s->n < 0 || s->n >= b) return 0;
    return s->what != SEASON_EUROPE_SEMI_LOSERS || f->b[s->n].clubs == 4;
}

int season_europe_po_valid(const SeasonEuropeForm *f)
{
    if (!f || f->brackets < 1 || f->brackets > SEASON_EUROPE_PO_MAX_BRACKETS || f->first < 0) return 0;
    int tables = season_europe_po_tables(f);
    if (tables < 1) return 0;
    for (int b = 0; b < f->brackets; b++) {
        const SeasonEuropeBracket *k = &f->b[b];
        if (k->clubs != 2 && k->clubs != 4) return 0;
        if (k->clubs == 4 && k->legs != 1 && k->legs != 2) return 0;
        if (k->final_legs != 1 && k->final_legs != 2) return 0;
        if (b < tables) {
            if (k->from[1].what != SEASON_EUROPE_TABLE) return 0;
            continue;
        }
        if (k->clubs != 2 || !source_ok(f, b, &k->from[0])) return 0;
        if (k->from[0].what == SEASON_EUROPE_SEMI_LOSERS) {
            if (k->from[1].what != SEASON_EUROPE_TABLE) return 0;
        } else if (k->from[1].what == SEASON_EUROPE_SEMI_LOSERS || !source_ok(f, b, &k->from[1])) {
            return 0;
        }
    }
    return 1;
}

int season_europe_po_tables(const SeasonEuropeForm *f)
{
    int n = 0;
    while (f && n < f->brackets && n < SEASON_EUROPE_PO_MAX_BRACKETS && is_table(&f->b[n])) n++;
    for (int b = n; f && b < f->brackets && b < SEASON_EUROPE_PO_MAX_BRACKETS; b++)
        if (is_table(&f->b[b])) return 0;               /* a table bracket after a later one */
    return n;
}

int season_europe_po_clubs(const SeasonEuropeForm *f)
{
    int n = 0;
    for (int b = 0; f && b < f->brackets && b < SEASON_EUROPE_PO_MAX_BRACKETS; b++) {
        const SeasonEuropeBracket *k = &f->b[b];
        if (is_table(k)) n += k->clubs;
        else n += (k->from[0].what == SEASON_EUROPE_PLACE) + (k->from[1].what == SEASON_EUROPE_PLACE);
    }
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
    int row = first, tables = season_europe_po_tables(f);
    for (int b = 0; b < tables; b++)
        for (int k = 0; k < f->b[b].clubs; k++) {
            if (f->skip_cup_winner && !f->b[b].cup_plays && row == cup_row) row++;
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
