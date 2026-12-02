/* The chains of the Asian and South American club cups (0.7.4 slice 27, season_club_chain.h). */
#include "season_club_chain.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;

#define CHECK(c, ...)                                                                                                  \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            fails++;                                                                                                   \
            printf("FAIL %d: ", __LINE__);                                                                             \
            printf(__VA_ARGS__);                                                                                       \
            printf("\n");                                                                                              \
        }                                                                                                              \
    } while (0)

static unsigned seed = 12345;

static int rnd(int n, void *ctx)
{
    (void)ctx;
    seed = seed * 1103515245u + 12345u;
    return (int)((seed >> 16) % (unsigned)n);
}

/* Every row reads, its dates go on from phase to phase, and the last step is a final of one tie (or the group of
 * the Pre-Libertadores, or the last qualifying stage). */
static void rows(void)
{
    for (int i = 0; i < season_chain_row_count; i++) {
        const SeasonChainRow *r = &season_chain_rows[i];
        SeasonChain c;
        if (!r->form) continue;
        CHECK(r->source && strlen(r->source) > 3, "%s %d has no source", r->file, r->from);
        int ok = season_chain_parse(r->form, &c);
        CHECK(ok, "%s %d does not read", r->file, r->from);
        if (!ok) continue;
        char form[2 * CHAIN_FORM_MAX];
        c.file = r->file, c.from = r->from;
        season_chain_form(&c, form, sizeof form);
        CHECK(strlen(form) < CHAIN_FORM_MAX - 1, "%s %d: a form of %d letters", r->file, r->from, (int)strlen(form));
        long done = 0;
        for (int ph = 0; ph < c.phases; ph++) {
            long phase_end = 0;
            for (int k = 0; k < c.steps[ph]; k++) {
                const ChainStep *s = &c.step[ph][k];
                long first = season_chain_abs(&s->day[0], r->from), last = season_chain_abs(&s->day[s->days - 1], r->from);
                if (s->days_e) {
                    long fe = season_chain_abs(&s->day_e[0], r->from), le = season_chain_abs(&s->day_e[s->days_e - 1], r->from);
                    first = fe < first ? fe : first, last = le > last ? le : last;
                }
                CHECK(first > done, "%s %d phase %d starts before phase %d ends", r->file, r->from, ph, ph - 1);
                for (int d = 1; d < s->days; d++)
                    CHECK(season_chain_abs(&s->day[d], r->from) > season_chain_abs(&s->day[d - 1], r->from),
                          "%s %d phase %d day %d", r->file, r->from, ph, d);
                for (int d = 1; d < s->days_e; d++)
                    CHECK(season_chain_abs(&s->day_e[d], r->from) > season_chain_abs(&s->day_e[d - 1], r->from),
                          "%s %d phase %d east day %d", r->file, r->from, ph, d);
                if (s->kind == 'G') {
                    int need = (s->size % 2 ? s->size : s->size - 1) * s->meetings;
                    CHECK(s->days == need && (!s->days_e || s->days_e == need), "%s %d phase %d: %d days, want %d",
                          r->file, r->from, ph, s->days, need);
                }
                if (last > phase_end) phase_end = last;
            }
            done = phase_end;
        }
        const ChainStep *f = &c.step[c.phases - 1][0];
        if (strcmp(r->file, "new_liber_qual") && strcmp(r->file, "new_goldcup_qual") && strcmp(r->file, "new_ofc_qual") &&
            strcmp(r->file, "new_acn_qual") && strcmp(r->file, "new_asian_qual"))
            CHECK(f->kind == 'K' && f->all == 1, "%s %d has no final", r->file, r->from);
        /* The next edition of the file starts after this one ends. */
        const SeasonChainRow *n = i + 1 < season_chain_row_count ? &season_chain_rows[i + 1] : NULL;
        SeasonChain d;
        if (n && n->form && !strcmp(n->file, r->file) && n->from == r->from + 1 && season_chain_parse(n->form, &d))
            CHECK(season_chain_abs(&d.step[0][0].day[0], n->from) > done + 10, "%s %d ends too late", r->file, r->from);
    }
}

/* The club counts and forms that the pages give. */
static void forms(void)
{
    CHECK(season_chain_row_count <= CHAIN_ROWS, "%d rows", season_chain_row_count);
    static const struct { const char *file; int y, list; const char *form; } want[] = {
        {"asia_club_champ", 2006, 27, "G4/3x4m2z4,3,4,4,4,4,4|K4x2eang1H1|K2x2ea|K1x2ea"},
        {"asia_club_champ", 2005, 24, "G4/3x4m2z4,4,4,4,4,2,2|K4x2eang1H1|K2x2ea|K1x2ea"},
        {"asia_club_champ", 2014, 49, "K0/2x1e|K3/4x1e|K4/4x1e|G4/4x4m2|K4/4x2easg1g2|K2/2x2ea|K1/1x2ea|K1x2eax"},
        {"asia_club_champ", 2016, 47, NULL}, {"asia_club_champ", 2017, 46, NULL}, {"asia_club_champ", 2018, 51, NULL},
        {"asia_club_champ", 2013, 47, NULL}, {"asia_club_champ", 2015, 45, NULL}, {"asia_club_champ", 2012, 35, NULL},
        {"asia_club_champ", 2011, 37, NULL},
        {"asia_club_champ", 2024, 27, "KW1x1e|K1/1x1ew0f|L3x4m1|K4/4x2ett8|K4x1ecx|K2x1ec|K1x1ec"},
        {"asia_club_champ", 2026, 36, "K2/2x1e|L4x4m1|K4/4x2ett8|K4x1ecx|K2x1ec|K1x1ec"},
        {"new_acl_two", 2024, 32, "KW2x1e|G4/4x4m2w0A2|K4/4x2esg1g2|K2/2x2e|K1/1x2e|K1x1ecx"},
        {"new_sudamericana", 2002, 21, NULL}, {"new_sudamericana", 2003, 35, NULL}, {"new_sudamericana", 2004, 35, NULL},
        {"new_sudamericana", 2005, 33, NULL}, {"new_sudamericana", 2006, 33, NULL}, {"new_sudamericana", 2007, 34, NULL},
        {"new_sudamericana", 2008, 33, NULL}, {"new_sudamericana", 2009, 30, NULL}, {"new_sudamericana", 2010, 38, NULL},
        {"new_sudamericana", 2012, 46, NULL}, {"new_sudamericana", 2017, 44, NULL}, {"new_sudamericana", 2021, 44, NULL},
        {"new_sudamericana", 2023, 44, "K16x1NBOL4CHI4COL4ECU4PAR4PER4URU4VEN4|G8x4m2w0ARG6BRA6Q4|K8x2dg2X8|K8x2sg1w2|K4x2|K2x2|K1x1ec"},
        {"new_liber_qual", 2005, 12, "K6x2anf"}, {"new_liber_qual", 2017, 19, "K3x2anBOL1ECU1PAR1PER1URU1VEN1|K8x2anw0f|K4x2a"},
        /* Slice 28c: the qualifying of the Gold Cup and the OFC Nations Cup. */
        {"new_goldcup_qual", 2003, 3, "G1x3m1Pf"}, {"new_goldcup_qual", 2015, 2, "K1x2eabf"},
        {"new_goldcup_qual", 2021, 12, "K6x1cYf|K3x1cbw0.0w0.5w0.1w0.4w0.2w0.3"}, {"new_goldcup_qual", 2024, 18, "K4x2eabf|K7x2eaZw0f"},
        {"new_ofc_qual", 2002, 5, "G1x5m1Pf"}, {"new_ofc_qual", 2004, 10, "G1x5m1Pf&G1x5m1Pf"}, {"new_ofc_qual", 2024, 3, "G1x3m1Pf"},
        {"new_acn_qual", 2002, 46, "G13x4m2z3,4,4,4,4,4,4,3,4,3,3,3,3Ff"}, {"new_acn_qual", 2012, 46, NULL}, {"new_acn_qual", 2014, 51, NULL},
        {"new_acn_qual", 2026, 54, "K6x2abf|G12x4m2Fw0f"}, {"new_asian_qual", 2003, 41, NULL}, {"new_asian_qual", 2016, 27, NULL},
        /* Slice 28: the pages of the CONCACAF and OFC editions. */
        {"con_champ", 2001, 16, "K8x2eDMEX4USA4CAM6CAR2|K4x2e|K2x2e|K1x1ec"}, {"con_champ", 2003, 8, "K4x2eDMEX2USA2CAM3CAR1|K2x2e|K1x2e"},
        {"con_champ", 2008, 24, "K8x2eaDMEX2USA2CRC1HON1PAN1CAN1GUA1SLV1PAN1BLZ1NCA1JAM1TRI1PUR1|G4x4m2PMEX2USA2CRC1HON1GUA1SLV1w0|K4x2easg1g2|K2x2ea|K1x2ea"}, {"con_champ", 2012, 24, "G8x3m2UMEX2USA2CRC1HON1GUA1PAN1MEX2USA2CRC1HON1SLV1CAN1GUA1PAN1SLV2NCA1CAR3|K4x2eatb1,8|K2x2eabw1.3w1.0w1.2w1.1|K1x2eabw2.1w2.0"},
        {"con_champ", 2017, 16, "K8x2aSMEX4USA4CAN1CRC2HON2PAN1SLV1CAR1|K4x2aB|K2x2ah0|K1x2ah0"}, {"con_champ", 2021, 15, NULL},
        {"con_champ", 2024, 27, "K11x2eaRMEX5USA7CAN3CAM5CAR2|K8x2eacw0.3MEX1w0.4USA1w0.5w0.0w0.6USA1w0.7CAM1w0.8w0.2w0.9w0.1w0.10CAR1|K4x2eah1|K2x2eah1|K1x1eh1"},
        {"oceania_club_champ", 2004, 13, "K5x2eabASA1NZL1COK1NCL1PNG1SAM1TGA1VAN1FIJ1SOL1|G2x4m1w0AUS1TAH2|K2x1ecsg1g2|K1x1ecbl&K1x1ecb"},
        {"oceania_club_champ", 2006, 6, "G2x3m2NZL2NCL1FIJ1SOL1TAH1|K1x2eag1"}, {"oceania_club_champ", 2009, 8, "G2x4m2NZL2FIJ1NCL1PNG1SOL1TAH1VAN1|K1x2eag1"},
        {"oceania_club_champ", 2013, 15, "G1x4m1ASA1COK1SAM1TGA1|G3x4m1g1FIJ2NZL2TAH2VAN2NCL1PNG1SOL1|K2x2eag1b2,1|K1x2ea"}, {"oceania_club_champ", 2017, 18, NULL},
        {"oceania_club_champ", 2023, 18, "G1x4m1ASA1COK1SAM1TGA1&K7x2eaNFIJ2NCL2PNG2SOL2TAH2VAN2NZL2|G2x4m1g1w0|K2x1ecsg1g2|K1x1ec"}, {"oceania_club_champ", 2024, 10, NULL},
        {"oceania_club_champ", 2025, 11, NULL},
    };
    for (size_t i = 0; i < sizeof want / sizeof want[0]; i++) {
        const SeasonChain *c = season_chain(want[i].file, want[i].y);
        char form[CHAIN_FORM_MAX] = "";
        CHECK(c, "%s %d: no chain", want[i].file, want[i].y);
        if (!c) continue;
        season_chain_form(c, form, sizeof form);
        CHECK(season_chain_list(c) == want[i].list, "%s %d: %d clubs in the list, want %d", want[i].file, want[i].y,
              season_chain_list(c), want[i].list);
        CHECK(!want[i].form || !strcmp(form, want[i].form), "%s %d: form %s", want[i].file, want[i].y, form);
    }
    CHECK(!season_chain("asia_club_champ", 2001) && !season_chain("asia_club_champ", 2022), "2001 and 2022 have no chain");
    CHECK(!season_chain("new_liber_qual", 2003) && !season_chain("new_liber_qual", 2004), "no qualifying 2003, 2004");
    CHECK(season_chain("new_sudamericana", 2040) == season_chain("new_sudamericana", 2027), "the last row stays");
}

static void league(void)
{
    for (int cols = 3; cols <= 4; cols++)
        for (int t = 0; t < 50; t++) {
            int8_t h[8][8], a[8][8];
            int met[16][16] = {{0}}, m = season_chain_league(cols, rnd, NULL, h, a);
            CHECK(m == 2 * cols, "league of %d columns: %d matches", cols, m);
            for (int d = 0; d < 8; d++) {
                int played[16] = {0};
                for (int i = 0; i < m; i++) {
                    CHECK(h[d][i] / 4 != a[d][i] / 4 && (h[d][i] / 4 + 1) % cols == a[d][i] / 4, "columns %d %d", h[d][i], a[d][i]);
                    played[h[d][i]]++, played[a[d][i]]++, met[h[d][i]][a[d][i]]++;
                }
                for (int c = 0; c < 4 * cols; c++) CHECK(played[c] == 1, "day %d club %d plays %d", d, c, played[c]);
            }
            for (int x = 0; x < 4 * cols; x++)
                for (int y = 0; y < 4 * cols; y++) CHECK(met[x][y] == ((x / 4 + 1) % cols == y / 4), "%d hosts %d", x, y);
        }
}

/* Slice 28b: the record of rule h, the seats of rule c and the pairs of rule R. */
static void concacaf_rules(void)
{
    ChainRecord a = {0, 0, 0, 0}, b = {0, 0, 0, 0};
    season_chain_record_add(&a, 2, 0, 0), season_chain_record_add(&a, 0, 1, 1);     /* 3 points, +1 */
    season_chain_record_add(&b, 1, 0, 0), season_chain_record_add(&b, 2, 2, 1);     /* 4 points */
    CHECK(season_chain_record_cmp(&a, &b) < 0 && season_chain_record_cmp(&b, &a) > 0, "record: points first");
    ChainRecord c = {3, 1, 2, 1}, d = {3, 1, 2, 0}, e = {3, 2, 2, 0};
    CHECK(season_chain_record_cmp(&c, &d) > 0 && season_chain_record_cmp(&e, &c) > 0, "record: difference, away goals");
    CHECK(season_chain_record_cmp(&c, &c) == 0, "record: level");
    int seen[5] = {0}, n = 0;
    for (int t = 0; t < 8; t++)
        if (season_chain_seat(t) >= 0) seen[season_chain_seat(t)]++, n++;
    for (int i = 0; i < 5; i++) CHECK(seen[i] == 1, "seat %d", i);
    CHECK(n == 5 && season_chain_seat(0) == 0 && season_chain_seat(1) == 4 && season_chain_seat(3) == 3 &&
          season_chain_seat(4) == 1 && season_chain_seat(7) == 2, "the bracket of 2024 to 2026");
    int nation[22], group[22], out[22];
    char zone[22] = {0};
    for (int i = 0; i < 22; i++) nation[i] = 1, group[i] = -1;
    CHECK(season_chain_pairs('R', 0, 2, 22, nation, zone, group, 1, rnd, NULL, out), "R: one nation may meet");
    for (int k = 0; k < 11; k++) CHECK(out[2 * k] >= 11 && out[2 * k + 1] == k, "R: seed %d at home in the second leg", k);
    CHECK(!season_chain_pairs('S', 0, 2, 22, nation, zone, group, 1, rnd, NULL, out), "S: not two of one nation");
    season_chain_pairs('h', 0, 2, 4, nation, zone, group, 1, rnd, NULL, out);
    CHECK(out[0] == 0 && out[1] == 1 && out[3] == 3, "h: the order of the sources");
}

static void pairs(void)
{
    int nation[32], group[32], out[32];
    char zone[32];
    for (int t = 0; t < 200; t++) {
        for (int i = 0; i < 16; i++) nation[i] = i / 4, group[i] = i % 8, zone[i] = i % 8 < 4 ? 'W' : 'E';
        CHECK(season_chain_pairs('s', 1, 2, 16, nation, zone, group, 1, rnd, NULL, out), "s: no pairing");
        for (int k = 0; k < 8; k++) {
            int a = out[2 * k], b = out[2 * k + 1];
            CHECK(b < 8 && a >= 8, "s: the seeded club is at home in the second leg");
            CHECK(zone[a] == zone[b] && group[a] != group[b], "s: zone or group");
        }
        /* 5 winners and 3 runners-up of each zone in the sources' order W, E, W, E (2021 to 2023/24). */
        char zone2[16];
        int group2[16], mixed = 0;
        for (int i = 0; i < 16; i++) zone2[i] = i < 5 || (i >= 10 && i < 13) ? 'W' : 'E', group2[i] = i % 10;
        CHECK(season_chain_pairs('s', 1, 1, 16, nation, zone2, group2, 1, rnd, NULL, out), "s: 5 and 3");
        for (int k = 0; k < 8; k++) mixed += zone2[out[2 * k]] != zone2[out[2 * k + 1]];
        CHECK(!mixed, "s: 5 and 3, zones");
        CHECK(season_chain_pairs('x', 0, 1, 8, nation, zone, group, 1, rnd, NULL, out), "x: no pairing");
        for (int k = 0; k < 4; k++) CHECK(zone[out[2 * k]] != zone[out[2 * k + 1]], "x: zones");
        for (int i = 0; i < 32; i++) nation[i] = i / 4, group[i] = -1;
        CHECK(season_chain_pairs('N', 0, 1, 32, nation, zone, group, 1, rnd, NULL, out), "N: no pairing");
        for (int k = 0; k < 16; k++) CHECK(nation[out[2 * k]] == nation[out[2 * k + 1]], "N: nations");
        CHECK(season_chain_pairs('n', 0, 1, 32, nation, zone, group, 1, rnd, NULL, out), "n: no pairing");
        for (int k = 0; k < 16; k++) CHECK(nation[out[2 * k]] != nation[out[2 * k + 1]], "n: nations");
        for (int i = 0; i < 4; i++) nation[i] = 1;
        CHECK(!season_chain_pairs('n', 0, 1, 4, nation, zone, group, 1, rnd, NULL, out), "n: strict");
        CHECK(season_chain_pairs('n', 0, 1, 4, nation, zone, group, 0, rnd, NULL, out), "n: relaxed");
    }
    /* Rule d: the first of 16 against the last, at home in the second leg. */
    CHECK(season_chain_pairs('d', 0, 2, 16, nation, zone, group, 1, rnd, NULL, out) && out[0] == 15 && out[1] == 0 &&
              out[14] == 8 && out[15] == 7, "d: 1 v 16");
    /* Places 1 to 8 of each table, West first: 1 v 8 in the zone, the higher place at home in the second leg. */
    for (int i = 0; i < 16; i++) zone[i] = i < 8 ? 'W' : 'E';
    CHECK(season_chain_pairs('t', 1, 2, 16, nation, zone, group, 1, rnd, NULL, out) && out[0] == 7 && out[1] == 0 &&
              out[6] == 4 && out[7] == 3 && out[8] == 15 && out[9] == 8, "t: 1 v 8");
    CHECK(season_chain_pairs('b', 0, 2, 4, nation, zone, group, 1, rnd, NULL, out) && out[0] == 0 && out[1] == 1, "b: home");
    CHECK(season_chain_pairs('B', 0, 2, 4, nation, zone, group, 1, rnd, NULL, out) && out[0] == 1 && out[1] == 0 &&
              out[2] == 3 && out[3] == 2, "B: the first is at home in the second leg");
    /* Slice 28: t with no zones, and the halves of S and D with no tie of two clubs of one nation. */
    memset(zone, 0, sizeof zone);
    CHECK(season_chain_pairs('t', 0, 2, 8, nation, zone, group, 1, rnd, NULL, out) && out[0] == 7 && out[1] == 0 &&
              out[6] == 4 && out[7] == 3, "t with no zones: 1 v 8");
    for (int t = 0; t < 200; t++) {
        for (int i = 0; i < 16; i++) nation[i] = i % 4, group[i] = -1;
        CHECK(season_chain_pairs('S', 0, 2, 16, nation, zone, group, 1, rnd, NULL, out), "S: no pairing");
        for (int k = 0; k < 8; k++)
            CHECK(out[2 * k + 1] < 8 && out[2 * k] >= 8 && nation[out[2 * k]] != nation[out[2 * k + 1]], "S: halves or nations");
        CHECK(season_chain_pairs('D', 0, 2, 16, nation, zone, group, 1, rnd, NULL, out), "D: no pairing");
        for (int k = 0; k < 8; k++)
            CHECK((out[2 * k + 1] < 8) != (out[2 * k] < 8) && nation[out[2 * k]] != nation[out[2 * k + 1]], "D: halves or nations");
    }
}

static void liber(void)
{
    ChainDay g[6], ko[4][2];
    CHECK(!season_liber_dates(2004, g, ko), "2004 keeps the original's days");
    for (int y = 2005; y <= 2040; y++) {
        CHECK(season_liber_dates(y, g, ko), "Libertadores %d does not read", y);
        long last = 0;
        for (int i = 0; i < 6; i++) {
            CHECK(season_chain_abs(&g[i], y) > last, "Libertadores %d day %d", y, i);
            last = season_chain_abs(&g[i], y);
        }
        for (int r = 0; r < 4; r++)
            for (int l = 0; l < 2; l++) {
                if (!ko[r][l].day) continue;
                CHECK(season_chain_abs(&ko[r][l], y) > last, "Libertadores %d round %d leg %d", y, r, l);
                last = season_chain_abs(&ko[r][l], y);
            }
        CHECK((ko[3][1].day == 0) == (y >= 2019), "one final from 2019 (%d)", y);
        /* The qualifying ends before the group draw (two days before the first group day at the latest). */
        const SeasonChain *q = season_chain("new_liber_qual", y);
        CHECK(q, "no qualifying %d", y);
        if (q) {
            const ChainStep *s = &q->step[q->phases - 1][0];
            CHECK(season_chain_abs(&s->day[s->days - 1], y) + 3 <= season_chain_abs(&g[0], y), "qualifying %d ends late", y);
        }
        /* The third places are known before the Sudamericana takes them. */
        const SeasonChain *c = y >= 2017 ? season_chain("new_sudamericana", y) : NULL;
        for (int ph = 0; c && ph < c->phases; ph++)
            for (int i = 0; i < c->step[ph][0].srcs; i++)
                if (c->step[ph][0].src[i].kind == 'X')
                    CHECK(season_chain_abs(&c->step[ph][0].day[0], y) > season_chain_abs(&g[5], y) + 3, "thirds %d", y);
    }
}

int main(void)
{
    rows();
    concacaf_rules();
    forms();
    league();
    pairs();
    liber();
    printf(fails ? "%d failures\n" : "ok\n", fails);
    return fails != 0;
}
