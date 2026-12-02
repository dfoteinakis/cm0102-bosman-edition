/* The plans of Portugal's third tier after its series (0.7.4 slice 12): season_por_third_plan.c. The first argument is
 * the rules table of Portugal (docs/research/rules-0.6.0/por.tsv): each por_second_b row must give its season's form,
 * so a row whose text changes shows here first. */
#include "season_por_third_plan.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failed;

static void same(const char *what, int got, int want)
{
    if (got == want) return;
    fprintf(stderr, "FAIL %s: got %d, want %d\n", what, got, want);
    failed = 1;
}

/* The form of each season of the rows (the start year), as the spec's items give them. */
static PorForm want_form(int season)
{
    if (season <= 2003) return POR_PLAYOUT3;            /* P24 */
    if (season == 2004 || season == 2012) return POR_NONE;     /* P25 (accepted: outside the game); no item */
    if (season <= 2006) return POR_KO4;                 /* S13 */
    if (season <= 2008) return POR_GROUPS_KO4;          /* S12 */
    if (season <= 2011) return POR_GROUP3;              /* S13 */
    if (season <= 2015) return POR_GROUPS_TIE;          /* S12 */
    if (season == 2016) return POR_GROUPS_CROSS;        /* S12, P22 */
    if (season <= 2019) return POR_KO8;                 /* S13 */
    if (season == 2020) return POR_GROUPS2;             /* S13 */
    if (season <= 2022) return POR_LIGA3_TWO;           /* S12, P23 */
    return POR_LIGA3_ONE;                               /* S12, P23 */
}

/* The column of a tab-separated line (0 first), copied to out. */
static void column(const char *line, int col, char *out, size_t n)
{
    const char *p = line;
    for (int c = 0; c < col && p; c++) {
        p = strchr(p, '\t');
        if (p) p++;
    }
    size_t k = 0;
    while (p && *p && *p != '\t' && *p != '\n' && *p != '\r' && k + 1 < n) out[k++] = *p++;
    out[k] = 0;
}

static int rows_of_table(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "FAIL cannot read %s\n", path);
        failed = 1;
        return 0;
    }
    static char line[16384];
    char head[256], file[64], season[16], playoffs[4096], split[1024];
    int pc = -1, sc = -1, fc = -1, yc = -1, rows = 0;
    if (!fgets(line, sizeof line, f)) {
        fclose(f);
        return 0;
    }
    for (int c = 0; c < 40; c++) {
        column(line, c, head, sizeof head);
        if (!strcmp(head, "playoffs")) pc = c;
        if (!strcmp(head, "split")) sc = c;
        if (!strcmp(head, "comp_file")) fc = c;
        if (!strcmp(head, "season")) yc = c;
    }
    while (fgets(line, sizeof line, f)) {
        column(line, fc, file, sizeof file);
        if (strcmp(file, "por_second_b")) continue;
        column(line, yc, season, sizeof season);
        column(line, pc, playoffs, sizeof playoffs);
        column(line, sc, split, sizeof split);
        int y = atoi(season);
        char what[64];
        snprintf(what, sizeof what, "row por_second_b %d", y);
        same(what, (int)season_por_third_form(y, playoffs, split), (int)want_form(y));
        rows++;
    }
    fclose(f);
    return rows;
}

int main(int argc, char **argv)
{
    /* The rows of the table: 2001/02 to 2027/28. */
    if (argc > 1) same("por_second_b rows", rows_of_table(argv[1]), 27);

    /* A changed text plays no second stage. */
    same("changed text", (int)season_por_third_form(2024, "3rd plays the 16th", "x"), (int)POR_NONE);
    same("no text", (int)season_por_third_form(2010, NULL, NULL), (int)POR_NONE);
    same("later row", (int)season_por_third_form(2031, "3rd of promotion series v 16th of Liga Portugal 2", ""),
         (int)POR_LIGA3_ONE);

    /* The slots of the phases. */
    int first[4], last[4];
    same("ko4 phases", season_por_third_phases(POR_KO4, 2, 1, first, last), 2);
    same("ko4 semis", first[0] * 10 + last[0], 23);
    same("ko4 final", first[1] * 10 + last[1], 44);
    same("ko4 count", season_por_third_count(POR_KO4, 2, 1), 6);
    same("ko4 has no relegation stage", season_por_third_has_rel(POR_KO4), 0);
    same("liga3 one phases", season_por_third_phases(POR_LIGA3_ONE, 1, 1, first, last), 2);
    same("liga3 one series", first[0] * 10 + last[0], 13);
    same("liga3 one tie", first[1] * 10 + last[1], 44);
    same("liga3 one count", season_por_third_count(POR_LIGA3_ONE, 1, 1), 6);
    same("liga3 one without relegation", season_por_third_phases(POR_LIGA3_ONE, 1, 0, first, last), 2);
    same("liga3 one without relegation tie", first[1] * 10 + last[1], 22);
    same("liga3 one counts differ", season_por_third_count(POR_LIGA3_ONE, 1, 0), 4);
    same("liga3 two phases", season_por_third_phases(POR_LIGA3_TWO, 1, 1, first, last), 3);
    same("liga3 two tie", first[2] * 10 + last[2], 66);
    same("groups cross phases", season_por_third_phases(POR_GROUPS_CROSS, 2, 1, first, last), 2);
    same("groups cross ties", first[1] * 10 + last[1], 56);
    same("groups cross without play-out", season_por_third_phases(POR_GROUPS_CROSS, 2, 0, first, last), 2);
    same("groups cross without play-out ties", first[1] * 10 + last[1], 45);
    same("play-out alone", season_por_third_phases(POR_PLAYOUT3, 2, 0, first, last), 0);
    same("play-out count", season_por_third_count(POR_PLAYOUT3, 2, 1), 4);
    same("none", season_por_third_phases(POR_NONE, 2, 1, first, last), 0);
    same("ko8 phases", season_por_third_phases(POR_KO8, 2, 1, first, last), 3);
    same("ko8 quarter-finals", first[0] * 10 + last[0], 25);
    same("ko8 final", first[2] * 10 + last[2], 88);
    same("groups2 count", season_por_third_count(POR_GROUPS2, 2, 1), 5);

    /* The play-out's relegated clubs by the rows' texts (por-3, por-12). */
    same("2001 play-out down", season_por_third_playout_down("16th of each zone to a three-club play-off (liguilha) at "
                                                             "neutral venues; the winner stays, the other two go down"), 2);
    same("2002 play-out down", season_por_third_playout_down("16th of each zone to a three-club play-off (poule) at "
                                                             "neutral venues; the last club goes down"), 1);

    /* The rank by points a match: 40 in 38 (1.05) beats 39 in 38; 36 in 34 (1.06) beats both; a level pair keeps
     * its order. */
    int pts[4] = {40, 39, 36, 40}, played[4] = {38, 38, 34, 38}, out[4];
    season_por_third_rank(pts, played, 4, out);
    same("rank 1", out[0], 2);
    same("rank 2", out[1], 0);
    same("rank 3", out[2], 3);
    same("rank 4", out[3], 1);

    /* The snake of eight and of four. */
    int a[4], b[4];
    same("snake 8", season_por_third_snake(8, a, b), 4);
    same("snake 8 a", a[0] * 1000 + a[1] * 100 + a[2] * 10 + a[3], 347);
    same("snake 8 b", b[0] * 1000 + b[1] * 100 + b[2] * 10 + b[3], 1256);
    same("snake 4", season_por_third_snake(4, a, b), 2);
    same("snake 4 a b", a[0] * 1000 + a[1] * 100 + b[0] * 10 + b[1], 312);
    same("snake 6", season_por_third_snake(6, a, b), 0);

    if (!failed) printf("season_por_third_plan: PASS\n");
    return failed;
}
