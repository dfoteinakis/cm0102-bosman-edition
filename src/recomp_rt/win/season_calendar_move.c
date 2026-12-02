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
