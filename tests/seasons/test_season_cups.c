/* Test of the cup round types and the cup table (0.6.0 slice 21, src/recomp_rt/win/season_cups.c).
 * The first checks use rounds as the original makes them (docs/research/2026-10-17-cup-round-record.md, section 4;
 * values from create_round_table of EngFaCup 0x56f320, EngCcCup 0x56c570, SpaCup 0x84d220): a type must leave a
 * round that already is that type as it is, so a row never changes what the base game does by mistake. */
#include "season_cups.h"

#include <stdio.h>
#include <string.h>

static int failures;

#define CHECK(cond, ...) do { if (!(cond)) { failures++; printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static void same(const char *what, char type, SeasonCupRound r)
{
    SeasonCupRound before = r;
    int changed = season_cups_apply(type, &r);
    CHECK(!changed && r.first == before.first && r.deciding == before.deciding && r.replays == before.replays &&
              r.legs == before.legs && r.days == before.days,
          "%s: type %c changed the round of the original (first 0x%x deciding 0x%x replays %d legs %d days %d)", what,
          type, r.first, r.deciding, r.replays, r.legs, r.days);
}

/* 0.7.4 slice 5: the cup engine (season_cups.c). */
static void engine_checks(void)
{
    /* A knockout: an even number of clubs in each round, 2 in the last. */
    int16_t ita[] = {36, 22, 12, 0, 8, 0, 0, 0};             /* the Coppa Italia of 78 clubs, 2008/09 on */
    CHECK(season_cup_engine_check(ita, 8) && season_cup_engine_clubs(ita, 8) == 78, "Coppa Italia 2008 layout");
    int16_t odd[] = {36, 21, 12, 0, 8, 0, 0, 0};
    CHECK(!season_cup_engine_check(odd, 8), "a round of 39 clubs passed");
    int16_t long_[] = {64, 0, 0, 0, 0, 0, 0};
    CHECK(!season_cup_engine_check(long_, 7), "64 clubs in 7 rounds passed (the last round holds 1)");
    CHECK(!season_cup_engine_check(ita, 1) && !season_cup_engine_check(ita, SEASON_CUP_ENGINE_MAX + 1),
          "a round count out of range passed");

    /* The fit: fewer clubs make the first round smaller, the rounds from the second keep their size. */
    int16_t knvb[] = {64, 8, 32, 6, 0, 0, 0, 0}, out[SEASON_CUP_ENGINE_MAX];
    CHECK(season_cup_engine_fit(knvb, 8, 200, out) == 110 && out[0] == 64, "KNVB 2024 with clubs to spare");
    CHECK(season_cup_engine_fit(knvb, 8, 90, out) == 90 && out[0] == 24 && out[1] == 28 &&
              season_cup_engine_check(out, 8) && out[0] / 2 + out[1] == 40, "KNVB 2024 with 90 clubs: %d %d", out[0], out[1]);
    CHECK(season_cup_engine_fit(knvb, 8, 70, out) == 0, "KNVB 2024 with 70 clubs fitted");

    /* The class round of each engine round: aligned to the final. */
    CHECK(season_cup_engine_source(10, 8, 0) == 0 && season_cup_engine_source(10, 8, 2) == 0 &&
              season_cup_engine_source(10, 8, 3) == 1 && season_cup_engine_source(10, 8, 9) == 7,
          "Belgian Cup of 10 rounds on the class's 8");
    CHECK(season_cup_engine_source(5, 7, 0) == 2 && season_cup_engine_source(5, 7, 4) == 6, "5 rounds on 7");
    CHECK(season_cup_engine_code(10, 9) == 150 && season_cup_engine_code(10, 8) == 130 &&
              season_cup_engine_code(10, 7) == 120 && season_cup_engine_code(10, 6) == 70 &&
              season_cup_engine_code(10, 0) == 10, "round codes");

    /* Days: 29 February counts, a serial goes back to its day. */
    CHECK(season_cup_day_serial(2000, 0) == 0 && season_cup_day_serial(2001, 0) == 366 &&
              season_cup_day_serial(1999, 364) == -1, "serial days");
    for (int s = -800; s < 40000; s += 37) {
        int y = 0, d = 0;
        season_cup_day_split(s, &y, &d);
        CHECK(season_cup_day_serial(y, d) == s, "serial %d split to %d day %d", s, y, d);
    }

    /* The dates: BelFaCup::create_round_table 0x41d310 in 2012 (draw, match; the semi-final second leg 14 days on). */
    static const int bel[8][4] = {{6, 7, 12, 7}, {13, 7, 19, 7}, {20, 7, 26, 7}, {15, 8, 5, 10},
                                  {6, 10, 29, 10}, {30, 10, 24, 12}, {25, 12, 28, 13}, {12, 15, 27, 16}};
    static const int month_start[17] = {0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335,
                                        366, 397, 425, 456, 486}; /* 2012 is a leap year; months 12 on are 2013 */
    SeasonCupWhen tw[8], w[SEASON_CUP_ENGINE_MAX];
    int base = season_cup_day_serial(2012, 0);
    for (int k = 0; k < 8; k++) {
        tw[k].draw = base + month_start[bel[k][1]] + bel[k][0] - 1;
        tw[k].match = base + month_start[bel[k][3]] + bel[k][2] - 1;
        tw[k].last = tw[k].match + (k == 6 ? 14 : 0);
    }
    int span[10] = {0, 0, 0, 0, 0, 0, 0, 7, 14, 0};            /* 2012: quarter-finals and semi-finals two legs */
    CHECK(season_cup_engine_when(tw, 8, 10, span, w), "Belgian Cup 2012 dates");
    for (int r = 1; r < 10; r++)
        CHECK(w[r].match - w[r - 1].match >= 7 && w[r].draw > w[r - 1].last && w[r].draw <= w[r].match,
              "Belgian Cup round %d: match %d after %d, draw %d", r + 1, w[r].match, w[r - 1].match, w[r].draw);
    CHECK(w[9].match == tw[7].match && w[8].match == tw[6].match && w[7].match == tw[5].match,
          "the last three rounds keep the class's dates");
    CHECK(w[0].match == tw[0].match, "the first round keeps the class's date");
    int extra = 0;
    for (int r = 0; r < 10; r++) {
        int known = 0;
        for (int k = 0; k < 8; k++) known |= w[r].match == tw[k].match;
        if (!known) {
            extra++;
            CHECK((w[r].match - w[r - 1].match) % 7 == 0, "extra round %d is not whole weeks after the round before", r);
        }
    }
    CHECK(extra == 2, "%d extra rounds, not 2", extra);
    int span11[11] = {0};
    span11[9] = 7;
    CHECK(season_cup_engine_when(tw, 8, 11, span11, w), "Belgian Cup of 11 rounds");
    CHECK(season_cup_engine_when(tw, 8, 6, NULL, w) && w[0].match == tw[2].match, "6 rounds on the class's 8");
    /* Rounds that cannot fit: the class's rounds a week apart, no gap before the last three, and the class's first draw
     * only a week before its first match, so a round before the first would come before its draw (0.7.4 slice 23). */
    SeasonCupWhen tight[3] = {{0, 7, 7}, {8, 14, 14}, {15, 21, 21}};
    CHECK(!season_cup_engine_when(tight, 3, 5, NULL, w), "5 rounds fitted into 3 rounds a week apart");
    /* A second leg on the day of the next round's first match does not fit. */
    int span2[3] = {7, 0, 0};
    CHECK(!season_cup_engine_when(tight, 3, 3, span2, w), "a second leg on the next round's day fitted");
    /* 0.7.4 slice 23: two class rounds in a row keep the class's own gap (the Emperor's Cup: semi-finals six days
     * before the final), on the class's count of rounds, on fewer and with extra rounds before them. An extra round
     * still needs a week. */
    SeasonCupWhen emp[4] = {{0, 30, 30}, {40, 70, 70}, {90, 100, 100}, {101, 106, 106}};
    CHECK(season_cup_engine_when(emp, 4, 4, NULL, w) && w[3].match == 106, "the class's six-day gap refused");
    CHECK(season_cup_engine_when(emp, 4, 3, NULL, w) && w[2].match == 106, "three rounds on the class's four");
    CHECK(season_cup_engine_when(emp, 4, 6, NULL, w) && w[5].match == 106, "extra rounds before the six-day gap");
    /* The Emperor's Cup: 7 class rounds a week apart or less (29 November to 2 January, drawn from 1 November), so
     * an extra round goes a week before the first, drawn on the class's first draw day; the next draw follows it. */
    SeasonCupWhen jec[7] = {{0, 28, 28}, {29, 35, 35}, {36, 42, 42}, {43, 49, 49}, {50, 52, 52}, {53, 56, 56},
                            {57, 62, 62}};
    CHECK(season_cup_engine_when(jec, 7, 8, NULL, w) && w[0].match == 21 && w[0].draw == 0 && w[1].match == 28 &&
              w[1].draw == 22 && w[7].match == 62, "Emperor's Cup of 8 rounds: %d %d %d", w[0].match, w[0].draw,
          w[1].draw);
    CHECK(season_cup_engine_when(jec, 7, 9, NULL, w) && w[0].match == 14 && w[1].match == 21 && w[2].match == 28,
          "Emperor's Cup of 9 rounds");
    /* A round before the first needs the class's first draw a week or more before the first match. */
    SeasonCupWhen late[2] = {{25, 30, 30}, {31, 40, 40}};
    CHECK(!season_cup_engine_when(late, 2, 3, NULL, w), "a round before the first fitted before its draw");
}

int main(void)
{
    /* EngFaCup: round 1 (first round proper) replays once, the replay has extra time and penalties; the semi-final
     * and the final are settled on the day. */
    same("FA Cup round 1", 'R', (SeasonCupRound){0, 3, 1, 1, 10});
    same("FA Cup semi-final", 'E', (SeasonCupRound){3, 0, 0, 1, 10});
    /* EngCcCup: the early rounds hold the seeded draw bit 0x400 and 0x200 on top of extra time and penalties; the
     * semi-final is over two legs with the League Cup away goals rule. */
    same("League Cup round 1", 'E', (SeasonCupRound){0x403, 3, 0, 1, 0});
    same("League Cup quarter-final", 'E', (SeasonCupRound){0x203, 0, 0, 1, 0});
    same("League Cup semi-final", 'H', (SeasonCupRound){0x4200, 0x4003, 0, 2, 21});
    /* SpaCup: rounds over two legs with away goals. */
    same("Copa del Rey round 4", 'L', (SeasonCupRound){0, 3, 0, 2, 7});

    /* A change keeps the draw bits. */
    SeasonCupRound r = {0x403, 3, 0, 1, 0};
    CHECK(season_cups_apply('P', &r) && r.first == 0x401 && r.legs == 1 && r.replays == 0, "P on 0x403 gave 0x%x", r.first);
    r = (SeasonCupRound){0x4200, 0x4003, 0, 2, 21};
    CHECK(season_cups_apply('N', &r) && r.first == 0x200 && r.deciding == 7 && r.legs == 2, "N on the League Cup semi-final");
    r = (SeasonCupRound){0, 3, 1, 1, 10};
    CHECK(season_cups_apply('E', &r) && r.first == 3 && r.replays == 0, "E on a replay round");
    r = (SeasonCupRound){3, 0, 0, 1, 10};
    CHECK(season_cups_apply('L', &r) && r.legs == 2 && r.days == 7 && r.first == 0 && r.deciding == 3, "L on a single match");
    r = (SeasonCupRound){0, 3, 0, 2, 14};
    CHECK(season_cups_apply('E', &r) && r.legs == 1 && r.first == 3 && r.days == 14, "E on a two-leg round");
    r = (SeasonCupRound){0x4200, 0x4003, 0, 2, 21};
    CHECK(season_cups_apply('Q', &r) && r.first == 0x200 && r.deciding == 5 && r.legs == 2, "Q on the League Cup semi-final");
    r = (SeasonCupRound){3, 0, 0, 1, 7};
    CHECK(season_cups_apply('S', &r) && r.deciding == 1 && r.replays == 1 && r.first == 0 && r.days == 10, "S on a single match");
    r = (SeasonCupRound){3, 0, 0, 1, 7};
    CHECK(season_cups_apply('R', &r) && r.days == 10 && r.deciding == 3, "R sets the replay days");
    CHECK(!season_cups_apply('.', &r) && !season_cups_apply('x', &r), "a letter that is no type changed a round");

    /* The table: the latest row not later than the season. */
    CHECK(season_cup_row_count > 10, "the table holds %d rows", season_cup_row_count);
    CHECK(!season_cups_row("eng_fa_cup", 2015), "FA Cup 2015 has a row");
    const SeasonCupRow *row = season_cups_row("eng_fa_cup", 2019);
    CHECK(row && row->season == 2018 && row->rounds == 9 && !strcmp(row->types, "RRRRREEEE"), "FA Cup 2019 row");
    row = season_cups_row("eng_fa_cup", 2099);
    CHECK(row && row->season == 2024 && !strcmp(row->types, "REEEEEEEE"), "FA Cup 2099 row (the rule stays)");
    CHECK(!season_cups_row("eng_no_such_cup", 2020), "a cup that is not in the table has a row");
    for (int i = 0; i < season_cup_row_count; i++) {
        const SeasonCupRow *x = &season_cup_rows[i];
        CHECK(x->season >= 2002 && (int)strlen(x->types) == x->rounds, "row %d (%s %d) is bad", i, x->file, x->season);
        if (season_cup_engine_row(x))
            CHECK(season_cup_engine_check(x->entry, x->rounds), "engine row %s %d is not a knockout", x->file, x->season);
    }
    engine_checks();
    if (failures) {
        printf("%d failures\n", failures);
        return 1;
    }
    printf("season cups: all checks pass\n");
    return 0;
}
