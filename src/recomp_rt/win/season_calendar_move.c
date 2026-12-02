/* Calendar moves of the rules table: the table, the states and the dates (season_calendar_move.h). Pure: no game
 * memory. */
#include "season_calendar_move.h"
#include "season_calendar.h"
#include "season_template.h"

#include <stdio.h>
#include <string.h>

#define WEEKS_52 364

/* Russia (rows rus-tur-10, 11, 37 and 38 of docs/research/rules-0.6.0/rus.tsv). The long season 2011-12 ran from 12
 * March 2011 to 22 May 2012 (Premier League) and from April 2011 to May 2012 (FNL); the 2012-13 season from 21 July
 * 2012 to 26 May 2013 (en.wikipedia.org 2011-12 and 2012-13 Russian Premier League, 2011-12 Russian Football National
 * League). key_nation_build_table 0x667150 writes entry 27 (0xb644f8, 0x668a0d..0x668abb): the start 25 March of the
 * game year + 1 (0x668a09..0x668a2d), the end 12 November (0x668a4a..0x668a70) and the update day of 27 December
 * (0x668a75..0x668a9e); its creator 0x836ac0 writes the parts (0x836b5b..0x836b8f) and the step +0x1d = 1 (0x836d9d).
 * After the move the entry changes on 20 June, the update day of England's entries (season_change.h), so a season of
 * July to May ends before it. The class's dates before 1 July (RusPrm::create_schedule 0x7ead50: 25 March to 29 June,
 * 0x7eb17f..0x7eb337; RusFirst::create_schedule 0x7ea220: 3 April to June) move to the spring of the next year, and
 * those after 31 May there are left out. */
const SeasonMove season_moves[] = {
    {"Russia", 27, {"rus_prm", "rus_first", NULL, NULL}, 20, 6, 1, 7, 31, 5, 1, 7, 1, 3,
     "The Russian leagues move to a season from July to May: the %d/%02d season is a long one, from March 2011 to May "
     "2012, with a split after the first stage."},
};
const int season_move_count = (int)(sizeof season_moves / sizeof season_moves[0]);

const SeasonMove *season_move_of(const char *file)
{
    for (int i = 0; file && i < season_move_count; i++)
        for (int k = 0; k < SEASON_MOVE_FILES && season_moves[i].files[k]; k++)
            if (!strcmp(season_moves[i].files[k], file)) return &season_moves[i];
    return NULL;
}

int season_move_state(int long_edition, int start_year, int changing_rules, int edition)
{
    if (long_edition <= 0) return SEASON_MOVE_BEFORE;
    if (start_year > long_edition) return SEASON_MOVE_AFTER;
    /* With changing rules off the start season's rules and calendar stay (Q232): a game that starts in the long
     * season's year or before keeps the class's calendar. */
    if (!changing_rules) return SEASON_MOVE_BEFORE;
    if (edition < long_edition) return SEASON_MOVE_BEFORE;
    return edition == long_edition ? SEASON_MOVE_LONG : SEASON_MOVE_AFTER;
}

int season_move_day(int base, int y, int month, int day)
{
    return season_template_day(base, y - base, season_calendar_doy(y, month, day));
}

int season_move_after_days(const SeasonMove *m, int base, const int *days, int n, int *out_days, int *out_from)
{
    int fold = season_move_day(base, base, m->fold_month, m->fold_day);
    int end = season_move_day(base, base + 1, m->end_month, m->end_day);
    int k = 0;
    for (int i = 0; i < n && k < SEASON_TEMPLATE_MAX; i++) {
        int d = days[i] < fold ? days[i] + WEEKS_52 : days[i];
        if (d > end) continue;
        out_days[k] = d;
        out_from[k++] = i;
    }
    return k;
}

int season_move_long_days(const SeasonMove *m, int base, const int *days, int n, int rounds, int more, int mode,
                          int earlier, SeasonTemplateDate *out, char *why, int why_size)
{
    if (why && why_size > 0) why[0] = 0;
    if (n < 1 || rounds < 1 || more < 0 || rounds + more > SEASON_TEMPLATE_MAX) {
        if (why) snprintf(why, (size_t)why_size, "%d class dates for %d and %d rounds", n, rounds, more);
        return 0;
    }
    if (season_template_plan_from(base, days, n, rounds, mode, earlier, out, why, why_size) != rounds) return 0;
    int last = out[0].day;
    for (int k = 0; k < rounds; k++)
        if (out[k].day > last) last = out[k].day;
    if (!more) return rounds;
    int fold = season_move_day(base, base, m->fold_month, m->fold_day);
    int end = season_move_day(base, base + 1, m->end_month, m->end_day);
    int spring[SEASON_TEMPLATE_MAX], from[SEASON_TEMPLATE_MAX], s = 0;
    for (int i = 0; i < n; i++) {
        int d = days[i] + WEEKS_52;
        if (days[i] < fold && d > last && d <= end) {
            spring[s] = d;
            from[s++] = i;
        }
    }
    if (!s) {
        if (why) snprintf(why, (size_t)why_size, "no class date before the fold for the second stage");
        return 0;
    }
    SeasonTemplateDate second[SEASON_TEMPLATE_MAX];
    if (season_template_plan_from(base, spring, s, more, SEASON_TEMPLATE_SEQUENTIAL, earlier, second, why, why_size) !=
        more)
        return 0;
    for (int k = 0; k < more; k++) {
        if (second[k].day <= last) {
            if (why) snprintf(why, (size_t)why_size, "the second stage starts before the first ends");
            return 0;
        }
        out[rounds + k] = (SeasonTemplateDate){second[k].day, from[second[k].from], second[k].added};
    }
    return rounds + more;
}

/* The real dates of a long season (0.7.4 slice 7b, audit A, S3), month, day and year after the edition: for each round
 * the day on which most of its matches were played (the earlier of two), both groups of the second stage together.
 * Source: RSSSF "Russia 2011/12" (tablesr/rus2012.html), which gives each match of both leagues. Rounds 31 and 32 of the
 * Premier League were played in November 2011, its other rounds from 3 March to 13 May 2012. The FNL's second stage ran
 * from 12 March to 12 May 2012 (its relegation group to 27 May on dates of its own: the game has one date a round for
 * both groups, so it takes the first 11 of the promotion group's). */
typedef struct {
    const char *file;
    int edition, rounds, more;
    int8_t day[52][3];
} RealDates;

static const RealDates real_dates[] = {
    {"rus_prm", 2011, 30, 14, {
    {3, 12, 0}, {3, 20, 0}, {4, 2, 0}, {4, 10, 0}, {4, 17, 0}, {4, 24, 0}, {5, 1, 0}, {5, 7, 0}, {5, 14, 0},
    {5, 21, 0}, {5, 29, 0}, {6, 10, 0}, {6, 14, 0}, {6, 18, 0}, {6, 22, 0}, {6, 26, 0}, {7, 24, 0}, {7, 31, 0},
    {8, 6, 0}, {8, 13, 0}, {8, 20, 0}, {8, 28, 0}, {9, 11, 0}, {9, 18, 0}, {9, 25, 0}, {10, 1, 0}, {10, 15, 0},
    {10, 22, 0}, {10, 29, 0}, {11, 5, 0}, {11, 19, 0}, {11, 26, 0}, {3, 3, 1}, {3, 11, 1}, {3, 18, 1},
    {3, 25, 1}, {3, 31, 1}, {4, 7, 1}, {4, 14, 1}, {4, 21, 1}, {4, 27, 1}, {5, 2, 1}, {5, 6, 1}, {5, 13, 1},
    }},
    {"rus_first", 2011, 38, 14, {
    {4, 4, 0}, {4, 7, 0}, {4, 15, 0}, {4, 18, 0}, {4, 25, 0}, {4, 28, 0}, {5, 4, 0}, {5, 7, 0}, {5, 15, 0},
    {5, 18, 0}, {5, 24, 0}, {5, 27, 0}, {6, 4, 0}, {6, 7, 0}, {6, 14, 0}, {6, 17, 0}, {6, 24, 0}, {6, 27, 0},
    {7, 11, 0}, {8, 9, 0}, {8, 12, 0}, {8, 19, 0}, {8, 22, 0}, {8, 29, 0}, {9, 1, 0}, {9, 6, 0}, {9, 12, 0},
    {9, 15, 0}, {9, 22, 0}, {9, 25, 0}, {10, 3, 0}, {10, 6, 0}, {10, 14, 0}, {10, 17, 0}, {10, 24, 0},
    {10, 27, 0}, {11, 4, 0}, {11, 7, 0}, {3, 12, 1}, {3, 16, 1}, {3, 20, 1}, {3, 27, 1}, {3, 31, 1}, {4, 4, 1},
    {4, 11, 1}, {4, 15, 1}, {4, 19, 1}, {4, 25, 1}, {4, 29, 1}, {5, 3, 1}, {5, 8, 1}, {5, 12, 1},
    }},
};

int season_move_real_days(const char *file, int base, const int *days, int n, int rounds, int more,
                          SeasonTemplateDate *out)
{
    for (size_t i = 0; file && n > 0 && i < sizeof real_dates / sizeof real_dates[0]; i++) {
        const RealDates *d = &real_dates[i];
        if (strcmp(d->file, file) || d->edition != base || d->rounds != rounds || d->more != more) continue;
        for (int k = 0; k < rounds + more; k++) {
            int day = season_move_day(base, base + d->day[k][2], d->day[k][0], d->day[k][1]);
            int weekday = season_template_weekday(base, day), best = 0, best_far = -1, same = 0;
            /* The class record that the round copies (its kick-off slots): the nearest of the same weekday, else the
             * nearest. A date of the spring after is 52 weeks from the class's. */
            for (int c = 0; c < n; c++) {
                int far = day - days[c], w = season_template_weekday(base, days[c]) == weekday;
                if (d->day[k][2]) far -= WEEKS_52;
                if (far < 0) far = -far;
                if (best_far < 0 || (w && !same) || (w == same && far < best_far)) best = c, best_far = far, same = w;
            }
            out[k] = (SeasonTemplateDate){day, best, !same};
        }
        return rounds + more;
    }
    return 0;
}

int season_move_entry(const SeasonMove *m, int state, int y, int game_year, int creating, int *update_doy,
                      SeasonMoveDate *start, SeasonMoveDate *end)
{
    if (state == SEASON_MOVE_BEFORE) return 0;
    /* An edition of the long season or of the new calendar ends in the year after its own, so it has no update day up
     * to the end of its own year: the update day of that year would come in the middle of the long season, or before
     * an edition that began at a change of the year before (27 December) had played, and the pass would run the
     * entry's hooks and start its complete competitions (0x5d5ccb). In a new game the new calendar has its update
     * day: the run to the start date (0x5cc850) gives the entry its start season's hooks on it, and the edition is not
     * complete then. A new game in the long season keeps the original's update day (27 December): the run to the
     * start date does not reach it, and season_change_new_game gives the entry its start season's hooks at the end
     * of the new game, after which the entry gets SEASON_MOVE_NO_UPDATE. */
    if (creating && state == SEASON_MOVE_LONG)
        *update_doy = SEASON_MOVE_KEEP_UPDATE;
    else
        *update_doy = !creating && game_year <= y ? SEASON_MOVE_NO_UPDATE
                                                  : season_calendar_doy(2001, m->update_month, m->update_day);
    if (state == SEASON_MOVE_LONG)
        *start = (SeasonMoveDate){m->long_start_day, m->long_start_month, y};
    else
        *start = (SeasonMoveDate){m->start_day, m->start_month, y};
    *end = (SeasonMoveDate){m->end_day, m->end_month, y + 1};
    return 1;
}
