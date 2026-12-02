/* The qualifying of the Gold Cup and the OFC Nations Cup, and the brackets and draws of the Gold Cup (0.7.4 slice 28c). */
#include "season_nat_qual.h"
#include "season_uefa_days.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failed;
#define CHECK(x, ...) do { if (!(x)) { printf("FAIL: "); printf(__VA_ARGS__); printf("\n"); failed++; } } while (0)

static unsigned seed = 7;
static int rnd(int n, void *ctx)
{
    (void)ctx;
    seed = seed * 1103515245u + 12345u;
    return (int)((seed >> 16) % (unsigned)n);
}

static int always(int y) { (void)y; return 1; }
static int odd(int y) { return y % 2; }
static int fours(int y) { return y % 4 == 0; }

/* Each edition has its chain in its own year, and as many teams as the chain takes. */
static void editions(void)
{
    for (int i = 0; i < season_nat_qual_edition_count; i++) {
        const NatQualEdition *e = &season_nat_qual_editions[i];
        const SeasonChainRow *r = season_chain_row(e->file, e->start);
        const SeasonChain *c = season_chain(e->file, e->start);
        char name[64];
        int n = 0, gold = !strcmp(e->file, NATQ_GOLD);
        CHECK(r && r->from == e->start && c, "%s %d has no row", e->file, e->start);
        if (!c) continue;
        while (season_nat_qual_name(e->teams, n, name, sizeof name)) n++;
        CHECK(n == season_chain_list(c) && n <= NATQ_MAX, "%s %d: %d teams, the chain takes %d", e->file, e->start, n, season_chain_list(c));
        for (int a = 0; a < n; a++)
            for (int b = 0; b < a; b++) {
                char other[64];
                season_nat_qual_name(e->teams, a, name, sizeof name), season_nat_qual_name(e->teams, b, other, sizeof other);
                CHECK(strcmp(name, other), "%s %d: %s twice", e->file, e->start, name);
            }
        CHECK(season_nat_qual_edition(gold, e->finals) == e && season_nat_qual_start(gold, e->finals) == e->start, "%s %d", e->file, e->finals);
        long last = season_chain_abs(&c->step[c->phases - 1][0].day[c->step[c->phases - 1][0].days - 1], e->start);
        CHECK(last < season_abs_day(e->finals, 7, 10), "%s %d ends after the finals start", e->file, e->start);
    }
    CHECK(!season_nat_qual_edition(1, 2019) && !season_nat_qual_edition(0, 2008) && !season_nat_qual_edition(1, 2002), "no qualifying");
    CHECK(season_nat_qual_start(1, 2029) == 2028 && season_nat_qual_start(0, 2028) == 2028, "after the table");
    CHECK(season_nat_qual_next(1, 2003, odd) == 2015 && season_nat_qual_next(1, 2023, odd) == 2025, "next gold");
    CHECK(season_nat_qual_next(1, 2024, odd) == 2027 && season_nat_qual_next(1, 2026, odd) == 2029, "next gold after 2024");
    CHECK(season_nat_qual_next(0, 2004, fours) == 2012 && season_nat_qual_next(0, 2024, fours) == 2028, "next ofc");
    CHECK(season_nat_qual_next(0, 2001, always) == 2002, "first ofc");
}

/* The quarter-finals that the pages show (thirds, then the pairs), and the two other combinations of 2017's table. */
static void brackets(void)
{
    static const struct { int year; const char *thirds, *pairs; } want[] = {
        {2005, "AC", "1A2B 1B3C 2C2A 1C3A"}, {2007, "CA", "1A2B 1B3C 2C2A 1C3A"}, {2009, "BC", "1A2B 1B3C 2C2A 1C3B"},
        {2011, "BA", "1B2C 1C3A 2A2B 1A3B"}, {2013, "BC", "2A2B 1A3C 1B2C 1C3B"}, {2015, "AC", "1A3C 2A1B 1C3A 2C2B"},
        {2017, "AC", "1A2B 1B3C 1C3A 2C2A"}, {2017, "AB", "1A2B 1B3A 1C3B 2C2A"}, {2017, "CB", "1A2B 1B3C 1C3B 2C2A"},
    };
    for (size_t i = 0; i < sizeof want / sizeof want[0]; i++) {
        char p[8][3], text[64] = "";
        CHECK(season_gold_bracket12(want[i].year, want[i].thirds, p), "bracket %d", want[i].year);
        for (int k = 0; k < 8; k++) snprintf(text + strlen(text), sizeof text - strlen(text), "%s%s", k && k % 2 == 0 ? " " : "", p[k]);
        CHECK(!strcmp(text, want[i].pairs), "bracket %d %s: %s, want %s", want[i].year, want[i].thirds, text, want[i].pairs);
    }
    static const char *const thirds[] = {"AB", "AC", "BC"};
    for (int y = 2005; y <= 2017; y += 2)
        for (int t = 0; t < 3; t++) {
            char p[8][3];
            int seen[4][4] = {{0}};
            CHECK(season_gold_bracket12(y, thirds[t], p), "bracket %d %s", y, thirds[t]);
            for (int k = 0; k < 8; k++) seen[p[k][0] - '1'][p[k][1] - 'A']++;
            for (int g = 0; g < 3; g++) CHECK(seen[0][g] == 1 && seen[1][g] == 1, "%d %s: group %c", y, thirds[t], 'A' + g);
            CHECK(seen[2][thirds[t][0] - 'A'] == 1 && seen[2][thirds[t][1] - 'A'] == 1, "%d %s: the thirds", y, thirds[t]);
            for (int k = 0; k < 8; k += 2) CHECK(p[k][1] != p[k + 1][1], "%d %s: one group meets itself", y, thirds[t]);
        }
    char p[8][3];
    CHECK(!season_gold_bracket12(2003, "AB", p) && !season_gold_bracket12(2005, "AA", p), "no bracket");
}

static void pots(void)
{
    for (int n = 12; n <= 16; n++)
        for (int round = 0; round < 50; round++) {
            int at[16], size[4] = {0};
            CHECK(season_gold_pots(n, 4, rnd, NULL, at), "pots");
            for (int i = 0; i < n; i++) size[at[i]]++;
            for (int g = 0; g < 4; g++) CHECK(size[g] == 3 || size[g] == 4 , "a group of %d of %d", size[g], n);
            for (int i = 0; i < 4; i++) CHECK(at[i] == i, "a seed");
            for (int p = 0; (p + 1) * 4 <= n; p++)
                for (int i = 0; i < 4; i++)
                    for (int j = 0; j < i; j++) CHECK(at[4 * p + i] != at[4 * p + j], "two of one pot in a group");
        }
}

/* The pairs of the rules Y and Z: the seeds keep their order and play at home; 1 against 14, the better team at home in the
 * second leg. */
static void pairs(void)
{
    int nation[14], group[14], out[14];
    char zone[14] = {0};
    for (int i = 0; i < 14; i++) nation[i] = i, group[i] = -1;
    for (int round = 0; round < 50; round++) {
        CHECK(season_chain_pairs('Y', 0, 1, 12, nation, zone, group, 1, rnd, NULL, out), "Y");
        for (int t = 0; t < 6; t++) CHECK(out[2 * t] == t && out[2 * t + 1] >= 6, "Y tie %d: %d v %d", t, out[2 * t], out[2 * t + 1]);
    }
    CHECK(season_chain_pairs('Z', 0, 2, 14, nation, zone, group, 1, rnd, NULL, out), "Z");
    for (int t = 0; t < 7; t++) CHECK(out[2 * t] == 13 - t && out[2 * t + 1] == t, "Z tie %d: %d v %d", t, out[2 * t], out[2 * t + 1]);
}

int main(void)
{
    editions();
    brackets();
    pots();
    pairs();
    if (!failed) printf("ok\n");
    return failed != 0;
}
