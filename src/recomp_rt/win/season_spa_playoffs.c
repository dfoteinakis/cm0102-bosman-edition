/* Spain: the promotion play-offs of the third tier (0.7.4 slice 11, items P19, P20 and P21; season_spa_playoffs.h).
 *
 * Real life. Rows spa-28 to spa-212 of the rules table (docs/research/rules-0.6.0/spa.tsv) and their sources:
 * - P19, 2004/05 to 2007/08: the top 4 of each of the four Segunda B groups make four brackets of four, one club of
 *   each group; 1st v 4th and 2nd v 3rd over two legs, then the two winners over two legs; the four winners go up
 *   (en.wikipedia "2006 Segunda División B play-offs": "the 1st placed team in each group playing the 4th placed team,
 *   and the 2nd placed playing 3rd"; away goals and penalties decide level ties there).
 * - P20, 2008/09 to 2019/20: the four group winners play two ties of two legs; the two winners go up and meet in a
 *   two-legged final for the title. The 2nd to 4th play a route of three rounds of two legs: round 1 the runners-up v
 *   the 4th of another group and the 3rd v the 3rd; round 2 the six winners and the two losers of the group winners'
 *   ties; round 3 the four winners; its two winners go up (en.wikipedia "2015 Segunda División B play-offs": 2nd v 4th
 *   of groups 1-3, 2-4, 3-1 and 4-2, 3rd v 3rd 1-3 and 2-4; away goals and extra time in the results).
 * - P21, 2021/22 on (Primera División RFEF, Primera Federación): two groups of 20; each winner goes up; the 2nd to 5th
 *   of each group play cross-group semi-finals and finals for two more places. 2021/22: one match each at neutral
 *   grounds, and a one-match final of the group winners for the title. 2022/23 to 2024/25: two legs, and a two-legged
 *   title final. From 2025/26: two legs, the first at the lower place, level after extra time to the better league
 *   place, and no title final (RFEF Bases de Primera Federación 2025/26 and 2026/27, the rows' sources).
 * A reserve side whose first team plays the division above takes no part (spa-28: "Reserve teams go up only if their
 * first team is in Primera"; spa-164: "Reserve teams must stay one division below their first team"): the next place
 * plays (season_esp_barred, open items 121 and 122).
 *
 * The original (SpaSecondB, vtable 0x96fc84). advance_stage 0x857150 moves +0x30 on; at 3 it calls
 * create_promotion_playoff_groups 0x857570 (four League_Stage groups of four in slots 3 to 6, six rounds from 21 May,
 * create_schedule 0x856260 at 0x856948..; +0x30 ends at 6 at 0x8577bf) and create_relegation_playoff 0x857860 (the four
 * 16th-placed clubs, a Cup_Stage in slot 7, drawn 15 May, +0x30 7 at 0x8579e8); at 8 create_relegation_playoff_final
 * 0x857a00 (slot 8). update_for_date 0x858160 calls advance_stage when +0x30 is 7 and slot 7 is complete. The result
 * handler +0x44 0x857b70 (club, code, stage, ...) ret 0x18: for stage 3 to 6 and code 0 it finds the club's group by its
 * group key +0x60 (B1 0x9cf62c the object, B2 to B4 0x9cf630..0x9cf638 slots 0 to 2), gives its row status 0 and a
 * promotion record (0x857c53..0x857c73, Staff_Records 0x869480); any other code gives the row 0xfe (0x857dd0). The
 * relegation play-off's stages 7 and 8 are its own (0x857c81, 0x857d3d). The promotion chain SpaFirst 0x850700 moves
 * the rows of status 0 of the object and slots 0 to 2 up.
 *
 * How. A season of a form here (season games, season_playoffs_on):
 * - P19 and P20: the wrap of 0x857570 builds Cup_Stages in slots 3 to 6 in place of the four groups, and sets +0x30 6
 *   as the original; advance_stage then calls 0x857860 as before, so the relegation play-off keeps its slots and
 *   dates. P19: one bracket of four in each slot (a knockout of two rounds, tree mode 1 of Cup_Stage::map_fixture_tree
 *   0x5241e0: entrant 2i at home first to 2i + 1, the winner of tie t to tie t / 2). P20: slot 3 is the first round
 *   (the two ties of the group winners and the six ties of the route, one round); slot 4 the route's second round,
 *   slot 5 the title final, slot 6 the route's third round. Slots 4 to 6 are made with the same day as slot 3 (the
 *   save walks every slot to +0x30, 0x689908..0x6899f1, and the relegation play-off must be built in slot 7 that day:
 *   its dates are fixed), but their first round is not set up (Cup::set_up_round 0x51c800, which draws the round,
 *   0x51c862..0x51c86c): their clubs are those of the first round in the meantime. When slot 3 is complete, the daily
 *   step (the wrap of 0x858160) writes the winners and losers into slots 4 and 5 and sets them up; when slot 4 is
 *   complete, slot 6. A save in between keeps the stages; the step reads the round's built flag (tie +0x34) again.
 * - P21 (the form with two groups of season_divisions.c, +0x2c 1 there): the stage count becomes 1 + the play-off's
 *   stages (season_spa_po_stage_count); when the two group tables are complete League::update_for_date 0x6847c0 calls
 *   advance_stage (0x6849d1..0x6849e0), and its wrap builds the two brackets of four in slots 1 and 2 and the title
 *   final in slot 3. The places: 1 up, 4 play-off places (season_spa_po_group_places).
 * - Results: every result of these stages that reaches 0x857b70 is kept from the original (its codes are those of a
 *   group). The daily step reads the stages instead: a stage's entries +0xa7 hold 6 bytes a club, +5 1 for the winner
 *   of its last round (a single round: each tie's winner, rows 2k and 2k + 1). A club that goes up gets the original's
 *   promotion (0x857b70 with stage 3 and code 0: status 0 and the record), once (its row status is 0 after); a club
 *   that is out gets 0xfe, as the original's groups give.
 * - No time: when the play-off cannot end before the season change (season_po_days_to_change), the original's groups
 *   play (P19, P20), or the two runners-up go up (P21, the nearest form of 0.6.2).
 * The shape notes (season_shape.h): ladder:16 (P19, P20), title:4 (P20), ladder:8 and title:2 (P21).
 *
 * The base game and RECOMP_SPA_PLAYOFFS=off (tests): nothing here acts. */
#include "win.h"
#include "season.h"
#include "season_change.h"
#include "season_esp_second.h"
#include "season_playoffs.h"
#include "season_po_shapes.h"
#include "season_rules.h"
#include "season_shape.h"
#include "season_sizes.h"
#include "season_spa_playoffs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_B "spa_second_b"
#define KEY_THIRD 0x009cf7b8u           /* the third tier's record id (SpaSecondB) */
#define KEY_SECOND 0x009cf628u          /* the Segunda (SpaSecondB::set_up_rules writes it to +0x1c, 0x856f46) */
#define COMPS 0x00ae23d0u               /* the club_comp table, 0x6b bytes a record */
#define COMP_SIZE 0x6bu
#define COMP_OBJECTS 0x00adadfcu
#define COMP_SLOTS 0x00adadf8u

#define F_NEW 0x00944cf1u               /* operator new, cdecl (size) */
#define F_CUP_STAGE 0x00522e00u         /* Cup_Stage::Cup_Stage, thiscall, 15 arguments */
#define F_SET_UP_ROUND 0x0051c800u      /* Cup::set_up_round, thiscall (round) */
#define F_RESULT 0x00857b70u            /* SpaSecondB +0x44 */

#define OBJ_RECORD 4u
#define OBJ_STAGES 0xcu
#define OBJ_STAGE_COUNT 0x2cu
#define OBJ_STAGE_NOW 0x30u
#define OBJ_CLUBS 0x3eu
#define OBJ_YEAR 0x40u
#define OBJ_TABLE 0xb1u
#define STAGE_TYPE 0x43u                /* 1 Cup_Stage, 2 League_Stage (the League save, 0x68992f..0x6899b5) */
#define CUP_ROUND_COUNT 0x3cu
#define CUP_ROUNDS 0xa3u
#define CUP_ENTRIES 0xa7u               /* 6 bytes a club: +0 the club, +4 the seed, +5 the result */
#define CUP_TIES 0xadu                  /* one block of ties a round, 0x35 bytes a tie */
#define CUP_COMPLETE 0xb1u
#define TIE_BUILT 0x34u
#define ROW_SIZE 0x3bu
#define ROW_STATUS 0x37u
#define UP 0xbeu
#define UP_PLAYOFF 0xbfu
#define ROUND_SIZE 0x68u
#define ST_UP 0
#define ST_OUT 0xfe

#define NAME_PLAYOFF 0xa0               /* SEASON_PO_NAME_PLAYOFF */
#define CODE_SF 130
#define CODE_FINAL 150

enum { FORM_NONE = 0, FORM_P19, FORM_P20, FORM_P21 };
enum { LEVEL_AWAY = 0, LEVEL_NO_AWAY = 1 };

typedef struct {
    int form;
    int legs;           /* 1 or 2 (the play-off's ties) */
    int title;          /* 0 none, else the legs of the title final */
    int level;          /* LEVEL_AWAY: away goals, extra time and penalties; LEVEL_NO_AWAY: no away goals */
} Form;

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

static int on(void)
{
    static int off = -1;
    if (off < 0) off = getenv("RECOMP_SPA_PLAYOFFS") && !strcmp(getenv("RECOMP_SPA_PLAYOFFS"), "off");
    return !off && season_playoffs_on();
}

static uint32_t call_this(uint32_t fn, uint32_t self, int nargs, const uint32_t *args)
{
    Cpu saved = cpu;
    cpu.ecx = self;
    uint32_t r = rt_callback(fn, nargs, args);
    if (!rt_unwinding) cpu = saved;
    return r;
}

static uint32_t call_cdecl(uint32_t fn, int nargs, const uint32_t *args)
{
    Cpu saved = cpu;
    uint32_t r = rt_callback(fn, nargs, args);
    if (!rt_unwinding) cpu = saved;
    return r;
}

static uint32_t object_of(uint32_t key)
{
    int32_t id = (int32_t)rd32(g_mem, key), slots = (int32_t)rd32(g_mem, COMP_SLOTS);
    uint32_t table = rd32(g_mem, COMP_OBJECTS);
    if (id < 0 || id >= slots || !readable(table)) return 0;
    uint32_t o = rd32(g_mem, table + 4u * (uint32_t)id);
    return readable(o) ? o : 0;
}

static uint32_t record_of(uint32_t key)
{
    int32_t id = (int32_t)rd32(g_mem, key);
    uint32_t comps = rd32(g_mem, COMPS);
    return id < 0 || !readable(comps) ? 0 : comps + (uint32_t)id * COMP_SIZE;
}

/* 1 when obj is the third tier's object. */
static int third(uint32_t obj)
{
    return readable(obj) && readable(rd32(g_mem, obj + OBJ_RECORD)) &&
           (int32_t)rd32(g_mem, rd32(g_mem, obj + OBJ_RECORD)) == (int32_t)rd32(g_mem, KEY_THIRD);
}

/* The form of a rules row. */
static Form form_of_row(const SeasonRule *r)
{
    Form f = {FORM_NONE, 2, 0, LEVEL_AWAY};
    const char *t = r ? r->playoffs_text : NULL;
    if (!t) return f;
    if (strstr(t, "play two-legged ties for 4 places")) {
        f.form = FORM_P19;
    } else if (strstr(t, "group winners play two-legged ties, the 2 winners go up and play for the title")) {
        f.form = FORM_P20;
        f.title = 2;
    } else if (strstr(t, "2nd to 5th of each group play off for 2 places")) {
        f.form = FORM_P21;
        f.legs = strstr(t, "single-match semi-finals") ? 1 : 2;
        f.title = strstr(t, "single-match final for the title") ? 1 : strstr(t, "two-legged final for the title") ? 2 : 0;
        f.level = LEVEL_NO_AWAY;
    }
    return f;
}

/* The form of the season that the third tier plays now. */
static Form form_now(uint32_t obj)
{
    Form none = {FORM_NONE, 2, 0, LEVEL_AWAY};
    if (!on() || !third(obj)) return none;
    return form_of_row(season_rules_row_of(FILE_B, season_playoffs_season_now(obj, FILE_B)));
}

int season_spa_po_group_places(int season, int *up, int *playoff)
{
    if (!on()) return 0;
    Form f = form_of_row(season_rules_row_of(FILE_B, season));
    if (f.form != FORM_P21) return 0;
    *up = 1;
    *playoff = 4;
    return 1;
}

static int p21_stages(const Form *f) { return 2 + (f->title ? 1 : 0); }

int season_spa_po_stage_count(uint32_t obj, int season)
{
    if (!on() || !third(obj)) return 1;
    Form f = form_of_row(season_rules_row_of(FILE_B, season));
    return f.form == FORM_P21 ? 1 + p21_stages(&f) : 1;
}

void season_spa_po_note(uint32_t obj)
{
    Form f = form_now(obj);
    if (f.form == FORM_NONE) return;
    int season = season_sizes_row_season(obj, FILE_B);
    if (f.form == FORM_P21) {
        season_shape_ladder(obj, season, 8);
        if (f.title) season_shape_title(obj, season, 2);
        return;
    }
    season_shape_ladder(obj, season, 16);
    if (f.form == FORM_P20) season_shape_title(obj, season, 4);
}

/* ---- The stage slots ---- */

static uint32_t slot(uint32_t obj, int i)
{
    uint32_t stages = rd32(g_mem, obj + OBJ_STAGES);
    if (!readable(stages) || i < 0 || i > (int32_t)rd32(g_mem, obj + OBJ_STAGE_NOW)) return 0;
    uint32_t s = rd32(g_mem, stages + 4u * (uint32_t)i);
    return readable(s) ? s : 0;
}

static int is_cup(uint32_t stage) { return readable(stage) && g_mem[stage + STAGE_TYPE] == 1; }

int season_spa_po_is_group(uint32_t stage) { return readable(stage) && g_mem[stage + STAGE_TYPE] == 2; }

void season_spa_po_hide(uint32_t obj, uint32_t saved[2])
{
    saved[0] = saved[1] = 0;
    if (!obj) obj = object_of(KEY_THIRD);
    uint32_t stages = readable(obj) ? rd32(g_mem, obj + OBJ_STAGES) : 0;
    if (!readable(stages) || !third(obj)) return;
    int count = (int32_t)rd32(g_mem, obj + OBJ_STAGE_COUNT);
    for (int i = 1; i <= 2 && i < count; i++) {
        uint32_t s = rd32(g_mem, stages + 4u * (uint32_t)i);
        if (is_cup(s)) {
            saved[i - 1] = s;
            wr32(g_mem, stages + 4u * (uint32_t)i, 0);
        }
    }
}

void season_spa_po_show(uint32_t obj, const uint32_t saved[2])
{
    if (!obj) obj = object_of(KEY_THIRD);
    uint32_t stages = readable(obj) ? rd32(g_mem, obj + OBJ_STAGES) : 0;
    for (int i = 1; i <= 2 && readable(stages); i++)
        if (saved[i - 1]) wr32(g_mem, stages + 4u * (uint32_t)i, saved[i - 1]);
}

/* The group tables of the season: the object, then slots 0 to 2 (the original's form) or slot 0 (two groups). */
static int groups(uint32_t obj, const Form *f, uint32_t *g)
{
    int n = f->form == FORM_P21 ? 2 : 4;
    g[0] = obj;
    uint32_t stages = rd32(g_mem, obj + OBJ_STAGES);
    for (int i = 1; i < n; i++) {
        g[i] = readable(stages) ? rd32(g_mem, stages + 4u * (uint32_t)(i - 1)) : 0;
        if (!season_spa_po_is_group(g[i])) return 0;
    }
    return n;
}

/* The play-off clubs of a group: from place `from` (0 the top) on, the first `want` that no reserve rule bars from the
 * division above, in place order. Returns the count found. */
static int places(uint32_t group, int from, uint32_t *out, int want)
{
    uint32_t club[64];
    int n = season_po_order(group, club, 64), k = 0;
    uint32_t above = record_of(KEY_SECOND);
    for (int i = from; i < n && k < want && !rt_unwinding; i++) {
        if (above && season_esp_barred(club[i], above, NULL)) {
            fprintf(stderr, "recomp: spa playoffs: %.40s (place %d) is a reserve side of a club above, the next place "
                            "plays\n", win_str(club[i] + 4), i + 1);
            continue;
        }
        out[k++] = club[i];
    }
    return k;
}

/* A Cup_Stage of n clubs (tree order) and `rounds` rounds at slot index, its first draw on day `first` after today,
 * each later round drawn the day after the last match before it and played 2 days after its draw; a second leg `gap`
 * days after the first. setup 0: the first round is not set up (a stage whose clubs come later). Returns the stage, or
 * 0; *last gets the day of its last match. */
static uint32_t make_stage(uint32_t obj, int index, const uint32_t *club, int n, int rounds, int legs, int neutral,
                           int level, int first, int gap, int setup, int *last)
{
    uint32_t year = (uint32_t)(int16_t)rd16(g_mem, obj + OBJ_YEAR);
    uint32_t table = season_sizes_game_malloc(ROUND_SIZE * (uint32_t)rounds);
    if (!table) return 0;
    memset(g_mem + table, 0, ROUND_SIZE * (size_t)rounds);
    int draw = first;
    for (int r = 0; r < rounds; r++) {
        uint32_t t = table + ROUND_SIZE * (uint32_t)r;
        int final = r == rounds - 1, teams = n >> r;
        wr16(g_mem, t + 7, (uint16_t)(final ? CODE_FINAL : CODE_SF));
        wr16(g_mem, t + 9, (uint16_t)r);
        wr16(g_mem, t + 0xb, 0);                    /* no home rule: the tree order (0x51e8b2) */
        /* The fixed bracket (0x200). One match: extra time and penalties on the day (3). Two legs: both in the second
         * leg (+0xf, OR'd in after the first leg, 0x51a6b3), with 0x4 no away goals (season_ladder.h). */
        unsigned decide = 3u | (level == LEVEL_NO_AWAY ? 4u : 0u);
        wr16(g_mem, t + 0xd, (uint16_t)(0x200u | (legs == 2 ? 0u : 3u)));
        wr16(g_mem, t + 0xf, (uint16_t)(legs == 2 ? decide : 0u));
        g_mem[t + 0x17] = 6;
        wr16(g_mem, t + 0x18, (uint16_t)teams);
        wr16(g_mem, t + 0x1a, (uint16_t)(teams / 2));
        wr16(g_mem, t + 0x1c, (uint16_t)(r == 0 ? n : 0));
        wr16(g_mem, t + 0x1e, 0);
        g_mem[t + 0x21] = (uint8_t)(legs == 2 ? 2 : 1);
        g_mem[t + 0x22] = (uint8_t)(legs == 2 ? gap : 0);
        int play = draw + 2;
        season_playoffs_round_dates(table, r, draw, play, neutral && legs == 1 ? 2 : 1, neutral && legs == 1 ? 4 : 0,
                                    year);
        if (rt_unwinding) return 0;
        *last = play + (legs == 2 ? gap : 0);
        draw = *last + 1;
    }
    uint32_t list = season_sizes_game_malloc(4u * (uint32_t)n), seeds = season_sizes_game_malloc((uint32_t)n);
    uint32_t sz[1] = {0xb2};
    uint32_t stage = list && seeds ? call_cdecl(F_NEW, 1, sz) : 0;
    if (!rt_unwinding && readable(stage)) {
        for (int i = 0; i < n; i++) {
            wr32(g_mem, list + 4u * (uint32_t)i, club[i]);
            g_mem[seeds + (uint32_t)i] = (uint8_t)(i + 1);
        }
        /* As season_po_shapes.c season_po_knockout_make: tree mode 1, the play-off flags 0x14. */
        uint32_t a[15] = {obj, (uint32_t)n, list, (uint32_t)rounds, rd32(g_mem, obj + OBJ_RECORD), table, year,
                          (uint32_t)index, 1, NAME_PLAYOFF, 0x14, 1, 0, 0, seeds};
        call_this(F_CUP_STAGE, stage, 15, a);
    }
    season_sizes_game_free(list);
    season_sizes_game_free(seeds);
    season_sizes_game_free(table);
    if (rt_unwinding || !readable(stage)) return 0;
    wr32(g_mem, rd32(g_mem, obj + OBJ_STAGES) + 4u * (uint32_t)index, stage);
    if (setup) {
        uint32_t r0[1] = {0};
        call_this(F_SET_UP_ROUND, stage, 1, r0);
        if (rt_unwinding) return 0;
    }
    return stage;
}

/* 1 when round 0 of a Cup_Stage is set up (tie 0 built, 0x51c862). */
static int set_up(uint32_t stage)
{
    uint32_t ties = rd32(g_mem, stage + CUP_TIES), t0 = readable(ties) ? rd32(g_mem, ties) : 0;
    return readable(t0) && g_mem[t0 + TIE_BUILT];
}

static int complete(uint32_t stage) { return is_cup(stage) && g_mem[stage + CUP_COMPLETE]; }

/* The winner and loser of tie k of the last round of a complete stage (entries 2k and 2k + 1 for a stage of one round;
 * for a bracket of two rounds k 0 gives the winner and the finalist). */
static void tie_result(uint32_t stage, int k, int rounds, uint32_t *win, uint32_t *lose)
{
    *win = *lose = 0;
    uint32_t e = rd32(g_mem, stage + CUP_ENTRIES);
    int n = (int16_t)rd16(g_mem, stage + OBJ_CLUBS);
    if (!readable(e)) return;
    if (rounds == 1) {
        for (int i = 2 * k; i < 2 * k + 2 && i < n; i++) {
            uint32_t c = rd32(g_mem, e + 6u * (uint32_t)i);
            if (g_mem[e + 6u * (uint32_t)i + 5] == 1) *win = c;
            else *lose = c;
        }
        return;
    }
    for (int i = 0; i < n && i < 64; i++) {
        uint8_t res = g_mem[e + 6u * (uint32_t)i + 5];
        if (res == 1) *win = rd32(g_mem, e + 6u * (uint32_t)i);
        if (res == 2) *lose = rd32(g_mem, e + 6u * (uint32_t)i);
    }
}

static void set_entry(uint32_t stage, int i, uint32_t club)
{
    uint32_t e = rd32(g_mem, stage + CUP_ENTRIES);
    if (readable(e) && readable(club)) wr32(g_mem, e + 6u * (uint32_t)i, club);
}

/* ---- Statuses ---- */

static uint32_t row_of(uint32_t group, uint32_t club)
{
    uint32_t t = rd32(g_mem, group + OBJ_TABLE);
    int n = (int16_t)rd16(g_mem, group + OBJ_CLUBS);
    for (int i = 0; readable(t) && i < n && i < 64; i++)
        if (rd32(g_mem, t + (uint32_t)i * ROW_SIZE) == club) return t + (uint32_t)i * ROW_SIZE;
    return 0;
}

static int promoting;                   /* promote's own call of 0x857b70 */

static uint32_t club_row(uint32_t obj, const Form *f, uint32_t club)
{
    uint32_t g[4];
    int n = groups(obj, f, g);
    for (int i = 0; i < n; i++) {
        uint32_t r = row_of(g[i], club);
        if (r) return r;
    }
    return 0;
}

/* A club goes up: the original's promotion of a play-off group's winner (0x857b70, stage 3, code 0: status 0 and the
 * record), once. */
static void promote(uint32_t obj, const Form *f, uint32_t club)
{
    uint32_t row = club_row(obj, f, club);
    if (!row || g_mem[row + ROW_STATUS] == ST_UP) return;
    uint32_t a[6] = {club, 0, 3, 0, 0, 0};
    promoting++;
    call_this(F_RESULT, obj, 6, a);
    promoting--;
    if (rt_unwinding) return;
    if (g_mem[row + ROW_STATUS] != ST_UP) g_mem[row + ROW_STATUS] = ST_UP;
    fprintf(stderr, "recomp: spa playoffs: %d: %.40s goes up\n", (int16_t)rd16(g_mem, obj + OBJ_YEAR),
            win_str(club + 4));
}

static void out(uint32_t obj, const Form *f, uint32_t club)
{
    uint32_t row = club_row(obj, f, club);
    if (row && g_mem[row + ROW_STATUS] != ST_UP) g_mem[row + ROW_STATUS] = ST_OUT;
}

/* ---- The days ---- */

/* The leg gap that lets `steps` rounds of two legs end before the season change: 7 days, or 4, or 3; 0 for none. A
 * round takes draw + 2 + gap + 1 days. */
static int fit_gap(uint32_t obj, int steps, int extra)
{
    int left = season_po_days_to_change(obj);
    static const int gaps[3] = {7, 4, 3};
    for (int i = 0; i < 3; i++)
        if (left < 0 || steps * (3 + gaps[i]) + extra <= left) return gaps[i];
    fprintf(stderr, "recomp: spa playoffs: %d: %d days to the season change, too few for the play-off\n",
            (int16_t)rd16(g_mem, obj + OBJ_YEAR), left);
    return 0;
}

/* ---- P19 and P20: the wrap of create_promotion_playoff_groups ---- */

static int build_p19(uint32_t obj, const Form *f)
{
    uint32_t g[4], top[4][4];
    if (groups(obj, f, g) != 4) return 0;
    for (int i = 0; i < 4; i++)
        if (places(g[i], 0, top[i], 4) != 4) return 0;
    int gap = fit_gap(obj, 2, 1), last = 0;
    if (!gap) return 0;
    for (int k = 0; k < 4 && !rt_unwinding; k++) {
        /* Bracket k: the 1st of group k, the 2nd of k + 1, the 3rd of k + 2, the 4th of k + 3 (each bracket one club of
         * each group, as the original's draw 0x857591..0x8576fb); 4th v 1st and 3rd v 2nd, the higher place at home in
         * the second leg; then the two winners. */
        uint32_t c[4] = {top[(k + 3) & 3][3], top[k][0], top[(k + 2) & 3][2], top[(k + 1) & 3][1]};
        if (!make_stage(obj, 3 + k, c, 4, 2, 2, 0, f->level, 1, gap, 1, &last)) return 0;
    }
    if (rt_unwinding) return 0;
    wr32(g_mem, obj + OBJ_STAGE_NOW, 6);
    fprintf(stderr, "recomp: spa playoffs: %d: four brackets of four (P19), legs %d days apart, the last match on day "
                    "%d\n", (int16_t)rd16(g_mem, obj + OBJ_YEAR), gap, last);
    return 1;
}

/* P20, slot 3: tie 0 G4 winner v G1 winner, tie 1 G3 v G2 (the group winners), ties 2 to 5 the 4th of group j + 2 v
 * the 2nd of group j, ties 6 and 7 the 3rd of groups 3 v 1 and 4 v 2 (the lower place at home first). */
static int build_p20(uint32_t obj, const Form *f)
{
    uint32_t g[4], top[4][4];
    if (groups(obj, f, g) != 4) return 0;
    for (int i = 0; i < 4; i++)
        if (places(g[i], 0, top[i], 4) != 4) return 0;
    int gap = fit_gap(obj, 3, 1), last = 0;
    if (!gap) return 0;
    uint32_t r1[16] = {top[3][0], top[0][0], top[2][0], top[1][0]};
    for (int j = 0; j < 4; j++) {
        r1[4 + 2 * j] = top[(j + 2) & 3][3];
        r1[5 + 2 * j] = top[j][1];
    }
    r1[12] = top[2][2], r1[13] = top[0][2], r1[14] = top[3][2], r1[15] = top[1][2];
    if (!make_stage(obj, 3, r1, 16, 1, 2, 0, f->level, 1, gap, 1, &last)) return 0;
    int second = last + 1;
    /* Slots 4 to 6 until their clubs are known: the clubs of slot 3's first ties, not set up. */
    if (!make_stage(obj, 4, r1 + 4, 8, 1, 2, 0, f->level, second, gap, 0, &last)) return 0;
    int third_round = last + 1;
    if (!make_stage(obj, 5, r1, 2, 1, f->title, 0, f->level, second, gap, 0, &last)) return 0;
    if (!make_stage(obj, 6, r1 + 4, 4, 1, 2, 0, f->level, third_round, gap, 0, &last)) return 0;
    wr32(g_mem, obj + OBJ_STAGE_NOW, 6);
    fprintf(stderr, "recomp: spa playoffs: %d: group winners' ties and the route (P20), legs %d days apart, the last "
                    "match on day %d\n", (int16_t)rd16(g_mem, obj + OBJ_YEAR), gap, last);
    return 1;
}

void o_00857570(void);
RT_WRAP(00857570, spa_po_groups)
{
    uint32_t obj = cpu.ecx;
    Form f = form_now(obj);
    int done = 0;
    if (f.form == FORM_P19) done = build_p19(obj, &f);
    else if (f.form == FORM_P20) done = build_p20(obj, &f);
    if (rt_unwinding) return;
    if (done) {
        rt_ret_stdcall(0, 0);
        return;
    }
    if (f.form == FORM_P19 || f.form == FORM_P20) {
        /* A stage made before the stop stays in its slot; the original writes slots 3 to 6 again. */
        fprintf(stderr, "recomp: spa playoffs: %d: the original's play-off groups\n",
                (int16_t)rd16(g_mem, obj + OBJ_YEAR));
    }
    o_00857570();
}

/* ---- P21: the wrap of advance_stage ---- */

static void p21_nearest(uint32_t obj, const Form *f)
{
    uint32_t g[2];
    if (groups(obj, f, g) != 2) return;
    for (int i = 0; i < 2; i++) {
        uint32_t c[1];
        if (places(g[i], 1, c, 1) == 1) promote(obj, f, c[0]);
    }
    wr32(g_mem, obj + OBJ_STAGE_COUNT, 1);      /* the season closes as with no play-off (0x6849d1) */
}

static int build_p21(uint32_t obj, const Form *f)
{
    uint32_t g[2], a[4], b[4], w[2][1];
    if (groups(obj, f, g) != 2 || places(g[0], 1, a, 4) != 4 || places(g[1], 1, b, 4) != 4) return 0;
    if (places(g[0], 0, w[0], 1) != 1 || places(g[1], 0, w[1], 1) != 1) w[0][0] = w[1][0] = 0;
    int gap = f->legs == 2 ? fit_gap(obj, 2, 1) : 4, last = 0;
    if (!gap || (f->legs == 1 && season_po_days_to_change(obj) >= 0 && season_po_days_to_change(obj) < 8)) return 0;
    /* Bracket 1: the 5th of group 2 v the 2nd of group 1, the 4th of group 1 v the 3rd of group 2; bracket 2 the other
     * way (cross-group, the lower place at home first). */
    uint32_t x[4] = {b[3], a[0], a[2], b[1]}, y[4] = {a[3], b[0], b[2], a[1]};
    int neutral = f->legs == 1;
    if (!make_stage(obj, 1, x, 4, 2, f->legs, neutral, f->level, 1, gap, 1, &last)) return 0;
    if (!make_stage(obj, 2, y, 4, 2, f->legs, neutral, f->level, 1, gap, 1, &last)) return 0;
    int n = 2;
    if (f->title && w[0][0] && w[1][0]) {
        uint32_t t[2] = {w[1][0], w[0][0]};
        if (!make_stage(obj, 3, t, 2, 1, f->title, f->title == 1, f->level, f->title == 1 ? last + 1 : 1, gap, 1,
                        &last))
            return 0;
        n = 3;
    }
    wr32(g_mem, obj + OBJ_STAGE_NOW, (uint32_t)n);
    wr32(g_mem, obj + OBJ_STAGE_COUNT, (uint32_t)n + 1u);
    fprintf(stderr, "recomp: spa playoffs: %d: cross-group play-off of the 2nd to 5th (P21)%s, legs %d, the last match "
                    "on day %d\n", (int16_t)rd16(g_mem, obj + OBJ_YEAR), n == 3 ? " and the title final" : "", f->legs,
            last);
    return 1;
}

void o_00857150(void);
RT_WRAP(00857150, spa_po_advance)
{
    uint32_t obj = cpu.ecx;
    Form f = form_now(obj);
    if (f.form != FORM_P21 || (int32_t)rd32(g_mem, obj + OBJ_STAGE_NOW) != 0 ||
        (int32_t)rd32(g_mem, obj + OBJ_STAGE_COUNT) < 2) {
        o_00857150();
        return;
    }
    if (!build_p21(obj, &f) && !rt_unwinding) {
        fprintf(stderr, "recomp: spa playoffs: %d: no play-off, the runners-up go up\n",
                (int16_t)rd16(g_mem, obj + OBJ_YEAR));
        p21_nearest(obj, &f);
    }
    if (rt_unwinding) return;
    rt_ret_stdcall(0, 0);
}

/* ---- The daily step ---- */

/* The play-off's Cup_Stages of the season: P19 and P20 slots 3 to 6, P21 slots 1 to 3. 0 when the slots hold none of
 * them (a season of the original's groups, or a save of an earlier build). */
static int ours(uint32_t obj, const Form *f, int *first, int *count)
{
    *first = f->form == FORM_P21 ? 1 : 3;
    *count = f->form == FORM_P21 ? p21_stages(f) : 4;
    for (int i = *first; i < *first + *count; i++)
        if (!is_cup(slot(obj, i))) return 0;
    return 1;
}

static void step(uint32_t obj)
{
    Form f = form_now(obj);
    int first, count;
    if (f.form == FORM_NONE || !ours(obj, &f, &first, &count)) return;
    uint32_t s[4];
    for (int i = 0; i < count; i++) s[i] = slot(obj, first + i);
    if (f.form == FORM_P19 || f.form == FORM_P21) {
        int brackets = f.form == FORM_P19 ? 4 : 2;
        for (int k = 0; k < brackets && !rt_unwinding; k++) {
            if (!complete(s[k])) continue;
            uint32_t win, lose;
            tie_result(s[k], 0, 2, &win, &lose);
            if (win) promote(obj, &f, win);
            uint32_t e = rd32(g_mem, s[k] + CUP_ENTRIES);
            for (int i = 0; i < 4 && readable(e); i++)
                if (rd32(g_mem, e + 6u * (uint32_t)i) != win) out(obj, &f, rd32(g_mem, e + 6u * (uint32_t)i));
        }
        return;
    }
    /* P20. */
    uint32_t w[8], l[8];
    if (complete(s[0])) {
        for (int k = 0; k < 8; k++) tie_result(s[0], k, 1, &w[k], &l[k]);
        for (int k = 0; k < 2 && !rt_unwinding; k++)
            if (w[k]) promote(obj, &f, w[k]);
        for (int k = 2; k < 8; k++)
            if (l[k]) out(obj, &f, l[k]);
        if (!set_up(s[1]) && !set_up(s[2]) && !rt_unwinding) {
            /* Round 2: each loser of the group winners' ties v a winner of round 1, the other four winners in pairs;
             * the title final of the two winners. */
            uint32_t r2[8] = {w[2], l[0], w[3], l[1], w[5], w[4], w[7], w[6]}, t[2] = {w[1], w[0]};
            int full = 1;
            for (int i = 0; i < 8; i++) full &= readable(r2[i]);
            if (full && readable(t[0]) && readable(t[1])) {
                for (int i = 0; i < 8; i++) set_entry(s[1], i, r2[i]);
                set_entry(s[2], 0, t[0]);
                set_entry(s[2], 1, t[1]);
                uint32_t r0[1] = {0};
                call_this(F_SET_UP_ROUND, s[1], 1, r0);
                if (!rt_unwinding) call_this(F_SET_UP_ROUND, s[2], 1, r0);
                if (rt_unwinding) return;
                fprintf(stderr, "recomp: spa playoffs: %d: round 2 and the title final drawn\n",
                        (int16_t)rd16(g_mem, obj + OBJ_YEAR));
            }
        }
    }
    if (complete(s[1])) {
        for (int k = 0; k < 4; k++) tie_result(s[1], k, 1, &w[k], &l[k]);
        for (int k = 0; k < 4; k++)
            if (l[k]) out(obj, &f, l[k]);
        if (!set_up(s[3]) && !rt_unwinding) {
            uint32_t r3[4] = {w[1], w[0], w[3], w[2]};
            int full = 1;
            for (int i = 0; i < 4; i++) full &= readable(r3[i]);
            if (full) {
                for (int i = 0; i < 4; i++) set_entry(s[3], i, r3[i]);
                uint32_t r0[1] = {0};
                call_this(F_SET_UP_ROUND, s[3], 1, r0);
                if (rt_unwinding) return;
                fprintf(stderr, "recomp: spa playoffs: %d: round 3 drawn\n", (int16_t)rd16(g_mem, obj + OBJ_YEAR));
            }
        }
    }
    if (complete(s[3])) {
        for (int k = 0; k < 2 && !rt_unwinding; k++) {
            tie_result(s[3], k, 1, &w[k], &l[k]);
            if (w[k]) promote(obj, &f, w[k]);
            if (l[k]) out(obj, &f, l[k]);
        }
    }
}

/* SpaSecondB::update_for_date 0x858160, thiscall (today, full) ret 8. */
void o_00858160(void);
RT_WRAP(00858160, spa_po_day)
{
    uint32_t obj = cpu.ecx;
    step(obj);
    if (rt_unwinding) return;
    cpu.ecx = obj;
    o_00858160();
}

/* SpaSecondB +0x44 0x857b70 (club, code, stage, &status, fixture, arg) ret 0x18: a result of a stage of this file goes
 * nowhere (the daily step reads the stages). */
void o_00857b70(void);
RT_WRAP(00857b70, spa_po_result)
{
    uint32_t obj = cpu.ecx;
    int stage = (int8_t)(rt_arg(2) & 0xff);
    Form f = form_now(obj);
    int first, count;
    if (f.form != FORM_NONE && ours(obj, &f, &first, &count) && stage >= first && stage < first + count &&
        !promoting) {
        rt_ret_stdcall(0, 6);
        return;
    }
    o_00857b70();
}

/* SpaSecondB::get_club_array 0x8581a0, thiscall (&clubs, &count) ret 8: it reads slots 1 and 2 as group tables
 * (0x8581a0..), so this file's stages there are hidden from it. */
void o_008581a0(void);
RT_WRAP(008581a0, spa_po_club_array)
{
    uint32_t obj = cpu.ecx, saved[2];
    season_spa_po_hide(obj, saved);
    o_008581a0();
    if (!rt_unwinding) season_spa_po_show(obj, saved);
}
