/* The plans of Portugal's third tier after its series (0.7.4 slice 12, items P22 to P24, S12 and S13; spec
 * docs/specs/2026-12-01-release-0.7.4-spec.md). Pure functions: no game memory, so
 * tests/seasons/test_season_por_third_plan.c runs them alone. The runtime is season_por_third.c. */
#ifndef RECOMP_SEASON_POR_THIRD_PLAN_H
#define RECOMP_SEASON_POR_THIRD_PLAN_H

/* The forms of the second stage, by the season of the rules row (its start year). */
typedef enum {
    POR_NONE = 0,
    POR_PLAYOUT3,       /* 2001/02 to 2003/04: the 16th of each zone in a play-out group of three */
    POR_KO4,            /* a play-off of four: two-leg semi-finals, the winners go up, a final of one match */
    POR_GROUP3,         /* 2009/10 to 2011/12: the zone winners in a group of three, the first two go up */
    POR_GROUPS_KO4,     /* 2007/08, 2008/09: a promotion group in each zone, then the play-off of four */
    POR_GROUPS_TIE,     /* 2013/14 to 2015/16: two promotion groups, their winners go up, the runners-up play off */
    POR_GROUPS_CROSS,   /* 2016/17: two promotion groups, the runners-up play the Segunda Liga's 17th and 18th */
    POR_LIGA3_TWO,      /* 2021/22, 2022/23: two promotion series of 4, the runners-up play off, then the 16th above */
    POR_LIGA3_ONE,      /* from 2023/24: one promotion series of 8, the 3rd plays the 16th of Liga Portugal 2 */
    POR_KO8,            /* 2017/18 to 2019/20: a knockout of 8, two-leg quarter-finals and semi-finals, a final */
    POR_GROUPS2         /* 2020/21: two promotion groups of 4, their winners go up */
} PorForm;

typedef struct {
    int first, last;            /* the start years of the rows (last 0: every later row) */
    PorForm form;
    char field;                 /* 'p' the playoffs text, 's' the split text of the row holds `part` */
    const char *part;
} PorFormRow;

/* The form rows, in order (season_por_third_plan.c). */
extern const PorFormRow season_por_third_rows[];
extern const int season_por_third_row_count;

/* The form of a season whose row has these texts (NULL counts as empty), or POR_NONE. A row whose text no longer holds
 * the part plays no second stage, so the format-row check shows a changed row. */
PorForm season_por_third_form(int season, const char *playoffs_text, const char *split_text);

/* The clubs that go down from the play-out group of 2001/02 to 2003/04: 2 when the text says the other two go down
 * (2001/02), 1 when it says the last club goes down (2002/03, 2003/04). */
int season_por_third_playout_down(const char *playoffs_text);

/* 1 when the form's first phase has relegation stages (the play-out group, the relegation series). */
int season_por_third_has_rel(PorForm form);

/* The stage slots of the second stage of a form, after the base slots (`base`: 2 for the class's three zones, 1 for the
 * two groups of the new form). rel 0: without the relegation stages of the first phase (no time for them; the zones'
 * or groups' places relegate). Returns the phase count (at most 4); first[k] and last[k] get the slots of phase k. 0
 * for POR_NONE, and for a form whose only stage is a relegation stage when rel is 0. The object's stage count is the
 * last slot + 2: League::update_for_date 0x6847c0 calls advance_stage once more when the last phase is complete
 * (+0x30 < +0x2c - 1, 0x6849d1..0x6849e3), and that call settles the season. */
int season_por_third_phases(PorForm form, int base, int rel, int first[4], int last[4]);

/* The stage count of a form: the last slot + 2, or 0 with no phase. */
int season_por_third_count(PorForm form, int base, int rel);

/* The rank of clubs by points per match, best first: points[i] in matches[i]. A level pair keeps the lower index
 * first. out gets the indexes. */
void season_por_third_rank(const int *points, const int *matches, int n, int *out);

/* Two groups of eight or four from a ranked list of 2k clubs (best first), in a snake: ranks 1, 4, 5, 8 in group a
 * and 2, 3, 6, 7 in group b (k = 4); k = 2: 1, 4 and 2, 3. Returns k, or 0 when n is not 2k with k 2 or 4. */
int season_por_third_snake(int n, int *a, int *b);

#endif
