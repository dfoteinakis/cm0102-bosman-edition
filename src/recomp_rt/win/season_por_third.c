/* Portugal's third tier after its series (0.7.4 slice 12, issue 173; items P22 to P24, S12 and S13 of
 * docs/research/2026-12-01-format-items.tsv; rows of docs/research/rules-0.6.0/por.tsv).
 *
 * Real life (the rows' texts and sources; the season pages of en.wikipedia.org for 2005/06 to 2025/26, read
 * 2 December 2026; docs/research/2026-12-02-portugal-third-tier.md):
 * - 2001/02 to 2003/04: the 16th of each of the three zones in a play-out of three clubs at neutral grounds; in
 *   2001/02 the winner stays and the other two go down (row por-3), in 2002/03 and 2003/04 the last club goes down
 *   (rows por-12, -21).
 * - 2005/06, 2006/07: the four series winners play two-leg semi-finals; the winners go up and meet in a final of one
 *   match at a neutral ground (Marinha Grande 2006, Anadia 2007).
 * - 2007/08, 2008/09: the top 6 of each series play a promotion group; the group winners play two-leg semi-finals, the
 *   winners go up, a final of one match (rows por-57, -66).
 * - 2009/10 to 2011/12: the three zone winners play a group, home and away (four matches each); the first two go up.
 * - 2013/14 to 2016/17: the top 2 of each of 8 series play two promotion groups of 8; the winners go up. The
 *   runners-up play each other over two legs for a third place (2013/14 to 2015/16), or each plays the Segunda Liga's
 *   17th or 18th over two legs (2016/17, item P22). The relegation groups add play-out losers (rows por-111 to -138).
 * - 2017/18 to 2019/20: a knockout of 8 (two-leg quarter-finals and semi-finals); the semi-final winners go up, a
 *   final at the Estádio Nacional. 2019/20 was stopped in April 2020 (the row's notes); the game plays the season to
 *   its end, so it plays the row's format. 2020/21: the 8 series winners in two promotion series of 4, home and away;
 *   the winners go up.
 * - Liga 3, 2021/22 and 2022/23: the top 4 of each of the two series play two promotion series of 4; the winners go
 *   up; the runners-up play each other over two legs, and the winner plays Liga Portugal 2's 16th over two legs. The
 *   rest play relegation series. From 2023/24: the top 4 of each series play one promotion series of 8 (14 matches,
 *   points from 0); the first two go up; the 3rd plays Liga Portugal 2's 16th over two legs, the first leg at the
 *   Liga 3 club (Lusitânia Lourosa v Feirense, 26 May and 2 June 2024). The bottom 6 of each series play relegation
 *   series.
 *
 * The game. PorSecondB (vtable 0x96e858) holds three zones of up to 20 clubs: its own table and League_Stage objects
 * in stage slots 0 and 1 (PorSecondB::PorSecondB 0x7d1920 sets the stage count +0x2c 2 at 0x7d198d and an array of 8
 * bytes at 0x7d1994; create_zone_stage 0x7d2870). From 2021/22, with the Portuguese extra division, season_divisions.c
 * plays Liga 3 as two groups: its own table and slot 0, +0x2c 1. advance_stage +0x28 is the empty function 0x5a8f60
 * and the result handler +0x44 is the base League's 0x686940. The class has no second stage and no play-off: the
 * zone or group places +0xbe and +0xc1 send clubs up and down directly.
 *
 * How. A season whose row holds the form's text (season_por_third_plan.c) gets more stage slots after the base slots
 * (2 for the zones, 1 for the groups): season_por_third_setup sets +0x2c to the last slot + 2 after the last zone or
 * group is built, so League::update_for_date 0x6847c0 calls advance_stage when the base tables are complete, and once
 * after each phase (+0x30 < +0x2c - 1, 0x6849d1..0x6849e3). Each advance builds the next phase of the form with the
 * builders of slice 4 (season_po_shapes.h): play-off groups (two meetings, weekly) and knockouts of two clubs (one
 * match, or two legs). A two-leg semi-final is a knockout of two of its own: the knockout of four has its final on the
 * day of a two-leg semi-final's second leg (season_po_knockout_make: semi-finals on day 4, final on day 8, LEG_GAP 4).
 * The advance after the last phase settles: it writes the statuses of the base tables (0 up, 3 down, 0xfe the rest;
 * League::update_positions_and_status 0x684cd0 wrote them from the places), and the stage count and the last stage go
 * back to the base, so the season closes the next day. The second stage's stages leave the array (as
 * season_playoffs.c drop_stage): the season change and its chains (PorPrm 0x7cfbf0, season_divisions.c) read only
 * the base tables. The promotion chain league_promote_and_relegate 0x689c80 moves the rows of status 0 and 5 up and 3
 * down.
 *
 * The game's three zones hold 60 clubs where the real tier had 4, 5 or 8 series (no new zones: items O15 to O30
 * are out of scope), so each form plays the real kind with the zones' clubs. The decisions, with the days that each
 * form needs and has, are in docs/research/2026-12-02-portugal-third-tier.md: the play-off of four takes the 3 zone
 * winners and the best runner-up, the knockout of 8 and the two promotion groups the top 2 of each zone and the best
 * two 3rds, ranked by points a match (seeds 1 v 4 and 2 v 3, or 1 v 8, 4 v 5, 2 v 7 and 3 v 6, the lower seed at
 * home first; the groups in a snake); a promotion group of 2007/08 and 2008/09 takes 4 clubs of a zone; the play-out
 * group of 2013/14 to 2016/17 takes the place above the direct places of each zone. A final is one match at the
 * better seed's ground, and a play-out group meets home and away (the play-off group of slice 4 has no neutral
 * ground and no single meeting).
 *
 * The tie with the Segunda Liga (P22, P23): the lower club at home first, two legs, extra time and penalties in the
 * second leg. It waits for the Segunda Liga's table. Its loser in the Segunda Liga keeps its place (status 2 never
 * moves); a winner of this tier takes status 0 and the Segunda Liga club status 3. The Segunda Liga's relegation
 * play-off places +0xc0 (1, or 2 in 2016/17) are set at its set_up_rules in a season of the tie, so the format line
 * shows them; a tie that is not played clears them.
 *
 * Time. The zones of 38 rounds end a few days before the update day of Portugal's entry, so the entry waits for the
 * second stage as for a play-off (season_playoffs_hold: while the object is live, at most WAIT_DAYS, 60, after its
 * update day; entry_unfinished leaves the object to that wait). A phase is built only when its last match is at
 * least MARGIN days before the end of that wait, with the later phases that follow it. The relegation stages of the
 * first phase (the play-out group, the relegation series) run beside the promotion stages; when they do not fit, the
 * first phase is built without them (the stage count of the variant without them), and the places of the zones or
 * groups relegate. When nothing fits, the settle plays the nearest form: the places of the class, or the stages played
 * so far.
 *
 * Save and load. The stages, +0x2c and +0x30 are in the League save 0x6891c0 and load 0x687b10. The variant is read
 * from +0x2c and the phase from +0x30. A load of a game of an earlier build in such a season has the class's +0x2c and
 * plays the class's form.
 *
 * The base game, changing rules off and RECOMP_POR_THIRD=off (tests): nothing here acts. */
#include "win.h"
#include "../rt_host.h"
#include "season.h"
#include "season_change.h"
#include "season_divisions.h"
#include "season_names.h"
#include "season_po_plan.h"
#include "season_playoffs.h"
#include "season_po_shapes.h"
#include "season_por_third.h"
#include "season_por_third_plan.h"
#include "season_rules.h"
#include "season_shape.h"
#include "season_sizes.h"
#include "season_template.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VT_POR_SECOND_B 0x0096e858u
#define FILE_B "por_second_b"
#define FILE_UP "por_second"

#define COMP_STAGES 0xcu
#define COMP_ABOVE 0x1cu                /* s32: the competition id of the league above (season_playoffs.c) */
#define COMP_STAGE_COUNT 0x2cu
#define COMP_STAGE_LAST 0x30u
#define COMP_MEETINGS 0x3cu             /* s16 */
#define COMP_CLUBS 0x3eu
#define COMP_YEAR 0x40u
#define COMP_LIVE 0x45u
#define COMP_MATCHES 0xa7u              /* s16: the matches of each club, -1 for (clubs - 1) x meetings */
#define COMP_DATES 0xa9u                /* s16: the records of the date template (season_po_shapes.c) */
#define COMP_TABLE 0xb1u
#define COMP_PAUSED 0xb5u
#define COMP_TEMPLATE 0xbau             /* the date template: records of DATE_SIZE bytes, +0 the day, +2 the year offset */
#define COMP_DONE 0xddu
#define DOWN_PLAYOFF 0xc0u
#define DOWN 0xc1u
#define COMP_SLOTS 0x00adadf8u          /* the competition object table: its size and its address */
#define COMP_OBJECTS 0x00adadfcu
#define GAME_DATE 0x00ae2c90u           /* s16 day of the year (0 = 1 January), +2 s16 year */
#define DATE_SIZE 0x41u

#define ROW_SIZE 0x3bu
#define ROW_PLAYED 0x11u                /* s8: matches played */
#define ROW_POINTS 0x19u                /* s16 */
#define ROW_STATUS 0x37u
#define ST_UP 0
#define ST_CHAMPION 5
#define ST_DOWN 3
#define ST_NONE 0xfe

#define TABLE_MAX 64
#define ENTRY_COMPS 256                 /* season_change_entry_comps: the competitions of an entry */
#define MARGIN 2                        /* the last match at least this many days before the season change */
#define GROUP_FIRST 2                   /* season_po_shapes.c: the first round at least 2 days away */
#define WEEK 7
#define TIE_DAYS 9                      /* a knockout of two over two legs: drawn tomorrow, legs on days 4 and 8 */
#define FINAL_DAYS 5                    /* one match on day 4 */
#define LATE_DAY 273                    /* season_playoffs.c: an update day from 1 October is not held */

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

static int on(void)
{
    static int off = -1;
    if (off < 0) off = getenv("RECOMP_POR_THIRD") && !strcmp(getenv("RECOMP_POR_THIRD"), "off");
    return !off && season_game_changes() && season_changing_rules();
}

static const char *club_name(uint32_t club) { return readable(club) ? win_str(club + 4) : "?"; }

static int is_tier(uint32_t obj) { return readable(obj) && rd32(g_mem, obj) == VT_POR_SECOND_B; }

static int year_of(uint32_t obj) { return (int16_t)rd16(g_mem, obj + COMP_YEAR); }

/* The base slots: 1 for the two groups of the new form (season_divisions.c), 2 for the class's zones. */
static int base_of(uint32_t obj) { return season_divisions_group_form(obj) ? 1 : 2; }

static int season_of(uint32_t obj) { return season_sizes_row_season(obj, FILE_B); }

/* The form of a season's row; liga3_base 1 when the tier plays the two groups of the new form. */
static PorForm row_form(int season, int new_form)
{
    if (!on()) return POR_NONE;
    const SeasonRule *r = season_rules_row_of(FILE_B, season);
    PorForm f = r ? season_por_third_form(season, r->playoffs_text, r->split_text) : POR_NONE;
    int liga3 = f == POR_LIGA3_TWO || f == POR_LIGA3_ONE;
    /* The Liga 3 forms need the two groups of the new form; the forms of the zones need the zones. */
    return f != POR_NONE && liga3 != new_form ? POR_NONE : f;
}

static PorForm form_of(uint32_t obj) { return is_tier(obj) ? row_form(season_of(obj), base_of(obj) == 1) : POR_NONE; }

/* The variant of a season with its second stage: 1 with the relegation stages, 0 without, -1 when the object does not
 * play the form (its stage count is neither). */
static int variant_of(uint32_t obj, PorForm f)
{
    int base = base_of(obj), c = (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT);
    int with = season_por_third_count(f, base, 1), without = season_por_third_count(f, base, 0);
    if (with && c == with) return 1;
    if (without && c == without && season_por_third_has_rel(f)) return 0;
    return -1;
}

int season_por_third_live(uint32_t obj) { return is_tier(obj) && variant_of(obj, form_of(obj)) >= 0; }

int season_por_third_unfinished(int e, int year, const char **file)
{
    uint32_t buf[ENTRY_COMPS];
    int n = season_change_entry_comps(e, buf, ENTRY_COMPS), seen = 0;
    for (int i = 0; i < n && !rt_unwinding; i++) {
        if (!is_tier(buf[i]) || year_of(buf[i]) >= year || form_of(buf[i]) == POR_NONE) continue;
        if (season_por_third_live(buf[i])) {
            *file = FILE_B;
            return 2;
        }
        seen = 1;
    }
    return seen;
}

/* The stage array holds `slots` slots (grown with the slots kept). */
static int ensure_room(uint32_t obj, int slots)
{
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    uint32_t have = readable(arr) && rt_is_block(arr) ? rt_block_size(arr) : (readable(arr) ? 8u : 0u);
    if (have >= 4u * (uint32_t)slots) return 1;
    uint32_t grown = season_sizes_game_malloc(4u * (uint32_t)slots);
    if (!grown) return 0;
    memset(g_mem + grown, 0, 4u * (size_t)slots);
    if (readable(arr) && have) memcpy(g_mem + grown, g_mem + arr, have);
    wr32(g_mem, obj + COMP_STAGES, grown);
    if (readable(arr) && rt_is_block(arr)) season_sizes_game_free(arr);
    return !rt_unwinding;
}

/* ---- The notes of the format-row check (docs/research/2026-12-01-format-shapes.md) ---- */

static void note_form(uint32_t obj, int season, PorForm f)
{
    switch (f) {
    case POR_PLAYOUT3: season_shape_playout(obj, season, 3); break;
    case POR_KO4: season_shape_ladder(obj, season, 4); break;
    case POR_GROUP3: season_shape_group(obj, season, 3); break;
    case POR_GROUPS_KO4:
        season_shape_structure(obj, season, "groups");
        season_shape_ladder(obj, season, 4);
        break;
    case POR_GROUPS_TIE:
    case POR_GROUPS_CROSS:
        season_shape_structure(obj, season, "groups");
        season_shape_ladder(obj, season, 2);
        season_shape_playout(obj, season, 3);
        break;
    case POR_LIGA3_TWO:
    case POR_LIGA3_ONE: season_shape_ladder(obj, season, 1); break;
    case POR_KO8: season_shape_ladder(obj, season, 8); break;
    /* The table gives row por-174 ladder:4: the encoder (tools/seasons/encode_leagues.py) reads the "2 promotion series
     * of 4" as four play-off places. The game plays the two series of 4, so the note keeps the table's piece. */
    case POR_GROUPS2: season_shape_ladder(obj, season, 4); break;
    default: break;
    }
}

/* No second stage played (no time, no clubs): a piece of 0 clubs, so that a row with a count fails the check (as
 * season_playoffs.c build_group). */
static void note_nearest(uint32_t obj, int season, PorForm f)
{
    switch (f) {
    case POR_PLAYOUT3: season_shape_playout(obj, season, 0); break;
    case POR_GROUP3: season_shape_group(obj, season, 0); break;
    case POR_GROUPS_KO4:
    case POR_GROUPS_TIE:
    case POR_GROUPS_CROSS:
        season_shape_structure(obj, season, "table");
        season_shape_ladder(obj, season, 0);
        if (f != POR_GROUPS_KO4) season_shape_playout(obj, season, 0);
        break;
    default: season_shape_ladder(obj, season, 0); break;
    }
}

void season_por_third_setup(uint32_t obj)
{
    if (!is_tier(obj)) return;
    int season = season_of(obj), base = base_of(obj);
    PorForm f = form_of(obj);
    int total = season_por_third_count(f, base, 1);
    if (!total) {
        /* A season after one with a second stage: the class's count again (the zones' 2; the new form's 1 is set by
         * season_divisions.c). */
        if ((int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT) > base) wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)base);
        return;
    }
    if (!ensure_room(obj, total)) return;
    wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)total);
    note_form(obj, season, f);
    fprintf(stderr, "recomp: por third: %d (edition %d): form %d, stage count %d\n", season, year_of(obj), (int)f, total);
}

/* ---- Tables ---- */

static uint32_t stage_slot(uint32_t obj, int i)
{
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    if (!readable(arr) || i < 0 || i > (int32_t)rd32(g_mem, obj + COMP_STAGE_LAST)) return 0;
    uint32_t s = rd32(g_mem, arr + 4u * (uint32_t)i);
    return readable(s) ? s : 0;
}

/* The base tables: the own table and the slots below the base. */
static int base_tables(uint32_t obj, uint32_t *t)
{
    int n = 0, base = base_of(obj);
    t[n++] = obj;
    for (int i = 0; i < base; i++) {
        uint32_t s = stage_slot(obj, i);
        if (s) t[n++] = s;
    }
    return n;
}

static uint32_t row_addr(uint32_t table, int i) { return rd32(g_mem, table + COMP_TABLE) + (uint32_t)i * ROW_SIZE; }

/* The clubs of a table in place order and their points and matches; returns the count. */
static int table_order(uint32_t table, uint32_t *club, int *points, int *played)
{
    int n = season_po_order(table, club, TABLE_MAX);
    for (int i = 0; i < n && !rt_unwinding; i++) {
        int at = season_po_row_of(table, club[i]);
        points[i] = at < 0 ? 0 : (int16_t)rd16(g_mem, row_addr(table, at) + ROW_POINTS);
        played[i] = at < 0 ? 0 : (int8_t)g_mem[row_addr(table, at) + ROW_PLAYED];
    }
    return rt_unwinding ? 0 : n;
}

/* The same order with the clubs that may go up first: a reserve side that may not go up into the division above
 * (season_playoffs_barred, as the play-off kind's playoff_rows) moves behind the others, so the promotion places go to
 * the next clubs. */
static int promotion_order(uint32_t obj, uint32_t table, uint32_t *club, int *points, int *played)
{
    int n = table_order(table, club, points, played), k = 0;
    uint32_t bc[TABLE_MAX];
    int bp[TABLE_MAX], bm[TABLE_MAX], nb = 0;
    for (int i = 0; i < n && !rt_unwinding; i++) {
        if (season_playoffs_barred(obj, club[i])) {
            bc[nb] = club[i], bp[nb] = points[i], bm[nb] = played[i], nb++;
            fprintf(stderr, "recomp: por third: %d: %.40s is a reserve side that may not go up, the next club plays\n",
                    year_of(obj), club_name(club[i]));
            continue;
        }
        club[k] = club[i], points[k] = points[i], played[k] = played[i], k++;
    }
    for (int i = 0; i < nb; i++) club[k] = bc[i], points[k] = bp[i], played[k] = bm[i], k++;
    return rt_unwinding ? 0 : n;
}

/* The league above (por_second), or 0. */
static uint32_t league_above(uint32_t obj)
{
    int32_t id = (int32_t)rd32(g_mem, obj + COMP_ABOVE), slots = (int32_t)rd32(g_mem, COMP_SLOTS);
    uint32_t table = rd32(g_mem, COMP_OBJECTS);
    if (id < 0 || id >= slots || !readable(table)) return 0;
    uint32_t o = rd32(g_mem, table + 4u * (uint32_t)id);
    return readable(o) && !strcmp(season_change_file(o), FILE_UP) ? o : 0;
}

/* 1 when every club of a league's own table has played its matches, as season_playoffs.c table_complete (the rows'
 * +0x11 against +0xa7, or (clubs - 1) x meetings; League::check_complete 0x689ad0). */
static int table_done(uint32_t lg)
{
    if (!readable(lg) || !readable(rd32(g_mem, lg + COMP_TABLE)) || g_mem[lg + COMP_PAUSED] || !rd32(g_mem, lg + COMP_LIVE))
        return 0;
    if (rd32(g_mem, lg + COMP_DONE)) return 1;
    int clubs = (int16_t)rd16(g_mem, lg + COMP_CLUBS), matches = (int16_t)rd16(g_mem, lg + COMP_MATCHES);
    if (matches == -1 && clubs > 0) matches = (clubs - 1) * (int16_t)rd16(g_mem, lg + COMP_MEETINGS);
    for (int i = 0; i < clubs; i++)
        if ((int8_t)g_mem[row_addr(lg, i) + ROW_PLAYED] < matches) return 0;
    return 1;
}

/* The club of the upper league `from_bottom` places above its direct relegation places (1: the place just above). */
static uint32_t upper_club(uint32_t up, int from_bottom)
{
    uint32_t club[TABLE_MAX];
    int n = season_po_order(up, club, TABLE_MAX), at = n - (int8_t)g_mem[up + DOWN] - from_bottom;
    return !rt_unwinding && at >= 0 && at < n ? club[at] : 0;
}

/* ---- Time ---- */

/* The days from today to the last day of the second stage: the entry's update day and the days that the entry waits
 * for an unfinished play-off after it (season_playoffs_hold, which holds the entry while the object is live). An update
 * day from 1 October (a change of a calendar-year league) is not held. -1 when the object is in no entry. */
static int left_days(uint32_t obj)
{
    int upd = season_playoffs_update_day(obj), wait = season_playoffs_wait_days();
    if (upd < 0) return -1;
    int today = (int16_t)rd16(g_mem, GAME_DATE), year = (int16_t)rd16(g_mem, GAME_DATE + 2), left = upd - today;
    if (left < -wait) left += season_template_year_days(year);
    return left + (upd < LATE_DAY ? wait : 0);
}

/* The days from today to the last round of a play-off group of `rounds` rounds, as season_po_shapes.c group_dates
 * draws it: weekly from the first day at least GROUP_FIRST days away that has the weekday of the league's last date.
 * -1 when the league has no date template. */
static int group_days(uint32_t obj, int rounds)
{
    uint32_t tmpl = rd32(g_mem, obj + COMP_TEMPLATE);
    int have = (int16_t)rd16(g_mem, obj + COMP_DATES), base = year_of(obj);
    if (!readable(tmpl) || have < 1 || rounds < 1) return -1;
    uint32_t last = tmpl + (uint32_t)(have - 1) * DATE_SIZE;
    int ly = base + (int16_t)rd16(g_mem, last + 2), ld = (int16_t)rd16(g_mem, last);
    if (ld < 0 || ld >= season_template_year_days(ly)) return -1;
    int want = season_template_weekday(ly, ld);
    int today = (int16_t)rd16(g_mem, GAME_DATE), ty = (int16_t)rd16(g_mem, GAME_DATE + 2);
    int now = season_template_day(base, ty - base, today), first = now + GROUP_FIRST;
    for (int k = 0; k < WEEK; k++, first++) {
        int y, d;
        season_template_split(base, first, &y, &d);
        if (season_template_weekday(base + y, d) == want) break;
    }
    return first + WEEK * (rounds - 1) - now;
}

/* 1 when `days` from today end at least MARGIN days before the season change. */
static int fits(uint32_t obj, int days)
{
    int l = left_days(obj);
    return days >= 0 && l >= 0 && days + MARGIN <= l;
}

/* The days of the phases after phase k (the ties and the final that follow a group or a semi-final). */
static int later_days(PorForm f, int k)
{
    switch (f) {
    case POR_KO4: return k == 0 ? FINAL_DAYS : 0;
    case POR_KO8: return k == 0 ? TIE_DAYS + FINAL_DAYS : k == 1 ? FINAL_DAYS : 0;
    case POR_GROUPS_KO4: return k == 0 ? TIE_DAYS + FINAL_DAYS : k == 1 ? FINAL_DAYS : 0;
    case POR_GROUPS_TIE:
    case POR_GROUPS_CROSS:
    case POR_LIGA3_ONE: return k == 0 ? TIE_DAYS : 0;
    case POR_LIGA3_TWO: return k == 0 ? 2 * TIE_DAYS : k == 1 ? TIE_DAYS : 0;
    default: return 0;
    }
}

/* ---- The builders ---- */

static uint32_t group(uint32_t obj, int index, const uint32_t *club, int n, const char *what)
{
    int days = -1;
    if (!ensure_room(obj, index + 1)) return 0;
    uint32_t s = season_po_group_make(obj, index, club, n, NULL, &days);
    if (s && !rt_unwinding) {
        fprintf(stderr, "recomp: por third: %d: %s of %d drawn in slot %d, %d days (%d to the season change):",
                year_of(obj), what, n, index, days, left_days(obj));
        for (int i = 0; i < n; i++) fprintf(stderr, "%s %.40s", i ? "," : "", club_name(club[i]));
        fprintf(stderr, "\n");
    }
    return s;
}

static uint32_t tie(uint32_t obj, int index, uint32_t home_first, uint32_t other, int legs, const char *what)
{
    if (!readable(home_first) || !readable(other) || !ensure_room(obj, index + 1)) return 0;
    uint32_t club[2] = {home_first, other};
    uint32_t s = season_po_knockout_make(obj, index, club, 2, 1, legs, SEASON_PO_NAME_PLAYOFF);
    if (s && !rt_unwinding)
        fprintf(stderr, "recomp: por third: %d: %s drawn in slot %d: %.40s v %.40s, %d leg%s\n", year_of(obj), what,
                index, club_name(home_first), club_name(other), legs, legs == 2 ? "s" : "");
    return s;
}

/* The winner of a knockout stage at a slot (0 when it is not complete). */
static uint32_t tie_winner(uint32_t obj, int index)
{
    uint32_t win = 0, second = 0;
    season_po_knockout_winners(stage_slot(obj, index), &win, &second);
    return win;
}

/* The clubs of a complete group at a slot in place order, or 0. */
static int ordered(uint32_t obj, int index, uint32_t *club)
{
    uint32_t s = stage_slot(obj, index);
    return s && season_po_stage_done(s) ? season_po_order(s, club, TABLE_MAX) : 0;
}

/* The zones' clubs at a place from the top (0: the winner) with their points and matches; returns the zones found. */
static int zone_places(uint32_t obj, int place, uint32_t *club, int *points, int *played)
{
    uint32_t t[3], c[TABLE_MAX];
    int pts[TABLE_MAX], pl[TABLE_MAX], k = 0, nt = base_tables(obj, t);
    for (int z = 0; z < nt; z++) {
        int n = promotion_order(obj, t[z], c, pts, pl);
        if (place >= n) continue;
        club[k] = c[place], points[k] = pts[place], played[k] = pl[place];
        k++;
    }
    return k;
}

/* The place above the direct relegation places of each zone (the zone's +0xc1). */
static int zone_playout(uint32_t obj, uint32_t *club)
{
    uint32_t t[3], c[TABLE_MAX];
    int pts[TABLE_MAX], pl[TABLE_MAX], k = 0, nt = base_tables(obj, t);
    for (int z = 0; z < nt; z++) {
        int n = table_order(t[z], c, pts, pl), at = n - (int8_t)g_mem[t[z] + DOWN] - 1;
        if (at >= 1 && at < n) club[k++] = c[at];
    }
    return k;
}

/* Four clubs ranked by points a match from candidates. */
static void rank_four(const uint32_t *all, const int *points, const int *played, uint32_t *four)
{
    int rank[4];
    season_por_third_rank(points, played, 4, rank);
    for (int i = 0; i < 4; i++) four[i] = all[rank[i]];
}

/* The four of a play-off: the zone winners and the best runner-up, ranked by points a match. */
static int four_of(uint32_t obj, uint32_t *four)
{
    uint32_t w[3], r[3], all[4];
    int wp[3], wm[3], rp[3], rm[3], ap[4], am[4], rr[3];
    if (zone_places(obj, 0, w, wp, wm) != 3 || zone_places(obj, 1, r, rp, rm) != 3) return 0;
    season_por_third_rank(rp, rm, 3, rr);
    for (int i = 0; i < 3; i++) all[i] = w[i], ap[i] = wp[i], am[i] = wm[i];
    all[3] = r[rr[0]], ap[3] = rp[rr[0]], am[3] = rm[rr[0]];
    rank_four(all, ap, am, four);
    return 4;
}

/* The four of the promotion groups of 2007/08 and 2008/09: the group winners and the best runner-up. */
static int four_of_groups(uint32_t obj, int index, uint32_t *four)
{
    uint32_t c[TABLE_MAX], all[4], r[3];
    int p[TABLE_MAX], m[TABLE_MAX], ap[4], am[4], rp[3], rm[3], rr[3];
    for (int g = 0; g < 3; g++) {
        uint32_t s = stage_slot(obj, index + g);
        if (!s || !season_po_stage_done(s) || table_order(s, c, p, m) < 2) return 0;
        all[g] = c[0], ap[g] = p[0], am[g] = m[0];
        r[g] = c[1], rp[g] = p[1], rm[g] = m[1];
    }
    season_por_third_rank(rp, rm, 3, rr);
    all[3] = r[rr[0]], ap[3] = rp[rr[0]], am[3] = rm[rr[0]];
    rank_four(all, ap, am, four);
    return 4;
}

/* The eight of the zones (the top 2 of each zone and the best two 3rds), ranked by points a match. */
static int eight_ranked(uint32_t obj, uint32_t *eight)
{
    uint32_t w[3], s[3], t3[3], all[8];
    int wp[3], wm[3], sp[3], sm[3], tp[3], tm[3], ap[8], am[8], rank[8], r3[3];
    if (zone_places(obj, 0, w, wp, wm) != 3 || zone_places(obj, 1, s, sp, sm) != 3 || zone_places(obj, 2, t3, tp, tm) != 3)
        return 0;
    int n = 0;
    for (int i = 0; i < 3; i++) all[n] = w[i], ap[n] = wp[i], am[n] = wm[i], n++;
    for (int i = 0; i < 3; i++) all[n] = s[i], ap[n] = sp[i], am[n] = sm[i], n++;
    season_por_third_rank(tp, tm, 3, r3);
    for (int i = 0; i < 2; i++) all[n] = t3[r3[i]], ap[n] = tp[r3[i]], am[n] = tm[r3[i]], n++;
    season_por_third_rank(ap, am, 8, rank);
    for (int i = 0; i < 8; i++) eight[i] = all[rank[i]];
    return 8;
}

/* The two promotion groups of 2013/14 to 2016/17 and 2020/21: the eight in a snake. */
static int eight_of(uint32_t obj, uint32_t *a, uint32_t *b)
{
    uint32_t eight[8];
    int ia[4], ib[4];
    if (eight_ranked(obj, eight) != 8 || season_por_third_snake(8, ia, ib) != 4) return 0;
    for (int i = 0; i < 4; i++) a[i] = eight[ia[i]], b[i] = eight[ib[i]];
    return 4;
}

/* The clubs of a table in place order less the `n` clubs of `taken` (the promotion series): the relegation series. */
static int rest_of(uint32_t table, const uint32_t *taken, int n, uint32_t *out)
{
    uint32_t c[TABLE_MAX];
    int p[TABLE_MAX], m[TABLE_MAX], k = 0, all = table_order(table, c, p, m);
    for (int i = 0; i < all; i++) {
        int in = 0;
        for (int j = 0; j < n; j++) in |= c[i] == taken[j];
        if (!in) out[k++] = c[i];
    }
    return k;
}

/* Two semi-finals of two legs: 4th v 1st and 3rd v 2nd, the lower seed at home first. */
static int semis(uint32_t obj, int index, const uint32_t *four)
{
    return tie(obj, index, four[3], four[0], 2, "semi-final") && tie(obj, index + 1, four[2], four[1], 2, "semi-final");
}

/* The relegated clubs of each relegation series of Liga 3: half the row's down count (2027/28 has none yet: 4, as
 * every row from 2023/24, Q248). */
static int liga3_down(int season)
{
    const SeasonRule *r = season_rules_row_of(FILE_B, season);
    int down = r && r->down >= 0 ? r->down : 4;
    return down / 2;
}

/* The upper league's ties: 1 built, 0 waits for the Segunda Liga's table, -1 not played. */
static int upper_ties(uint32_t obj, int index, const uint32_t *lower, int n)
{
    uint32_t up = league_above(obj);
    for (int i = 0; i < n; i++)
        if (!readable(lower[i])) return -1;
    if (!up) return -1;
    if (!table_done(up)) return fits(obj, TIE_DAYS) ? 0 : -1;
    if (!fits(obj, TIE_DAYS)) return -1;
    uint32_t u[2] = {upper_club(up, n), upper_club(up, 1)};      /* n 2: the 17th and the 18th; n 1: the 16th */
    if (!u[0] || !u[n - 1]) return -1;
    g_mem[up + DOWN_PLAYOFF] = (uint8_t)n;
    season_shape_playout(up, season_sizes_row_season(up, FILE_UP), n);
    const char *what = n == 2 ? "tie with the Segunda Liga" : "tie with Liga Portugal 2's 16th";
    for (int i = 0; i < n; i++)
        if (!tie(obj, index + i, lower[i], u[i], 2, what)) return i ? 1 : -1;
    return 1;
}

/* Builds phase k of the form. 1 built, 0 waits (the next day again), -1 not played (the settle plays the nearest
 * form). rel: the variant with the relegation stages. */
static int build_phase(uint32_t obj, PorForm f, int k, int rel, const int *first)
{
    int i = first[k];
    uint32_t c[TABLE_MAX], a[TABLE_MAX], b[TABLE_MAX], four[4];
    int p[TABLE_MAX], m[TABLE_MAX];
    switch (f) {
    case POR_PLAYOUT3:
        if (zone_playout(obj, c) != 3 || !fits(obj, group_days(obj, season_po_group_rounds(3, 2)))) return -1;
        return group(obj, i, c, 3, "play-out group") ? 1 : -1;
    case POR_GROUP3:
        if (zone_places(obj, 0, c, p, m) != 3 || !fits(obj, group_days(obj, season_po_group_rounds(3, 2)))) return -1;
        return group(obj, i, c, 3, "group of the zone winners") ? 1 : -1;
    case POR_KO4:
        if (k == 0) {
            if (!four_of(obj, four) || !fits(obj, TIE_DAYS + later_days(f, k))) return -1;
            return semis(obj, i, four) ? 1 : -1;
        }
        if (!fits(obj, FINAL_DAYS)) return -1;
        return tie(obj, i, tie_winner(obj, i - 2), tie_winner(obj, i - 1), 1, "final") ? 1 : -1;
    case POR_GROUPS_KO4:
        if (k == 0) {
            uint32_t t[3];
            if (base_tables(obj, t) != 3 || !fits(obj, group_days(obj, season_po_group_rounds(4, 2)) + later_days(f, k)))
                return -1;
            for (int z = 0; z < 3; z++)
                if (promotion_order(obj, t[z], c, p, m) < 4 || !group(obj, i + z, c, 4, "promotion group")) return -1;
            return 1;
        }
        if (k == 1) {
            if (!four_of_groups(obj, first[0], four) || !fits(obj, TIE_DAYS + later_days(f, k))) return -1;
            return semis(obj, i, four) ? 1 : -1;
        }
        if (!fits(obj, FINAL_DAYS)) return -1;
        return tie(obj, i, tie_winner(obj, i - 2), tie_winner(obj, i - 1), 1, "final") ? 1 : -1;
    case POR_GROUPS_TIE:
    case POR_GROUPS_CROSS:
        if (k == 0) {
            if (!eight_of(obj, a, b) || !fits(obj, group_days(obj, season_po_group_rounds(4, 2)) + later_days(f, k)))
                return -1;
            if (!group(obj, i, a, 4, "promotion group A") || !group(obj, i + 1, b, 4, "promotion group B")) return -1;
            if (!rel) return 1;
            return zone_playout(obj, c) == 3 && group(obj, i + 2, c, 3, "play-out group") ? 1 : -1;
        }
        if (ordered(obj, first[0], a) < 2 || ordered(obj, first[0] + 1, b) < 2) return -1;
        if (f == POR_GROUPS_TIE) {
            if (!fits(obj, TIE_DAYS)) return -1;
            return tie(obj, i, a[1], b[1], 2, "runners-up play-off") ? 1 : -1;
        } else {
            uint32_t lower[2] = {a[1], b[1]};
            return upper_ties(obj, i, lower, 2);
        }
    case POR_KO8:
        if (k == 0) {
            uint32_t e[8];
            if (eight_ranked(obj, e) != 8 || !fits(obj, TIE_DAYS + later_days(f, k))) return -1;
            /* Seeds 1 v 8, 4 v 5, 2 v 7, 3 v 6, the lower seed at home first; the semi-finals pair the first two and the
             * last two quarter-finals. */
            static const int pair[4][2] = {{7, 0}, {4, 3}, {6, 1}, {5, 2}};
            for (int q = 0; q < 4; q++)
                if (!tie(obj, i + q, e[pair[q][0]], e[pair[q][1]], 2, "quarter-final")) return -1;
            return 1;
        }
        if (k == 1) {
            if (!fits(obj, TIE_DAYS + later_days(f, k))) return -1;
            return tie(obj, i, tie_winner(obj, i - 3), tie_winner(obj, i - 4), 2, "semi-final") &&
                   tie(obj, i + 1, tie_winner(obj, i - 1), tie_winner(obj, i - 2), 2, "semi-final") ? 1 : -1;
        }
        if (!fits(obj, FINAL_DAYS)) return -1;
        return tie(obj, i, tie_winner(obj, i - 2), tie_winner(obj, i - 1), 1, "final") ? 1 : -1;
    case POR_GROUPS2:
        if (!eight_of(obj, a, b) || !fits(obj, group_days(obj, season_po_group_rounds(4, 2)))) return -1;
        return group(obj, i, a, 4, "promotion group A") && group(obj, i + 1, b, 4, "promotion group B") ? 1 : -1;
    case POR_LIGA3_TWO:
    case POR_LIGA3_ONE: {
        if (k == 0) {
            uint32_t t[2];
            if (base_tables(obj, t) != 2) return -1;
            int n1 = promotion_order(obj, t[0], a, p, m), n2 = promotion_order(obj, t[1], b, p, m);
            int promo = f == POR_LIGA3_ONE ? 8 : 4;
            if (n1 < 6 || n2 < 6) return -1;
            if (!fits(obj, group_days(obj, season_po_group_rounds(promo, 2)) + later_days(f, k))) return -1;
            if (f == POR_LIGA3_ONE) {
                uint32_t eight[8];
                for (int x = 0; x < 4; x++) eight[x] = a[x], eight[4 + x] = b[x];
                if (!group(obj, i, eight, 8, "promotion series")) return -1;
                i++;
            } else {
                if (!group(obj, i, a, 4, "promotion series A") || !group(obj, i + 1, b, 4, "promotion series B")) return -1;
                i += 2;
            }
            if (!rel) return 1;
            uint32_t ra[TABLE_MAX], rb[TABLE_MAX];
            int na = rest_of(t[0], a, 4, ra), nb = rest_of(t[1], b, 4, rb);
            return group(obj, i, ra, na, "relegation series A") && group(obj, i + 1, rb, nb, "relegation series B") ? 1 : -1;
        }
        if (f == POR_LIGA3_TWO && k == 1) {
            if (ordered(obj, first[0], a) < 2 || ordered(obj, first[0] + 1, b) < 2 || !fits(obj, TIE_DAYS + later_days(f, k)))
                return -1;
            return tie(obj, i, a[1], b[1], 2, "runners-up play-off") ? 1 : -1;
        }
        uint32_t lower[1] = {0};
        if (f == POR_LIGA3_ONE) {
            if (ordered(obj, first[0], c) >= 3) lower[0] = c[2];
        } else {
            lower[0] = tie_winner(obj, first[1]);
        }
        return upper_ties(obj, i, lower, 1);
    }
    default: break;
    }
    return -1;
}

/* 1 when the relegation stages of the first phase fit beside the promotion stages: the play-out group, or the
 * relegation series of the groups less the 4 clubs of each promotion series (at most SEASON_PO_GROUP_MAX clubs). */
static int rel_fits(uint32_t obj, PorForm f)
{
    if (f == POR_PLAYOUT3 || f == POR_GROUPS_TIE || f == POR_GROUPS_CROSS)
        return fits(obj, group_days(obj, season_po_group_rounds(3, 2)));
    if (f != POR_LIGA3_TWO && f != POR_LIGA3_ONE) return 0;
    uint32_t t[2];
    if (base_tables(obj, t) != 2) return 0;
    int most = 0;
    for (int g = 0; g < 2; g++) {
        int n = (int16_t)rd16(g_mem, t[g] + COMP_CLUBS) - 4;
        if (n < 2 || n > SEASON_PO_GROUP_MAX) return 0;
        if (n > most) most = n;
    }
    return fits(obj, group_days(obj, season_po_group_rounds(most, 2)));
}

/* ---- The settle ---- */

typedef struct {
    uint32_t up[8], down[16], upper_down[2];
    int nup, ndown, nupper;
    int promotion, relegation;          /* 1: the second stage decided who goes up (down) */
} Settle;

static void add_up(Settle *s, uint32_t c) { if (c && s->nup < 8) s->up[s->nup++] = c; }
static void add_down(Settle *s, uint32_t c) { if (c && s->ndown < 16) s->down[s->ndown++] = c; }

/* A tie between a club of this tier (lower) and the upper league: a lower winner goes up, the upper club down. */
static void cross_outcome(uint32_t obj, int index, uint32_t lower, Settle *s)
{
    uint32_t st = stage_slot(obj, index), win = 0, second = 0;
    if (!st || !lower || !season_po_knockout_winners(st, &win, &second)) return;
    if (win == lower) {
        add_up(s, lower);
        if (s->nupper < 2) s->upper_down[s->nupper++] = second;
    }
    fprintf(stderr, "recomp: por third: %d: %.40s wins the tie with %.40s\n", year_of(obj), club_name(win),
            club_name(second));
}

static void read_outcome(uint32_t obj, PorForm f, int rel, const int *first, const int *last, int phases, Settle *s)
{
    uint32_t c[TABLE_MAX], d[TABLE_MAX];
    int done = (int32_t)rd32(g_mem, obj + COMP_STAGE_LAST), season = season_of(obj);
    switch (f) {
    case POR_PLAYOUT3:
        if (ordered(obj, first[0], c) == 3) {
            const SeasonRule *r = season_rules_row_of(FILE_B, season);
            if (season_por_third_playout_down(r ? r->playoffs_text : NULL) == 2) add_down(s, c[1]);
            add_down(s, c[2]);
            s->relegation = 1;
        }
        break;
    case POR_GROUP3: {
        const SeasonRule *r = season_rules_row_of(FILE_B, season);
        int up = r && r->up > 0 && r->up <= 3 ? r->up : 2;
        if (ordered(obj, first[0], c) == 3) {
            for (int i = 0; i < up; i++) add_up(s, c[i]);
            s->promotion = 1;
        }
        break;
    }
    case POR_KO4:
    case POR_GROUPS_KO4: {
        int k = f == POR_KO4 ? 0 : 1;
        if (phases > k && done >= last[k]) {
            uint32_t w1 = tie_winner(obj, first[k]), w2 = tie_winner(obj, first[k] + 1);
            if (w1 && w2) add_up(s, w1), add_up(s, w2), s->promotion = 1;
        }
        if (phases > k + 1 && done >= last[k + 1] && tie_winner(obj, first[k + 1]))
            fprintf(stderr, "recomp: por third: %d: %.40s win the final\n", year_of(obj),
                    club_name(tie_winner(obj, first[k + 1])));
        break;
    }
    case POR_KO8:
        if (phases > 1 && done >= last[1]) {
            uint32_t w1 = tie_winner(obj, first[1]), w2 = tie_winner(obj, first[1] + 1);
            if (w1 && w2) add_up(s, w1), add_up(s, w2), s->promotion = 1;
        }
        if (phases > 2 && done >= last[2] && tie_winner(obj, first[2]))
            fprintf(stderr, "recomp: por third: %d: %.40s win the final\n", year_of(obj),
                    club_name(tie_winner(obj, first[2])));
        break;
    case POR_GROUPS2:
        if (ordered(obj, first[0], c) >= 1 && ordered(obj, first[0] + 1, d) >= 1)
            add_up(s, c[0]), add_up(s, d[0]), s->promotion = 1;
        break;
    case POR_GROUPS_TIE:
    case POR_GROUPS_CROSS:
        if (ordered(obj, first[0], c) >= 2 && ordered(obj, first[0] + 1, d) >= 2) {
            add_up(s, c[0]), add_up(s, d[0]);
            s->promotion = 1;
            if (phases > 1 && done >= last[1]) {
                if (f == POR_GROUPS_TIE) add_up(s, tie_winner(obj, first[1]));
                else cross_outcome(obj, first[1], c[1], s), cross_outcome(obj, first[1] + 1, d[1], s);
            }
        }
        if (rel && ordered(obj, first[0] + 2, c) == 3) add_down(s, c[1]), add_down(s, c[2]), s->relegation = 1;
        break;
    case POR_LIGA3_TWO:
    case POR_LIGA3_ONE: {
        int promo = f == POR_LIGA3_ONE ? 1 : 2, k = liga3_down(season), series = 0;
        if (f == POR_LIGA3_ONE && ordered(obj, first[0], c) >= 3) add_up(s, c[0]), add_up(s, c[1]), s->promotion = 1;
        if (f == POR_LIGA3_TWO && ordered(obj, first[0], c) >= 2 && ordered(obj, first[0] + 1, d) >= 2)
            add_up(s, c[0]), add_up(s, d[0]), s->promotion = 1;
        for (int g = 0; rel && g < 2; g++) {
            int n = ordered(obj, first[0] + promo + g, c);
            if (n > k) {
                for (int i = n - k; i < n; i++) add_down(s, c[i]);
                series++;
            }
        }
        s->relegation = series == 2;
        int t = phases - 1;
        if (s->promotion && done >= last[t]) {
            uint32_t lower = 0;
            if (f == POR_LIGA3_ONE && ordered(obj, first[0], c) >= 3) lower = c[2];
            if (f == POR_LIGA3_TWO) lower = tie_winner(obj, first[1]);
            cross_outcome(obj, first[t], lower, s);
        }
        break;
    }
    default: break;
    }
}

static int in_list(const uint32_t *l, int n, uint32_t c)
{
    for (int i = 0; i < n; i++)
        if (l[i] == c) return 1;
    return 0;
}

static int tie_form(PorForm f) { return f == POR_GROUPS_CROSS || f == POR_LIGA3_TWO || f == POR_LIGA3_ONE; }

static void settle(uint32_t obj, PorForm f, int rel, const int *first, const int *last, int phases, const char *why)
{
    int base = base_of(obj), season = season_of(obj);
    Settle s;
    memset(&s, 0, sizeof s);
    read_outcome(obj, f, rel, first, last, phases, &s);
    if (rt_unwinding) return;
    /* The base tables: their statuses from the second stage. */
    uint32_t t[3];
    int nt = base_tables(obj, t), liga3 = f == POR_LIGA3_TWO || f == POR_LIGA3_ONE;
    for (int z = 0; z < nt; z++) {
        int n = (int16_t)rd16(g_mem, t[z] + COMP_CLUBS);
        for (int i = 0; i < n && i < TABLE_MAX; i++) {
            uint32_t row = row_addr(t[z], i), club = rd32(g_mem, row);
            int st = g_mem[row + ROW_STATUS];
            if (s.promotion && (st == ST_UP || st == ST_CHAMPION) && !in_list(s.up, s.nup, club)) st = ST_NONE;
            if (s.relegation && liga3 && st == ST_DOWN) st = ST_NONE;
            if (in_list(s.up, s.nup, club)) st = ST_UP;
            if (in_list(s.down, s.ndown, club)) st = ST_DOWN;
            g_mem[row + ROW_STATUS] = (uint8_t)st;
        }
    }
    /* The upper league's clubs that lost a tie go down; with no tie played, it keeps no play-off place. */
    uint32_t up = league_above(obj);
    for (int i = 0; up && i < s.nupper; i++) {
        int at = season_po_row_of(up, s.upper_down[i]);
        if (at >= 0) g_mem[row_addr(up, at) + ROW_STATUS] = ST_DOWN;
    }
    if (tie_form(f) && (int32_t)rd32(g_mem, obj + COMP_STAGE_LAST) < last[phases - 1]) {
        season_shape_ladder(obj, season, 0);
        if (up) {
            g_mem[up + DOWN_PLAYOFF] = 0;
            season_shape_playout(up, season_sizes_row_season(up, FILE_UP), 0);
        }
    }
    if (!s.promotion && !s.relegation) note_nearest(obj, season, f);
    int said = 0;
    fprintf(stderr, "recomp: por third: %d: settled (%s):", year_of(obj), why);
    for (int i = 0; i < s.nup; i++) fprintf(stderr, "%s %.40s up", said++ ? "," : "", club_name(s.up[i]));
    for (int i = 0; i < s.ndown; i++) fprintf(stderr, "%s %.40s down", said++ ? "," : "", club_name(s.down[i]));
    for (int i = 0; i < s.nupper; i++)
        fprintf(stderr, "%s %.40s down from the Segunda Liga", said++ ? "," : "", club_name(s.upper_down[i]));
    fprintf(stderr, "%s\n", said ? "" : " the places of the zones or groups");
    /* The stages of the second stage leave the array (as drop_stage): the season closes the next day with the base. */
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    for (int i = base; readable(arr) && phases && i <= last[phases - 1]; i++) wr32(g_mem, arr + 4u * (uint32_t)i, 0);
    wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)base);
    wr32(g_mem, obj + COMP_STAGE_LAST, (uint32_t)(base - 1));
}

int season_por_third_advance(uint32_t obj)
{
    if (!is_tier(obj)) return 0;
    PorForm f = form_of(obj);
    int rel = variant_of(obj, f);
    if (rel < 0) return 0;
    int base = base_of(obj), first[4], last[4];
    int phases = season_por_third_phases(f, base, rel, first, last);
    int now = (int32_t)rd32(g_mem, obj + COMP_STAGE_LAST), k = -1;
    if (now == base - 1) k = 0;
    for (int j = 0; j < phases; j++)
        if (now == last[j]) k = j + 1;
    if (k < 0) {
        settle(obj, f, rel, first, last, phases, "a phase is not complete");
        return 1;
    }
    if (k >= phases) {
        settle(obj, f, rel, first, last, phases, "the second stage is complete");
        return 1;
    }
    if (k == 0 && rel && season_por_third_has_rel(f) && !rel_fits(obj, f)) {
        /* No time for the relegation stages: the variant without them (the places relegate). */
        int without = season_por_third_count(f, base, 0);
        fprintf(stderr, "recomp: por third: %d: no relegation stages (%d days to the season change)\n", year_of(obj),
                left_days(obj));
        if (!without) {
            settle(obj, f, 1, first, last, phases, "no time for the play-out");
            return 1;
        }
        wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)without);
        rel = 0;
        phases = season_por_third_phases(f, base, rel, first, last);
    }
    int r = build_phase(obj, f, k, rel, first);
    if (rt_unwinding) return 1;
    if (r < 0) {
        /* A phase built in part: its stages stay to +0x30 and the settle reads the complete ones. */
        fprintf(stderr, "recomp: por third: %d: phase %d not played (%d days to the season change)\n", year_of(obj), k + 1,
                left_days(obj));
        settle(obj, f, rel, first, last, phases, "the nearest form");
    }
    return 1;
}

int season_por_third_result(uint32_t obj, int stage)
{
    return stage >= 0 && stage != 0xff && season_por_third_live(obj) && stage >= base_of(obj);
}

/* The Segunda Liga's places of a season with a tie with the tier below (planned from the tier's row and the extra
 * division; the tier's object can be missing at a new game). */
void season_por_third_upper_rules(uint32_t obj)
{
    if (!on() || !readable(obj) || strcmp(season_change_file(obj), FILE_UP)) return;
    int season = season_sizes_row_season(obj, FILE_UP), tier = season_divisions_por_tier(season);
    PorForm f = tier ? row_form(season, tier == 2) : POR_NONE;
    int n = f == POR_GROUPS_CROSS ? 2 : (f == POR_LIGA3_TWO || f == POR_LIGA3_ONE) ? 1 : 0;
    int had = (int8_t)g_mem[obj + DOWN_PLAYOFF];
    g_mem[obj + DOWN_PLAYOFF] = (uint8_t)n;
    /* The direct places are the row's count (the tie's loser goes down beside them). season_sizes.c set_places
     * reads a relegation play-off place as one of the row's places, and the class's set_up_rules does not write
     * +0xc0, so a second set_up_rules of a season of the tie, or the first one after it, read our place and kept one
     * direct place less (2016/17: 3 for the row's 4, 19th to 22nd). */
    const SeasonRule *r = (had || n) ? season_rules_row_of(FILE_UP, season) : NULL;
    if (r && r->down >= 0 && r->down <= 30) g_mem[obj + DOWN] = (uint8_t)r->down;
    if (n) {
        season_shape_playout(obj, season, n);
        fprintf(stderr, "recomp: por third: %s %d: %d place%s above the direct places play%s the tier below\n", FILE_UP,
                season, n, n == 2 ? "s" : "", n == 2 ? "" : "s");
    }
}

/* ---- The class's readers of slot 1 in the new form ----
 *
 * PorSecondB::get_club_array 0x7d2b80 and set_predicted_positions 0x7d2cd0 read the own table and slots 0 and 1 with
 * no test (the loop of 2 at 0x7d2c57..0x7d2cb2). In the new form slot 1 is empty (season_divisions.c group_build), so
 * while a stage of the second stage is there, slot 1 is emptied for the call, as the reader finds it in the rest of
 * the season. */
static void slot1_hidden(void (*original)(void))
{
    uint32_t obj = cpu.ecx, arr = is_tier(obj) ? rd32(g_mem, obj + COMP_STAGES) : 0;
    if (!readable(arr) || base_of(obj) != 1 || (int32_t)rd32(g_mem, obj + COMP_STAGE_LAST) < 1) {
        original();
        return;
    }
    uint32_t saved = rd32(g_mem, arr + 4u);
    wr32(g_mem, arr + 4u, 0);
    original();
    wr32(g_mem, arr + 4u, saved);
}

void o_007d2b80(void);
RT_WRAP(007d2b80, por_third_club_array) { slot1_hidden(o_007d2b80); }
void o_007d2cd0(void);
RT_WRAP(007d2cd0, por_third_positions) { slot1_hidden(o_007d2cd0); }
