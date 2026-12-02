/* The plans of Portugal's third tier after its series (0.7.4 slices 12 and 12b, items P22 to P24, S12 and S13; spec
 * docs/specs/2026-12-01-release-0.7.4-spec.md; the real forms in docs/research/2026-12-02-portugal-third-tier.md).
 * Pure functions: no game memory, so tests/seasons/test_season_por_third_plan.c runs them alone. The runtime is
 * season_por_third.c. */
#ifndef RECOMP_SEASON_POR_THIRD_PLAN_H
#define RECOMP_SEASON_POR_THIRD_PLAN_H

#include "season_template.h"

/* The forms of the second stage, by the season of the rules row (its start year). */
typedef enum {
    POR_NONE = 0,
    POR_PLAYOUT3,       /* 2001/02 to 2003/04: the 16th of each zone in a play-out of three, one meeting, neutral */
    POR_KO4,            /* 2005/06, 2006/07: a knockout of four, two-leg semi-finals, a final of one match, neutral */
    POR_GROUP3,         /* 2009/10 to 2011/12: the zone winners in a group of three, the first two go up */
    POR_GROUPS_KO4,     /* 2007/08: promotion groups of 6, relegation groups of 4, then the knockout of four */
    POR_GROUPS_TIE,     /* 2013/14, 2014/15: two promotion groups of 8, a relegation group of 8 in each zone, the
                         * runners-up tie, a final, a play-out tie */
    POR_GROUPS_CROSS,   /* 2016/17: as POR_GROUPS_TIE2, the runners-up play the Segunda Liga's 17th and 18th */
    POR_LIGA3_TWO,      /* 2021/22, 2022/23: two promotion series of 4, a final, the runners-up tie, then the 16th
                         * above; relegation series of 4 */
    POR_LIGA3_ONE,      /* from 2023/24: one promotion series of 8, the 3rd plays the 16th of Liga Portugal 2;
                         * relegation series of 6 */
    POR_KO8,            /* 2017/18, 2018/19: a knockout of 8, two-leg quarter-finals and semi-finals, a final */
    POR_GROUPS2,        /* 2020/21: two promotion groups of 4, a final; the Liga 3 qualification groups of 4 */
    POR_GROUPS_KO4_ONE, /* 2008/09: promotion groups of 6, one relegation group of 6, then the knockout of four */
    POR_GROUPS_TIE2,    /* 2015/16: as POR_GROUPS_TIE with play-outs of two rounds */
    POR_BEST2,          /* 2019/20 (L22): the season in full, the two clubs with the most points go up, none down */
    POR_GROUPS2_NOQ     /* 2020/21 when the next season has no Liga 3 (no extra division): no qualification groups */
} PorForm;
#define POR_FORM_LAST POR_GROUPS2_NOQ

typedef struct {
    int first, last;            /* the start years of the rows (last 0: every later row) */
    PorForm form;
    char field;                 /* 'p' the playoffs text, 's' the split text, 'u' the up text of the row holds `part` */
    const char *part;
} PorFormRow;

/* The form rows, in order (season_por_third_plan.c). */
extern const PorFormRow season_por_third_rows[];
extern const int season_por_third_row_count;

/* The form of a season whose row has these texts (NULL counts as empty), or POR_NONE. A row whose text no longer holds
 * the part plays no second stage, so the format-row check shows a changed row. */
PorForm season_por_third_form(int season, const char *playoffs_text, const char *split_text, const char *up_text);

/* The clubs that go down from the play-out group of 2001/02 to 2003/04: 2 when the text says the other two go down
 * (2001/02), 1 when it says the last club goes down (2002/03, 2003/04). */
int season_por_third_playout_down(const char *playoffs_text);

/* The stages of phase k of a form: *promo promotion stages (groups, ties, finals), then *rel stages that decide who
 * goes down (relegation groups, play-out ties) or, in 2020/21, the Liga 3 qualification groups. Returns 1, or 0 when
 * the form has no phase k. */
int season_por_third_phase_stages(PorForm form, int k, int *promo, int *rel);

/* The stage slots of each phase after the base slots (`base`: 2 for the class's three zones, 1 for the two groups of
 * the new form). Returns the phase count (at most 3); first[k] and last[k] get the slots of phase k. */
int season_por_third_phases(PorForm form, int base, int first[3], int last[3]);

/* The stage count of a form: the last slot + 2 (League::update_for_date 0x6847c0 calls advance_stage once more when
 * the last phase is complete, +0x30 < +0x2c - 1 at 0x6849d1..0x6849e3, and that call settles the season); base + 1 for
 * POR_BEST2 (one advance, when the zones are complete, settles); 0 for POR_NONE. */
int season_por_third_count(PorForm form, int base);

/* The rank of clubs by points per match, best first: points[i] in matches[i]. A level pair keeps the lower index
 * first. out gets the indexes. */
void season_por_third_rank(const int *points, const int *matches, int n, int *out);

/* Two groups of eight or four from a ranked list of 2k clubs (best first), in a snake: ranks 1, 4, 5, 8 in group a
 * and 2, 3, 6, 7 in group b (k = 4); k = 2: 1, 4 and 2, 3. Returns k, or 0 when n is not 2k with k 2 or 4. */
int season_por_third_snake(int n, int *a, int *b);

/* g groups of `size` from a ranked list of g x size (index 0 best), in a snake over the rows: row r of g ranks goes
 * to the groups in order (r even) or backwards (r odd). out[i * size + j] gets the rank of club j of group i. Returns
 * g, or 0 when the sizes are out of range (g 1 to 8, size 2 to 8). */
int season_por_third_snake_groups(int g, int size, int *out);

/* The relegation groups of a zone of n clubs (places 0 to n - 1, 0 the top): the bottom places of the zone, in
 * *groups groups of *size in a snake (season_por_third_snake_groups), below the top 6 (the places that can reach a
 * promotion group). 2007/08: the bottom 8 in two groups of 4 (each real series' 8 clubs below its promotion group);
 * 2008/09: the bottom 6 in one group (the real relegation groups of 6); 2013/14 to 2016/17: the bottom 8 in one group
 * of 8 (the real relegation groups of 8). place[i * size + j] gets the zone place of club j of group i. Returns the
 * group count, or 0 for a form with none or a zone too small. */
int season_por_third_zone_rel(PorForm form, int n, int *groups, int *size, int *place);

/* The relegated places of a relegation group of a form (0 the top): flags[j] 1 for a place that goes down, 2 for the
 * place that plays a play-out tie. 2007/08 groups of 4: the last two (the worse of the two groups' 2nd places goes
 * down too, season_por_third_worse_second); 2008/09 group of 6: 4th to 6th; 2013/14 to 2016/17 groups of 8: 7th and
 * 8th down, 6th to the play-outs. Liga 3: the row's down count over the series (down_each). Returns the count down. */
int season_por_third_rel_places(PorForm form, int size, int down_each, int *flags);

/* The points a club takes into a group of the second stage from its points in the series: 2007/08 and 2008/09 half,
 * rounded up, in every group (the season pages' tables: Ribeirão 44 to 22 in 2007/08, Penafiel 50 to 25 in
 * 2008/09); 2013/14 to 2015/16 relegation groups half, rounded up (2013/14: Fafe 33 to 17); 2016/17 relegation groups
 * a quarter, rounded up ("25% of the first-stage points"); every other group 0. rel: 1 for a relegation group. */
int season_por_third_carry(PorForm form, int rel, int points);

/* The bonus points of Liga 3's relegation series by the club's place in its series (1 the top): 2021/22 and 2022/23
 * 13 - place (5th 8 to 12th 1); from 2023/24 11 - place (5th 6 to 10th 1). 0 for other forms or places. */
int season_por_third_liga3_bonus(PorForm form, int place);

/* The days that a form needs after the last round of its zones or series: the groups of its first phase (weekly, the
 * first round at most 9 days after the last round: 7 x rounds + 2) and each later phase (a day for the advance and the
 * knockout days of season_po_knockout_days). 0 for POR_NONE and POR_BEST2. */
int season_por_third_need_days(PorForm form);

/* The zones' dates moved earlier so that the second stage fits (lead decision of 0.7.4 slice 12b; the real seasons
 * played their second stage from February or March to May or June): the class's n days (days from 1 January of
 * base) with the last date on or before `target`. The class's dates on or before the target stay; the others become
 * midweek dates in the gaps and earlier starts (season_template_plan_from in `mode`, at most SEASON_TEMPLATE_EARLIER
 * earlier starts). out gets n dates (the class's index of each in .from). Returns n, or 0 when no plan fits (why
 * says why). */
int season_por_third_zone_dates(int base, const int *days, int n, int target, int mode, SeasonTemplateDate *out,
                                char *why, int why_size);

#endif
