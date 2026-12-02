/* The formats and dates of the group stages of the Asian and South American club cups (0.7.4 slice 27,
 * season_club_groups.h). Rows: docs/research/rules-0.6.0/continental.tsv (asia_club_champ, new acl_two, new
 * sudamericana); the choices: docs/research/2026-12-02-afc-conmebol-cups.md.
 *
 * Years. The AFC Champions League object holds +0x40 = Y, the start year of its season (constructor year argument,
 * 0x831d45), and its rules row is season Y: the row of 2003/04 is the 2004 edition. The Asia entry (6) starts the
 * next edition on 28 August, so an edition of a calendar year (2004 to 2022) plays its groups on their real days in
 * Y + 1 and its knockout up to mid-August of Y + 1, where the real knockout ran to November (lead decision D5). ACL
 * Two holds +0x40 = Y, its season's start year. The Copa Sudamericana holds the edition year E (season_club_cups.c),
 * which the row of season E - 1 gives. */
#include "season_club_groups.h"
#include "season_club_editions.h"

#include <stdio.h>
#include <string.h>

#define MAX_GROUPS_CLUB 16              /* MAX_GROUPS of season_cup_groups.c */
#define NONE CLUB_GROUPS_BYE_EUROPE
#define HOLDER CLUB_GROUPS_BYE_HOLDER
#define LIB3 CLUB_GROUPS_EXTRA_LIB_THIRD

/* file, from, groups, clubs, base clubs, base legs, base pairs, base first, meetings, per group, bye, extra,
 * knockout clubs, knockout legs, first group day, step, final, source */
static const SeasonClubGroupRow rows[] = {
    /* AFC Champions League. 2001/02 keeps the original's zones (the last Asian Club Championship). */
    {"asia_club_champ", 2002, 4, 32, 32, 2, 0, {16, 10, 0}, 2, 1, NONE, 0, 4, "22", {9, 3, 1}, 14, {16, 8, 1},
     "qualifying 13 August to 27 November 2002; 4 groups of 4 from 9 March 2003; semi-finals and final two legs"},
    {"asia_club_champ", 2003, 7, 29, 0, 0, 0, {0}, 2, 1, HOLDER, 0, 8, "222", {10, 2, 1}, 14, {16, 8, 1},
     "7 groups of 4 from 10 February 2004; group winners and the holder to two-legged quarter-finals"},
    {"asia_club_champ", 2004, 7, 29, 0, 0, 0, {0}, 2, 1, HOLDER, 0, 8, "222", {8, 3, 1}, 14, {16, 8, 1},
     "7 groups of 4 from 8 March 2005"},
    {"asia_club_champ", 2005, 6, 25, 0, 0, 0, {0}, 2, 1, HOLDER, 0, 8, "222", {8, 3, 1}, 14, {16, 8, 1},
     "25 clubs from 8 March 2006: 6 groups of 4 and the holder"},
    {"asia_club_champ", 2006, 7, 29, 0, 0, 0, {0}, 2, 1, HOLDER, 0, 8, "222", {7, 3, 1}, 14, {16, 8, 1},
     "from 7 March 2007: 7 groups of 4 and the holder (29 clubs; the row counts 27, the groups of 4 of its text and "
     "https://en.wikipedia.org/wiki/2007_AFC_Champions_League give 28 and the holder)"},
    {"asia_club_champ", 2007, 7, 29, 0, 0, 0, {0}, 2, 1, HOLDER, 0, 8, "222", {12, 3, 1}, 14, {16, 8, 1},
     "29 clubs from 12 March 2008: 7 groups of 4 and the holder"},
    {"asia_club_champ", 2008, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "1221", {10, 3, 1}, 14, {16, 8, 1},
     "8 groups of 4 from 10 March 2009; single-match round of 16, two-legged quarter-finals and semi-finals, "
     "single-match final"},
    {"asia_club_champ", 2009, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "1221", {23, 2, 1}, 14, {16, 8, 1},
     "2010 edition from 30 January (qualifying); groups from 23 February 2010"},
    {"asia_club_champ", 2010, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "1221", {1, 3, 1}, 14, {16, 8, 1},
     "2011 edition from 12 February (qualifying); groups from 1 March 2011"},
    {"asia_club_champ", 2011, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "1221", {6, 3, 1}, 14, {16, 8, 1},
     "2012 edition from 10 February (qualifying); groups from 6 March 2012"},
    {"asia_club_champ", 2012, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2222", {26, 2, 1}, 14, {16, 8, 1},
     "2013 edition: 8 groups of 4, knockout to a two-legged final"},
    {"asia_club_champ", 2013, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2222", {25, 2, 1}, 14, {16, 8, 1},
     "2014 edition: 8 groups of 4, two-legged knockout and final"},
    {"asia_club_champ", 2014, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2222", {24, 2, 1}, 14, {16, 8, 1},
     "2015 edition"},
    {"asia_club_champ", 2015, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2222", {23, 2, 1}, 14, {16, 8, 1},
     "2016 edition"},
    {"asia_club_champ", 2016, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2222", {20, 2, 1}, 14, {16, 8, 1},
     "2017 edition: groups from 20 February 2017"},
    {"asia_club_champ", 2017, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2222", {12, 2, 1}, 14, {16, 8, 1},
     "2018 edition: groups from 12 February 2018"},
    {"asia_club_champ", 2018, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2222", {4, 3, 1}, 14, {16, 8, 1},
     "2019 edition: groups from 4 March 2019"},
    {"asia_club_champ", 2019, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "1111", {10, 2, 1}, 14, {16, 8, 1},
     "2020 edition: groups from 10 February 2020, single-match knockout"},
    {"asia_club_champ", 2020, 10, 40, 0, 0, 0, {0}, 2, 1, NONE, 0, 16, "1111", {14, 4, 1}, 7, {16, 8, 1},
     "2021 edition: 10 groups of 4 from 14 April 2021; the 10 winners and the 6 best runners-up, single matches"},
    {"asia_club_champ", 2021, 10, 40, 0, 0, 0, {0}, 2, 1, NONE, 0, 16, "1112", {7, 4, 1}, 7, {16, 8, 1},
     "2022 edition from 7 April 2022: 10 groups of 4, single matches, two-legged final"},
    {"asia_club_champ", 2022, 0, 0, 0, 0, 0, {0}, 0, 0, NONE, 0, 0, "", {0}, 0, {0},
     "not held (the edition moves to autumn and spring)"},
    {"asia_club_champ", 2023, 10, 40, 0, 0, 0, {0}, 2, 1, NONE, 0, 16, "2222", {18, 9, 0}, 14, {25, 5, 1},
     "18 September 2023 to 25 May 2024: 10 groups of 4, two-legged knockout and final"},
    /* The ACL Elite: a league stage of East 12 and West 12, eight games each. The cup group engine plays groups of
     * at most 10 clubs: 3 groups of 8 meeting once (7 games), the first five of each and the best sixth to a round
     * of 16 (D6). */
    {"asia_club_champ", 2024, 3, 24, 0, 0, 0, {0}, 1, 5, NONE, 0, 16, "2111", {16, 9, 0}, 21, {3, 5, 1},
     "16 September 2024 to 3 May 2025; two-legged round of 16, finals in Jeddah"},
    {"asia_club_champ", 2025, 3, 24, 0, 0, 0, {0}, 1, 5, NONE, 0, 16, "2111", {15, 9, 0}, 21, {25, 4, 1},
     "15 September 2025 to 25 April 2026"},
    /* A league stage of 32 from 2026/27: 4 groups of 8 meeting once (7 games), the first four of each (D6). */
    {"asia_club_champ", 2026, 4, 32, 0, 0, 0, {0}, 1, 4, NONE, 0, 16, "2111", {14, 9, 0}, 21, {1, 5, 1},
     "14 September 2026 to 1 May 2027"},
    {"asia_club_champ", 2027, 4, 32, 0, 0, 0, {0}, 1, 4, NONE, 0, 16, "2111", {13, 9, 0}, 21, {29, 4, 1},
     "13 September 2027 to 29 April 2028"},

    /* AFC Champions League Two: 8 groups of 4, the first two of each to a two-legged knockout, a single final. */
    {"new_acl_two", 2024, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2221", {17, 9, 0}, 14, {18, 5, 1},
     "17 September 2024 to 18 May 2025"},
    {"new_acl_two", 2025, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2221", {16, 9, 0}, 14, {16, 5, 1},
     "16 September 2025 to 16 May 2026"},
    {"new_acl_two", 2026, 8, 32, 0, 0, 0, {0}, 2, 2, NONE, 0, 16, "2221", {15, 9, 0}, 14, {15, 5, 1},
     "15 September 2026 to 15 May 2027"},

    /* Copa Sudamericana (edition year). A first stage of 32 clubs in ties of one nation (all but Argentina and
     * Brazil), 16 clubs straight to 8 groups of 4 (12 of Argentina and Brazil, the 4 losers of the Libertadores' last
     * qualifying stage: season_liber_qual_losers, until C26 the clubs of the highest reputation in neither cup),
     * the group winners and the eight Libertadores third places to the round of 16. From 2023 the runners-up play
     * those third places first; the engine plays the form of 2021 and 2022 (D7). */
    {"new_sudamericana", 2021, 8, 48, 32, 2, 1, {16, 3, 0}, 2, 1, NONE, LIB3, 16, "2221", {20, 4, 0}, 7,
     {20, 11, 0}, "row 2020/21: 2021 edition, two-legged first stage, final 20 November 2021"},
    {"new_sudamericana", 2022, 8, 48, 32, 2, 1, {8, 3, 0}, 2, 1, NONE, LIB3, 16, "2221", {5, 4, 0}, 7,
     {1, 10, 0}, "row 2021/22: 2022 edition, final 1 October 2022"},
    {"new_sudamericana", 2023, 8, 48, 32, 1, 1, {7, 3, 0}, 2, 1, NONE, LIB3, 16, "2221", {4, 4, 0}, 7,
     {28, 10, 0}, "row 2022/23: 2023 edition, single-match first stage, final 28 October 2023"},
    {"new_sudamericana", 2024, 8, 48, 32, 1, 1, {5, 3, 0}, 2, 1, NONE, LIB3, 16, "2221", {2, 4, 0}, 7,
     {23, 11, 0}, "row 2023/24: 2024 edition, final 23 November 2024"},
    {"new_sudamericana", 2025, 8, 48, 32, 1, 1, {4, 3, 0}, 2, 1, NONE, LIB3, 16, "2221", {1, 4, 0}, 7,
     {22, 11, 0}, "row 2024/25: 2025 edition, final 22 November 2025"},
    {"new_sudamericana", 2026, 8, 48, 32, 1, 1, {3, 3, 0}, 2, 1, NONE, LIB3, 16, "2221", {7, 4, 0}, 7,
     {21, 11, 0}, "row 2025/26: 2026 edition (inference: the dates of 2025)"},
    {"new_sudamericana", 2027, 8, 48, 32, 2, 1, {2, 3, 0}, 2, 1, NONE, LIB3, 16, "2221", {6, 4, 0}, 7,
     {20, 11, 0}, "row 2026/27: 2027 edition, two-legged first stage (inference: the dates of 2025)"},
};
#define ROW_COUNT ((int)(sizeof rows / sizeof rows[0]))

int season_club_groups_file(const char *file)
{
    for (int i = 0; file && i < ROW_COUNT; i++)
        if (!strcmp(rows[i].file, file)) return 1;
    return 0;
}

const SeasonClubGroupRow *season_club_group_row(const char *file, int y)
{
    const SeasonClubGroupRow *best = NULL;
    for (int i = 0; file && i < ROW_COUNT; i++)
        if (!strcmp(rows[i].file, file) && rows[i].from <= y && (!best || rows[i].from > best->from)) best = &rows[i];
    return best;
}

/* Days are counted from 1 January of the object's year y. A row date is day, month 1 to 12, years after y. */
static int year_len(int year) { return 365 + season_club_is_leap(year); }

static int abs_day(const int8_t d[3], int y)
{
    int n = 0;
    for (int k = 0; k < d[2]; k++) n += year_len(y + k);
    return n + season_club_day_of_year(d[0], d[1], y + d[2]);
}

/* An absolute day (from 1 January of y) as day, month 0 to 11 and years after y. */
static void to_date(int day, int y, int8_t out[3])
{
    int year = y;
    while (day >= year_len(year)) day -= year_len(year), year++;
    while (day < 0) year--, day += year_len(year);
    int m = 12;
    while (m > 1 && season_club_day_of_year(1, m, year) > day) m--;
    out[0] = (int8_t)(day - season_club_day_of_year(1, m, year) + 1);
    out[1] = (int8_t)(m - 1);
    out[2] = (int8_t)(year - y);
}

/* The first absolute day from day on that meets no duty of a national side (at most 7 days later). */
static int free_day(int y, int day)
{
    for (int k = 0; k < 7; k++) {
        int8_t d[3];
        to_date(day + k, y, d);
        int year = y + d[2];
        if (!season_club_meets_duty(year, season_club_day_of_year(d[0], d[1] + 1, year))) return day + k;
    }
    return day;
}

int season_club_groups_base_day(const SeasonClubGroupRow *r, int y, int *doy, int *year)
{
    if (!r || r->groups <= 0 || r->base_clubs <= 0) return 0;
    int8_t d[3];
    to_date(free_day(y, abs_day(r->base_first, y)), y, d);
    *year = y + d[2];
    *doy = season_club_day_of_year(d[0], d[1] + 1, *year);
    return 1;
}

int season_club_groups_make(const char *file, int y, SeasonCupGroups *out)
{
    const SeasonClubGroupRow *r = season_club_group_row(file, y);
    if (!r || r->groups <= 0 || !out) return 0;
    int sizes[MAX_GROUPS_CLUB];
    int direct = r->clubs - r->base_clubs + r->base_clubs / 2;      /* the clubs of the group stage */
    if (r->bye_kind == HOLDER) direct--;
    if (r->groups > MAX_GROUPS_CLUB || !season_cup_group_sizes(direct, r->groups, sizes)) return 0;
    int days = season_cup_group_days(sizes[0], r->meetings);
    int rounds = (int)strlen(r->ko_legs);
    if (days > 10 || rounds < 1 || rounds > 5 || (1 << rounds) != r->ko_clubs) return 0;
    memset(out, 0, sizeof *out);
    out->file = r->file;
    out->from = r->from;
    out->groups = r->groups;
    out->base_rounds = r->base_clubs > 0 ? 1 : 0;
    out->meetings = r->meetings;
    out->per_group = r->per_group;
    out->byes = r->bye_kind == HOLDER;
    out->bye_kind = r->bye_kind;
    out->extra_kind = r->extra_kind;
    out->ko_clubs = r->ko_clubs;
    int first = abs_day(r->group_first, y), last = first;
    for (int d = 0; d < days; d++) {
        int day = free_day(y, first + d * r->step);
        if (day < last) day = last;
        to_date(day, y, out->days[d]);
        last = day + 1;
    }
    /* The group draw: 7 days before the first match day, or the day after the first stage when that is later. */
    int draw = first - 7;
    if (r->base_clubs > 0) {
        int after = free_day(y, abs_day(r->base_first, y)) + (r->base_legs == 2 ? 7 : 0) + 1;
        if (after > draw) draw = after < first - 1 ? after : first - 1;
    }
    to_date(draw, y, out->draw);
    /* The knockout: from 14 days after the last group match day to the final, evenly; ko[] from the final back. */
    int final = abs_day(r->final, y), start = last - 1 + 14;
    for (int i = 0; i < rounds; i++) {
        int day = rounds == 1 ? final : start + (final - start) * i / (rounds - 1);
        if (i < rounds - 1) day = free_day(y, day);
        int legs = r->ko_legs[i] == '2' ? 2 : 1;
        SeasonNewRound *k = &out->ko[rounds - 1 - i];
        int8_t d[3];
        to_date(day, y, d);
        k->legs = (int8_t)legs;
        k->flags = CUP_PENALTIES | CUP_EXTRA_TIME;
        k->day = d[0], k->month = d[1], k->year = d[2];
        k->gap = (int8_t)(legs == 2 ? 7 : 0);
    }
    return 1;
}
