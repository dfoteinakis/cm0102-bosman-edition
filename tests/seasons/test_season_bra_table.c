/* Every form of season_bra_form_table.c played with the pure code (0.7.4 slice 21c): each stage gets its clubs, its ties or
 * fixtures, the season has a champion and its clubs down, all different, and the match days fit 14 January to 10 May. */
#include "season_bra_form.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DAYS 33     /* Sundays and Wednesdays of 14 January to 10 May: 33 or 34 */

static int fails;
static void fail(const BraForm *f, const char *what, int k)
{
    printf("%s %d: %s %d\n", f->uf, f->season + 1, what, k);
    fails++;
}

static void play(const BraForm *f)
{
    static BraPlan p;
    BraSeason s;
    memset(&s, 0, sizeof s);
    int days = 0;
    for (int i = season_bra_form_next(f, &s, -1); i < f->stages; i = season_bra_form_next(f, &s, i)) {
        const BraStage *st = &f->stage[i];
        BraPlayed *q = &s.stage[i];
        if (i < 0 || (q->n = season_bra_form_clubs(f, &s, i, q->club)) < 2) {
            fail(f, "no clubs in stage", i);
            return;
        }
        if (st->kind == BRA_TABLE) {
            int rounds = season_bra_form_plan(st, q->n, &p);
            if (rounds < 1) fail(f, "no fixtures in stage", i);
            days += rounds;
            memcpy(q->order, q->club, sizeof q->order);
            for (int k = q->n - 1; k > 0; k--) {
                int j = rand() % (k + 1), t = q->order[k];
                q->order[k] = q->order[j], q->order[j] = t;
            }
            for (int k = 0; k < q->n; k++) q->points[q->order[k]] = 3 * (q->n - k);
        } else {
            int lots[BRA_TIES_MAX] = {0}, home[BRA_TIES_MAX], away[BRA_TIES_MAX], better[BRA_TIES_MAX];
            int t = season_bra_form_ties(f, &s, i, lots, home, away, better);
            if (t * 2 != q->n) {
                fail(f, "no ties in stage", i);
                return;
            }
            days += st->legs;
            for (int k = 0; k < t; k++) {
                int w = rand() % 2;
                q->win[k] = w ? home[k] : away[k], q->lose[k] = w ? away[k] : home[k];
            }
        }
        q->done = 1;
    }
    int c = season_bra_form_champion(f, &s), seen = 0;
    if (c < 0) fail(f, "no champion", 0);
    if (season_bra_form_runner_up(f, &s) == c) fail(f, "the runner-up is the champion", c);
    for (int k = 0; k < f->downs; k++) {
        int d = season_bra_form_down(f, &s, k);
        if (d < 0 || d == c || (seen & (1 << d))) fail(f, "club down", k + 1);
        if (d >= 0) seen |= 1 << d;
    }
    if (days > DAYS) fail(f, "match days", days);
}

int main(void)
{
    for (int i = 0; i < season_bra_form_count; i++)
        for (int k = 0; k < 20; k++) {
            int before = fails;
            srand((unsigned)(1000 * i + k));
            play(&season_bra_forms[i]);
            if (fails > before) break;
        }
    printf("%d forms, %d faults\n", season_bra_form_count, fails);
    return fails != 0;
}
