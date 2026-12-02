/* Calendar moves of the rules table in the game (season_calendar_move.h has the rules and the dates; 0.7.4 slice 6).
 *
 * The league table entry. key_nation_build_table 0x667150 writes each entry from fixed code, with no field for the
 * calendar, and the nation's creator writes the parts (Russia: entry 27 at 0xb644f8, 0x668a0d..0x668abb, creator
 * 0x836ac0). The fields are those of season_calendar_game.c: +0x15 the update day (s16 day of the year of a date in
 * 2001), +0x17 the two-years flag, +0x1d the step of the parts' years (s8, 1), +0x2a the start and +0x39 the end
 * (Date: +0 s16 day of the year, +2 s16 year, +4 the leap flag), +0x32 the start parts (u16 day, u8 month from 0, u16
 * year, u16 weekday) and +0x41 the end parts. game_season_update_pass 0x5d5ae0, on the update day (0x5d5bc8), steps
 * +0x35 and +0x44 by +0x1d when +0x35 is not the game year (0x5d5bef..0x5d5c0f), builds both dates from the parts
 * (0x5d5c0e..0x5d5c56) and calls start_new_season (vtable +8, 0x5d5d1c) of each competition of the entry that is
 * complete (vtable +0xc, 0x5d5ccb). So a long season that is not complete on the old update day goes on, and the new
 * update day starts the next edition when the long season is over.
 *
 * Nothing of the entry is in the save: a load builds it again (0x667150 at 0x82b845, 0x669180 at 0x82c5aa). The state
 * comes from the start year, changing rules and the edition +0x40 of the top league, which the save holds, and the
 * entry is written after every 0x669180 (a new game and a load) and after each start_new_season of the top league
 * (the rule kind below). No save field (L10).
 *
 * The leagues: season_sizes_schedule asks season_move_template for the dates of each league of a move (their classes
 * are GROWN in tools/recomp/league_sizes.py). The two-years flag (+0x17) stays the original's: the history rows keep
 * the class's one-year label (the year in which the season ends). */
#include "win.h"
#include "season.h"
#include "season_calendar.h"
#include "season_calendar_move.h"
#include "season_change.h"
#include "season_league.h"
#include "season_rules.h"
#include "season_shape.h"
#include "season_sizes.h"
#include "season_split.h"
#include "season_template.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ENTRIES 0xb63d60u
#define ENTRY_SIZE 0x48u
#define E_UPDATE 0x15u              /* s16 day of the year */
#define E_START 0x2au               /* Date */
#define E_START_PARTS 0x32u         /* u16 day, u8 month from 0 (+2), u16 year (+3), u16 weekday (+5) */
#define E_END 0x39u                 /* Date */
#define E_END_PARTS 0x41u
#define NO_WEEKDAY 0xffffu          /* Date::Date keeps the date (0x54a0f2) */
#define COMP_CLUBS 0x3eu            /* s16 the club count (League::check_complete 0x689b3d) */
#define COMP_YEAR 0x40u             /* s16 the edition (start_new_season adds 1, 0x574c10) */
#define COMP_MATCHES 0xa7u          /* s16 the matches of each club (season_sizes.c, season_split.c) */
#define GAME_DATE 0xae2c90u         /* s16 day of the year, s16 year */
#define MOVES_MAX 8
#define LAST_EDITION 2099           /* the seasons of a rules table row (SEASON_RULE_FIRST to 2099) */

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

static int logging(void)
{
    static int on = -1;
    if (on < 0) on = getenv("RECOMP_CALENDAR_LOG") && *getenv("RECOMP_CALENDAR_LOG");
    return on;
}

static const char *const STATE_NAMES[] = {"the class's calendar", "the long season", "the new calendar"};

static int index_of(const SeasonMove *m) { return (int)(m - season_moves); }

int season_move_long_edition(const SeasonMove *m)
{
    static int found[MOVES_MAX], made[MOVES_MAX];
    int i = index_of(m);
    if (i < 0 || i >= MOVES_MAX) return 0;
    if (made[i]) return found[i];
    made[i] = 1;
    for (int y = SEASON_RULE_FIRST; y <= LAST_EDITION && !found[i]; y++) {
        const SeasonRule *r = season_league_edition_row(m->files[0], y);
        const SeasonLeagueRule *e = r ? season_league_rule_of(m->files[0], r) : NULL;
        if (e && e->calendar == 2 && season_league_real_starts(r, y)) found[i] = y;
    }
    return found[i];
}

static int state_at(const SeasonMove *m, int edition)
{
    if (!season_sizes_on()) return SEASON_MOVE_BEFORE;
    return season_move_state(season_move_long_edition(m), season_start_year(), season_changing_rules(), edition);
}

int season_move_state_of(uint32_t obj, const char *file)
{
    const SeasonMove *m = season_move_of(file);
    if (!m || !readable(obj)) return SEASON_MOVE_BEFORE;
    return state_at(m, (int16_t)rd16(g_mem, obj + COMP_YEAR));
}

int season_move_split_allowed(uint32_t obj, const char *file, int row_calendar)
{
    if (row_calendar != 2 || !season_move_of(file)) return 1;
    return season_move_state_of(obj, file) == SEASON_MOVE_LONG;
}

/* 1 when a league of the long season holds its long template: the matches of the table and of the split's largest
 * section in +0xa7, as season_sizes_schedule writes them (season_split.c reads the same, state()). An edition that a
 * 0.7.3 game made (a save of 2011 loaded), or whose long template had no room, holds the class's 30 and plays the
 * class's calendar to its end: its entry keeps the original's update day, and the next edition takes the new calendar
 * at the change of 27 December (L10: a save from before the move loads and plays on). */
static int long_made(uint32_t obj, const char *file)
{
    SeasonSplit sp;
    int n = (int16_t)rd16(g_mem, obj + COMP_CLUBS);
    if (!season_split_of(obj, file, n, season_split_meetings(obj), &sp)) return 1;
    return (int16_t)rd16(g_mem, obj + COMP_MATCHES) == sp.after + sp.matches_max;
}

/* The top league object of a move, or 0 when its nation is not selected. */
static uint32_t top_league(const SeasonMove *m)
{
    uint32_t comps[32];
    int n = season_change_entry_comps(m->entry, comps, 32);
    for (int i = 0; i < n; i++)
        if (!strcmp(season_change_file(comps[i]), m->files[0])) return comps[i];
    return 0;
}

static void write_date(uint32_t at, SeasonMoveDate d)
{
    wr16(g_mem, at, (uint16_t)season_calendar_doy(d.year, d.month, d.day));
    wr16(g_mem, at + 2, (uint16_t)d.year);
    wr32(g_mem, at + 4, season_template_year_days(d.year) == 366);
}

static void write_parts(uint32_t at, SeasonMoveDate d)
{
    wr16(g_mem, at, (uint16_t)d.day);
    g_mem[at + 2] = (uint8_t)(d.month - 1);
    wr16(g_mem, at + 3, (uint16_t)d.year);
    wr16(g_mem, at + 5, NO_WEEKDAY);
}

/* The state of the entry of a move whose top league is top (season_move_state, and long_made). */
static int entry_state(const SeasonMove *m, uint32_t top)
{
    int state = state_at(m, (int16_t)rd16(g_mem, top + COMP_YEAR));
    return state == SEASON_MOVE_LONG && !long_made(top, m->files[0]) ? SEASON_MOVE_BEFORE : state;
}

/* Writes the entry of a move in a state for the season of edition y (BEFORE leaves the original's). creating: in a
 * new game, before its end (season_move_entry). */
static void write_entry_as(const SeasonMove *m, int state, int y, int creating, const char *why)
{
    int update;
    SeasonMoveDate start, end;
    if (!season_move_entry(m, state, y, (int16_t)rd16(g_mem, GAME_DATE + 2), creating, &update, &start, &end)) return;
    uint32_t at = ENTRIES + (uint32_t)m->entry * ENTRY_SIZE;
    if (update == SEASON_MOVE_KEEP_UPDATE) update = (int16_t)rd16(g_mem, at + E_UPDATE);
    else wr16(g_mem, at + E_UPDATE, (uint16_t)update);
    write_parts(at + E_START_PARTS, start);
    write_parts(at + E_END_PARTS, end);
    write_date(at + E_START, start);
    write_date(at + E_END, end);
    if (logging())
        fprintf(stderr, "recomp: calendar: %s %d: %s (%s), %d-%02d-%02d to %d-%02d-%02d, update day %d\n", m->nation, y,
                STATE_NAMES[state], why, start.year, start.month, start.day, end.year, end.month, end.day, update);
}

static void write_entry(const SeasonMove *m, int state, int y, const char *why)
{
    write_entry_as(m, state, y, season_change_is_creating(), why);
}

/* The format-row check (season_shape.h): a long season notes "transition" for each transition row that it holds, the
 * row of its edition and that of the season before (Russia: rows 2010/11, the first stage, and 2011/12). */
static void note_transition(uint32_t obj, const char *file, int edition)
{
    for (int s = edition - 1; s <= edition; s++) {
        const SeasonLeagueRule *e = season_league_rule(file, s);
        if (e && e->calendar == 2) season_shape_transition(obj, s);
    }
}

/* ---- The leagues ---- */

static void log_days(const char *what, const char *file, int base, const SeasonTemplateDate *p, const int *d, int n)
{
    fprintf(stderr, "recomp: calendar: %s %d: %s %d", file, base, what, n);
    for (int k = 0; k < n; k++) {
        int yoff, doy;
        season_template_split(base, p ? p[k].day : d[k], &yoff, &doy);
        fprintf(stderr, " %d/%d", doy, base + yoff);
    }
    fprintf(stderr, "\n");
}

int season_move_template(uint32_t obj, const char *file, int base, const int *days, int n, int rounds, int more,
                         int mode, int earlier, int probe, int *out_days, int *out_from, int *count,
                         SeasonTemplateDate *plan)
{
    *count = 0;
    const SeasonMove *m = season_move_of(file);
    if (!m || !readable(obj)) return 0;
    int state = state_at(m, base);
    if (state == SEASON_MOVE_AFTER) {
        *count = season_move_after_days(m, base, days, n, out_days, out_from);
        if (logging() && !probe) log_days("days of the new calendar", file, base, NULL, out_days, *count);
        return 1;
    }
    if (state != SEASON_MOVE_LONG) return 0;
    if (!probe) note_transition(obj, file, base);
    char why[160];
    int got = season_move_real_days(file, base, days, n, rounds, more, plan);
    if (!got) got = season_move_long_days(m, base, days, n, rounds, more, mode, earlier, plan, why, sizeof why);
    if (!got) {
        if (!probe)
            fprintf(stderr, "recomp: calendar: %s %d: no room for the long season of %d and %d rounds: %s; the class's "
                            "dates stay\n", file, base, rounds, more, why);
        return -1;
    }
    *count = got;
    if (logging() && !probe) log_days("the long season", file, base, plan, NULL, got);
    return 2;
}

/* ---- The entry ---- */

static void write_all(const char *why)
{
    for (int i = 0; i < season_move_count; i++) {
        const SeasonMove *m = &season_moves[i];
        uint32_t top = top_league(m);
        if (!top) continue;
        int edition = (int16_t)rd16(g_mem, top + COMP_YEAR), state = entry_state(m, top);
        write_entry(m, state, edition, why);
        if (state != SEASON_MOVE_LONG) continue;
        /* A load in the long season: its notes again (they are not in the save). */
        uint32_t comps[32];
        int n = season_change_entry_comps(m->entry, comps, 32);
        for (int k = 0; k < n; k++) {
            const char *file = season_change_file(comps[k]);
            if (season_move_of(file) == m && (int16_t)rd16(g_mem, comps[k] + COMP_YEAR) == edition)
                note_transition(comps[k], file, edition);
        }
    }
}

void season_move_comps_made(void) { write_all("the competitions made"); }

static uint8_t start_keep[MOVES_MAX][ENTRY_SIZE];
static int start_kept[MOVES_MAX];

void season_move_start_date_before(int start_year)
{
    for (int i = 0; i < season_move_count && i < MOVES_MAX; i++) {
        const SeasonMove *m = &season_moves[i];
        int state = state_at(m, start_year);
        start_kept[i] = state != SEASON_MOVE_BEFORE;
        if (!start_kept[i]) continue;
        memcpy(start_keep[i], g_mem + ENTRIES + (uint32_t)m->entry * ENTRY_SIZE, ENTRY_SIZE);
        write_entry(m, state, start_year, "the start date");
    }
}

void season_move_start_date_after(void)
{
    for (int i = 0; i < season_move_count && i < MOVES_MAX; i++) {
        if (!start_kept[i]) continue;
        memcpy(g_mem + ENTRIES + (uint32_t)season_moves[i].entry * ENTRY_SIZE, start_keep[i], ENTRY_SIZE);
        start_kept[i] = 0;
    }
}

/* The rule kind: after the start_new_season of a move's top league. The original's pass has already stepped the
 * parts; the entry of the new edition's state replaces them. The change that starts the long season gives the news. */
static void move_after(const SeasonChange *c)
{
    if (!c->comp) return;
    const SeasonMove *m = season_move_of(c->file);
    if (!m || c->entry != m->entry || strcmp(c->file, m->files[0])) return;
    /* The end of a new game in the long season (season_change_new_game: the start season's hooks of an entry whose
     * update day is from 1 October, c->started 0): the entry of the game, with no update day in the long season's
     * first year. */
    if (!c->started) {
        if (c->creating && c->start && entry_state(m, c->comp) == SEASON_MOVE_LONG)
            write_entry_as(m, SEASON_MOVE_LONG, (int16_t)rd16(g_mem, c->comp + COMP_YEAR), 0, "the new game made");
        return;
    }
    int edition = (int16_t)rd16(g_mem, c->comp + COMP_YEAR), state = entry_state(m, c->comp);
    write_entry(m, state, edition, "the season change");
    if (state == SEASON_MOVE_LONG && !c->start && m->news) season_change_news(m->news, edition, (edition + 1) % 100);
}

void season_move_daily(void)
{
    for (int i = 0; i < season_move_count; i++) {
        const SeasonMove *m = &season_moves[i];
        uint32_t at = ENTRIES + (uint32_t)m->entry * ENTRY_SIZE;
        if (rd16(g_mem, at + E_UPDATE) != SEASON_MOVE_NO_UPDATE) continue;
        uint32_t top = top_league(m);
        int edition = top ? (int16_t)rd16(g_mem, top + COMP_YEAR) : 0;
        /* The state alone: the entry got no update day in the long state (an edition without the long template,
         * long_made, keeps the original's), and a split that fell back to one table later must still change. */
        int state = top ? state_at(m, edition) : SEASON_MOVE_BEFORE;
        if (state == SEASON_MOVE_BEFORE || (int16_t)rd16(g_mem, GAME_DATE + 2) <= edition) continue;
        write_entry(m, state, edition, "the last year of the edition");
    }
}

const SeasonRuleKind season_kind_calendar_move = {"calendar move", NULL, NULL, NULL, NULL, NULL, move_after};

void season_move_log_entries(const char *when)
{
    if (!logging()) return;
    for (int i = 0; i < season_move_count; i++) {
        const SeasonMove *m = &season_moves[i];
        uint32_t top = top_league(m), at = ENTRIES + (uint32_t)m->entry * ENTRY_SIZE;
        if (!top) continue;
        fprintf(stderr, "recomp: calendar: %s entry at %s on day %d of %d: edition %d, update day %d, start %d/%d, "
                        "end %d/%d, start year %d, end year %d\n", m->nation, when, (int16_t)rd16(g_mem, GAME_DATE),
                (int16_t)rd16(g_mem, GAME_DATE + 2), (int16_t)rd16(g_mem, top + COMP_YEAR),
                (int16_t)rd16(g_mem, at + E_UPDATE), (int16_t)rd16(g_mem, at + E_START),
                (int16_t)rd16(g_mem, at + E_START + 2), (int16_t)rd16(g_mem, at + E_END),
                (int16_t)rd16(g_mem, at + E_END + 2), (int16_t)rd16(g_mem, at + E_START_PARTS + 3),
                (int16_t)rd16(g_mem, at + E_END_PARTS + 3));
    }
}
