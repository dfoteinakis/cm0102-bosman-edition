/* The European play-off shape in the game (0.7.4 slice 3; season_europe_po.h, plan season_europe_po_plan.c).
 *
 * The original. A plain league (HolPrm, vtable 0x96b920: advance_stage +0x28 the empty 0x5a8f60, result handler +0x44
 * the base 0x686940, record_final_positions +0xa4 0x68aa30) has no stages. League::update_for_date 0x6847c0 closes its
 * season once the table and the stages 0..+0x30 are complete; while +0x30 < +0x2c - 1 it calls advance_stage each day
 * after the table is complete (0x6849aa..0x6849e3). check_complete 0x689ad0 with a first argument of 1 also asks the
 * stages 0..+0x30 and needs +0x30 >= +0x2c - 1 (0x689bb6..0x689be8); with 0 it asks only the table, as HolFirst does for
 * the Eredivisie before its nacompetitie (0x5f66da..0x5f66e3), so that play-off does not wait for this one.
 *
 * Here, in a season game (season_sizes_on), for a league file with a form (SEASON_EUROPE_PO):
 * - season_europe_po_rules, after the other rule steps of set_up_rules (season_sizes_rules): one empty stage slot per
 *   bracket, +0x2c the bracket count, +0x30 -1, and the shape note europe:N. A season with no form clears them.
 * - advance_stage (the wrap of 0x5a8f60, season_uefa_cup.c): once this season's domestic cup final is played (at most
 *   CUP_WAIT days), the entrants (season_europe_po_pick) and one Cup_Stage per bracket, as the English play-off stage
 *   of season_playoffs.c build_stage: the round table of EngFirst +0x3c 0x571980 (stage 0: a two-leg semi-final, id
 *   0x82, fixed pairs +0x0d 0x200, and a one-match final, id 0x96), Cup_Stage::Cup_Stage 0x522e00 with the bracket's
 *   stage number, and Cup::set_up_round 0x51c800. +0x30 is set only once the stages exist (the save reads stages
 *   0..+0x30, League::save 0x6891c0).
 * - A result of a bracket reaches +0x44 with its stage number (the wrap of 0x686940, season_playoffs.c): no news of
 *   promotion or relegation, as the Belgian stages.
 * - record_final_positions 0x68aa30 stores each club's place in club +0x5f (0x68aa6d), which collect_european_clubs
 *   0x904040 sorts by (0x905ce0). After it (the wrap in season_bel_playoffs.c), the winner of each complete bracket (fate
 *   1 at +5 of its entry in the stage's list +0xa7) takes the +0x5f of the bracket's best placed entrant, and that club
 *   the winner's. The seeding then gives the winner that place: the nation's last league place when the form's first is
 *   0 (season_uefa_league_places), else the place of the form's first entrant.
 * - The season change of the league's entry waits for the brackets (season_playoffs_hold calls season_europe_po_unfinished).
 * - After Uefa_Seeding::update_season 0x9035a0 a line gives each winner's European competition and entry code.
 *
 * The base game, RECOMP_LEAGUE_SIZES=off and RECOMP_EUROPE_PO=off (tests): no form, no stage, and the wraps pass on. */
#include "win.h"
#include "season.h"
#include "season_change.h"
#include "season_europe_po.h"
#include "season_names.h"
#include "season_playoffs.h"
#include "season_shape.h"
#include "season_sizes.h"
#include "season_uefa.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define F_EMPTY 0x005a8f60u             /* advance_stage of a class with no stages */
#define F_BASE_RESULT 0x00686940u       /* League +0x44, base */
#define F_ENG_ROUNDS 0x00571980u        /* EngFirst +0x3c (stage, &rounds, &name, flag), thiscall: reads only the year */
#define F_CUP_STAGE 0x00522e00u         /* Cup_Stage::Cup_Stage, thiscall, 15 arguments */
#define F_SET_UP_ROUND 0x0051c800u      /* Cup::set_up_round, thiscall (round) */
#define F_NEW 0x00944cf1u               /* operator new, cdecl (size) */
#define CUP_STAGE_VTABLE 0x00969468u    /* Cup_Stage (0x522e80) */
#define COMP_RECORDS 0x00ae23d0u        /* the competition records, 0x6b bytes each, the name at +4 */
#define GAME_DATE 0x00ae2c90u           /* s16 day of the year, +2 s16 year */
#define ENTRIES 0x00b63d60u             /* the league table entries */
#define ENTRY_COUNT 35

#define COMP_RECORD 4u
#define COMP_STAGES 0x0cu
#define COMP_STAGE_COUNT 0x2cu          /* s32 */
#define COMP_STAGE_NOW 0x30u            /* s32, -1 before the first stage */
#define COMP_CLUBS 0x3eu
#define COMP_YEAR 0x40u
#define COMP_TABLE 0xb1u
#define CUP_ROUNDS 0x3cu                /* s16: the rounds of a stage */
#define CUP_LIST 0xa7u                  /* 6 bytes an entry: +0 the club, +5 its fate (1 the winner) */
#define CUP_COMPLETE 0xb1u              /* Cup::check_complete 0x521e00 */
#define ROW_SIZE 0x3bu
#define ROUND_SIZE 0x68u
#define CLUB_NAME 4u
#define CLUB_NATION 0x53u
#define CLUB_LAST_PLACE 0x5fu           /* s8, stored by 0x68aa30 at 0x68aa6d */
#define CLUB_UEFA_COMP 0x1dbu           /* the record id of the club's UEFA competition, -1 for none (Uefa_Seeding) */
#define CLUB_UEFA_CODE 0x1dfu           /* its entry code */

#define ID_SEMI 0x82                    /* EngFirst's semi-final (0x572af3) */
#define ID_FINAL 0x96                   /* EngFirst's final (0x572b6e) */
#define LEG_GAP 3                       /* days between two legs: a free day before the next draw (season_ned_playoff.c) */
#define CUP_WAIT 21                     /* the days the draw waits for this season's cup final */
#define MAX_FORMS 16
#define MAX_WINNERS 16

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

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

static const char *club_name(uint32_t club) { return readable(club) ? win_str(club + CLUB_NAME) : "?"; }

/* ---- The forms ---- */

static struct { const char *file; SeasonEuropeFormFn fn; } forms[MAX_FORMS];
static int form_count;

void season_europe_po_register(const char *file, SeasonEuropeFormFn fn)
{
    if (form_count < MAX_FORMS && file && fn) forms[form_count].file = file, forms[form_count++].fn = fn;
}

static int on(void)
{
    static int off = -1;
    if (off < 0) off = getenv("RECOMP_EUROPE_PO") && !strcmp(getenv("RECOMP_EUROPE_PO"), "off");
    return !off && season_sizes_on() && season_game_changes();
}

static int plain(uint32_t obj)
{
    uint32_t vt = readable(obj) ? rd32(g_mem, obj) : 0;
    return readable(vt) && rd32(g_mem, vt + 0x28) == F_EMPTY && rd32(g_mem, vt + 0x44) == F_BASE_RESULT;
}

static SeasonEuropeFormFn form_fn(uint32_t obj, const char **file)
{
    const char *f = season_change_file(obj);
    for (int i = 0; f && i < form_count; i++)
        if (!strcmp(forms[i].file, f)) {
            if (file) *file = f;
            return forms[i].fn;
        }
    return NULL;
}

/* 1 and the form and row season of a league of the shape in its edition now. */
static int form_now(uint32_t obj, SeasonEuropeForm *f, int *season)
{
    const char *file = "";
    SeasonEuropeFormFn fn = on() && plain(obj) ? form_fn(obj, &file) : NULL;
    if (!fn) return 0;
    *season = season_sizes_row_season(obj, file);
    return *season >= 0 && fn(*season, f) && season_europe_po_valid(f);
}

/* 1 when the rules step gave the edition its stages. */
static int live(uint32_t obj, SeasonEuropeForm *f, int *season)
{
    return form_now(obj, f, season) && (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT) == f->brackets &&
           readable(rd32(g_mem, obj + COMP_STAGES));
}

/* ---- The rules step ---- */

void season_europe_po_rules(uint32_t obj)
{
    const char *file = "";
    if (!on() || !plain(obj) || !form_fn(obj, &file)) return;
    SeasonEuropeForm f;
    int season = -1, has = form_now(obj, &f, &season);
    int32_t count = (int32_t)rd32(g_mem, obj + COMP_STAGE_COUNT);
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    /* A save loads +0x2c, +0x30 and the stages after the constructor's set_up_rules: never undo a built edition. */
    if ((int32_t)rd32(g_mem, obj + COMP_STAGE_NOW) >= 0 && has && count == f.brackets) return;
    if (!has) {
        if (count > 0 && count <= SEASON_EUROPE_PO_MAX_BRACKETS) {
            for (int b = 0; readable(arr) && b < count; b++) wr32(g_mem, arr + 4u * (uint32_t)b, 0);
            wr32(g_mem, obj + COMP_STAGE_COUNT, 0);
            wr32(g_mem, obj + COMP_STAGE_NOW, 0xffffffffu);
        }
        return;
    }
    /* The array of one slot that another kind made holds one bracket; more take a new array (the old one stays in the
     * heap, as a stage of an old season does, season_playoffs.c drop_stage). */
    if (!readable(arr) || f.brackets > 1) {
        arr = season_sizes_game_malloc(4u * SEASON_EUROPE_PO_MAX_BRACKETS);
        if (!arr) return;
        memset(g_mem + arr, 0, 4u * SEASON_EUROPE_PO_MAX_BRACKETS);
        wr32(g_mem, obj + COMP_STAGES, arr);
    }
    for (int b = 0; b < f.brackets; b++) wr32(g_mem, arr + 4u * (uint32_t)b, 0);
    wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)f.brackets);
    wr32(g_mem, obj + COMP_STAGE_NOW, 0xffffffffu);
    season_shape_europe(obj, season, season_europe_po_clubs(&f));
}

/* ---- The brackets ---- */

/* The bracket number of a stage object of this edition, or -1. A stage of an old season can stay in the heap and its
 * block can go to another cup, so the stage must be a Cup_Stage of this league's record and edition. */
static int bracket_of(uint32_t obj, uint32_t stage, int brackets)
{
    if (!readable(stage) || rd32(g_mem, stage) != CUP_STAGE_VTABLE ||
        rd32(g_mem, stage + COMP_RECORD) != rd32(g_mem, obj + COMP_RECORD) ||
        rd16(g_mem, stage + COMP_YEAR) != rd16(g_mem, obj + COMP_YEAR))
        return -1;
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    for (int b = 0; readable(arr) && b < brackets; b++)
        if (rd32(g_mem, arr + 4u * (uint32_t)b) == stage) return b;
    return -1;
}

static int row_count(uint32_t obj)
{
    int n = (int16_t)rd16(g_mem, obj + COMP_CLUBS);
    return n > 0 && n <= SEASON_EUROPE_PO_MAX_ROWS ? n : 0;
}

static uint32_t row_club(uint32_t obj, int i)
{
    uint32_t table = rd32(g_mem, obj + COMP_TABLE);
    return readable(table) && i >= 0 && i < row_count(obj) ? rd32(g_mem, table + (uint32_t)i * ROW_SIZE) : 0;
}

static int row_of(uint32_t obj, uint32_t club)
{
    for (int i = 0; club && i < row_count(obj); i++)
        if (row_club(obj, i) == club) return i;
    return -1;
}

/* The round table of a bracket from EngFirst's (two rounds: a two-leg semi-final and a one-match final). */
static uint32_t round_table(uint32_t obj, const SeasonEuropeBracket *k, int *rounds)
{
    uint32_t outs = season_sizes_game_malloc(8);
    if (!outs) return 0;
    uint32_t ra[4] = {0, outs, outs + 4, 0};
    uint32_t eng = call_this(F_ENG_ROUNDS, obj, 4, ra);
    int eng_rounds = (int16_t)rd16(g_mem, outs);
    season_sizes_game_free(outs);
    if (rt_unwinding) return 0;
    *rounds = k->clubs == 4 ? 2 : 1;
    uint32_t table = readable(eng) && eng_rounds == 2 ? season_sizes_game_malloc((uint32_t)*rounds * ROUND_SIZE) : 0;
    uint32_t year = (uint32_t)(int16_t)rd16(g_mem, obj + COMP_YEAR);
    uint32_t semi = eng, final = eng + ROUND_SIZE;
    for (int r = 0; table && r < *rounds; r++) {
        int last = r == *rounds - 1, legs = last ? k->final_legs : k->legs;
        uint32_t t = table + (uint32_t)r * ROUND_SIZE;
        memcpy(g_mem + t, g_mem + (legs == 2 ? semi : final), ROUND_SIZE);
        wr16(g_mem, t + 0x07, last ? ID_FINAL : ID_SEMI);
        wr16(g_mem, t + 0x09, (uint16_t)r);
        wr16(g_mem, t + 0x18, (uint16_t)(last ? 2 : 4));
        wr16(g_mem, t + 0x1a, (uint16_t)(last ? 1 : 2));
        wr16(g_mem, t + 0x1c, (uint16_t)(r == 0 ? k->clubs : 0));
        wr16(g_mem, t + 0x1e, 0);
        if (r == 0) {
            /* The first round plays the list in fixed pairs (Cup::draw_round skips the draw 0x51e220, 0x51c5e4..0x51c5f1)
             * with list 0 at home first and no home swap of Cup::set_home_teams_for_round 0x51e870 (+0x0b bits 1 and 8,
             * 0x51e8b7..0x51ea3d), as the play-off of six (season_playoffs.c build_six). */
            wr16(g_mem, t + 0x0d, rd16(g_mem, t + 0x0d) | 0x200u);
            g_mem[t + 0x0b] &= (uint8_t)~0x09u;
        } else {
            /* The final of two semi-final winners is drawn (no fixed pairs), as the English play-off's. A two-leg final
             * takes the semi-final's deciding flags +0x0f, as season_playoffs.c build_stage does (0x51a6b3). */
            wr16(g_mem, t + 0x0d, rd16(g_mem, t + 0x0d) & ~0x200u);
            if (legs == 2) wr16(g_mem, t + 0x0f, rd16(g_mem, semi + 0x0f));
        }
        if (legs == 2) {
            g_mem[t + 0x21] = 2;
            g_mem[t + 0x22] = LEG_GAP;
        }
    }
    season_sizes_game_free(eng);
    if (!table || rt_unwinding) return rt_unwinding ? 0 : table;
    /* From today: the first round drawn tomorrow and played two days later; the final drawn the day after the last
     * semi-final match and played three days later; all at the clubs' grounds (venue 0). */
    int match0 = 3, after = match0 + (k->clubs == 4 && k->legs == 2 ? LEG_GAP : 0);
    season_playoffs_round_dates(table, 0, 1, match0, *rounds == 1 ? 2u : 1u, 0, year);
    if (*rounds == 2 && !rt_unwinding) season_playoffs_round_dates(table, 1, after + 1, after + 4, 2u, 0, year);
    return rt_unwinding ? 0 : table;
}

static uint32_t build_bracket(uint32_t obj, int b, const SeasonEuropeBracket *k, const int rows[])
{
    int rounds = 0, order[SEASON_EUROPE_PO_MAX_CLUBS];
    uint32_t table = round_table(obj, k, &rounds);
    uint32_t list = table ? season_sizes_game_malloc(4u * (uint32_t)k->clubs) : 0;
    if (!list) {
        season_sizes_game_free(table);
        return 0;
    }
    season_europe_po_order(k->clubs, k->clubs == 2 ? k->final_legs : k->legs, order);
    for (int i = 0; i < k->clubs; i++) wr32(g_mem, list + 4u * (uint32_t)i, row_club(obj, rows[order[i]]));
    uint32_t size[1] = {0xb2};
    uint32_t stage = call_cdecl(F_NEW, 1, size);
    if (rt_unwinding || !readable(stage)) {
        season_sizes_game_free(list);
        season_sizes_game_free(table);
        return 0;
    }
    uint32_t year = (uint32_t)(int16_t)rd16(g_mem, obj + COMP_YEAR);
    uint32_t args[15] = {obj, (uint32_t)k->clubs, list, (uint32_t)rounds, rd32(g_mem, obj + COMP_RECORD), table, year,
                         (uint32_t)b, 1, 0xa0, 0x14, 0, 0, 0, 0};       /* as season_playoffs.c build_stage */
    call_this(F_CUP_STAGE, stage, 15, args);
    if (rt_unwinding) return 0;
    wr32(g_mem, rd32(g_mem, obj + COMP_STAGES) + 4u * (uint32_t)b, stage);
    season_sizes_game_free(list);
    season_sizes_game_free(table);
    uint32_t r0[1] = {0};
    call_this(F_SET_UP_ROUND, stage, 1, r0);
    return rt_unwinding ? 0 : stage;
}

/* The draw waits for this season's cup final, at most CUP_WAIT days from the first day the table was complete. */
static struct { uint32_t obj; int year, day; } waiting;

static int cup_ready(uint32_t obj, uint32_t nation)
{
    int year = (int16_t)rd16(g_mem, obj + COMP_YEAR), today = (int16_t)rd16(g_mem, GAME_DATE);
    if (season_uefa_cup_final_played(nation) || rt_unwinding) return 1;
    if (waiting.obj != obj || waiting.year != year) waiting.obj = obj, waiting.year = year, waiting.day = today;
    int days = today - waiting.day;
    if (days < 0) days += 365;
    return days >= CUP_WAIT;
}

/* No play-off this season: the season closes with the table (0x6849d1). */
static void none(uint32_t obj, const char *why)
{
    wr32(g_mem, obj + COMP_STAGE_COUNT, 0);
    wr32(g_mem, obj + COMP_STAGE_NOW, 0xffffffffu);
    fprintf(stderr, "recomp: europe po: %s %d: no play-off: %s\n", season_change_file(obj),
            (int16_t)rd16(g_mem, obj + COMP_YEAR), why);
}

static void build(uint32_t obj, const SeasonEuropeForm *f, int season)
{
    int n = row_count(obj);
    uint32_t nation = readable(row_club(obj, 0)) ? rd32(g_mem, row_club(obj, 0) + CLUB_NATION) : 0;
    if (!n || !readable(nation)) {
        none(obj, "no table");
        return;
    }
    if (!cup_ready(obj, nation) || rt_unwinding) return;
    uint32_t cup = season_uefa_cup_final_played(nation) ? season_uefa_cup_winner(nation) : 0;
    if (rt_unwinding) return;
    int cup_row = row_of(obj, cup), direct = -1, places = -1, seeding = -1;
    if (f->first == 0) {
        places = season_uefa_league_places(nation, &seeding);
        if (rt_unwinding) return;
        direct = places - 1;
        /* The club that takes the cup place when the cup winner holds a league place: the runner-up to 2014/15 when it
         * holds none (season_uefa_seeding.c, assign_all step 4), else the best club with no place, a place lower. */
        if (cup_row >= 0 && cup_row < direct) {
            uint32_t ru = season_uefa_cup_runner_up(nation, seeding);
            int ru_row = rt_unwinding ? -1 : row_of(obj, ru);
            if (ru && ru_row >= direct) cup_row = ru_row;
        }
    }
    int first = season_europe_po_first_row(f, direct, cup_row, n), rows[SEASON_EUROPE_PO_MAX_BRACKETS][SEASON_EUROPE_PO_MAX_CLUBS];
    if (first < 0 || !season_europe_po_pick(f, first, cup_row, n, rows)) {
        char why[96];
        snprintf(why, sizeof why, "%d league places, first row %d of %d", places, first, n);
        none(obj, why);
        return;
    }
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    for (int b = 0; b < f->brackets; b++) wr32(g_mem, arr + 4u * (uint32_t)b, 0);     /* no pointer of last season */
    for (int b = 0; b < f->brackets; b++) {
        const SeasonEuropeBracket *k = &f->b[b];
        if (!build_bracket(obj, b, k, rows[b])) {
            if (rt_unwinding) return;
            /* Out of memory: the brackets made so far play, the season closes after them. */
            wr32(g_mem, obj + COMP_STAGE_COUNT, (uint32_t)b);
            if (b == 0) none(obj, "the stage was not made");
            else wr32(g_mem, obj + COMP_STAGE_NOW, (uint32_t)(b - 1));
            return;
        }
        fprintf(stderr, "recomp: europe po: %s %d: bracket %d drawn on day %d of %d: %d legs, final %d legs:",
                season_change_file(obj), season, b, (int16_t)rd16(g_mem, GAME_DATE), (int16_t)rd16(g_mem, GAME_DATE + 2),
                k->clubs == 4 ? k->legs : 0, k->final_legs);
        for (int i = 0; i < k->clubs; i++)
            fprintf(stderr, " %d %.40s%s", rows[b][i] + 1, club_name(row_club(obj, rows[b][i])), i + 1 < k->clubs ? "," : "");
        fprintf(stderr, " (league places %d, seeding %d, cup place %d %.40s)\n", places, seeding, cup_row + 1,
                club_name(row_club(obj, cup_row)));
    }
    wr32(g_mem, obj + COMP_STAGE_NOW, (uint32_t)(f->brackets - 1));
}

int season_europe_po_advance(uint32_t obj)
{
    SeasonEuropeForm f;
    int season;
    if (!live(obj, &f, &season)) return 0;
    if ((int32_t)rd32(g_mem, obj + COMP_STAGE_NOW) < 0) build(obj, &f, season);
    return 1;
}

int season_europe_po_result(uint32_t obj, int stage, uint32_t club, int code)
{
    SeasonEuropeForm f;
    int season;
    if (stage < 0 || stage >= SEASON_EUROPE_PO_MAX_BRACKETS || !live(obj, &f, &season) || stage >= f.brackets)
        return 0;
    if (code == 1)
        fprintf(stderr, "recomp: europe po: %s %d: bracket %d won by %.40s (place %d) on day %d of %d\n",
                season_change_file(obj), season, stage, club_name(club), row_of(obj, club) + 1,
                (int16_t)rd16(g_mem, GAME_DATE), (int16_t)rd16(g_mem, GAME_DATE + 2));
    return 1;
}

/* ---- The places ---- */

static struct { uint32_t club; int year; char file[24]; } winners[MAX_WINNERS];
static int winner_count;

static void remember(uint32_t club, int year, const char *file)
{
    for (int i = 0; i < winner_count; i++)
        if (winners[i].club == club && winners[i].year == year) return;
    if (winner_count == MAX_WINNERS) winner_count = 0;
    winners[winner_count].club = club;
    winners[winner_count].year = year;
    snprintf(winners[winner_count++].file, sizeof winners[0].file, "%s", file);
}

void season_europe_po_final_places(uint32_t obj)
{
    SeasonEuropeForm f;
    int season;
    if (!live(obj, &f, &season)) return;
    uint32_t arr = rd32(g_mem, obj + COMP_STAGES);
    int now = (int32_t)rd32(g_mem, obj + COMP_STAGE_NOW);
    for (int b = 0; b <= now && b < f.brackets; b++) {
        uint32_t stage = rd32(g_mem, arr + 4u * (uint32_t)b), list = readable(stage) ? rd32(g_mem, stage + CUP_LIST) : 0;
        if (bracket_of(obj, stage, f.brackets) != b || !g_mem[stage + CUP_COMPLETE] || !readable(list)) continue;
        uint32_t win = 0, best = 0;
        int best_row = SEASON_EUROPE_PO_MAX_ROWS;
        for (int i = 0; i < f.b[b].clubs; i++) {
            uint32_t club = rd32(g_mem, list + 6u * (uint32_t)i);
            int row = row_of(obj, club);
            if (g_mem[list + 6u * (uint32_t)i + 5] == 1) win = club;
            if (row >= 0 && row < best_row) best = club, best_row = row;
        }
        if (!readable(win) || !readable(best)) continue;
        remember(win, (int16_t)rd16(g_mem, obj + COMP_YEAR), season_change_file(obj));
        if (win == best) {
            fprintf(stderr, "recomp: europe po: %s %d: bracket %d: %.40s keeps its place %d\n", season_change_file(obj),
                    season, b, club_name(win), (int8_t)g_mem[win + CLUB_LAST_PLACE]);
            continue;
        }
        uint8_t keep = g_mem[win + CLUB_LAST_PLACE];
        g_mem[win + CLUB_LAST_PLACE] = g_mem[best + CLUB_LAST_PLACE];
        g_mem[best + CLUB_LAST_PLACE] = keep;
        fprintf(stderr, "recomp: europe po: %s %d: bracket %d: %.40s takes place %d for Europe, %.40s place %d\n",
                season_change_file(obj), season, b, club_name(win), (int8_t)g_mem[win + CLUB_LAST_PLACE],
                club_name(best), (int8_t)g_mem[best + CLUB_LAST_PLACE]);
    }
}

/* Uefa_Seeding::update_season, thiscall, no arguments: after it, the European place of each winner (a test line). */
void o_009035a0(void);
RT_WRAP(009035a0, europe_po_seeding)
{
    o_009035a0();
    if (rt_unwinding || !winner_count) return;
    uint32_t recs = rd32(g_mem, COMP_RECORDS);
    for (int i = 0; i < winner_count; i++) {
        uint32_t club = winners[i].club;
        int32_t id = (int32_t)rd32(g_mem, club + CLUB_UEFA_COMP);
        fprintf(stderr, "recomp: europe po: %s %d: winner %.40s: %s%.50s, entry code %d\n", winners[i].file,
                winners[i].year, club_name(club), id < 0 ? "no European place" : "",
                id >= 0 && readable(recs) ? win_str(recs + 0x6bu * (uint32_t)id + 4) : "", (int8_t)g_mem[club + CLUB_UEFA_CODE]);
    }
    winner_count = 0;
}

/* ---- The season change ---- */

static int table_done(uint32_t obj)
{
    uint32_t a[2] = {0, 0};
    return (call_this(rd32(g_mem, rd32(g_mem, obj) + 0x10), obj, 2, a) & 0xff) && !rt_unwinding;   /* check_complete */
}

int season_europe_po_holds(uint32_t obj)
{
    SeasonEuropeForm f;
    int season;
    return live(obj, &f, &season) && ((int32_t)rd32(g_mem, obj + COMP_STAGE_NOW) >= 0 || table_done(obj));
}

int season_europe_po_unfinished(int e, int year, const char **file)
{
    uint32_t buf[256];
    int n = season_change_entry_comps(e, buf, 256), seen = 0;
    for (int i = 0; i < n && !rt_unwinding; i++) {
        uint32_t obj = buf[i];
        if ((int16_t)rd16(g_mem, obj + COMP_YEAR) >= year || !season_europe_po_holds(obj)) continue;
        seen = 1;
        uint32_t a[2] = {1, 1};
        if ((int32_t)rd32(g_mem, obj + COMP_STAGE_NOW) < 0 ||
            !(call_this(rd32(g_mem, rd32(g_mem, obj) + 0x10), obj, 2, a) & 0xff)) {
            *file = season_change_file(obj);
            return 2;
        }
    }
    return seen;
}
