/* The plans of Portugal's third tier after its series (0.7.4 slice 12). See season_por_third_plan.h. */
#include "season_por_third_plan.h"

#include <string.h>

/* Each row names the rules rows of docs/research/rules-0.6.0/por.tsv that it covers and a part of their text. */
const PorFormRow season_por_third_rows[] = {
    {2001, 2003, POR_PLAYOUT3, 'p', "16th of each zone to a three-club play-off"},            /* por-3, -12, -21 */
    {2005, 2006, POR_KO4, 'p', "series winners to championship play-off"},                   /* por-39, -48 */
    {2007, 2008, POR_GROUPS_KO4, 'p', "top 6 of each series to a promotion group"},          /* por-57, -66 */
    {2009, 2011, POR_GROUP3, 'p', "zone winners to a play-off"},                             /* por-75, -84, -93 */
    {2013, 2015, POR_GROUPS_TIE, 's', "promotion and relegation groups"},                    /* por-111, -120, -129 */
    {2016, 2016, POR_GROUPS_CROSS, 's', "promotion and relegation groups"},                  /* por-138 */
    {2017, 2017, POR_KO8, 'p', "5 series winners and the 3 best runners-up"},                /* por-147 */
    {2018, 2019, POR_KO8, 'p', "top 2 of each series to two-legged play-offs"},              /* por-156, -165 */
    {2020, 2020, POR_GROUPS2, 'p', "series winners to 2 promotion series of 4"},             /* por-174 */
    {2021, 2022, POR_LIGA3_TWO, 'p', "promotion-series runners-up play each other"},         /* por-184, -193 */
    {2023, 0, POR_LIGA3_ONE, 'p', "3rd of promotion series v 16th of Liga Portugal 2"},      /* por-202 on */
};
const int season_por_third_row_count = (int)(sizeof season_por_third_rows / sizeof season_por_third_rows[0]);

PorForm season_por_third_form(int season, const char *playoffs_text, const char *split_text)
{
    for (int i = 0; i < season_por_third_row_count; i++) {
        const PorFormRow *r = &season_por_third_rows[i];
        if (season < r->first || (r->last && season > r->last)) continue;
        const char *text = r->field == 's' ? split_text : playoffs_text;
        return text && strstr(text, r->part) ? r->form : POR_NONE;
    }
    return POR_NONE;
}

/* The slots of each phase, from the base: {count of phases, size of phase 1, 2, 3, the relegation stages of phase 1
 * (the last slots of phase 1)}. */
static const int sizes[][5] = {
    [POR_NONE] = {0, 0, 0, 0, 0},
    [POR_PLAYOUT3] = {1, 1, 0, 0, 1},          /* the play-out group */
    [POR_KO4] = {2, 2, 1, 0, 0},               /* two semi-finals; the final */
    [POR_GROUP3] = {1, 1, 0, 0, 0},            /* the group of the zone winners */
    [POR_GROUPS_KO4] = {3, 3, 2, 1, 0},        /* three promotion groups; two semi-finals; the final */
    [POR_GROUPS_TIE] = {2, 3, 1, 0, 1},        /* two promotion groups and the play-out group; the runners-up */
    [POR_GROUPS_CROSS] = {2, 3, 2, 0, 1},      /* two promotion groups and the play-out group; two cross ties */
    [POR_LIGA3_TWO] = {3, 4, 1, 1, 2},         /* two promotion and two relegation series; runners-up; the tie */
    [POR_LIGA3_ONE] = {2, 3, 1, 0, 2},         /* one promotion and two relegation series; the tie */
    [POR_KO8] = {3, 4, 2, 1, 0},               /* four quarter-finals; two semi-finals; the final */
    [POR_GROUPS2] = {1, 2, 0, 0, 0},           /* two promotion groups */
};
#define FORM_LAST POR_GROUPS2

int season_por_third_playout_down(const char *playoffs_text)
{
    return playoffs_text && strstr(playoffs_text, "the last club goes down") ? 1 : 2;
}

int season_por_third_has_rel(PorForm form)
{
    return (int)form > 0 && form <= FORM_LAST && sizes[form][4] > 0;
}

int season_por_third_phases(PorForm form, int base, int rel, int first[4], int last[4])
{
    if ((int)form <= 0 || form > FORM_LAST) return 0;
    int n = sizes[form][0], at = base;
    for (int k = 0; k < n; k++) {
        int size = sizes[form][k + 1] - (k == 0 && !rel ? sizes[form][4] : 0);
        if (size <= 0) return 0;
        first[k] = at;
        last[k] = at + size - 1;
        at = last[k] + 1;
    }
    return n;
}

int season_por_third_count(PorForm form, int base, int rel)
{
    int first[4], last[4], n = season_por_third_phases(form, base, rel, first, last);
    return n ? last[n - 1] + 2 : 0;
}

void season_por_third_rank(const int *points, const int *matches, int n, int *out)
{
    for (int i = 0; i < n; i++) {
        int j = i;
        /* a better than b: points[a] / matches[a] > points[b] / matches[b], by cross products (no matches: 0). */
        for (; j > 0; j--) {
            int a = i, b = out[j - 1];
            long long pa = (long long)points[a] * (matches[b] > 0 ? matches[b] : 1);
            long long pb = (long long)points[b] * (matches[a] > 0 ? matches[a] : 1);
            if (matches[a] <= 0) pa = 0;
            if (matches[b] <= 0) pb = 0;
            if (pa <= pb) break;
            out[j] = out[j - 1];
        }
        out[j] = i;
    }
}

int season_por_third_snake(int n, int *a, int *b)
{
    if (n == 8) {
        static const int sa[4] = {0, 3, 4, 7}, sb[4] = {1, 2, 5, 6};
        for (int i = 0; i < 4; i++) a[i] = sa[i], b[i] = sb[i];
        return 4;
    }
    if (n == 4) {
        a[0] = 0, a[1] = 3, b[0] = 1, b[1] = 2;
        return 2;
    }
    return 0;
}
