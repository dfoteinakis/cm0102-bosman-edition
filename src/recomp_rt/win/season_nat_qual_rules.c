/* The qualifying of the Gold Cup and the OFC Nations Cup, and the draws of the Gold Cup (season_nat_qual.h). Pure: no game
 * memory. Each row names its page (W is en.wikipedia.org, read on 2 December 2026). */
#include "season_nat_qual.h"

#include <stdio.h>
#include <string.h>

/* Gold Cup, the order of the teams. 2021 and 2023: the thirds of League A, the seconds of League B and the winners of
 * League C of the Nations League. 2025 on: the play-in in pairs, the League C nation first, at home in the first leg
 * (the best second against the best fifth of League A, the third winner against the other fifth, the second winner
 * against the best sixth, the best winner against the other sixth), then the quarter-final losers, the thirds and
 * fourths of League A and the two best seconds of League B.
 * The play-off of 2002 (Cuba v Panama, July and August 2001) was over before a game makes the object. The Gold Cups of
 * 2005 to 2013 and of 2019 had no qualifying of their own (regional cups; the Nations League qualifying). */
const NatQualEdition season_nat_qual_editions[] = {
    /* W 2003 CONCACAF Gold Cup qualification, "Qualifying round" */
    {NATQ_GOLD, 2003, 2003, "Martinique;Trinidad & Tobago;Honduras", "", "Martinique", 2},
    /* W 2015 CONCACAF Gold Cup qualification (CFU-UNCAF play-off) */
    {NATQ_GOLD, 2015, 2015, "French Guiana;Honduras", "", "", 1},
    /* W 2017 CONCACAF Gold Cup qualification (CFU-UNCAF play-off) */
    {NATQ_GOLD, 2017, 2017, "Haiti;Nicaragua", "", "", 1},
    /* W 2021 CONCACAF Gold Cup qualification */
    {NATQ_GOLD, 2021, 2021, "Cuba;Bermuda;Trinidad & Tobago;Haiti;French Guiana;Montserrat;Guyana;"
     "St Vincent & The Grenadines;Barbados;Bahamas;Guatemala;Guadeloupe", "", "United States", 1},
    /* W 2023 CONCACAF Gold Cup qualification */
    {NATQ_GOLD, 2023, 2023, "Surinam/Suriname;Martinique;Curaçao/Netherlands Antilles;Grenada;Guadeloupe;Guyana;"
     "Antigua & Barbuda;French Guiana;Sint Maarten;St Kitts & Nevis;Saint Lucia;Puerto Rico", "", "United States", 1},
    /* W 2024-25 CONCACAF Nations League Play-in; W 2025 CONCACAF Gold Cup qualification */
    {NATQ_GOLD, 2024, 2025, "Cayman Islands;Guadeloupe;St Kitts & Nevis;Cuba;Belize;French Guiana;Barbados;Guyana;"
     "Costa Rica;Jamaica;Surinam/Suriname;Honduras;Guatemala;Nicaragua;Martinique;Trinidad & Tobago;"
     "St Vincent & The Grenadines;Bermuda", "", "", 1},
    /* W 2026-27 CONCACAF Nations League Play-in; W 2027 CONCACAF Gold Cup qualification */
    {NATQ_GOLD, 2026, 2027, "Aruba;Martinique;Antigua & Barbuda;Trinidad & Tobago;Saint-Martin;El Salvador;Montserrat;"
     "Nicaragua;Curaçao/Netherlands Antilles;Guatemala;Haiti;Jamaica;Dominican Republic;Surinam/Suriname;Costa Rica;"
     "Honduras;Puerto Rico;French Guiana", "", "", 1},
    /* W 2002 OFC Nations Cup qualification (the Cook Islands withdrew before the first match) */
    {NATQ_OFC, 2002, 2002, "Samoa;Tonga;Papua New Guinea;American Samoa;New Caledonia", "Cook Islands", "Samoa", 2},
    /* W 2006 FIFA World Cup qualification - OFC first round: group 1 in Honiara and group 2 in Apia. The host table of the
     * game has one host a year for both groups: the Solomon Islands. */
    {NATQ_OFC, 2004, 2004, "Solomon Islands;Tahiti;New Caledonia;Tonga;Cook Islands;Vanuatu;Fiji;Papua New Guinea;Samoa;"
     "American Samoa", "", "Solomon Islands", 2},
    /* W 2014 FIFA World Cup qualification - OFC first round */
    {NATQ_OFC, 2011, 2012, "Samoa;Tonga;American Samoa;Cook Islands", "", "Samoa", 1},
    /* W 2018 FIFA World Cup qualification - OFC first round */
    {NATQ_OFC, 2015, 2016, "Samoa;American Samoa;Cook Islands;Tonga", "", "Tonga", 1},
    /* W 2024 OFC Men's Nations Cup qualification (American Samoa did not enter) */
    {NATQ_OFC, 2024, 2024, "Tonga;Samoa;Cook Islands", "American Samoa", "Tonga", 1},
};
const int season_nat_qual_edition_count = (int)(sizeof season_nat_qual_editions / sizeof season_nat_qual_editions[0]);

const NatQualEdition *season_nat_qual_edition(int gold, int finals)
{
    const char *file = gold ? NATQ_GOLD : NATQ_OFC;
    const NatQualEdition *last = NULL;
    for (int i = 0; i < season_nat_qual_edition_count; i++) {
        const NatQualEdition *e = &season_nat_qual_editions[i];
        if (strcmp(e->file, file)) continue;
        if (e->finals == finals) return e;
        last = e;
    }
    return last && finals > last->finals ? last : NULL;
}

int season_nat_qual_start(int gold, int finals)
{
    const NatQualEdition *e = season_nat_qual_edition(gold, finals);
    return e ? finals - (e->finals - e->start) : 0;
}

int season_nat_qual_next(int gold, int start, int (*held)(int))
{
    for (int y = start; y <= start + 13; y++) {
        int s = season_nat_qual_start(gold, y);
        if (s > start && held(y)) return y;
    }
    return 0;
}

int season_nat_qual_name(const char *list, int i, char *out, int room)
{
    const char *p = list ? list : "";
    for (; *p && i > 0; i--) {
        p += strcspn(p, ";");
        if (*p == ';') p++;
    }
    if (!*p) return 0;
    snprintf(out, (size_t)room, "%.*s", (int)strcspn(p, ";"), p);
    return 1;
}

/* The quarter-finals of the Gold Cups of three groups, from the year on (W 2005 to 2017 CONCACAF Gold Cup, the group and
 * knockout pages of 2011 to 2017: the matches with the group tables; W 2017 CONCACAF Gold Cup knockout stage has the
 * table of the combinations). Pairs 1 and 2 give a semi-final, pairs 3 and 4 the other. The thirds: x meets 1B (C or A),
 * z meets 1A (C or B) and y meets 1C (the other third). The pages of 2005 to 2015 show one combination each, and the
 * others follow: no third meets the winner of its own group, which leaves one choice when C is in. For A and B, 1B takes
 * A in the table of 2017 and 1A took B in 2011. */
static const struct { int from; const char *pair[8]; } brackets12[] = {
    {2005, {"1A", "2B", "1B", "3x", "2C", "2A", "1C", "3y"}},
    {2011, {"1B", "2C", "1C", "3y", "2A", "2B", "1A", "3z"}},
    {2013, {"2A", "2B", "1A", "3z", "1B", "2C", "1C", "3y"}},
    {2015, {"1A", "3z", "2A", "1B", "1C", "3y", "2C", "2B"}},
    {2017, {"1A", "2B", "1B", "3x", "1C", "3y", "2C", "2A"}},
};

int season_gold_bracket12(int year, const char thirds[2], char out[8][3])
{
    const char *const *pair = NULL;
    for (size_t i = 0; i < sizeof brackets12 / sizeof brackets12[0]; i++)
        if (brackets12[i].from <= year) pair = brackets12[i].pair;
    char a = thirds[0] < thirds[1] ? thirds[0] : thirds[1], b = thirds[0] < thirds[1] ? thirds[1] : thirds[0];
    if (!pair || a < 'A' || b > 'C' || a == b) return 0;
    char first = b == 'C' ? 'C' : 0;                        /* the third that meets 1A or 1B */
    for (int k = 0; k < 8 && !first; k++)
        if (pair[k][1] == 'x' || pair[k][1] == 'z') first = pair[k][1] == 'x' ? 'A' : 'B';
    for (int k = 0; k < 8; k++) {
        char group = pair[k][1];
        if (group == 'x' || group == 'z') group = first;
        else if (group == 'y') group = first == a ? b : a;
        out[k][0] = pair[k][0], out[k][1] = group, out[k][2] = 0;
    }
    return 1;
}

int season_gold_pots(int n, int g, ChainRandom rnd, void *ctx, int *at)
{
    if (g < 2 || g > 8) return 0;
    for (int p = 0; p * g < n; p++) {
        int order[8];
        for (int i = 0; i < g; i++) order[i] = i;
        for (int i = g - 1; p && i > 0; i--) {
            int j = rnd(i + 1, ctx);
            if (j < 0) return 0;
            int t = order[i];
            order[i] = order[j], order[j] = t;
        }
        for (int i = 0; i < g && p * g + i < n; i++) at[p * g + i] = order[i];
    }
    return 1;
}
