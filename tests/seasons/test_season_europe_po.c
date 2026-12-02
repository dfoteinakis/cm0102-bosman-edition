/* The plan of the European play-off shape and the Eredivisie's forms (0.7.4 slice 3, item P26). The real entrants are
 * those of the season pages (en.wikipedia.org "20xx-yy Eredivisie", nl.wikipedia.org "Eredivisie 20xx/yy") and the
 * KNVB rules of 1 August 2026, art. 2. */
#include "season_europe_po.h"

#include <stdio.h>
#include <string.h>

static int failures;

#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); failures++; } } while (0)

/* The game file registers the forms; here the test keeps the Dutch one. */
static SeasonEuropeFormFn ned;

void season_europe_po_register(const char *file, SeasonEuropeFormFn fn)
{
    if (!strcmp(file, "hol_prm")) ned = fn;
}

/* The table places (from 1) of bracket b, from a first row, direct places and a cup winner's row. */
static int places(const SeasonEuropeForm *f, int direct, int cup_row, int rows, int b, int out[4])
{
    int pick[SEASON_EUROPE_PO_MAX_BRACKETS][SEASON_EUROPE_PO_MAX_CLUBS];
    int first = season_europe_po_first_row(f, direct, cup_row, rows);
    if (first < 0 || !season_europe_po_pick(f, first, cup_row, rows, pick)) return 0;
    for (int k = 0; k < f->b[b].clubs; k++) out[k] = pick[b][k] + 1;
    return 1;
}

static int same(const int *a, int p, int q, int r, int s) { return a[0] == p && a[1] == q && a[2] == r && a[3] == s; }

static void check_forms(void)
{
    SeasonEuropeForm f;
    CHECK(ned != NULL);
    if (!ned) return;
    CHECK(!ned(2001, &f) && !ned(2004, &f));                     /* the nacompetitie groups, no European play-off */
    CHECK(ned(2005, &f) && f.brackets == 3 && f.first == 2 && f.b[2].legs == 2 && f.b[2].final_legs == 2);
    CHECK(ned(2006, &f) && f.brackets == 3);
    CHECK(ned(2007, &f) && f.brackets == 2 && f.first == 2);
    CHECK(ned(2008, &f) && f.brackets == 1 && f.first == 0 && f.b[0].legs == 2 && f.b[0].final_legs == 2);
    CHECK(ned(2018, &f) && f.b[0].legs == 2);
    CHECK(!ned(2019, &f));                                      /* abandoned */
    CHECK(ned(2020, &f) && f.b[0].legs == 1 && f.b[0].final_legs == 1);
    CHECK(ned(2021, &f) && f.b[0].legs == 2 && ned(2022, &f) && f.b[0].final_legs == 2);
    CHECK(ned(2023, &f) && f.b[0].legs == 1 && ned(2026, &f) && f.b[0].legs == 1 && ned(2030, &f));
    for (int s = 2005; s <= 2030; s++)
        if (ned(s, &f)) {
            CHECK(season_europe_po_valid(&f) && f.skip_cup_winner);
            CHECK(season_europe_po_clubs(&f) == 4 * f.brackets);
        }
}

static void check_places(void)
{
    SeasonEuropeForm f;
    int p[4];
    if (!ned) return;
    /* 2005/06: 2 to 5, 6 to 9 and 10 to 13. */
    ned(2005, &f);
    CHECK(places(&f, -1, -1, 18, 0, p) && same(p, 2, 3, 4, 5));
    CHECK(places(&f, -1, -1, 18, 1, p) && same(p, 6, 7, 8, 9));
    CHECK(places(&f, -1, -1, 18, 2, p) && same(p, 10, 11, 12, 13));
    /* 2007/08: the cup winner Feyenoord (6th) did not play: Groningen 7th, NEC 8th, Roda 9th and Utrecht 10th did. */
    ned(2007, &f);
    CHECK(places(&f, -1, 5, 18, 0, p) && same(p, 2, 3, 4, 5));
    CHECK(places(&f, -1, 5, 18, 1, p) && same(p, 7, 8, 9, 10));
    /* From 2008/09: the four clubs after the direct places. 2012/13: four direct places, Utrecht 5th to Heerenveen 8th. */
    ned(2012, &f);
    CHECK(places(&f, 4, -1, 18, 0, p) && same(p, 5, 6, 7, 8));
    /* 2008/09: the cup winner Heerenveen (5th) did not play: 6th to 9th. */
    ned(2008, &f);
    CHECK(places(&f, 4, 4, 18, 0, p) && same(p, 6, 7, 8, 9));
    /* 2024/25 and 2025/26: the cup winner 7th did not play: 5, 6, 8 and 9. */
    ned(2024, &f);
    CHECK(places(&f, 4, 6, 18, 0, p) && same(p, 5, 6, 8, 9));
    /* 2026/27 (KNVB art. 2): three direct places, so 4th to 7th; a cup winner 1st to 3rd gives its place on: 5th to 8th;
     * a cup winner 4th to 7th does not play and the 8th does. */
    ned(2026, &f);
    CHECK(places(&f, 3, -1, 18, 0, p) && same(p, 4, 5, 6, 7));
    CHECK(places(&f, 3, 1, 18, 0, p) && same(p, 5, 6, 7, 8));
    CHECK(places(&f, 3, 4, 18, 0, p) && same(p, 4, 6, 7, 8));
    /* No known places (the original's seeding) or a table too short: no play-off. */
    CHECK(!places(&f, -1, -1, 18, 0, p));
    CHECK(!places(&f, 16, -1, 18, 0, p));
}

static void check_order(void)
{
    int o[4];
    /* Two legs: the better placed club at home in the second leg (list 0 is at home first): 4th v 1st, 3rd v 2nd. */
    season_europe_po_order(4, 2, o);
    CHECK(same(o, 3, 0, 2, 1));
    /* One match at the better placed club: 1st v 4th, 2nd v 3rd. */
    season_europe_po_order(4, 1, o);
    CHECK(same(o, 0, 3, 1, 2));
    season_europe_po_order(2, 2, o);
    CHECK(o[0] == 1 && o[1] == 0);
    season_europe_po_order(2, 1, o);
    CHECK(o[0] == 0 && o[1] == 1);
}

static void check_valid(void)
{
    SeasonEuropeForm f = {0};
    CHECK(!season_europe_po_valid(&f));
    f.brackets = 1;
    f.b[0] = (SeasonEuropeBracket){4, 2, 1};
    CHECK(season_europe_po_valid(&f));
    f.b[0].clubs = 3;
    CHECK(!season_europe_po_valid(&f));
    f.b[0] = (SeasonEuropeBracket){2, 0, 2};
    CHECK(season_europe_po_valid(&f));
    f.b[0].final_legs = 3;
    CHECK(!season_europe_po_valid(&f));
    f.b[0].final_legs = 1;
    f.brackets = SEASON_EUROPE_PO_MAX_BRACKETS + 1;
    CHECK(!season_europe_po_valid(&f));
}

int main(void)
{
    check_valid();
    check_forms();
    check_places();
    check_order();
    printf("%s (%d failures)\n", failures ? "FAIL" : "ok", failures);
    return failures != 0;
}
