/* The Japanese transition season of 2026 (0.7.4 slice 22, item S05; rows aus-jap-kor-214 and -241, season 2025/26).
 *
 * Real life. "J1 100 Year Vision League" (Wikipedia, read 2 December 2026): two regions of ten, East and West, double
 * round robin from 6 February to 23 May 2026; a match level after 90 minutes goes to a shoot-out, 2 points for its winner
 * and 1 for its loser; then the clubs of the same place of both regions play home and away (30 May to 7 June, the East
 * hosts the second leg), extra time and penalties when level on aggregate: the firsts for the title, the seconds for 3rd
 * and 4th, and so on. No relegation. "2026 J2-J3 100 Year Vision League": four groups of ten, the same matches and points,
 * then one match between clubs of the same place with extra time and penalties. The game has no J3 (L5): its J2 plays an
 * East and a West of ten clubs, 18 matches a club as in real life, and one match for each pair of places.
 *
 * How. The edition is the transition season of the calendar move (season_calendar_move.h, state LONG). The size engine
 * gives the template 18 dates (season_sizes_schedule: two zones). The fixtures are a fixed list as a subgroups season's
 * (season_subgroups.c; League::create_fixtures 0x6835c0 reads +0xea). The table keeps the East above the West with the
 * order +0xa3 (as the split engine; not in the save, set again at a load). The match flags +0xab 0x1: a league match level
 * after 90 minutes goes to penalties (0x1 without 0x2: CM3_MATCH_ENGINE::period_completed 0x6bd930, 0x6bdaab and
 * 0x6bdadb). JapJ1 and JapJ2 count such a match by League::apply_result_to_table 0x685f60 (0x6862af..0x6863e9): the
 * shoot-out's winner gets points_for_result (vtable +0x90, 0x66d770: +0xc3, 1 point), the loser none. Here both get one
 * point more after it: 2 and 1. The fixture: +0x43 and +0x44 the goals, +0x49 and +0x4a the penalties. A row: +0x27 and
 * +0x35 the points at home and away, +0x19 their sum (0x6864a9..0x6864b1).
 *
 * The ties are stages of the league: the tie of rank r is stage ties - 1 - r, so the final is the last one, all made on
 * the day the table is complete (season_po_knockout_make). The rule flags +0xd9 lose 0x1, so the table gives no champion
 * (0x684dc0); the final's winner gets the champion status and the record (0x868c50), the loser the finalist's record
 * (0x86c000, as 0x664077..0x66408f). The final places (club +0x5f, 0x68aa30) come from the ties. */
#include "win.h"
#include "season.h"
#include "season_calendar_move.h"
#include "season_change.h"
#include "season_jap_vision.h"
#include "season_jap_vision_plan.h"
#include "season_po_shapes.h"
#include "season_rules.h"
#include "season_shape.h"
#include "season_sizes.h"
#include "season_subgroups.h"

#include <stdio.h>
#include <string.h>

#define F_CHAMPIONS_RECORD 0x00868c50u
#define F_FINALIST_RECORD 0x0086c000u
#define F_NEW 0x00944cf1u
#define STAFF_RECORDS 0x00dd7f00u
#define COMP_RECORD 4u
#define COMP_STAGES 0xcu
#define COMP_STAGE_COUNT 0x2cu
#define COMP_STAGE_LAST 0x30u
#define COMP_CLUBS 0x3eu
#define COMP_YEAR 0x40u
#define COMP_ORDER 0xa3u
#define COMP_DATES 0xa9u
#define COMP_MATCH_FLAGS 0xabu
#define COMP_TABLE 0xb1u
#define COMP_PLACES 0xbeu               /* four bytes: up, up play-off, down play-off, down */
#define RULE_FLAGS 0xd9u
#define FLAG_CHAMPION 0x1u
#define SORTED_LEAGUE 0x00b679fcu
#define ORDER_GLOBAL 0x00b67a00u
#define ROW_SIZE 0x3bu
#define ROW_POINTS 0x19u
#define ROW_HOME_POINTS 0x27u
#define ROW_AWAY_POINTS 0x35u
#define ROW_STATUS 0x37u
#define ST_CHAMPION 5
#define CLUB_NAME 4u
#define CLUB_DIVISION 0x57u
#define CLUB_LAST_PLACE 0x5fu
#define FIXED_SIZE 0x10u
#define LEAST_TIES 4                    /* more than the class's 3 stages of J1 */

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

static uint32_t call_this(uint32_t fn, uint32_t self, int nargs, const uint32_t *args)
{
    Cpu saved = cpu;
    cpu.ecx = self;
    uint32_t r = rt_callback(fn, nargs, args);
    if (!rt_unwinding) cpu = saved;
    return r;
}

static const char *file_of(uint32_t obj)
{
    const char *f = readable(obj) ? season_change_file(obj) : NULL;
    return f && (!strcmp(f, "jap_j1") || !strcmp(f, "jap_j2")) ? f : NULL;
}

static int is_j1(uint32_t obj)
{
    const char *f = file_of(obj);
    return f && f[5] == 'j' && f[6] == '1';
}

static int edition(uint32_t obj) { return (int16_t)rd16(g_mem, obj + COMP_YEAR); }
static const char *club_name(uint32_t c) { return readable(c) ? win_str(c + CLUB_NAME) : "?"; }

/* The edition is the transition season now (its set-up and its fixtures). */
static int now(uint32_t obj)
{
    const char *f = file_of(obj);
    return f && season_sizes_on() && season_move_state_of(obj, f) == SEASON_MOVE_LONG;
}

/* A league made as the transition season: the edition of the move, with the ties' stage count. The date does not count,
 * so a season that runs over its change day keeps its form. */
int season_jap_vision_live(uint32_t obj)
{
    const char *f = file_of(obj);
    const SeasonMove *m = f ? season_move_of(f) : NULL;
    if (!m || !season_sizes_on() || !season_changing_rules() || edition(obj) != season_move_long_edition(m) ||
        season_start_year() >= edition(obj))
        return 0;
    int ties = (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT);
    return ties >= LEAST_TIES && ties <= JAP_VISION_CLUBS / 2;
}

int season_jap_vision_regions(uint32_t obj, int n, int *east, int *west)
{
    if (n < 2 * LEAST_TIES || n > JAP_VISION_CLUBS || n % 2 || !now(obj)) return 0;
    *east = *west = n / 2;
    return 1;
}

/* ---- The regions of a table ---- */

typedef struct {
    uint32_t obj;
    int year, n, region[JAP_VISION_CLUBS];
    uint32_t club[JAP_VISION_CLUBS];
} Regions;

static Regions cache[2];

static uint32_t row_at(uint32_t obj, int i) { return rd32(g_mem, obj + COMP_TABLE) + (uint32_t)i * ROW_SIZE; }

static Regions *regions_of(uint32_t obj, int fresh)
{
    Regions *g = &cache[is_j1(obj) ? 0 : 1];
    if (!fresh && g->obj == obj && g->year == edition(obj)) return g;
    g->obj = 0;
    int n = (int16_t)rd16(g_mem, obj + COMP_CLUBS);
    if (n < 2 || n > JAP_VISION_CLUBS || n % 2 || !readable(rd32(g_mem, obj + COMP_TABLE))) return NULL;
    const char *name[JAP_VISION_CLUBS];
    unsigned id[JAP_VISION_CLUBS];
    for (int i = 0; i < n; i++) {
        uint32_t c = rd32(g_mem, row_at(obj, i));
        if (!readable(c)) return NULL;
        g->club[i] = c;
        name[i] = club_name(c);
        id[i] = rd32(g_mem, c);
    }
    if (!jap_vision_regions(n, name, id, g->region)) return NULL;
    g->obj = obj;
    g->year = edition(obj);
    g->n = n;
    return g;
}

static int region_of(const Regions *g, uint32_t club)
{
    for (int i = 0; i < g->n; i++)
        if (g->club[i] == club) return g->region[i];
    return -1;
}

static void order_body(void)
{
    uint32_t a = rt_arg(0), b = rt_arg(1), obj = rd32(g_mem, SORTED_LEAGUE);
    int r = 0;
    for (int k = 0; k < 2; k++)
        if (obj && cache[k].obj == obj && readable(a) && readable(b)) {
            int x = region_of(&cache[k], rd32(g_mem, a)), y = region_of(&cache[k], rd32(g_mem, b));
            if (x >= 0 && y >= 0) r = x - y;
        }
    rt_ret_cdecl((uint32_t)r);
}

static uint32_t order_addr;

static void set_order(uint32_t obj)
{
    if (!order_addr) order_addr = rt_host_fn("jap_vision_order", order_body);
    if (regions_of(obj, 1)) wr32(g_mem, obj + COMP_ORDER, order_addr);
}

int season_jap_vision_sort_order(uint32_t obj)
{
    if (!order_addr || !readable(obj) || rd32(g_mem, obj + COMP_ORDER) != order_addr) return 0;
    wr32(g_mem, ORDER_GLOBAL, order_addr);
    return 1;
}

void season_jap_vision_loaded(uint32_t obj)
{
    if (season_jap_vision_live(obj)) set_order(obj);
}

/* ---- The rules ---- */

void season_jap_vision_reset(uint32_t obj)
{
    const char *f = file_of(obj);
    if (!f || is_j1(obj) || !season_sizes_on() || now(obj) || (rd16(g_mem, obj + RULE_FLAGS) & FLAG_CHAMPION))
        return;
    wr32(g_mem, obj + COMP_STAGE_COUNT, 0);
    wr32(g_mem, obj + COMP_STAGE_LAST, 0xffffffffu);
    wr32(g_mem, obj + COMP_ORDER, 0);
    wr16(g_mem, obj + RULE_FLAGS, (uint16_t)(rd16(g_mem, obj + RULE_FLAGS) | FLAG_CHAMPION));
    fprintf(stderr, "recomp: jap vision: %s %d: one table again\n", f, edition(obj));
}

int season_jap_vision_rules(uint32_t obj)
{
    const char *f = file_of(obj);
    if (!f) return 0;
    if (order_addr && rd32(g_mem, obj + COMP_ORDER) == order_addr && !season_jap_vision_live(obj))
        wr32(g_mem, obj + COMP_ORDER, 0);
    if (!now(obj)) return 0;
    int n = season_sizes_count(obj), season = season_sizes_row_season(obj, f), ties = n / 2;
    if (n < 2 * LEAST_TIES || n > JAP_VISION_CLUBS || n % 2 || season_sizes_kept(obj)) {
        fprintf(stderr, "recomp: jap vision: %s %d: FAULT: %d clubs, one table\n", f, edition(obj), n);
        return 0;
    }
    uint32_t arr = season_sizes_game_malloc(4u * (uint32_t)ties);
    if (!arr) return 0;
    for (int i = 0; i < ties; i++) wr32(g_mem, arr + 4u * (uint32_t)i, 0);
    uint32_t old = rd32(g_mem, obj + COMP_STAGES);
    wr32(g_mem, obj + COMP_STAGES, arr);
    if (is_j1(obj) && readable(old)) season_sizes_game_free(old);   /* 0x66374c's malloc, as season_jap_title.c */
    wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)ties);
    wr32(g_mem, obj + COMP_STAGE_LAST, 0xffffffffu);
    wr16(g_mem, obj + RULE_FLAGS, (uint16_t)(rd16(g_mem, obj + RULE_FLAGS) & ~(FLAG_CHAMPION | 0x8u)));
    wr16(g_mem, obj + COMP_MATCH_FLAGS, 0x1);
    wr32(g_mem, obj + COMP_PLACES, 0);
    season_shape_structure(obj, season, "zones");
    season_shape_title(obj, season, n);
    fprintf(stderr, "recomp: jap vision: %s %d: row %d, two regions of %d, %d ties of %s\n", f, edition(obj), season, ties,
            ties, is_j1(obj) ? "two legs" : "one match");
    return 1;
}

/* ---- The fixtures ---- */

static int list_on;

int season_jap_vision_drop_fixture(uint32_t fx)
{
    return list_on && readable(fx) && rd32(g_mem, fx + 0xcu) == rd32(g_mem, fx + 0x10u);
}

void season_jap_vision_fixtures_end(void) { list_on = 0; }

uint32_t season_jap_vision_fixtures(uint32_t league)
{
    if (!file_of(league) || !now(league) || !season_jap_vision_live(league)) return 0;
    Regions *g = regions_of(league, 1);
    static SubgroupsPlan p;
    int rounds = g ? season_subgroups_plan1(g->n, g->region, 2, &p) : 0, dates = (int16_t)rd16(g_mem, league + COMP_DATES);
    if (!rounds || rounds != dates) {
        fprintf(stderr, "recomp: jap vision: %s %d: FAULT: %d dates for %d rounds\n", file_of(league), edition(league), dates,
                rounds);
        return 0;
    }
    int per = g->n / 2;
    uint32_t sz[1] = {4u + FIXED_SIZE * (uint32_t)(rounds * per)};
    Cpu saved = cpu;
    uint32_t block = rt_callback(F_NEW, 1, sz);
    if (rt_unwinding) return 0;
    cpu = saved;
    if (!readable(block)) return 0;
    memset(g_mem + block, 0, sz[0]);
    wr32(g_mem, block, (uint32_t)(rounds * per));
    uint32_t list = block + 4, rest = rd32(g_mem, g->club[0]);
    for (int r = 0; r < rounds; r++)
        for (int k = 0; k < per; k++) {
            uint32_t e = list + FIXED_SIZE * (uint32_t)(r * per + k);
            int play = k < p.count[r];
            wr16(g_mem, e + 2, (uint16_t)edition(league));
            wr32(g_mem, e + 8, play ? rd32(g_mem, g->club[p.home[r][k]]) : rest);
            wr32(g_mem, e + 0xc, play ? rd32(g_mem, g->club[p.away[r][k]]) : rest);
        }
    set_order(league);
    list_on = 1;
    fprintf(stderr, "recomp: jap vision: %s %d: %d rounds in two regions of %d\n", file_of(league), edition(league), rounds,
            per);
    for (int i = 0; i < g->n; i++)
        fprintf(stderr, "recomp: jap vision: %s %d: %s %.40s\n", file_of(league), edition(league),
                g->region[i] == JAP_EAST ? "East" : "West", club_name(g->club[i]));
    return list;
}

/* ---- The results ---- */

void season_jap_vision_result(uint32_t league, uint32_t match)
{
    if (!season_jap_vision_live(league) || !readable(match) || g_mem[match + 0x42] != 0xff) return;
    if (g_mem[match + 0x43] != g_mem[match + 0x44] || g_mem[match + 0x49] == g_mem[match + 0x4a]) return;
    for (int side = 0; side < 2; side++) {
        int at = season_po_row_of(league, rd32(g_mem, match + (side ? 0x20u : 0x1cu)));
        if (at < 0) continue;
        uint32_t row = row_at(league, at), pts = row + (side ? ROW_AWAY_POINTS : ROW_HOME_POINTS);
        wr16(g_mem, pts, (uint16_t)(rd16(g_mem, pts) + 1));
        wr16(g_mem, row + ROW_POINTS, (uint16_t)(rd16(g_mem, row + ROW_POINTS) + 1));
    }
}

/* ---- The ties ---- */

int season_jap_vision_advance(uint32_t obj)
{
    if (!season_jap_vision_live(obj)) return 0;
    int ties = (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT), last = (int32_t)rd32(g_mem, obj + COMP_STAGE_LAST);
    if (last >= 0) return 1;
    uint32_t club[JAP_VISION_CLUBS + 1];
    int n = season_po_order(obj, club, JAP_VISION_CLUBS + 1), legs = is_j1(obj) ? 2 : 1;
    if (rt_unwinding) return 1;
    Regions *g = regions_of(obj, 1);
    int ok = g && n == 2 * ties;
    for (int i = 0; ok && i < n; i++) ok = region_of(g, club[i]) == (i < ties ? JAP_EAST : JAP_WEST);
    if (!ok) {
        fprintf(stderr, "recomp: jap vision: %s %d: FAULT: the table does not hold two regions of %d\n", file_of(obj),
                edition(obj), ties);
        wr32(g_mem, obj + COMP_STAGE_COUNT, 0);     /* the season closes on its table, with its champion */
        wr16(g_mem, obj + RULE_FLAGS, (uint16_t)(rd16(g_mem, obj + RULE_FLAGS) | FLAG_CHAMPION));
        return 1;
    }
    for (int s = 0; s < ties; s++) {
        int t[2], rank = jap_vision_rank(ties, s);
        jap_vision_tie(ties, rank, legs, t);
        uint32_t two[2] = {club[t[0]], club[t[1]]};
        if (!season_po_knockout_make(obj, s, two, 2, 1, legs, SEASON_PO_NAME_CHAMPIONSHIP)) {
            if (!rt_unwinding) {
                fprintf(stderr, "recomp: jap vision: %s %d: FAULT: tie %d not made\n", file_of(obj), edition(obj), s);
                wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)((int32_t)rd32(g_mem, obj + COMP_STAGE_LAST) + 1));
                wr16(g_mem, obj + RULE_FLAGS, (uint16_t)(rd16(g_mem, obj + RULE_FLAGS) | FLAG_CHAMPION));
            }
            return 1;
        }
        fprintf(stderr, "recomp: jap vision: %s %d: places %d and %d: %.40s v %.40s, %d leg%s, %d days to the season change\n",
                file_of(obj), edition(obj), 2 * rank + 1, 2 * rank + 2, club_name(two[0]), club_name(two[1]), legs,
                legs == 2 ? "s" : "", season_po_days_to_change(obj));
    }
    return 1;
}

int season_jap_vision_status(uint32_t obj, int stage, int code, uint32_t club)
{
    if (stage < 0 || stage == 0xff || !season_jap_vision_live(obj)) return 0;
    if (stage != (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT) - 1 || !readable(club)) return 1;
    if (code == 1) {
        /* J1 only: league_promote_and_relegate 0x689c80 moves a row of status 5 of a lower division up (0x689d1a..
         * 0x689e2c), and this season has no promotion. */
        int at = is_j1(obj) ? season_po_row_of(obj, club) : -1;
        if (at >= 0) g_mem[row_at(obj, at) + ROW_STATUS] = ST_CHAMPION;
        uint32_t a[2] = {club, rd32(g_mem, obj + COMP_RECORD)};
        call_this(F_CHAMPIONS_RECORD, rd32(g_mem, STAFF_RECORDS), 2, a);
        if (!rt_unwinding)
            fprintf(stderr, "recomp: jap vision: %s %d: %.40s win the final\n", file_of(obj), edition(obj), club_name(club));
    } else if (code == 2) {
        uint32_t a[5] = {club, rd32(g_mem, obj + COMP_RECORD), 0, 0x96, 0x50};
        call_this(F_FINALIST_RECORD, rd32(g_mem, STAFF_RECORDS), 5, a);
    }
    return 1;
}

int season_jap_vision_news(uint32_t obj, int stage)
{
    if (stage < 0 || !season_jap_vision_live(obj)) return -1;
    return stage == (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT) - 1 ? 2 : 3;
}

static uint32_t final_of(uint32_t obj, uint32_t *win, uint32_t *second)
{
    *win = *second = 0;
    if (!season_jap_vision_live(obj)) return 0;
    uint32_t st = season_po_stage_at(obj, (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT) - 1);
    return st && season_po_knockout_winners(st, win, second) ? st : 0;
}

int season_jap_vision_honours(uint32_t obj)
{
    uint32_t w, s, st = final_of(obj, &w, &s);
    if (!st) return 0;
    call_this(rd32(g_mem, rd32(g_mem, st) + 0x30), st, 0, NULL);
    return 1;
}

int season_jap_vision_rows(uint32_t obj, uint32_t *saved, int max)
{
    uint32_t w, s;
    if (is_j1(obj) || !final_of(obj, &w, &s)) return 0;
    return season_po_rows_swap(obj, w, s, saved, max);
}

void season_jap_vision_places(uint32_t obj)
{
    if (!season_jap_vision_live(obj)) return;
    int ties = (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT);
    uint32_t rec = rd32(g_mem, obj + COMP_RECORD);
    for (int r = 0; r < ties; r++) {
        uint32_t two[2];
        if (!season_po_knockout_winners(season_po_stage_at(obj, jap_vision_stage(ties, r)), &two[0], &two[1])) continue;
        for (int k = 0; k < 2; k++)
            if (readable(two[k]) && rd32(g_mem, two[k] + CLUB_DIVISION) == rec)
                g_mem[two[k] + CLUB_LAST_PLACE] = (uint8_t)(2 * r + 1 + k);
    }
}
