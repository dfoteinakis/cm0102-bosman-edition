/* The qualifying of the CONCACAF Gold Cup and of the OFC Nations Cup (0.7.4 slice 28c, items C33 and C35, issue 193;
 * season_nat_qual.h). Sources and decisions: docs/research/2026-12-02-concacaf-ofc.md.
 *
 * Each is an object of the class Eur_Super_Cup (ctor 0x57a100, vtable 0x969f80, size 0xb2) on its own new record, as the
 * Finalissima (season_gold_cup.c), in the international entry 1. The class is the Cup base with its own slots 0, 2, 15 and
 * 35 only (docs/research/2026-10-18-gold-cup-class.md section 7.1). The object plays the chain of its edition in its
 * stages (season_club_chain_game.c); the entrants are national teams:
 *   - the constructor takes two teams (0x57a500, called at 0x57a18e) and one round (0x57a3c0, at 0x57a1d6), which is never
 *     played: +0xb1 is set, so Cup::update_for_date 0x51f890 does no draw of the cup's own (0x51f9f9..0x51fa01) and calls
 *     slot 10 while the stages up to +0x30 are complete and +0x30 < +0x2c - 1 (0x51f8cb..0x51f904); then it ends the
 *     edition once (0x51f90c..0x51f92f: the honours, slot 12, and +0x4c);
 *   - the kind +0x42 is 4, as the Finalissima (the reason is at finalissima_make), and the stages take 4 too;
 *   - slot 2 (start_new_season 0x57a750) only runs the hooks of the season change. The next edition starts here, 25 days
 *     before its first match, with the steps of that function: the stages freed, Comp_Stats archived (0x4a1c50, 0x57a769),
 *     the year, +0x4c;
 *   - it has no winner: the honours, the staff records and the fate texts of a place in a stage do nothing.
 * A save keeps +0x2c, +0x30, +0x40, +0x4c, +0xb1 and the stages (Cup::save_cup_to_disk 0x5210f0: 0x521535, 0x521293,
 * 0x5212df; load 0x51fc00: 0x520c40, 0x51ff18, 0x52007e).
 *
 * Only with changing rules on. A nation that the data cannot field leaves its place empty (L28, logged): its tie has no
 * match and the other team is through, its group has a team fewer. When no tie or group of the edition has two teams,
 * nothing is played and the team that is there is through. */
#include "win.h"
#include "season.h"
#include "season_change.h"
#include "season_club_chain_game.h"
#include "season_comps.h"
#include "season_intl.h"
#include "season_nat_qual.h"
#include "season_nl.h"
#include "season_uefa_days.h"

#include <stdio.h>
#include <string.h>

#define ENTRY 1
#define SUPER_CTOR 0x0057a100u          /* Eur_Super_Cup, thiscall (year, record), ret 8 */
#define SUPER_SIZE 0xb2u
#define SUPER_VTABLE 0x00969f80u
#define GAME_NEW 0x00944cf1u
#define GAME_MALLOC 0x00944e46u
#define GAME_FREE 0x009452cau
#define TABLE_SORT 0x006827d0u          /* League table sort, thiscall (0) */
#define STATS_ARCHIVE 0x004a1c50u       /* Comp_Stats, thiscall (1) */

#define NATIONS 0xae23a8u
#define NATION_COUNT 0xae2350u
#define NATION_SIZE 0x122u
#define HOSTS 0xb5e134u                 /* HostCountry: +0 rows of 0x22 bytes, +4 the count (season_gold_cup.c) */
#define HOST_ROW 0x22u

#define F_RECORD 0x4u
#define F_STATS 0x8u
#define F_STAGES 0xcu
#define F_STAGE_COUNT 0x2cu
#define F_STAGE_NOW 0x30u
#define F_TEAMS 0x3eu
#define F_YEAR 0x40u
#define F_KIND 0x42u
#define F_DRAWN 0x45u
#define F_COMPLETE 0x4cu
#define F_BASE_DONE 0xb1u
#define F_TABLE 0xb1u
#define ROW_SIZE 0x3bu
#define CLUB_REPUTATION 0x80u
#define START_BEFORE 25
#define F_CUP_LIST 0xa7u                 /* Cup: entries of 6 bytes, +0 the club, +4 a seed byte (0x57a51e) */
#define KEPT_DIRECT 100

extern const SeasonCompDef season_nl_concacaf_comp;
extern const SeasonCompDef season_goldcup_qual_comp, season_ofc_qual_comp;
static uint32_t making_obj;             /* the object whose constructor runs now */
static int making_gold, making_start;

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

static uint32_t call_cdecl(uint32_t fn, int nargs, const uint32_t *args)
{
    Cpu saved = cpu;
    uint32_t r = rt_callback(fn, nargs, args);
    if (!rt_unwinding) cpu = saved;
    return r;
}

static uint32_t call_this(uint32_t fn, uint32_t self, int nargs, const uint32_t *args)
{
    Cpu saved = cpu;
    cpu.ecx = self;
    uint32_t r = rt_callback(fn, nargs, args);
    if (!rt_unwinding) cpu = saved;
    return r;
}

static const SeasonCompDef *def_of(int gold) { return gold ? &season_goldcup_qual_comp : &season_ofc_qual_comp; }
static uint32_t object_of(int gold) { return season_comps_on() ? season_comps_object(def_of(gold)) : 0; }
static int year_of(uint32_t obj) { return (int16_t)rd16(g_mem, obj + F_YEAR); }

/* 1 the Gold Cup's object, 0 the OFC's, -1 another object. */
static int which(uint32_t obj)
{
    if (!readable(obj) || !season_comps_on()) return -1;
    if (making_obj == obj) return making_gold;
    return obj == season_comps_object(&season_goldcup_qual_comp) ? 1 : obj == season_comps_object(&season_ofc_qual_comp) ? 0 : -1;
}

int season_nat_qual_is(uint32_t obj) { return which(obj) >= 0; }

int season_nat_qual_record(uint32_t rec)
{
    return rec && season_comps_on() &&
           (rec == season_comps_record_of(&season_goldcup_qual_comp) || rec == season_comps_record_of(&season_ofc_qual_comp) ||
            (making_obj && rd32(g_mem, making_obj + F_RECORD) == rec));
}

/* Changing rules on: the table's Gold Cups, then every two years (season_intl_gold_edition). Not that function: a new
 * game's records are chosen before its rules are set (season_comps.c wanted). */
static int gold_held(int y)
{
    int last = 0;
    for (int i = 0; i < season_nl_gold_cup_count; i++) {
        if (season_nl_gold_cups[i].year == y) return 1;
        if (season_nl_gold_cups[i].year > last) last = season_nl_gold_cups[i].year;
    }
    return last && y > last && (y - last) % 2 == 0;
}

static int ofc_held(int y) { return season_intl_edition("oceania_nations", y) != NULL; }

/* The finals year of the edition that starts in the object's year `start`, 0 with none. */
static int finals_of(int gold, int start)
{
    int y = season_nat_qual_next(gold, start - 1, gold ? gold_held : ofc_held);
    return y && season_nat_qual_start(gold, y) == start ? y : 0;
}

static const SeasonChain *chain_of(uint32_t obj)
{
    int gold = which(obj);
    return gold >= 0 && season_chain_on() ? season_chain(gold ? NATQ_GOLD : NATQ_OFC, year_of(obj)) : NULL;
}

static const SeasonChain *playing(uint32_t obj)
{
    const SeasonChain *c = chain_of(obj);
    return c && (int32_t)rd32(g_mem, obj + F_STAGE_COUNT) == c->stages ? c : NULL;
}

static long first_day(int gold, int start)
{
    const SeasonChain *c = season_chain(gold ? NATQ_GOLD : NATQ_OFC, start);
    return c ? season_chain_abs(&c->step[0][0].day[0], start) : 0;
}

/* ---- Nations ---- */

static uint32_t team_named(const char *name)
{
    int id = season_nl_nation_by_name(name);
    return id >= 0 && season_nl_nation_can_play(id) ? season_nl_nation_team(id) : 0;
}

int season_nat_qual_enters(int gold, int finals, uint32_t nation)
{
    const NatQualEdition *e = season_nat_qual_edition(gold, finals);
    char name[64];
    for (int list = 0; e && list < 2; list++)
        for (int i = 0; season_nat_qual_name(list ? e->out : e->teams, i, name, sizeof name); i++) {
            int id = season_nl_nation_by_name(name);
            if (id >= 0 && rd32(g_mem, NATIONS) + (uint32_t)id * NATION_SIZE == nation) return 1;
        }
    return 0;
}

/* The places of one league (0 is A) of the CONCACAF Nations League of `year`, the best first: the rows of season_nl_rank.
 * Its own groups must be over; the leagues end on different days, so season_nl_concacaf_results (every group) comes too
 * late for the play-in of November. The layout of season_nl.c: group g is the object (g 0) or stage g - 1, the groups of
 * the leagues in order; the stage count is the groups, and one more with quarter-finals. */
static int league_rows(int year, int league, SeasonNlRow *rows)
{
    uint32_t self = season_comps_object(&season_nl_concacaf_comp);
    const SeasonNlEdition *e = NULL;
    for (int i = 0; i < season_nl_edition_count; i++)
        if (!strcmp(season_nl_editions[i].confed, "CONCACAF") && (!e || season_nl_editions[i].year <= year)) e = &season_nl_editions[i];
    if (!readable(self) || !e || e->year > year || !rd32(g_mem, self + F_DRAWN) || league >= e->leagues) return 0;
    int groups = 0, first = 0, n = 0, slots = (int32_t)rd32(g_mem, self + F_STAGE_COUNT);
    for (int l = 0; l < e->leagues; l++) first += l < league ? e->groups[l] : 0, groups += e->groups[l];
    uint32_t arr = rd32(g_mem, self + F_STAGES), st0 = readable(arr) ? rd32(g_mem, arr) : 0;
    if (slots != groups + (e->byes > 0) || !readable(st0) || (int16_t)rd16(g_mem, st0 + F_YEAR) != year) return 0;
    for (int g = first; g < first + e->groups[league]; g++) {
        uint32_t st = g ? rd32(g_mem, arr + 4u * (uint32_t)(g - 1)) : self;
        uint32_t table = readable(st) ? rd32(g_mem, st + F_TABLE) : 0;
        int teams = readable(table) ? (int16_t)rd16(g_mem, st + F_TEAMS) : 0, want = teams ? (int16_t)rd16(g_mem, st + 0xa7u) : 0;
        if (teams <= 0 || want <= 0) return 0;
        for (int r = 0; r < teams; r++)
            if ((int8_t)g_mem[table + (uint32_t)r * ROW_SIZE + 0x11u] < want) return 0;
        uint32_t zero[1] = {0};
        call_this(TABLE_SORT, st, 1, zero);
        if (rt_unwinding) return 0;
        for (int r = 0; r < teams && n < NL_MAX_NATIONS; r++) {
            uint32_t row = table + (uint32_t)r * ROW_SIZE, at = row + 0xeu * rd32(g_mem, st + 0xadu);
            int id = season_nl_nation_of_club(rd32(g_mem, row)), gf = (int16_t)rd16(g_mem, at + 0x15), ga = (int16_t)rd16(g_mem, at + 0x17);
            if (id >= 0)
                rows[n++] = (SeasonNlRow){id, league, g - first + 1, r + 1, (int8_t)g_mem[row + 0x11], (int16_t)rd16(g_mem, at + 0x19),
                                          gf - ga, gf, 0};
        }
    }
    season_nl_rank(rows, n);
    return n;
}

/* Place pos of the rows, the rank-th best (from 0): the nation's team, or 0. */
static uint32_t ranked(const SeasonNlRow *rows, int n, int pos, int rank)
{
    for (int i = 0; i < n; i++)
        if (rows[i].pos == pos && !rank--) return season_nl_nation_can_play(rows[i].nation) ? season_nl_nation_team(rows[i].nation) : 0;
    return 0;
}

/* The Nations League edition that gives the places of the Gold Cup of a year: the one of the year before, after the table
 * (item 209: only two in four autumns hold one) the one before it. */
static int nl_year(int finals, int league, SeasonNlRow *rows, int *n)
{
    int y = finals == 2021 ? 2019 : finals - 1;
    *n = league_rows(y, league, rows);
    if (!*n && finals > 2027 && !rt_unwinding) *n = league_rows(--y, league, rows);
    return *n && !rt_unwinding ? y : 0;
}

/* The entrants from the Nations League. Returns 0 when the game holds no such edition (then the real entrants play). */
static int nl_teams(int finals, int phase, uint32_t *out)
{
    SeasonNlRow a[NL_MAX_NATIONS], b[NL_MAX_NATIONS], c[NL_MAX_NATIONS], all[NL_MAX_NATIONS];
    int na = 0, nb = 0, nc = 0, n = 0, year = finals >= 2021 ? nl_year(finals, 0, a, &na) : 0;
    if (!year || rt_unwinding) return 0;
    nc = league_rows(year, 2, c);
    if (finals < 2025) {
        nb = league_rows(year, 1, b);
        if (rt_unwinding || !nb || !nc) return 0;
        for (int k = 0; k < 4; k++) out[n++] = ranked(a, na, 3, k);
        for (int k = 0; k < 4; k++) out[n++] = ranked(b, nb, 2, k);
        for (int k = 0; k < 4; k++) out[n++] = ranked(c, nc, 1, k);
        return n;
    }
    if (rt_unwinding || !nc) return 0;
    /* W 2024-25 CONCACAF Nations League Play-in, "Summary". */
    uint32_t low[4] = {ranked(c, nc, 2, 0), ranked(c, nc, 1, 2), ranked(c, nc, 1, 1), ranked(c, nc, 1, 0)};
    for (int k = 0; k < 4; k++) out[n++] = low[k], out[n++] = ranked(a, na, k < 2 ? 5 : 6, k % 2);
    if (phase < 1) return n;
    int winners[4], nw = 0, m = season_nl_concacaf_results(year, all, winners, &nw);
    nb = league_rows(year, 1, b);
    if (rt_unwinding || m < 8 || nw < 4 || !nb) return 0;
    for (int i = 0; i < m && n < 12; i++) {                 /* the byes (group 0) and the first two of each group that lost */
        if (all[i].league || (all[i].group > 0 && all[i].pos > 2)) continue;
        int won = 0;
        for (int w = 0; w < nw; w++) won |= winners[w] == all[i].nation;
        if (!won) out[n++] = season_nl_nation_team(all[i].nation);
    }
    while (n < 12) out[n++] = 0;
    for (int k = 0; k < 4; k++) out[n++] = ranked(a, na, 3 + k / 2, k % 2);
    for (int k = 0; k < 2; k++) out[n++] = ranked(b, nb, 2, k);
    return n;
}

/* What the object keeps of its edition, in the cup's own list of clubs (+0xa7, +0x3e), which the base cup never plays and a
 * save holds: the seed byte (+4) is the place in the chain's list from 1, or from KEPT_DIRECT + 1 a team that goes straight
 * to the Gold Cup. The Nations League can draw its next edition before the Gold Cup's draw (June 2023: its finals end on 18
 * June, the qualifying on the 20th), and its tables are then gone. The list has no empty entry. */
static int kept(uint32_t obj, int direct, uint32_t *out, int max)
{
    uint32_t list = readable(obj) ? rd32(g_mem, obj + F_CUP_LIST) : 0;
    int n = readable(list) ? (int16_t)rd16(g_mem, obj + F_TEAMS) : 0, count = 0;
    memset(out, 0, sizeof out[0] * (size_t)max);
    for (int i = 0; i < n; i++) {
        uint32_t at = list + 6u * (uint32_t)i;
        int place = (int)g_mem[at + 4] - 1 - (direct ? KEPT_DIRECT : 0);
        if (place < 0 || place >= max || (!direct && place >= KEPT_DIRECT)) continue;
        out[place] = rd32(g_mem, at);
        if (place >= count) count = place + 1;
    }
    return count;
}

static void keep(uint32_t obj, const uint32_t *team, int n, const uint32_t *direct, int m)
{
    uint32_t old = rd32(g_mem, obj + F_CUP_LIST), sz[1] = {6u * (uint32_t)(n + m > 2 ? n + m : 2)}, fr[1] = {old};
    int count = 0;
    for (int i = 0; i < n; i++) count += team[i] != 0;
    for (int i = 0; i < m; i++) count += direct[i] != 0;
    if (count < 2) return;
    uint32_t list = call_cdecl(GAME_MALLOC, 1, sz);
    if (rt_unwinding || !readable(list)) return;
    memset(g_mem + list, 0, sz[0]);
    uint32_t at = list;
    for (int i = 0; i < n + m; i++) {
        uint32_t t = i < n ? team[i] : direct[i - n];
        if (!t) continue;
        wr32(g_mem, at, t);
        g_mem[at + 4] = (uint8_t)(i < n ? i + 1 : KEPT_DIRECT + 1 + i - n);
        at += 6;
    }
    if (readable(old)) call_cdecl(GAME_FREE, 1, fr);
    wr32(g_mem, obj + F_CUP_LIST, list);
    wr16(g_mem, obj + F_TEAMS, (uint16_t)count);
}

/* An edition that starts keeps nothing yet: the seed bytes are 0. */
static void forget(uint32_t obj)
{
    uint32_t list = rd32(g_mem, obj + F_CUP_LIST);
    for (int i = 0; readable(list) && i < (int16_t)rd16(g_mem, obj + F_TEAMS); i++) g_mem[list + 6u * (uint32_t)i + 4] = 0;
}

int season_nat_qual_direct(int finals, uint32_t *out, int max)
{
    uint32_t obj = object_of(1);
    return readable(obj) && year_of(obj) == season_nat_qual_start(1, finals) ? kept(obj, 1, out, max) : 0;
}

/* The entrants of an edition into out (the chain's list): from the Nations League, else the real ones. The count. */
static int entrants(int gold, int finals, int phase, uint32_t *out, int log)
{
    const NatQualEdition *e = season_nat_qual_edition(gold, finals);
    char name[64];
    memset(out, 0, sizeof out[0] * NATQ_MAX);
    int n = gold ? nl_teams(finals, phase, out) : 0;
    if (rt_unwinding || !e) return 0;
    if (n) {
        if (log)
            for (int i = 0; i < n; i++)
                if (!out[i]) fprintf(stderr, "recomp: national qualifying: gold cup %d: place %d is empty (L28)\n", finals, i + 1);
        return n;
    }
    for (; n < NATQ_MAX && season_nat_qual_name(e->teams, n, name, sizeof name); n++) {
        out[n] = team_named(name);
        if (rt_unwinding) return 0;
        if (!out[n] && log)
            fprintf(stderr, "recomp: national qualifying: %s %d: the data cannot field %s, its place stays empty (L28)\n",
                    gold ? "gold cup" : "ofc", finals, name);
    }
    return n;
}

int season_nat_qual_list(uint32_t obj, const SeasonChain *c, int phase, uint32_t *out)
{
    uint32_t teams[NATQ_MAX];
    int gold = which(obj), n = season_chain_list(c);
    memset(out, 0, sizeof out[0] * CHAIN_CLUBS);
    int have = kept(obj, 0, teams, NATQ_MAX);
    if (!have) have = entrants(gold, finals_of(gold, year_of(obj)), phase, teams, 1);
    for (int i = 0; i < have && i < n; i++) out[i] = teams[i];
    return n;
}

int season_nat_qual_through(uint32_t obj)
{
    int gold = which(obj);
    const NatQualEdition *e = gold >= 0 ? season_nat_qual_edition(gold, finals_of(gold, year_of(obj))) : NULL;
    return e ? e->through : 1;
}

/* ---- Results ---- */

/* 1 when a tie or a group of the first phase has two teams. */
static int can_play(int gold, int finals, const SeasonChain *c, uint32_t *only)
{
    uint32_t teams[NATQ_MAX];
    uint32_t obj = object_of(gold);
    int n = readable(obj) && year_of(obj) == season_nat_qual_start(gold, finals) ? kept(obj, 0, teams, NATQ_MAX) : 0;
    if (!n) n = entrants(gold, finals, 0, teams, 0);
    int at = 0, plays = 0;
    *only = 0;
    for (int k = 0; k < c->steps[0]; k++) {
        const ChainStep *s = &c->step[0][k];
        int per = s->kind == 'K' ? 2 * s->all : s->all * s->size, have = 0;
        for (int i = 0; i < per && at + i < n; i++)
            if (teams[at + i]) have++, *only = teams[at + i];
        if (s->kind == 'K' && s->rule == 'b')
            for (int t = 0; t < s->all && at + 2 * t + 1 < n; t++) plays |= teams[at + 2 * t] && teams[at + 2 * t + 1];
        else plays |= s->kind == 'K' ? have > s->all : have >= 2;
        at += per;
    }
    return plays;
}

static int group_over(uint32_t stage)
{
    uint32_t table = readable(stage) ? rd32(g_mem, stage + F_TABLE) : 0;
    int teams = readable(table) ? (int16_t)rd16(g_mem, stage + F_TEAMS) : 0;
    for (int r = 0; r < teams; r++)
        if ((int8_t)g_mem[table + (uint32_t)r * ROW_SIZE + 0x11u] < (int16_t)rd16(g_mem, stage + 0xa7u)) return 0;
    return teams > 0;
}

int season_nat_qual_winners(int gold, int finals, uint32_t *out, int max)
{
    uint32_t obj = object_of(gold);
    const NatQualEdition *e = season_nat_qual_edition(gold, finals);
    if (!readable(obj) || !e || !season_changing_rules() || year_of(obj) != season_nat_qual_start(gold, finals)) return 0;
    const SeasonChain *c = chain_of(obj);
    if (!c) return 0;
    if (!playing(obj)) {                                    /* nothing to play: the one team that is there */
        uint32_t only;
        if (can_play(gold, finals, c, &only) || rt_unwinding || !only || max < 1) return 0;
        out[0] = only;
        return 1;
    }
    const ChainStep *s = &c->step[c->phases - 1][0];
    if (!season_chain_last(obj, c)) return 0;
    if (s->kind == 'K') {
        return season_chain_decided(obj, c, c->phases - 1) ? season_chain_through(obj, c, c->phases - 1, 1, out, max) : 0;
    }
    int n = 0;
    for (int k = 0; k < c->steps[c->phases - 1]; k++) {
        s = &c->step[c->phases - 1][k];
        for (int g = 0; g < s->all; g++) {
            uint32_t arr = rd32(g_mem, obj + F_STAGES), stage = rd32(g_mem, arr + 4u * (uint32_t)(s->stage + g)), zero[1] = {0};
            if (!group_over(stage)) return 0;
            call_this(TABLE_SORT, stage, 1, zero);
            if (rt_unwinding) return 0;
            for (int p = 0; p < e->through && n < max; p++) {
                uint32_t t = season_chain_table_club(obj, s, g, p);
                if (t) out[n++] = t;
            }
        }
    }
    return n;
}

int season_nat_qual_losers(int gold, int finals, uint32_t *out, int max)
{
    uint32_t obj = object_of(gold);
    if (!readable(obj) || year_of(obj) != season_nat_qual_start(gold, finals) || !playing(obj)) return 0;
    const SeasonChain *c = playing(obj);
    return season_chain_last(obj, c) ? season_chain_through(obj, c, c->phases - 1, 0, out, max) : 0;
}

/* 1 when this game plays the qualifying of those finals: the record is in the data (a save of 0.7.3 has none), and the
 * first match comes after the start of the game. */
static int in_game(int gold, int finals)
{
    const NatQualEdition *e = season_nat_qual_edition(gold, finals);
    int start = season_nat_qual_start(gold, finals);
    return e && season_comps_on() && season_changing_rules() && season_chain_on() && season_comps_record(def_of(gold)->record) &&
           first_day(gold, start) > season_abs_day(season_start_year(), 8, 15);
}

long season_nat_qual_last_day(int gold, int finals)
{
    if (!in_game(gold, finals)) return 0;
    int start = season_nat_qual_start(gold, finals);
    const SeasonChain *c = season_chain(gold ? NATQ_GOLD : NATQ_OFC, start);
    const ChainStep *s = c ? &c->step[c->phases - 1][0] : NULL;
    return s ? season_chain_abs(&s->day[s->days - 1], start) : 0;
}

void season_nat_qual_form(int gold, int finals, char *out, int room)
{
    uint32_t teams[NATQ_MAX];
    char form[CHAIN_FORM_MAX];
    *out = 0;
    if (!season_nat_qual_winners(gold, finals, teams, NATQ_MAX) || rt_unwinding || !playing(object_of(gold))) return;
    season_chain_form(playing(object_of(gold)), form, sizeof form);
    snprintf(out, (size_t)room, "%s>", form);
}

/* ---- The object ---- */

/* Each day from 12 days before the first match of a phase to its draw: the teams of the edition as they are now. The places
 * of a phase that is drawn do not change. */
static void refresh(uint32_t obj)
{
    const SeasonChain *c = playing(obj);
    int32_t now = (int32_t)rd32(g_mem, obj + F_STAGE_NOW);
    int gold = which(obj), finals = finals_of(gold, year_of(obj)), ph = -1;
    for (int p = 0; c && p < c->phases; p++)
        if (c->step[p][0].stage == now + 1) ph = p;
    if (ph < 0 || season_chain_today() < season_chain_abs(&c->step[ph][0].day[0], year_of(obj)) - 12) return;
    uint32_t have[NATQ_MAX], team[NATQ_MAX], direct[16];
    int n = entrants(gold, finals, ph, team, 0), m = 0, h = kept(obj, 0, have, NATQ_MAX);
    if (rt_unwinding || !n) return;
    int drawn = ph ? season_chain_list_at(c, ph, 0) : 0;
    for (int i = 0; i < drawn && h; i++) team[i] = have[i];
    if (gold && finals >= 2021) m = season_gold_cup_direct(finals, direct, 16);
    if (gold && !m && !rt_unwinding) m = kept(obj, 1, direct, 16);
    if (!rt_unwinding) keep(obj, team, n > drawn ? n : drawn, direct, m);
}

static void set_up(uint32_t obj)
{
    const SeasonChain *c = chain_of(obj);
    uint32_t only;
    g_mem[obj + F_BASE_DONE] = 1;
    wr32(g_mem, obj + F_COMPLETE, 0);
    if (c && can_play(which(obj), finals_of(which(obj), year_of(obj)), c, &only)) {
        season_chain_set_up(obj, c, 0);
        return;
    }
    if (rt_unwinding) return;
    season_chain_set_up(obj, NULL, 0);
    fprintf(stderr, "recomp: national qualifying: %s %d: no two teams, nothing is played (L28)\n",
            which(obj) ? "gold cup" : "ofc", year_of(obj));
}

/* The next edition on its own day. */
static void next_edition(uint32_t obj)
{
    int gold = which(obj), y = season_nat_qual_next(gold, year_of(obj), gold ? gold_held : ofc_held);
    int start = y ? season_nat_qual_start(gold, y) : 0;
    if (!start || !season_changing_rules() || season_chain_today() < first_day(gold, start) - START_BEFORE) return;
    uint32_t stats = rd32(g_mem, obj + F_STATS), one[1] = {1};
    season_chain_set_up(obj, NULL, 0);                      /* frees the stages of the edition that ended */
    if (!rt_unwinding && readable(stats)) call_this(STATS_ARCHIVE, stats, 1, one);
    if (rt_unwinding) return;
    wr16(g_mem, obj + F_YEAR, (uint16_t)start);
    forget(obj);
    set_up(obj);
    if (!rt_unwinding) fprintf(stderr, "recomp: national qualifying: %s of %d starts\n", gold ? "gold cup" : "ofc nations cup", y);
}

static void qual_start(void)                                /* slot 2 */
{
    uint32_t self = cpu.ecx;
    season_change_start(self, 0);
    if (!rt_unwinding) season_change_start(self, 1);
    if (!rt_unwinding) rt_ret_stdcall(0, 0);
}

static void qual_update(void)                               /* slot 5, thiscall (Date *today, int), ret 8 */
{
    if (which(cpu.ecx) >= 0) {
        Cpu saved = cpu;
        uint32_t obj = cpu.ecx;
        next_edition(obj);
        if (!rt_unwinding) refresh(obj);
        if (rt_unwinding) return;
        cpu = saved;
    }
    rt_jump(0x51f890u);
}

static void qual_advance(void)                              /* slot 10, thiscall () */
{
    const SeasonChain *c = playing(cpu.ecx);
    if (c) season_chain_advance(cpu.ecx, c);
    if (!rt_unwinding) rt_ret_cdecl(0);
}

static void qual_honours(void) { rt_ret_cdecl(0); }         /* slot 12, thiscall (): no winner */
static void qual_staff(void) { rt_ret_stdcall(0, 6); }      /* slot 17, ret 0x18 */
static void qual_fate(void) { rt_jump(0x48c6d0u); }         /* slot 18, the Comp's own text */

int season_nat_qual_base(uint32_t obj, uint32_t two[2])
{
    if (!making_obj || obj != making_obj) return 0;
    uint32_t teams[NATQ_MAX];
    int n = entrants(making_gold, finals_of(making_gold, making_start), 0, teams, 0), m = 0;
    if (rt_unwinding) return 1;
    for (int i = 0; i < n && m < 2; i++)
        if (teams[i]) two[m++] = teams[i];
    for (int id = 0; id < (int)rd32(g_mem, NATION_COUNT) && m < 2; id++) {
        uint32_t t = season_nl_nation_can_play(id) ? season_nl_nation_team(id) : 0;
        if (rt_unwinding) return 1;
        if (t && (m == 0 || t != two[0])) two[m++] = t;
    }
    return 1;
}

/* A host row of the HostCountry table for each edition at one place (as gold_host_rows of season_gold_cup.c, which gives
 * the layout): the venue code plays a match with venue flag 4 at the host's national stadium (0x85c5ff..0x85c61c,
 * 0x85c727..0x85c78b). The rows are in the save with the table. */
static void host_rows(uint32_t rec, int gold)
{
    uint32_t hc = rd32(g_mem, HOSTS), key = rd32(g_mem, rec);
    uint32_t rows = readable(hc) ? rd32(g_mem, hc) : 0;
    int count = readable(hc) ? (int16_t)rd16(g_mem, hc + 4u) : 0;
    if (!readable(rows) || count <= 0 || count > 1000) return;
    struct { int year, nation, cycle; } plan[16];
    int n = 0;
    for (int i = 0; i < season_nat_qual_edition_count && n < 16; i++) {
        const NatQualEdition *e = &season_nat_qual_editions[i];
        int id = *e->host && !strcmp(e->file, gold ? NATQ_GOLD : NATQ_OFC) ? season_nl_nation_by_name(e->host) : -1, have = 0;
        for (int k = 0; k < count; k++)
            if (rd32(g_mem, rows + (uint32_t)k * HOST_ROW) == key) {
                /* A row with a cycle moves on once its year is past (daily_update 0x5faafa..0x5fab01). */
                int y = (int16_t)rd16(g_mem, rows + (uint32_t)k * HOST_ROW + 4u), cycle = g_mem[rows + (uint32_t)k * HOST_ROW + 0x21u];
                have |= y == e->start || (cycle > 0 && y > e->start && (y - e->start) % cycle == 0);
            }
        if (id < 0 || have) continue;
        /* After the table the last row's form stays (Q248): the OFC host of 2024 every four years. */
        int last = !gold && i + 1 == season_nat_qual_edition_count;
        plan[n].year = e->start, plan[n].nation = id, plan[n++].cycle = last ? 4 : 0;
    }
    if (!n) return;
    uint32_t sz[1] = {(uint32_t)(count + n) * HOST_ROW}, now = call_cdecl(GAME_MALLOC, 1, sz), fr[1] = {rows};
    if (rt_unwinding || !readable(now)) return;
    memset(g_mem + now, 0, sz[0]);
    memcpy(g_mem + now, g_mem + rows, (size_t)count * HOST_ROW);
    call_cdecl(GAME_FREE, 1, fr);
    if (rt_unwinding) return;
    for (int k = 0; k < n; k++) {
        uint32_t row = now + (uint32_t)(count + k) * HOST_ROW;
        wr32(g_mem, row, key);
        wr16(g_mem, row + 4u, (uint32_t)plan[k].year);
        for (int j = 0; j < 6; j++) wr32(g_mem, row + 6u + 4u * (uint32_t)j, 0xffffffffu);
        wr32(g_mem, row + 6u, (uint32_t)plan[k].nation);
        wr8(g_mem, row + 0x1eu, 0xfd);                      /* the choice is fixed */
        wr16(g_mem, row + 0x1fu, 1);
        wr8(g_mem, row + 0x21u, (uint8_t)plan[k].cycle);
    }
    wr32(g_mem, hc, now);
    wr16(g_mem, hc + 4u, (uint32_t)(count + n));
}

/* The first edition whose first match comes after the game's day (a new game: after 15 August of the start year, the
 * update day of the entry). */
static int first_start(int gold, int season)
{
    long today = season_chain_today(), from = season_abs_day(season_start_year(), 8, 15);
    if (today < from) today = from;
    int start = season - 1;
    for (int i = 0; i < 16; i++) {
        int y = season_nat_qual_next(gold, start, gold ? gold_held : ofc_held);
        if (!y) return 0;
        start = season_nat_qual_start(gold, y);
        if (first_day(gold, start) > today) return start;
    }
    return 0;
}

static uint32_t make(const SeasonCompDef *d, uint32_t rec, int year, int loading)
{
    int gold = d == &season_goldcup_qual_comp, start = loading ? year : first_start(gold, year);
    if (!loading && !season_changing_rules()) return 0;
    uint32_t v = start ? season_comps_vtable(d, SUPER_VTABLE, 40) : 0, size[1] = {SUPER_SIZE};
    if (!v) return 0;
    season_comps_set_slot(v, 2, "nat_qual_start", qual_start);
    season_comps_set_slot(v, 5, "nat_qual_update", qual_update);
    season_comps_set_slot(v, 10, "nat_qual_advance", qual_advance);
    season_comps_set_slot(v, 12, "nat_qual_honours", qual_honours);
    season_comps_set_slot(v, 17, "nat_qual_staff", qual_staff);
    season_comps_set_slot(v, 18, "nat_qual_fate", qual_fate);
    uint32_t obj = call_cdecl(GAME_NEW, 1, size), ca[2] = {(uint32_t)start, rec};
    if (rt_unwinding || !readable(obj)) return 0;
    making_obj = obj, making_gold = gold, making_start = start;
    obj = call_this(SUPER_CTOR, obj, 2, ca);
    if (!rt_unwinding && readable(obj)) {
        wr32(g_mem, obj, v);
        wr8(g_mem, obj + F_KIND, 4);
        if (!loading) set_up(obj);
        if (!rt_unwinding) host_rows(rec, gold);
    }
    making_obj = 0;
    return rt_unwinding || !readable(obj) ? 0 : obj;
}

/* Season s holds an edition (its first match comes from 15 August of s to 14 August of s + 1). The object is made once,
 * in the first such season from the start season on, and stays. */
static int held(const SeasonCompDef *d, int s)
{
    int gold = d == &season_goldcup_qual_comp;
    if (!season_next_rules() && !season_changing_rules()) return 0;
    for (int start = s; start <= s + 1; start++) {
        int y = finals_of(gold, start);
        long day = y ? first_day(gold, start) : 0;
        if (day > season_abs_day(s, 8, 15) && day <= season_abs_day(s + 1, 8, 15)) return 1;
    }
    return 0;
}

const SeasonCompDef season_goldcup_qual_comp = {"goldcup_qualifying", NATQ_GOLD, "CONCACAF Gold Cup Qualifying", ENTRY, make,
                                                "World Cup CONCACAF Qualifying Section", "Gold Cup Qualifying", 12, 0, held};
const SeasonCompDef season_ofc_qual_comp = {"ofc_nations_qualifying", NATQ_OFC, "OFC Nations Cup Qualifying", ENTRY, make,
                                            "World Cup Oceania Qualifying Section", "OFC Nations Cup Qualifying", 12, 0, held};
