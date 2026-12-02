/* The forms of the new league and regional cups (0.7.4 slice 26, season_cup_forms.h): the parser, the match lists and
 * every row. */
#include "season_cup_forms.h"

#include <stdio.h>
#include <string.h>

static int bad;

static void check(int ok, const char *what)
{
    if (!ok) printf("FAIL: %s\n", what), bad++;
}

/* Every club plays once a day at most, meets the clubs that the form gives, and has at most a difference in home
 * matches that the count allows. */
static void list_check(char kind, int n, int groups, int meetings, int days)
{
    static CupFormList l;
    int meet[32][32] = {{0}}, home[32] = {0}, all[32] = {0}, ok = 1;
    char what[120];
    snprintf(what, sizeof what, "list %c of %d clubs in %d groups, %d meetings", kind, n, groups, meetings);
    if (season_cup_form_list(kind, n, groups, meetings, &l) != days) {
        check(0, what);
        return;
    }
    for (int d = 0; d < l.days; d++) {
        int used[32] = {0};
        ok &= l.matches[d] == n / 2;
        for (int i = 0; i < l.matches[d]; i++) {
            int a = l.home[d][i], b = l.away[d][i];
            ok &= a != b && a >= 0 && b >= 0 && a < n && b < n && !used[a] && !used[b];
            used[a] = used[b] = 1;
            meet[a][b]++, home[a]++, all[a]++, all[b]++;
        }
    }
    for (int a = 0; a < n; a++) {
        int cross = 0;
        for (int b = 0; b < n; b++) {
            int ga = season_cup_form_group_of(kind, groups, a), gb = season_cup_form_group_of(kind, groups, b);
            int m = meet[a][b] + meet[b][a];
            if (a == b) continue;
            if (kind == 'S') ok &= m == meetings;
            if (kind == 'C') ok &= m == (ga / 2 == gb / 2 && ga != gb ? meetings : 0);
            if (kind == 'Z' && ga == gb) ok &= m == meetings;
            if (kind == 'Z' && ga != gb) cross += m;
        }
        if (kind == 'Z') ok &= cross == 1;
        ok &= all[a] == all[0];
        int diff = 2 * home[a] - all[a];
        ok &= diff >= -2 && diff <= 2;
    }
    check(ok, what);
}

int main(void)
{
    static CupForm f;
    char err[120];
    for (int i = 0; i < season_cup_form_row_count; i++) {
        const CupFormRow *r = &season_cup_form_rows[i];
        if (!r->form) continue;
        char what[200];
        int ok = season_cup_form_parse(r->form, &f, err, sizeof err);
        snprintf(what, sizeof what, "%s %d: %s", r->file, r->from, ok ? "" : err);
        check(ok, what);
        if (!ok) continue;
        long last = -100000;
        for (int k = 0; k < f.steps; k++) {
            const CupFormStep *s = &f.step[k];
            int in = 0;
            for (int d = 0; d < s->days; d++) {
                long day = season_cup_form_abs(&s->day[d], r->from);
                snprintf(what, sizeof what, "%s %d step %d: day %d is not after the one before", r->file, r->from, k + 1, d + 1);
                check(day > last, what);
                last = day;
            }
            for (int x = 0; x < s->srcs; x++) {
                const CupFormSrc *c = &s->src[x];
                if (c->kind == 'w' || c->kind == 'l') in += f.step[c->step].clubs / 2;
                else if (c->kind == 'g') in += c->group >= 0 ? 1 : f.step[c->step].groups;
                else if (c->kind == 'b' || c->kind == 'S' || c->kind == 'N' || c->kind == 'F') in += c->count;
                else if (strchr("DOURT", c->kind)) in += c->from ? c->to - c->from + 1 : 1000;
                else in++;
                if (c->kind == 'w' || c->kind == 'l') check(f.step[c->step].kind == 'K', r->file);
                if (c->kind == 'g' || c->kind == 'b') check(f.step[c->step].kind != 'K', r->file);
            }
            snprintf(what, sizeof what, "%s %d step %d: the sources give %d clubs of %d", r->file, r->from, k + 1, in, s->real);
            check(in >= 1000 || in == s->real, what);
            if (strchr("CZS", s->kind)) {
                static CupFormList l;
                snprintf(what, sizeof what, "%s %d step %d: its matches", r->file, r->from, k + 1);
                int days = season_cup_form_list(s->kind, s->clubs, s->groups, s->meetings, &l);
                check(days > 0 && days <= s->days, what);
            }
        }
    }
    list_check('S', 16, 1, 1, 15);
    list_check('C', 16, 2, 1, 8);
    list_check('C', 12, 2, 1, 6);
    list_check('C', 20, 4, 1, 5);
    list_check('Z', 26, 2, 1, 13);
    list_check('Z', 28, 2, 1, 14);
    check(!season_cup_form_parse("K16 @1.1 <F16", &f, err, sizeof err), "no final");
    check(!season_cup_form_parse("G4x4 @1.1,2.1 <F16|K2 @3.1", &f, err, sizeof err), "too few days");
    check(!season_cup_form_parse("K2 <F2", &f, err, sizeof err), "no dates");
    check(season_cup_form_parse("K100 @1.2 P <F100|K64 @1.3 P <w <F14|K2 @1.4 P", &f, err, sizeof err), err);
    int fresh[CUP_FORM_STEPS] = {40, 14, 0};
    CupFormPlan plan;
    check(season_cup_form_plan(&f, fresh, &plan) == 2 && plan.slot[0] == -1 && plan.clubs[1] == 54,
          "40 of 100 clubs: the first round is not played");
    fresh[0] = 60;
    check(season_cup_form_plan(&f, fresh, &plan) == 3 && plan.clubs[1] == 64, "60 of 100 clubs: 10 ties and 40 byes");
    check(season_cup_form_ties(100, 60) == 10 && season_cup_form_ties(64, 64) == 32, "ties");
    for (int y = 1999; y < 2030; y++)
        for (int m = 0; m < 12; m++) {
            CupFormDay d = {28, (int8_t)m, 0};
            int yy, mm, dd;
            season_cup_form_date(season_cup_form_abs(&d, y), &yy, &mm, &dd);
            check(yy == y && mm == m && dd == 28, "dates");
        }
    CupFormDay d = {1, 0, 0};
    check(season_cup_form_abs(&d, 2000) == 0 && season_cup_form_abs(&d, 2001) == 366, "1 January 2000 is day 0");
    char key[40];
    season_cup_form_step_key(&f.step[0], key, sizeof key);
    check(!strcmp(key, "K100l1P"), key);
    printf("%d forms, %s\n", season_cup_form_row_count, bad ? "FAIL" : "ok");
    return bad != 0;
}
