/* The K League of two stages and a championship, 2004 to 2006 (0.7.4 slice 4, item S02; rows aus-jap-kor-327 to -329,
 * seasons 2003/04 to 2005/06 of the rules table).
 *
 * Real life (en.wikipedia.org 2004, 2005 and 2006 K League and their Championship pages): 13, 13 and 14 clubs. Each
 * stage is one round robin (12, 12 and 13 rounds). The overall table holds both stages. The championship takes the two
 * stage winners and the best two clubs of the overall table that are not stage winners (2004: Suwon won stage 2 and was
 * top overall, so the 3rd, Jeonnam, played; 2006: the 4th, FC Seoul). Semi-finals of one match at the stage winners'
 * grounds: the stage winner with the better overall place plays the lower of the two others (2004 Pohang v Ulsan, Suwon
 * v Jeonnam; 2005 Busan v Incheon, Seongnam v Ulsan; 2006 Seongnam v FC Seoul, Suwon v Pohang). A final of two legs,
 * the first at the winner of the first stage winner's semi-final (Pohang, Incheon, Seongnam). The final's winner is the
 * champion (Suwon on penalties after 0-0 and 0-0, Ulsan 6-3, Seongnam 3-1).
 *
 * The original. KorLeague (vtable 0x96cdd0) is a plain league: add_result +0x04 League::add_result 0x685d30,
 * advance_stage +0x28 the empty 0x5a8f60, honours +0x30 0x684640, result handler +0x44 0x686940, final places +0xa4
 * 0x68aa30. KorLeague::set_up_rules 0x66bcc0 does not write the rule flags +0xd9, so they keep League::League's 3
 * (0x6822a7). 0.7.2 plays these rows as one table of the same matches (twice the row's meetings, season_sizes_asia.c).
 *
 * How (the model is JapJ1: create_half_season_stage 0x663c20, add_result 0x663940, the result handler 0x663db0):
 * - set_up_rules (season_kor_stages_rules): the stage count +0x2c 3 (two stage tables and the championship), no stage
 *   yet (+0x30 -1), the rule flags +0xd9 with 0x40 and without 0x1. 0x40: league_next_schedule_round 0x68a030 takes the
 *   dates in order (0x68a081..0x68a08f), so fixture round r of League::create_fixtures 0x6835c0 is on date r - 1, and
 *   the first n' - 1 rounds play each pair once (the grid round is r mod (n' - 1), 0x683b14..0x683b26; the home side
 *   turns in the second half, 0x683b56..0x683b71). Without 0x1 update_positions_and_status 0x684cd0 gives the top row no
 *   champion status and code 5 (0x684dc0), as JapJ1's flags 8 (0x6636b2). A season of one table that follows takes
 *   0x1 back and loses 0x40 (a K League object has 0x40 only from here).
 * - Each league result (the wrap of 0x685d30): the stage table of its half takes it too (season_po_table_add), the half
 *   by the match's date index +0x34 below n' - 1 (as JapJ1 0x66395a with its 15). Each stage table is made at the
 *   first result of its half, of the clubs of the table then, each club with n - 1 matches (season_po_table_make).
 * - The day the table and both stage tables are complete, advance_stage makes the championship in stages[2]
 *   (season_po_stage_four, season_po_knockout_make): semi-finals of one match on day 4, the final's legs on days 8
 *   and 12. Its winner (result code 1) gets the champion status 5 in the table and the title record (Staff_Records::
 *   add_league_champions_record 0x868c50, as the base handler's code 5, 0x686948..0x686957); the finalist (code 2) the
 *   record of JapJ1's finalist (0x86c000, as 0x664077..0x66408f). The stage tables' codes move nothing.
 * - The honours (0x684640) and the final places (0x68aa30, the AFC places) take the winner first and the finalist
 *   second.
 * - No time for the championship before the season change (its update day): the overall table's top club is the
 *   champion (status 5 and the record), the nearest form (Q247).
 * Save and load: the stages and +0x2c, +0x30 and +0xd9 are in the League save 0x6891c0 and load 0x687b10. A save of an
 * earlier build in such a season has +0x2c 0 and plays its season as one table.
 *
 * The base game and RECOMP_KOR_STAGES=off (tests): nothing here acts (season_game_changes). */
#include "win.h"
#include "season_change.h"
#include "season_kor_stages.h"
#include "season_names.h"
#include "season_po_plan.h"
#include "season_po_shapes.h"
#include "season_rules.h"
#include "season_shape.h"
#include "season_sizes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VT_KOR_LEAGUE 0x0096cdd0u
#define F_ADD_RESULT 0x00685d30u
#define F_CHAMPIONS_RECORD 0x00868c50u  /* Staff_Records::add_league_champions_record, thiscall (club, record) */
#define F_FINALIST_RECORD 0x0086c000u   /* Staff_Records, thiscall (club, record, 0, 0x96, 0x50): JapJ1's finalist */
#define STAFF_RECORDS 0x00dd7f00u

#define COMP_RECORD 4u
#define COMP_STAGES 0xcu
#define COMP_STAGE_COUNT 0x2cu
#define COMP_STAGE_LAST 0x30u
#define COMP_CLUBS 0x3eu
#define COMP_YEAR 0x40u
#define COMP_TABLE 0xb1u
#define RULE_FLAGS 0xd9u                /* u16: 0x1 a champion row (0x684dc0), 0x40 the dates in order (0x68a081) */
#define FLAG_CHAMPION 0x1u
#define FLAG_IN_ORDER 0x40u
#define MATCH_STAGE 0x42u
#define MATCH_DATE_INDEX 0x34u          /* s16: the template date of the match (League::create_fixtures 0x68372d) */
#define ROW_SIZE 0x3bu
#define ROW_STATUS 0x37u
#define ST_CHAMPION 5

#define KOR_STAGES 3                    /* the two stage tables and the championship */
#define CHAMPIONSHIP 2
#define TABLE_MAX 64

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

static int on(void)
{
    static int off = -1;
    if (off < 0) off = getenv("RECOMP_KOR_STAGES") && !strcmp(getenv("RECOMP_KOR_STAGES"), "off");
    return !off && season_game_changes();
}

static uint32_t call_this(uint32_t fn, uint32_t self, int nargs, const uint32_t *args)
{
    Cpu saved = cpu;
    cpu.ecx = self;
    uint32_t r = rt_callback(fn, nargs, args);
    if (!rt_unwinding) cpu = saved;
    return r;
}

/* A season of two stages and a championship: the rows whose texts say so (aus-jap-kor-327 to -329). */
static int stage_row(int season)
{
    const SeasonRule *r = season_rules_row_of("kor_league", season);
    return r && r->season == season && r->split_text && !strcmp(r->split_text, "two stages") && r->playoffs_text &&
           strstr(r->playoffs_text, "the two stage winners and the top two of the overall table") != NULL;
}

/* The K League of a stage season made here: the cheap tests first (every league result comes through the wrap). */
static int live(uint32_t obj)
{
    return readable(obj) && rd32(g_mem, obj) == VT_KOR_LEAGUE &&
           (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT) == KOR_STAGES && (rd16(g_mem, obj + RULE_FLAGS) & FLAG_IN_ORDER);
}

static const char *club_name(uint32_t club) { return readable(club) ? win_str(club + 4) : "?"; }

void season_kor_stages_rules(uint32_t obj)
{
    if (!readable(obj) || rd32(g_mem, obj) != VT_KOR_LEAGUE) return;
    int season = season_sizes_row_season(obj, "kor_league");
    uint16_t flags = rd16(g_mem, obj + RULE_FLAGS);
    /* Off (a later load with the test switch, or no season game): a league that a stage season left takes its one
     * table back too. */
    if (!on() || !stage_row(season)) {
        if (flags & FLAG_IN_ORDER) {
            /* The season after a stage season: one table again, with its champion row. The stages of last season
             * stay in the heap (as season_playoffs.c drop_stage); the save reads none of them now. */
            wr16(g_mem, obj + RULE_FLAGS, (uint16_t)((flags & ~FLAG_IN_ORDER) | FLAG_CHAMPION));
            wr32(g_mem, obj + COMP_STAGE_COUNT, 0);
            wr32(g_mem, obj + COMP_STAGE_LAST, 0xffffffffu);
            fprintf(stderr, "recomp: kor stages: row %d is one table\n", season);
        }
        return;
    }
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    if (!readable(arr) || (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT) < KOR_STAGES) {
        arr = season_sizes_game_malloc(4u * KOR_STAGES);
        if (!arr) return;
        wr32(g_mem, obj + COMP_STAGES, arr);
    }
    for (int i = 0; i < KOR_STAGES; i++) wr32(g_mem, arr + 4u * (uint32_t)i, 0);
    wr32(g_mem, obj + COMP_STAGE_COUNT, KOR_STAGES);
    wr32(g_mem, obj + COMP_STAGE_LAST, 0xffffffffu);
    wr16(g_mem, obj + RULE_FLAGS, (uint16_t)((flags | FLAG_IN_ORDER) & ~FLAG_CHAMPION));
    season_shape_structure(obj, season, "stages");
    season_shape_title(obj, season, 4);
    fprintf(stderr, "recomp: kor stages: row %d (edition %d): two stages and a championship of 4\n", season,
            (int16_t)rd16(g_mem, obj + COMP_YEAR));
}

/* The rounds of a stage: n' - 1, n' the clubs rounded up to even. */
static int stage_rounds(uint32_t obj)
{
    int n = (int16_t)rd16(g_mem, obj + COMP_CLUBS);
    return n + (n & 1) - 1;
}

void o_00685d30(void);
RT_WRAP(00685d30, league_add_result)
{
    uint32_t self = cpu.ecx, match = rt_arg(0);
    if (!live(self) || !readable(match) || g_mem[match + MATCH_STAGE] != 0xff) {
        o_00685d30();
        return;
    }
    o_00685d30();
    if (rt_unwinding) return;
    Cpu saved = cpu;
    int half = (int16_t)rd16(g_mem, match + MATCH_DATE_INDEX) >= stage_rounds(self) ? 1 : 0;
    int last = (int32_t)rd32(g_mem, self + COMP_STAGE_LAST);
    /* Each stage table at the first result of its half (the first stage's at the latest then too). */
    for (int i = last + 1; i <= half && !rt_unwinding; i++) {
        int n = (int16_t)rd16(g_mem, self + COMP_CLUBS);
        if (!season_po_table_make(self, i, i ? SEASON_PO_NAME_SECOND : SEASON_PO_NAME_FIRST, n - 1)) {
            if (!rt_unwinding)
                fprintf(stderr, "recomp: kor stages: %d: stage table %d not made\n", (int16_t)rd16(g_mem, self + COMP_YEAR),
                        i + 1);
            break;
        }
        fprintf(stderr, "recomp: kor stages: %d: stage %d begins on day %d (%d clubs, %d matches each)\n",
                (int16_t)rd16(g_mem, self + COMP_YEAR), i + 1, (int16_t)rd16(g_mem, 0x00ae2c90u), n, n - 1);
    }
    if (!rt_unwinding) season_po_table_add(self, match, half);
    if (!rt_unwinding) cpu = saved;
}

/* The champion status and the title record of a club (the base handler's code 5). */
static void champion(uint32_t obj, uint32_t club)
{
    int at = season_po_row_of(obj, club);
    if (at >= 0) g_mem[rd32(g_mem, obj + COMP_TABLE) + (uint32_t)at * ROW_SIZE + ROW_STATUS] = ST_CHAMPION;
    uint32_t a[2] = {club, rd32(g_mem, obj + COMP_RECORD)};
    call_this(F_CHAMPIONS_RECORD, rd32(g_mem, STAFF_RECORDS), 2, a);
}

/* No championship: the overall table's top club is the champion, and the season closes. */
static void no_championship(uint32_t obj, const char *why)
{
    uint32_t top[TABLE_MAX];
    /* The format-row check sees the nearest form: no championship of 4. */
    season_shape_title(obj, season_sizes_row_season(obj, "kor_league"), 0);
    int n = season_po_order(obj, top, TABLE_MAX);
    wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)((int32_t)rd32(g_mem, obj + COMP_STAGE_LAST) + 1));
    if (rt_unwinding || !n) return;
    champion(obj, top[0]);
    fprintf(stderr, "recomp: kor stages: %d: no championship (%s); %.40s, top of the table, is the champion\n",
            (int16_t)rd16(g_mem, obj + COMP_YEAR), why, club_name(top[0]));
}

int season_kor_stages_advance(uint32_t obj)
{
    if (!live(obj)) return 0;
    int last = (int32_t)rd32(g_mem, obj + COMP_STAGE_LAST), year = (int16_t)rd16(g_mem, obj + COMP_YEAR);
    if (last >= CHAMPIONSHIP) return 1;
    if (last != 1) {
        no_championship(obj, "a stage table is missing");
        return 1;
    }
    int left = season_po_days_to_change(obj);
    if (left <= SEASON_PO_KNOCKOUT_DAYS) {         /* -1: no entry, no update day (as build_group) */
        no_championship(obj, "no days before the season change");
        return 1;
    }
    uint32_t order[TABLE_MAX], s1[TABLE_MAX], s2[TABLE_MAX];
    int n = season_po_order(obj, order, TABLE_MAX);
    int n1 = season_po_order(season_po_stage_at(obj, 0), s1, TABLE_MAX);
    int n2 = season_po_order(season_po_stage_at(obj, 1), s2, TABLE_MAX);
    if (rt_unwinding) return 1;
    int ids[TABLE_MAX], w1 = -1, w2 = -1, tree[4];
    for (int i = 0; i < n; i++) {
        ids[i] = i;
        if (n1 && order[i] == s1[0]) w1 = i;
        if (n2 && order[i] == s2[0]) w2 = i;
    }
    if (w1 < 0 || w2 < 0 || !season_po_stage_four(ids, n, w1, w2, tree)) {
        no_championship(obj, "no stage winners in the table");
        return 1;
    }
    uint32_t club[4] = {order[tree[0]], order[tree[1]], order[tree[2]], order[tree[3]]};
    if (!season_po_knockout_make(obj, CHAMPIONSHIP, club, 4, 1, 2, SEASON_PO_NAME_CHAMPIONSHIP)) {
        if (!rt_unwinding) no_championship(obj, "the knockout was not made");
        return 1;
    }
    fprintf(stderr, "recomp: kor stages: %d: stage winners %.40s and %.40s; championship drawn on day %d: %.40s v %.40s, "
                    "%.40s v %.40s (%d days to the season change)\n", year, club_name(s1[0]), club_name(s2[0]),
            (int16_t)rd16(g_mem, 0x00ae2c90u), club_name(club[0]), club_name(club[1]), club_name(club[2]),
            club_name(club[3]), left);
    return 1;
}

int season_kor_stages_result(uint32_t obj, int stage, int code, uint32_t club)
{
    if (stage < 0 || stage == 0xff || !live(obj)) return 0;
    if (stage == CHAMPIONSHIP && code == 1 && readable(club)) {
        champion(obj, club);
        if (!rt_unwinding)
            fprintf(stderr, "recomp: kor stages: %d: %.40s win the championship\n", (int16_t)rd16(g_mem, obj + COMP_YEAR),
                    club_name(club));
    } else if (stage == CHAMPIONSHIP && code == 2 && readable(club)) {
        uint32_t a[5] = {club, rd32(g_mem, obj + COMP_RECORD), 0, 0x96, 0x50};
        call_this(F_FINALIST_RECORD, rd32(g_mem, STAFF_RECORDS), 5, a);
    }
    return 1;
}

static int finalists(uint32_t obj, uint32_t *win, uint32_t *second)
{
    *win = *second = 0;
    return live(obj) && season_po_knockout_winners(season_po_stage_at(obj, CHAMPIONSHIP), win, second);
}

int season_kor_stages_honours(uint32_t obj, uint32_t *saved, int max)
{
    uint32_t win, second;
    if (!finalists(obj, &win, &second)) return 0;
    return season_po_rows_swap(obj, win, second, saved, max);
}

void season_kor_stages_final_places(uint32_t obj)
{
    uint32_t win, second;
    if (finalists(obj, &win, &second)) season_po_final_places(obj, win, second);
}
