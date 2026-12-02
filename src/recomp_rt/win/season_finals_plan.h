/* Finals series and title play-offs of a few clubs, round by round (0.7.4 slice 19): the K League championship
 * play-off of 2007 to 2011, the NSL and A-League finals series and the J1 championship stage of 2015 and 2016. Each tie
 * is a knockout of 2 clubs (season_po_knockout_make, slice 4), one stage of the league each. A plan says who plays each
 * tie: a table place (seed 0 the top of the table) or the winner or loser of an earlier tie.
 *
 * This file is pure (no game memory): the unit test tests/seasons/test_season_finals_plan.c runs it. */
#ifndef RECOMP_SEASON_FINALS_PLAN_H
#define RECOMP_SEASON_FINALS_PLAN_H

#define FIN_TIES_MAX 8

/* A side of a tie. */
enum {
    FIN_SEED = 0,       /* the club of table place ref (0 the top) */
    FIN_WIN = 1,        /* the winner of tie ref */
    FIN_LOSE = 2,       /* the loser of tie ref */
    FIN_HIGH = 3,       /* the better placed of the winners of ties ref and ref2 */
    FIN_LOW = 4,        /* the worse placed of the winners of ties ref and ref2 */
};

/* The ground. A two-leg tie has the host's ground in the second leg. */
enum {
    FIN_HOST_A = 0,     /* side a hosts the match (or the second leg) */
    FIN_HOST_HIGH = 1,  /* the better placed side hosts the match (or the second leg) */
    FIN_A_FIRST = 2,    /* side a hosts the first leg (two legs) or the match */
};

typedef struct {
    int kind, ref, ref2;
} FinSide;

typedef struct {
    FinSide a, b;
    int legs;           /* 1 or 2 */
    int host;
} FinTie;

typedef struct {
    int clubs;          /* the table places that take part: 0 to clubs - 1 */
    int n;              /* the ties; the last is the final, whose winner is the champion */
    FinTie tie[FIN_TIES_MAX];
} FinPlan;

/* The seed of a side, from the winners and losers of the ties before (win[t], lose[t]: seeds). -1 when unknown. */
int fin_side_seed(const FinSide *s, const int *win, const int *lose);

/* The two seeds of tie t in list order: out[0] plays at home in the (first) match. Returns 0 when a side is unknown. */
int fin_tie_list(const FinPlan *p, int t, const int *win, const int *lose, int out[2]);

/* The end of the batch that starts at tie `start`: the ties from start on whose sides need no tie at or after start.
 * The batch is built on one day. Returns start when start >= n. */
int fin_batch_end(const FinPlan *p, int start);

/* The K League championship play-off of the top six, 2007 to 2011: 3rd v 6th and 4th v 5th, the winners, then the 2nd,
 * one match each at the better place; a final of two legs against the 1st, who has the second leg. */
void fin_plan_kor_six(FinPlan *p);

/* The NSL and A-League finals series by the text of the rules row. Returns 0 for a text of no form here (the class
 * plays: the home-and-away series of six of 2002/03, or a text that this file does not know). */
int fin_plan_aus(const char *playoffs_text, FinPlan *p);

/* The J1 championship stage of 2015 and 2016: the two stage winners and the top three of the table. place1 and place2
 * are the table places (0 the top) of the stage winners. The clubs in place order: q[0..k-1]; the best has a bye to the
 * final, the others play a ladder of one match each at the better place from the bottom up, and the final has two legs,
 * the second at the club with the bye. Returns k (3 to 5); the plan's seeds are indexes into q. */
int fin_plan_j1(int place1, int place2, int *q, FinPlan *p);

#endif
