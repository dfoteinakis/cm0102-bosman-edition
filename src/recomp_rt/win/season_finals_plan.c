/* Finals series and title play-offs of a few clubs (season_finals_plan.h). Pure. */
#include "season_finals_plan.h"

#include <stddef.h>
#include <string.h>

int fin_side_seed(const FinSide *s, const int *win, const int *lose)
{
    switch (s->kind) {
    case FIN_SEED:
        return s->ref;
    case FIN_WIN:
        return win[s->ref];
    case FIN_LOSE:
        return lose[s->ref];
    case FIN_HIGH:
    case FIN_LOW: {
        int x = win[s->ref], y = win[s->ref2];
        if (x < 0 || y < 0) return -1;
        int high = x < y ? x : y, low = x < y ? y : x;
        return s->kind == FIN_HIGH ? high : low;
    }
    }
    return -1;
}

int fin_tie_list(const FinPlan *p, int t, const int *win, const int *lose, int out[2])
{
    if (t < 0 || t >= p->n) return 0;
    const FinTie *tie = &p->tie[t];
    int a = fin_side_seed(&tie->a, win, lose), b = fin_side_seed(&tie->b, win, lose);
    if (a < 0 || b < 0) return 0;
    int host = tie->host == FIN_HOST_HIGH ? (a < b ? a : b) : a, other = host == a ? b : a;
    if (tie->host == FIN_A_FIRST || tie->legs != 2) {
        /* one match at the host's ground; FIN_A_FIRST: side a has the first leg */
        out[0] = tie->host == FIN_A_FIRST ? a : host;
        out[1] = tie->host == FIN_A_FIRST ? b : other;
    } else {
        /* two legs, the host has the second */
        out[0] = other;
        out[1] = host;
    }
    return 1;
}

static int needs(const FinSide *s, int start)
{
    if (s->kind == FIN_SEED) return 0;
    if (s->ref >= start) return 1;
    return (s->kind == FIN_HIGH || s->kind == FIN_LOW) && s->ref2 >= start;
}

int fin_batch_end(const FinPlan *p, int start)
{
    int t = start;
    while (t < p->n && !needs(&p->tie[t].a, start) && !needs(&p->tie[t].b, start)) t++;
    return t;
}

static FinSide seed(int k) { return (FinSide){FIN_SEED, k, 0}; }
static FinSide won(int t) { return (FinSide){FIN_WIN, t, 0}; }
static FinSide lost(int t) { return (FinSide){FIN_LOSE, t, 0}; }

static void add(FinPlan *p, FinSide a, FinSide b, int legs, int host)
{
    if (p->n < FIN_TIES_MAX) p->tie[p->n++] = (FinTie){a, b, legs, host};
}

void fin_plan_kor_six(FinPlan *p)
{
    memset(p, 0, sizeof *p);
    p->clubs = 6;
    add(p, seed(2), seed(5), 1, FIN_HOST_A);
    add(p, seed(3), seed(4), 1, FIN_HOST_A);
    add(p, won(0), won(1), 1, FIN_HOST_HIGH);
    add(p, seed(1), won(2), 1, FIN_HOST_A);
    add(p, seed(0), won(3), 2, FIN_HOST_A);
}

/* The double chance of six: the major semi-final of the top two (its loser plays the preliminary final), the
 * elimination finals 3rd v 6th and 4th v 5th, the minor semi-final of their winners, the preliminary final and the
 * grand final at the major semi-final's winner. */
static void double_six(FinPlan *p, int elim_legs, int minor_legs)
{
    p->clubs = 6;
    add(p, seed(0), seed(1), 2, FIN_HOST_A);
    add(p, seed(2), seed(5), elim_legs, elim_legs == 2 ? FIN_A_FIRST : FIN_HOST_A);
    add(p, seed(3), seed(4), elim_legs, elim_legs == 2 ? FIN_A_FIRST : FIN_HOST_A);
    add(p, won(1), won(2), minor_legs, FIN_HOST_HIGH);
    add(p, lost(0), won(3), 1, FIN_HOST_A);
    add(p, won(0), won(4), 1, FIN_HOST_A);
}

/* The top six of one week of elimination finals: 3rd v 6th and 4th v 5th, the 1st v the worse placed winner and the
 * 2nd v the better placed, then the grand final at the better placed finalist. */
static void top_six(FinPlan *p, int semi_legs)
{
    p->clubs = 6;
    add(p, seed(2), seed(5), 1, FIN_HOST_A);
    add(p, seed(3), seed(4), 1, FIN_HOST_A);
    add(p, seed(0), (FinSide){FIN_LOW, 0, 1}, semi_legs, FIN_HOST_A);
    add(p, seed(1), (FinSide){FIN_HIGH, 0, 1}, semi_legs, FIN_HOST_A);
    add(p, won(2), won(3), 1, FIN_HOST_HIGH);
}

int fin_plan_aus(const char *text, FinPlan *p)
{
    memset(p, 0, sizeof *p);
    if (!text) return 0;
    if (strstr(text, "page play-off system")) {
        /* The modified Page system of four: two-leg semi-finals 1st v 2nd (major) and 3rd v 4th (minor), the
         * preliminary final at the major's loser, the grand final at the major's winner. */
        p->clubs = 4;
        add(p, seed(0), seed(1), 2, FIN_HOST_A);
        add(p, seed(2), seed(3), 2, FIN_HOST_A);
        add(p, lost(0), won(1), 1, FIN_HOST_A);
        add(p, won(0), won(2), 1, FIN_HOST_A);
        return 1;
    }
    if (strstr(text, "no double chance")) {
        top_six(p, 1);
        return 1;
    }
    if (strstr(text, "double chance")) {
        double_six(p, 1, 1);
        return 1;
    }
    if (strstr(text, "two-legged semi-finals")) {
        top_six(p, 2);
        return 1;
    }
    if (strstr(text, "major and minor semi-finals, two legs")) {
        double_six(p, 2, 2);
        return 1;
    }
    if (strstr(text, "elimination finals, semi-finals, preliminary final")) {
        double_six(p, 2, 1);
        return 1;
    }
    return 0;
}

int fin_plan_j1(int place1, int place2, int *q, FinPlan *p)
{
    memset(p, 0, sizeof *p);
    int cand[5] = {place1, place2, 0, 1, 2}, k = 0;
    for (int i = 0; i < 5; i++) {
        if (cand[i] < 0) continue;
        int seen = 0;
        for (int j = 0; j < k; j++) seen |= q[j] == cand[i];
        if (!seen) q[k++] = cand[i];
    }
    for (int i = 1; i < k; i++)
        for (int j = i; j > 0 && q[j] < q[j - 1]; j--) {
            int t = q[j];
            q[j] = q[j - 1];
            q[j - 1] = t;
        }
    p->clubs = k;
    /* The ladder from the bottom: the two worst, then each better club against the winner before. */
    add(p, seed(k - 2), seed(k - 1), 1, FIN_HOST_A);
    for (int s = k - 3; s >= 1; s--) add(p, seed(s), won(p->n - 1), 1, FIN_HOST_A);
    add(p, seed(0), won(p->n - 1), 2, FIN_HOST_A);
    return k;
}
