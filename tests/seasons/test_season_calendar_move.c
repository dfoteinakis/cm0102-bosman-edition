/* Test of the calendar moves of the rules table (0.7.4 slice 6, src/recomp_rt/win/season_calendar_move.c): the state
 * of an edition, the dates of the long season and of the new calendar, and the entry. Pure: no game memory.
 *
 * Usage: season_calendar_move_test */
#include "season_calendar.h"
#include "season_calendar_move.h"
#include "season_template.h"

#include <stdio.h>
#include <string.h>

static int failures;

#define CHECK(cond, ...) do { if (!(cond)) { failures++; fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__); \
    fprintf(stderr, __VA_ARGS__); fputc('\n', stderr); } } while (0)

/* The class's dates of edition 2010 as the game made them (run-logs 0.7.4-s06 formats-try1, "league sizes: rus_prm
 * template 2010: class 30" and "rus_first template 2010: class 36"): RusPrm::create_schedule 0x7ead50 and
 * RusFirst::create_schedule 0x7ea220, each date snapped to its weekday (20 June twice). */
static const int PRM_2010[][2] = {
    {3,27}, {4,3}, {4,10}, {4,17}, {4,24}, {5,2}, {5,9}, {5,15}, {5,19}, {5,23}, {6,10}, {6,14}, {6,20}, {6,20}, {6,29},
    {7,10}, {7,17}, {7,24}, {7,31}, {8,7}, {8,15}, {8,21}, {8,29}, {9,8}, {9,25}, {10,3}, {10,16}, {10,23}, {11,7},
    {11,14}
};
static const int FIRST_2010[][2] = {
    {4,4}, {4,10}, {4,17}, {4,23}, {4,29}, {5,5}, {5,11}, {5,17}, {5,23}, {5,29}, {6,4}, {6,10}, {6,16}, {6,22}, {6,28},
    {7,7}, {7,13}, {7,17}, {7,28}, {8,3}, {8,9}, {8,15}, {8,21}, {8,27}, {9,2}, {9,8}, {9,12}, {9,16}, {9,22}, {9,28},
    {10,4}, {10,10}, {10,16}, {10,23}, {10,29}, {11,4}
};

static int days_of(const int (*md)[2], int n, int base, int *out)
{
    for (int i = 0; i < n; i++) out[i] = season_move_day(base, base, md[i][0], md[i][1]);
    return n;
}

static void test_state(void)
{
    /* Russia: the long season is edition 2011. */
    CHECK(season_move_state(2011, 2001, 1, 2010) == SEASON_MOVE_BEFORE, "2001 start, edition 2010");
    CHECK(season_move_state(2011, 2001, 1, 2011) == SEASON_MOVE_LONG, "2001 start, edition 2011");
    CHECK(season_move_state(2011, 2001, 1, 2012) == SEASON_MOVE_AFTER, "2001 start, edition 2012");
    CHECK(season_move_state(2011, 2010, 1, 2030) == SEASON_MOVE_AFTER, "2010 start, edition 2030");
    CHECK(season_move_state(2011, 2011, 1, 2011) == SEASON_MOVE_LONG, "2011 start, rules on");
    /* Changing rules off (Q232): the start season's calendar stays, unless the game starts after the long season. */
    CHECK(season_move_state(2011, 2001, 0, 2001) == SEASON_MOVE_BEFORE, "base game");
    CHECK(season_move_state(2011, 2010, 0, 2012) == SEASON_MOVE_BEFORE, "2010 start, rules off");
    CHECK(season_move_state(2011, 2011, 0, 2011) == SEASON_MOVE_BEFORE, "2011 start, rules off");
    CHECK(season_move_state(2011, 2016, 0, 2016) == SEASON_MOVE_AFTER, "2016 start, rules off");
    CHECK(season_move_state(0, 2016, 1, 2016) == SEASON_MOVE_BEFORE, "no long season");
}

static void test_table(void)
{
    const SeasonMove *m = season_move_of("rus_first");
    CHECK(m && m == season_move_of("rus_prm") && m->entry == 27, "Russia's move holds both leagues, entry 27");
    CHECK(!season_move_of("eng_prm") && !season_move_of(NULL), "no move of other files");
}

/* The long season: 30 rounds of the class's 2010 dates, then 14 in the spring of 2011, up to 31 May. */
static void test_long(void)
{
    const SeasonMove *m = season_move_of("rus_prm");
    int days[64];
    int n = days_of(PRM_2010, 30, 2010, days);
    SeasonTemplateDate out[SEASON_TEMPLATE_MAX];
    char why[160];
    int got = season_move_long_days(m, 2010, days, n, 30, 14, SEASON_TEMPLATE_SEQUENTIAL, 4, out, why, sizeof why);
    CHECK(got == 44, "rus_prm long season: %d dates (%s), want 44", got, why);
    int march = season_move_day(2010, 2011, 3, 1), may = season_move_day(2010, 2011, 5, 31);
    int nov = season_move_day(2010, 2010, 11, 14);
    for (int k = 0; k < got; k++) {
        CHECK(k == 0 || out[k].day > out[k - 1].day, "rus_prm long season: date %d not after the one before", k);
        CHECK(out[k].from >= 0 && out[k].from < n, "rus_prm long season: date %d copies record %d", k, out[k].from);
        if (k < 30) CHECK(out[k].day <= nov, "rus_prm first stage: date %d after 14 November 2010", k);
        else CHECK(out[k].day >= march && out[k].day <= may, "rus_prm second stage: date %d (day %d) not from March "
                   "to May 2011", k, out[k].day);
        if (!out[k].added)
            CHECK(season_template_weekday(2010, out[k].day) == season_template_weekday(2010, days[out[k].from]),
                  "rus_prm long season: date %d has another weekday than its record", k);
    }
    /* The FNL: 38 rounds of 20 clubs from 36 class dates, then the 14 rounds of the promotion group. */
    n = days_of(FIRST_2010, 36, 2010, days);
    m = season_move_of("rus_first");
    got = season_move_long_days(m, 2010, days, n, 38, 14, SEASON_TEMPLATE_SHUFFLED, 4, out, why, sizeof why);
    CHECK(got == 52, "rus_first long season: %d dates (%s), want 52", got, why);
    for (int k = 38; k < got; k++)
        CHECK(out[k].day > out[37].day && out[k].day <= may, "rus_first second stage: date %d (day %d)", k, out[k].day);
    /* No room: more rounds after the split than the spring can hold. */
    got = season_move_long_days(m, 2010, days, n, 38, 60, SEASON_TEMPLATE_SHUFFLED, 4, out, why, sizeof why);
    CHECK(got == 0 && why[0], "rus_first long season of 60 more rounds: %d dates, want none and a reason", got);
}

/* The real dates of 2011-12 (RSSSF rus2012): Premier League 12 March 2011 to 13 May 2012, rounds 31 and 32 in November
 * 2011, none from December to February; the FNL 4 April 2011 to 12 May 2012, its second stage from 12 March. */
static void test_real(void)
{
    int days[64];
    SeasonTemplateDate out[SEASON_TEMPLATE_MAX];
    int n = days_of(PRM_2010, 30, 2011, days);
    int got = season_move_real_days("rus_prm", 2011, days, n, 30, 14, out);
    CHECK(got == 44, "rus_prm real dates: %d, want 44", got);
    CHECK(out[0].day == season_move_day(2011, 2011, 3, 12), "rus_prm starts on 12 March 2011");
    CHECK(out[29].day == season_move_day(2011, 2011, 11, 5), "rus_prm round 30 on 5 November 2011");
    CHECK(out[30].day == season_move_day(2011, 2011, 11, 19) && out[31].day == season_move_day(2011, 2011, 11, 26),
          "rus_prm rounds 31 and 32 in November 2011");
    CHECK(out[32].day == season_move_day(2011, 2012, 3, 3) && out[43].day == season_move_day(2011, 2012, 5, 13),
          "rus_prm rounds 33 to 44 from 3 March to 13 May 2012");
    for (int k = 1; k < got; k++) CHECK(out[k].day > out[k - 1].day, "rus_prm real date %d not after the one before", k);
    for (int k = 0; k < got; k++) CHECK(out[k].from >= 0 && out[k].from < n, "rus_prm real date %d record", k);
    n = days_of(FIRST_2010, 36, 2011, days);
    got = season_move_real_days("rus_first", 2011, days, n, 38, 14, out);
    CHECK(got == 52, "rus_first real dates: %d, want 52", got);
    CHECK(out[0].day == season_move_day(2011, 2011, 4, 4) && out[37].day == season_move_day(2011, 2011, 11, 7) &&
          out[38].day == season_move_day(2011, 2012, 3, 12) && out[51].day == season_move_day(2011, 2012, 5, 12),
          "rus_first real dates");
    for (int k = 1; k < got; k++) CHECK(out[k].day > out[k - 1].day, "rus_first real date %d not after the one before", k);
    CHECK(!season_move_real_days("rus_prm", 2010, days, n, 30, 14, out), "no real dates of another edition");
    CHECK(!season_move_real_days("rus_prm", 2011, days, n, 34, 14, out), "no real dates of another size");
}

/* The new calendar: the class's dates before 1 July move 52 weeks on; those after 31 May of the next year go. */
static void test_after(void)
{
    const SeasonMove *m = season_move_of("rus_prm");
    int days[64], out[64], from[64];
    int n = days_of(PRM_2010, 30, 2010, days);
    int got = season_move_after_days(m, 2010, days, n, out, from);
    CHECK(got == 25, "rus_prm new calendar: %d days, want 25 (the five June dates go)", got);
    int july = season_move_day(2010, 2010, 7, 1), may = season_move_day(2010, 2011, 5, 31);
    for (int k = 0; k < got; k++) {
        CHECK(out[k] >= july && out[k] <= may, "rus_prm new calendar: day %d outside July 2010 to May 2011", out[k]);
        CHECK(season_template_weekday(2010, out[k]) == season_template_weekday(2010, days[from[k]]),
              "rus_prm new calendar: day %d has another weekday", out[k]);
    }
    /* The plan then gives the 30 rounds of 16 clubs from the 25 days (Wednesdays in the gaps of the autumn). */
    SeasonTemplateDate plan[SEASON_TEMPLATE_MAX];
    char why[160];
    int r = season_template_plan(2010, out, got, 30, SEASON_TEMPLATE_SEQUENTIAL, plan, why, sizeof why);
    CHECK(r == 30, "rus_prm new calendar: plan of 30 rounds gives %d (%s)", r, why);
    for (int k = 0; k < r; k++)
        CHECK(plan[k].day >= season_move_day(2010, 2010, 6, 21) && plan[k].day <= may,
              "rus_prm new calendar: planned date %d (day %d) before the change of 20 June or after May", k,
              plan[k].day);
}

static void test_entry(void)
{
    const SeasonMove *m = season_move_of("rus_prm");
    int update;
    SeasonMoveDate start, end;
    CHECK(!season_move_entry(m, SEASON_MOVE_BEFORE, 2010, 2010, 0, &update, &start, &end), "BEFORE keeps the original's");
    /* The long season starts at the change of 27 December 2010: no update day in 2010 and 2011, 20 June in 2012. */
    CHECK(season_move_entry(m, SEASON_MOVE_LONG, 2011, 2010, 0, &update, &start, &end) &&
          update == SEASON_MOVE_NO_UPDATE && start.day == 1 && start.month == 3 && start.year == 2011 &&
          end.day == 31 && end.month == 5 && end.year == 2012, "the long season: 1 March 2011 to 31 May 2012");
    CHECK(season_move_entry(m, SEASON_MOVE_LONG, 2011, 2011, 0, &update, &start, &end) &&
          update == SEASON_MOVE_NO_UPDATE, "the long season has no update day in 2011");
    CHECK(season_move_entry(m, SEASON_MOVE_LONG, 2011, 2012, 0, &update, &start, &end) && update == 170,
          "the long season changes on 20 June 2012 (day 170)");
    /* The new calendar: edition 2012 starts at the change of 20 June 2012 and changes on 20 June 2013. An edition 2012
     * that began at the change of 27 December 2011 (a 0.7.3 save of 2011) has no update day in 2012 either. */
    CHECK(season_move_entry(m, SEASON_MOVE_AFTER, 2012, 2012, 0, &update, &start, &end) &&
          update == SEASON_MOVE_NO_UPDATE && start.day == 1 && start.month == 7 && start.year == 2012 &&
          end.year == 2013, "the new calendar: 1 July 2012 to 31 May 2013, no update day in 2012");
    CHECK(season_move_entry(m, SEASON_MOVE_AFTER, 2012, 2011, 0, &update, &start, &end) &&
          update == SEASON_MOVE_NO_UPDATE, "edition 2012 made in December 2011: no update day");
    CHECK(season_move_entry(m, SEASON_MOVE_AFTER, 2012, 2013, 0, &update, &start, &end) && update == 170,
          "edition 2012 changes on 20 June 2013");
    /* A new game keeps the update day for the start season's hooks of its run to the start date. */
    CHECK(season_move_entry(m, SEASON_MOVE_AFTER, 2025, 2025, 1, &update, &start, &end) && update == 170,
          "a new game of 2025: update day 170");
    /* A new game in the long season keeps the original's update day (27 December) until the end of the new game. */
    CHECK(season_move_entry(m, SEASON_MOVE_LONG, 2011, 2011, 1, &update, &start, &end) &&
          update == SEASON_MOVE_KEEP_UPDATE && start.year == 2011 && end.year == 2012,
          "a new game of 2011: the update day stays");
}

int main(void)
{
    test_state();
    test_table();
    test_long();
    test_real();
    test_after();
    test_entry();
    if (failures) {
        fprintf(stderr, "season_calendar_move_test: %d failures\n", failures);
        return 1;
    }
    printf("season_calendar_move_test: PASS\n");
    return 0;
}
