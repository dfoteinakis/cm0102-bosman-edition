/* The finals series and title play-offs of 0.7.4 slice 19: season_finals_plan.c. The worked checks are real seasons
 * (their pages are in the comments of the rules rows and of season_aus_finals.c, season_kor_stages.c and
 * season_jap_title.c). */
#include "season_finals_plan.h"

#include <stdio.h>
#include <string.h>

static int failed;

static void same(const char *what, int got, int want)
{
    if (got == want) return;
    fprintf(stderr, "FAIL %s: got %d, want %d\n", what, got, want);
    failed = 1;
}

/* Tie t of plan p is the list home v away with the results so far. */
static void tie(const char *what, const FinPlan *p, int t, const int *win, const int *lose, int home, int away,
                int legs)
{
    int out[2] = {-9, -9};
    char at[128];
    snprintf(at, sizeof at, "%s, tie %d listed", what, t);
    same(at, fin_tie_list(p, t, win, lose, out), 1);
    snprintf(at, sizeof at, "%s, tie %d first home", what, t);
    same(at, out[0], home);
    snprintf(at, sizeof at, "%s, tie %d away", what, t);
    same(at, out[1], away);
    snprintf(at, sizeof at, "%s, tie %d legs", what, t);
    same(at, p->tie[t].legs, legs);
}

int main(void)
{
    FinPlan p;
    int win[FIN_TIES_MAX], lose[FIN_TIES_MAX];

    /* NSL 2001/02: Perth 0, Newcastle 1, Olympic 2, Brisbane 3, South Melbourne 4, Melbourne Knights 5. Olympic won the
     * grand final at Perth. */
    same("nsl 2001/02 form", fin_plan_aus("top six to a finals series (elimination finals, semi-finals, preliminary "
                                          "final, grand final)", &p), 1);
    same("nsl 2001/02 ties", p.n, 6);
    memset(win, -1, sizeof win);
    memset(lose, -1, sizeof lose);
    same("nsl 2001/02 batch 1", fin_batch_end(&p, 0), 3);
    tie("nsl 2001/02", &p, 0, win, lose, 1, 0, 2);
    tie("nsl 2001/02", &p, 1, win, lose, 2, 5, 2);     /* the better place has the first leg */
    tie("nsl 2001/02", &p, 2, win, lose, 3, 4, 2);
    win[0] = 0, lose[0] = 1, win[1] = 2, lose[1] = 5, win[2] = 4, lose[2] = 3;
    same("nsl 2001/02 batch 2", fin_batch_end(&p, 3), 4);
    tie("nsl 2001/02", &p, 3, win, lose, 2, 4, 1);     /* minor semi-final at Olympic */
    win[3] = 2, lose[3] = 4;
    tie("nsl 2001/02", &p, 4, win, lose, 1, 2, 1);     /* preliminary final at Newcastle */
    win[4] = 2, lose[4] = 1;
    tie("nsl 2001/02", &p, 5, win, lose, 0, 2, 1);     /* grand final at Perth */

    /* NSL 2002/03 keeps the class's series of six. */
    same("nsl 2002/03 class", fin_plan_aus("top six play a home-and-away championship series; top two meet in the "
                                           "grand final", &p), 0);
    same("unknown", fin_plan_aus("unknown", &p), 0);

    /* NSL 2003/04: two legs in the elimination finals and the minor semi-final. */
    same("nsl 2003/04 form", fin_plan_aus("top six to a finals series (major and minor semi-finals, two legs, grand "
                                          "final)", &p), 1);
    same("nsl 2003/04 minor legs", p.tie[3].legs, 2);

    /* A-League 2005/06 to 2008/09: the Page system of four. */
    same("a-league page", fin_plan_aus("top four, page play-off system, grand final", &p), 1);
    same("a-league page clubs", p.clubs, 4);
    memset(win, -1, sizeof win);
    memset(lose, -1, sizeof lose);
    same("a-league page batch", fin_batch_end(&p, 0), 2);
    tie("a-league page", &p, 0, win, lose, 1, 0, 2);
    tie("a-league page", &p, 1, win, lose, 3, 2, 2);
    /* 2005/06: Sydney (1) beat Adelaide (0), Central Coast (2) beat Newcastle (3), Central Coast won at Adelaide,
     * Sydney won the grand final at home. */
    win[0] = 1, lose[0] = 0, win[1] = 2, lose[1] = 3;
    tie("a-league page", &p, 2, win, lose, 0, 2, 1);
    win[2] = 2, lose[2] = 0;
    tie("a-league page", &p, 3, win, lose, 1, 2, 1);

    /* A-League 2009/10 to 2011/12: the double chance of six with one-match elimination finals. */
    same("a-league double", fin_plan_aus("top six, four weeks, double chance, grand final", &p), 1);
    same("a-league double ties", p.n, 6);
    same("a-league double elimination legs", p.tie[1].legs, 1);

    /* A-League 2012/13 to 2020/21 ("no double chance" holds "double chance"). */
    same("a-league top six", fin_plan_aus("top six, three weeks, no double chance, grand final", &p), 1);
    same("a-league top six ties", p.n, 5);
    same("a-league top six semi legs", p.tie[2].legs, 1);

    /* A-League 2021/22: Melbourne City 0, Melbourne Victory 1, Western United 2, Adelaide 3, Central Coast 4,
     * Wellington 5. Western United won the grand final at City. */
    same("a-league 2021/22", fin_plan_aus("top six; 3rd to 6th play single-leg elimination finals; two-legged "
                                          "semi-finals; grand final", &p), 1);
    memset(win, -1, sizeof win);
    memset(lose, -1, sizeof lose);
    same("a-league 2021/22 batch 1", fin_batch_end(&p, 0), 2);
    tie("a-league 2021/22", &p, 0, win, lose, 2, 5, 1);
    tie("a-league 2021/22", &p, 1, win, lose, 3, 4, 1);
    win[0] = 2, lose[0] = 5, win[1] = 3, lose[1] = 4;
    same("a-league 2021/22 batch 2", fin_batch_end(&p, 2), 4);
    tie("a-league 2021/22", &p, 2, win, lose, 3, 0, 2);   /* the 1st v the worse placed winner, second leg at City */
    tie("a-league 2021/22", &p, 3, win, lose, 2, 1, 2);
    win[2] = 0, lose[2] = 3, win[3] = 2, lose[3] = 1;
    tie("a-league 2021/22", &p, 4, win, lose, 0, 2, 1);

    /* K League 2007 to 2011. 2009: Jeonbuk (1st) had the second leg of the final against Seongnam. */
    fin_plan_kor_six(&p);
    memset(win, -1, sizeof win);
    memset(lose, -1, sizeof lose);
    same("k league batch 1", fin_batch_end(&p, 0), 2);
    tie("k league", &p, 0, win, lose, 2, 5, 1);
    tie("k league", &p, 1, win, lose, 3, 4, 1);
    win[0] = 5, lose[0] = 2, win[1] = 3, lose[1] = 4;
    tie("k league", &p, 2, win, lose, 3, 5, 1);           /* the better placed winner at home */
    win[2] = 5, lose[2] = 3;
    tie("k league", &p, 3, win, lose, 1, 5, 1);
    win[3] = 5, lose[3] = 1;
    tie("k league", &p, 4, win, lose, 5, 0, 2);           /* the 1st has the second leg */

    /* J1 2015: Hiroshima 0 (second stage), Urawa 1 (first stage), Gamba 2. Gamba won at Urawa, Hiroshima won the final
     * with the second leg at home. */
    int q[5];
    same("j1 2015 clubs", fin_plan_j1(1, 0, q, &p), 3);
    same("j1 2015 q", q[0] * 100 + q[1] * 10 + q[2], 12);
    memset(win, -1, sizeof win);
    memset(lose, -1, sizeof lose);
    tie("j1 2015", &p, 0, win, lose, 1, 2, 1);
    win[0] = 2, lose[0] = 1;
    same("j1 2015 batch", fin_batch_end(&p, 1), 2);
    tie("j1 2015", &p, 1, win, lose, 2, 0, 2);
    same("j1 2015 final", p.n, 2);
    /* 2016: Urawa 0 (second stage), Kawasaki 1, Kashima 2 (first stage). */
    same("j1 2016 clubs", fin_plan_j1(2, 0, q, &p), 3);
    /* Two stage winners outside the top three: five clubs, a ladder of four ties. */
    same("j1 five clubs", fin_plan_j1(4, 3, q, &p), 5);
    same("j1 five ties", p.n, 4);
    memset(win, -1, sizeof win);
    memset(lose, -1, sizeof lose);
    tie("j1 five", &p, 0, win, lose, 3, 4, 1);
    win[0] = 4;
    tie("j1 five", &p, 1, win, lose, 2, 4, 1);
    win[1] = 2;
    tie("j1 five", &p, 2, win, lose, 1, 2, 1);
    win[2] = 1;
    tie("j1 five", &p, 3, win, lose, 1, 0, 2);
    /* A stage winner who is also in the top three counts once. */
    same("j1 four clubs", fin_plan_j1(0, 3, q, &p), 4);
    same("j1 four q", q[3], 3);

    if (failed) return 1;
    printf("season_finals_plan: all checks pass\n");
    return 0;
}
