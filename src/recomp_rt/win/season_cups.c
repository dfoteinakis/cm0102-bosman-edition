/* The part of the cup rule kind that does not touch the game's memory (season_cups.h). */
#include "season_cups.h"

#include <string.h>

const SeasonCupRow *season_cups_row(const char *file, int season)
{
    const SeasonCupRow *best = NULL;
    for (int i = 0; i < season_cup_row_count; i++) {
        const SeasonCupRow *r = &season_cup_rows[i];
        if (!strcmp(r->file, file) && r->season <= season && (!best || r->season > best->season)) best = r;
    }
    return best;
}

/* The days to a second leg when a single-match round becomes a two-leg round (the original's two-leg rounds use
 * 7 and 14: SpaCup 0x84d220, BelFaCup 0x41d310). */
#define SECOND_LEG_DAYS 7
/* The days to a replay when a round that had none gets one (the FA Cup rounds use 10, EngFaCup 0x56f320). */
#define REPLAY_DAYS 10

int season_cups_apply(char type, SeasonCupRound *r)
{
    SeasonCupRound was = *r;
    uint16_t keep = (uint16_t)(r->first & ~CUP_RULE_BITS);
    switch (type) {
    case 'E':                                   /* single match, extra time and penalties on the day */
        r->first = (uint16_t)(keep | CUP_EXTRA_TIME | CUP_PENALTIES);
        r->replays = 0;
        r->legs = 1;
        break;
    case 'P':                                   /* single match, penalties after 90 minutes */
        r->first = (uint16_t)(keep | CUP_PENALTIES);
        r->replays = 0;
        r->legs = 1;
        break;
    case 'R':                                   /* single match, one replay with extra time and penalties */
    case 'S':                                   /* the same, a level replay goes straight to penalties */
        r->first = keep;
        r->deciding = type == 'S' ? CUP_PENALTIES : CUP_EXTRA_TIME | CUP_PENALTIES;
        if (r->replays == 0) r->days = REPLAY_DAYS;
        r->replays = 1;
        r->legs = 1;
        break;
    case 'L':                                   /* two legs, away goals count */
    case 'N':                                   /* two legs, no away goals rule */
    case 'Q':                                   /* the same, penalties after the second leg, no extra time */
    case 'H':                                   /* two legs, away goals count only after extra time */
        r->first = (uint16_t)(keep | (type == 'H' ? CUP_AWAY_AFTER_ET : 0));
        r->deciding = (uint16_t)(type == 'Q' ? CUP_PENALTIES | CUP_NO_AWAY_GOALS :
                                 CUP_EXTRA_TIME | CUP_PENALTIES |
                                 (type == 'N' ? CUP_NO_AWAY_GOALS : type == 'H' ? CUP_AWAY_AFTER_ET : 0));
        r->replays = 0;
        if (r->legs != 2) r->days = SECOND_LEG_DAYS;
        r->legs = 2;
        break;
    default:
        return 0;
    }
    return was.first != r->first || was.deciding != r->deciding || was.replays != r->replays || was.legs != r->legs ||
           was.days != r->days;
}

/* ---- The cup engine by season (0.7.4 slice 5): the part that reads no game memory ---- */

int season_cup_engine_row(const SeasonCupRow *row) { return row && row->entry[0] > 0; }

int season_cup_engine_check(const int16_t *entry, int rounds)
{
    if (!entry || rounds < 2 || rounds > SEASON_CUP_ENGINE_MAX || entry[0] < 2) return 0;
    int carry = 0;
    for (int r = 0; r < rounds; r++) {
        if (entry[r] < 0) return 0;
        int teams = carry + entry[r];
        if (teams < 2 || teams % 2) return 0;
        carry = teams / 2;
    }
    return carry == 1;
}

int season_cup_engine_clubs(const int16_t *entry, int rounds)
{
    int n = 0;
    for (int r = 0; r < rounds && r < SEASON_CUP_ENGINE_MAX; r++) n += entry[r];
    return n;
}

int season_cup_engine_fit(const int16_t *entry, int rounds, int have, int16_t *out)
{
    if (!season_cup_engine_check(entry, rounds)) return 0;
    for (int r = 0; r < rounds; r++) out[r] = entry[r];
    int n = season_cup_engine_clubs(out, rounds);
    /* Two fewer in round 1 is one winner fewer in round 2, which one more new club of round 2 fills: one club fewer. */
    while (n > have && out[0] > 2) {
        out[0] = (int16_t)(out[0] - 2);
        out[1] = (int16_t)(out[1] + 1);
        n -= 1;
    }
    return n <= have && season_cup_engine_check(out, rounds) ? n : 0;
}

int season_cup_engine_source(int rounds, int class_rounds, int r)
{
    int k = r - (rounds - class_rounds);
    return k < 0 ? 0 : k >= class_rounds ? class_rounds - 1 : k;
}

int season_cup_engine_code(int rounds, int r)
{
    int from_final = rounds - 1 - r;
    if (from_final == 0) return 150;
    if (from_final == 1) return 130;
    if (from_final == 2) return 120;
    return 10 * (r + 1);
}

static int leap_year(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int season_cup_day_serial(int year, int day)
{
    int n = day;
    for (int y = 2000; y < year; y++) n += 365 + leap_year(y);
    for (int y = year; y < 2000; y++) n -= 365 + leap_year(y);
    return n;
}

void season_cup_day_split(int serial, int *year, int *day)
{
    int y = 2000;
    while (serial < 0) serial += 365 + leap_year(--y);
    while (serial >= 365 + leap_year(y)) serial -= 365 + leap_year(y++);
    *year = y;
    *day = serial;
}

#define WEEK 7
#define KEEP_LAST 3             /* the quarter-finals, semi-finals and final keep the class's dates */

int season_cup_engine_when(const SeasonCupWhen *tmpl, int class_rounds, int rounds, const int *span,
                           SeasonCupWhen *out)
{
    if (class_rounds < 1 || class_rounds > SEASON_CUP_ENGINE_MAX || rounds < 1 || rounds > SEASON_CUP_ENGINE_MAX)
        return 0;
    /* The class round whose dates each engine round takes, or -1 for an extra round (0.7.4 slice 23). */
    int src[SEASON_CUP_ENGINE_MAX];
    if (rounds <= class_rounds) {
        for (int r = 0; r < rounds; r++) {
            src[r] = season_cup_engine_source(rounds, class_rounds, r);
            out[r] = tmpl[src[r]];
        }
    } else {
        /* The class's first matches in order, then each extra round into the largest gap that may take one: a gap
         * whose earlier round is before the last three (the gap into the quarter-finals counts, so the quarter-finals,
         * semi-finals and final keep their dates). */
        int match[SEASON_CUP_ENGINE_MAX], from[SEASON_CUP_ENGINE_MAX], n = class_rounds;
        for (int r = 0; r < n; r++) match[r] = tmpl[r].match, from[r] = r;
        while (n < rounds) {
            int best = -1, gap = 0, keep = n < KEEP_LAST ? n : KEEP_LAST;
            for (int r = 0; r + 1 <= n - keep; r++)
                if (match[r + 1] - match[r] > gap) gap = match[r + 1] - match[r], best = r;
            int weeks = best < 0 ? 0 : gap / (2 * WEEK);    /* the middle of the gap, in whole weeks after it */
            if (weeks < 1) {
                /* No gap takes one (0.7.4 slice 23: the Emperor's Cup plays its class rounds a week apart or less,
                 * from 29 November, JapEmpCup::create_round_table 0x661ff0): the extra round goes a week before the
                 * first round, drawn on the class's first draw day, so no draw comes before the class's own first. */
                for (int r = n; r > 0; r--) match[r] = match[r - 1], from[r] = from[r - 1];
                match[0] = match[1] - WEEK;
                from[0] = -2;
                n++;
                continue;
            }
            for (int r = n; r > best + 1; r--) match[r] = match[r - 1], from[r] = from[r - 1];
            match[best + 1] = match[best] + weeks * WEEK;
            from[best + 1] = -1;                /* an extra round: no class date of its own */
            n++;
        }
        for (int r = 0; r < rounds; r++) {
            src[r] = from[r] >= 0 ? from[r] : -1;
            if (from[r] >= 0) {
                out[r] = tmpl[from[r]];
            } else if (from[r] == -2) {
                out[r].match = match[r];            /* a round before the class's first: its first draw day */
                out[r].draw = tmpl[0].draw;
            } else {
                /* The class's first round gives the days from the draw to the match. */
                out[r].match = match[r];
                out[r].draw = match[r] - (tmpl[0].match - tmpl[0].draw);
            }
        }
    }
    for (int r = 0; r < rounds; r++) {
        out[r].last = out[r].match + (span ? span[r] : 0);
        if (r > 0 && out[r].draw <= out[r - 1].last) out[r].draw = out[r - 1].last + 1;
        if (out[r].draw > out[r].match) return 0;
        /* Two rounds that keep two rounds of the class in a row keep the class's own gap: JapEmpCup::create_round_table
         * 0x661ff0 sets round 4 on 20 December, its quarter-finals on 23 December, its semi-finals on day 0x1b of
         * December (push 0x1b, 0xb at 0x6623bc) and its final on day 2 of January of the next year (push 2 at 0x66245f,
         * month 0 at 0x66245e, the next year 1 at 0x66245c), three, four and six days apart, which a week's gap refused, so no engine row of the Emperor's Cup was applied (0.7.4
         * slice 23). Any other pair needs a week. */
        int least = r > 0 && src[r] >= 0 && src[r - 1] >= 0 && src[r] == src[r - 1] + 1 ? 1 : WEEK;
        if (r > 0 && (out[r].match - out[r - 1].match < least || out[r - 1].last >= out[r].match)) return 0;
    }
    return 1;
}
